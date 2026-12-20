// SPDX-License-Identifier: GPL-3.0-or-later
#include "dockpreview.hpp"
#include <QApplication>
#include <QIcon>
#include <QLinearGradient>
#include <QPainter>
#include <QPainterPath>
#include <QRadialGradient>
#include <QStyle>
#include <algorithm>

namespace luvarek
{
namespace
{
constexpr int kCategoryIcons = 5;
const char *const kCategoryNames[kCategoryIcons] = {"applications-internet", "applications-office",
                                                     "applications-graphics", "applications-multimedia",
                                                     "applications-system"};
const QStyle::StandardPixmap kCategoryFallback[kCategoryIcons] = {
    QStyle::SP_DriveNetIcon, QStyle::SP_FileIcon, QStyle::SP_DesktopIcon, QStyle::SP_MediaPlay,
    QStyle::SP_ComputerIcon};

QColor alpha(QColor c, int percent)
{
    c.setAlpha(qRound(std::clamp(percent, 0, 100) * 255 / 100.0));
    return c;
}

// The three system indicators of LUVAREK's dock (dockindicators.hpp), at one size.
void indicator(QPainter &p, const QRectF &cell, const QPalette &pal, const QString &style, const QString &label,
               const QString &value, double fraction)
{
    const QColor fg = pal.color(QPalette::WindowText), accent = pal.color(QPalette::Highlight);
    p.save();
    QFont f = p.font();
    if (style == "text") {
        f.setPixelSize(std::max(6, int(cell.height() / 3.4)));
        p.setFont(f);
        p.setPen(fg);
        p.drawText(cell, Qt::AlignCenter, label + "\n" + value);
        p.restore();
        return;
    }
    const qreal e = std::min(cell.width(), cell.height());
    const QRectF r(cell.center().x() - e / 2 + 2, cell.top() + 1, e - 4, e - 6);
    QColor track = fg;
    track.setAlpha(45);
    p.setPen(QPen(track, 1.6));
    p.setBrush(Qt::NoBrush);
    p.drawEllipse(r);
    if (style == "marbles") {
        QPainterPath clip;
        clip.addEllipse(r);
        p.setClipPath(clip);
        QColor fill = accent;
        fill.setAlpha(115);
        p.fillRect(QRectF(r.left(), r.bottom() - r.height() * fraction, r.width(), r.height() * fraction), fill);
        p.setClipping(false);
    } else {
        p.setPen(QPen(accent, 1.6, Qt::SolidLine, Qt::RoundCap));
        p.drawArc(r, 90 * 16, -int(fraction * 5760));
    }
    f.setPixelSize(std::max(6, int(e / 4)));
    p.setFont(f);
    p.setPen(fg);
    p.drawText(r, Qt::AlignCenter, value);
    f.setPixelSize(std::max(5, int(e / 6)));
    p.setFont(f);
    p.drawText(QRectF(r.x() - 2, cell.top() + e - 7, r.width() + 4, 7), Qt::AlignCenter, label);
    p.restore();
}
} // namespace

DesktopPreview::DesktopPreview(QWidget *parent) : QWidget(parent)
{
    setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Preferred);
}

void DesktopPreview::setState(const DesktopPreviewState &s)
{
    const bool newBackground = s.wallpaper.cacheKey() != state.wallpaper.cacheKey() ||
                               s.palette.color(QPalette::Window) != state.palette.color(QPalette::Window) ||
                               s.palette.color(QPalette::Highlight) != state.palette.color(QPalette::Highlight);
    state = s;
    if (newBackground || background.isNull())
        renderBackground();
    update();
}

void DesktopPreview::resizeEvent(QResizeEvent *)
{
    renderBackground();
}

void DesktopPreview::renderBackground()
{
    const QSize size = this->size().expandedTo({1, 1});
    background = QPixmap(size);
    QPainter p(&background);
    p.setRenderHint(QPainter::Antialiasing);
    p.setRenderHint(QPainter::SmoothPixmapTransform);
    if (!state.wallpaper.isNull()) {
        const QPixmap w = state.wallpaper.scaled(size, Qt::KeepAspectRatioByExpanding, Qt::SmoothTransformation);
        p.drawPixmap((size.width() - w.width()) / 2, (size.height() - w.height()) / 2, w);
    } else {
        const QColor accent = state.palette.color(QPalette::Highlight), window = state.palette.color(QPalette::Window);
        QLinearGradient g(0, 0, size.width(), size.height());
        g.setColorAt(0, accent.darker(170));
        g.setColorAt(1, window);
        p.fillRect(background.rect(), g);
        // A few soft shapes, so transparency and Frost have something to show.
        for (int i = 0; i < 3; ++i) {
            QRadialGradient r(size.width() * (0.2 + 0.3 * i), size.height() * (0.75 - 0.2 * i), size.height() * 0.45);
            QColor c = i == 1 ? accent.lighter(130) : accent;
            c.setAlpha(110);
            r.setColorAt(0, c);
            c.setAlpha(0);
            r.setColorAt(1, c);
            p.fillRect(background.rect(), r);
        }
    }
    p.end();
    // Frost: a cheap blur of the desktop behind the dock.
    frosted = background.scaled(std::max(1, size.width() / 10), std::max(1, size.height() / 10), Qt::IgnoreAspectRatio,
                                Qt::SmoothTransformation)
                  .scaled(size, Qt::IgnoreAspectRatio, Qt::SmoothTransformation);
    thick = std::clamp<qreal>(qRound(size.height() * 0.17), 26, 46);
    icon = qRound(thick * 0.62);
}

QPixmap DesktopPreview::shaped(const QString &name, QStyle::StandardPixmap fallback, int size) const
{
    QIcon source = QIcon::fromTheme(name);
    if (source.isNull())
        source = style()->standardIcon(fallback);
    const QString shape = state.dock ? state.dock->iconShape : QStringLiteral("native");
    const qreal dpr = devicePixelRatioF();
    const int px = qRound(size * dpr);
    QPixmap pm(px, px);
    pm.fill(Qt::transparent);
    QPainter p(&pm);
    p.setRenderHint(QPainter::Antialiasing);
    p.setRenderHint(QPainter::SmoothPixmapTransform);
    if (shape == "native") {
        p.drawPixmap(QRect(0, 0, px, px), source.pixmap(px, px));
    } else {
        // As shapedIcon() in LUVAREK (panel/iconshape.hpp).
        const QRectF r(1, 1, px - 2, px - 2);
        QPainterPath path;
        if (shape == "marbles")
            path.addEllipse(r);
        else
            path.addRoundedRect(r, shape == "rounded" ? px * .22 : 0, shape == "rounded" ? px * .22 : 0);
        p.setClipPath(path);
        p.fillPath(path, state.palette.color(QPalette::Highlight).darker(140));
        const int inner = int(px * .72);
        p.drawPixmap((px - inner) / 2, (px - inner) / 2, source.pixmap(inner, inner));
        if (shape == "marbles") {
            QRadialGradient g(px * .30, px * .18, px * .85);
            g.setColorAt(0, QColor(255, 255, 255, 105));
            g.setColorAt(.48, QColor(255, 255, 255, 0));
            g.setColorAt(1, QColor(0, 0, 0, 105));
            p.fillPath(path, g);
        }
    }
    p.end();
    pm.setDevicePixelRatio(dpr);
    return pm;
}

QList<DesktopPreview::Item> DesktopPreview::items(int module, bool vertical) const
{
    Q_UNUSED(vertical);
    QList<Item> out;
    const DockTheme d = state.dock.value_or(DockTheme{});
    const QPalette pal = state.palette;
    const qreal i = icon;
    auto iconItem = [&](const QString &name, QStyle::StandardPixmap fb, qreal size, qreal zoom = 1, bool running = false) {
        const QPixmap pm = shaped(name, fb, int(size * zoom));
        out << Item{size, [pm, size, zoom, running, pal, this](QPainter &p, const QRectF &r, bool v) {
                        const qreal s = size * zoom;
                        // A magnified icon grows away from the screen edge.
                        QPointF c = r.center();
                        const QString e = edgeOf();
                        if (zoom > 1) {
                            const qreal grow = (s - size) / 2;
                            if (e == "bottom")
                                c.ry() -= grow;
                            else if (e == "top")
                                c.ry() += grow;
                            else if (e == "left")
                                c.rx() += grow;
                            else
                                c.rx() -= grow;
                        }
                        p.drawPixmap(QRectF(c.x() - s / 2, c.y() - s / 2, s, s), pm, pm.rect());
                        if (running) {
                            p.setPen(Qt::NoPen);
                            p.setBrush(pal.color(QPalette::Highlight));
                            const QPointF dot = v ? QPointF(e == "right" ? r.left() + 2 : r.right() - 2, c.y())
                                                  : QPointF(c.x(), e == "top" ? r.top() + 2 : r.bottom() - 2);
                            p.drawEllipse(dot, 1.6, 1.6);
                        }
                    }};
    };
    if (module == 0) {
        iconItem("start-here", QStyle::SP_TitleBarMenuButton, i);
        out << Item{i * 0.8, [pal](QPainter &p, const QRectF &r, bool v) {
                        // Two virtual desktops, the first one active.
                        p.save();
                        const qreal side = std::min(v ? r.height() / 2.3 : r.width() / 2.3, (v ? r.width() : r.height()) * 0.42);
                        const qreal w = side * 1.25, h = side; // two small screens
                        for (int k = 0; k < 2; ++k) {
                            const QRectF b = v ? QRectF(r.center().x() - w / 2, r.center().y() - h - 1 + k * (h + 2), w, h)
                                               : QRectF(r.center().x() - w - 1 + k * (w + 2), r.center().y() - h / 2, w, h);
                            p.setPen(QPen(alpha(pal.color(QPalette::WindowText), 45), 1));
                            p.setBrush(k == 0 ? alpha(pal.color(QPalette::Highlight), 80) : Qt::NoBrush);
                            p.drawRoundedRect(b, 2, 2);
                        }
                        p.restore();
                    }};
        const QString style = d.indicators;
        const qreal e = thick - 6;
        const struct
        {
            const char *label, *value;
            double fraction;
        } values[] = {{"CPU", "23%", .23}, {"RAM", "41%", .41}, {"TEMP", "48°", .48}};
        for (const auto &v : values)
            out << Item{style == "text" ? e * 1.1 : e, [=](QPainter &p, const QRectF &r, bool) {
                            indicator(p, r, pal, style, QString::fromLatin1(v.label), QString::fromUtf8(v.value),
                                      v.fraction);
                        }};
    } else if (module == 1) {
        if (d.system == "hidden" && d.hasLayout)
            iconItem("system-log-out", QStyle::SP_DialogCloseButton, i);
        const bool magnify = d.modules[1].magnify && d.zoom > 100;
        for (int k = 0; k < kCategoryIcons; ++k)
            iconItem(QString::fromLatin1(kCategoryNames[k]), kCategoryFallback[k], i,
                     magnify && k == 2 ? d.zoom / 100.0 : 1.0);
    } else if (module == 2) {
        iconItem("utilities-terminal", QStyle::SP_ComputerIcon, i, 1, true);
        iconItem("system-file-manager", QStyle::SP_DirIcon, i, 1, true);
    } else {
        iconItem("network-wireless", QStyle::SP_DriveNetIcon, i * 0.68);
        iconItem("audio-volume-high", QStyle::SP_MediaVolume, i * 0.68);
        out << Item{thick * 1.15, [pal, this](QPainter &p, const QRectF &r, bool v) {
                        p.save();
                        QFont f = p.font();
                        f.setPixelSize(std::max(7, int(thick * (v ? 0.24 : 0.3))));
                        p.setFont(f);
                        p.setPen(pal.color(QPalette::WindowText));
                        p.drawText(r, Qt::AlignCenter, v ? QStringLiteral("14\n35") : QStringLiteral("14:35"));
                        p.restore();
                    }};
    }
    return out;
}

qreal DesktopPreview::length(const QList<Item> &list, qreal spacing) const
{
    qreal sum = 0;
    for (const auto &it : list)
        sum += it.length;
    return sum + spacing * std::max<qsizetype>(0, list.size() - 1) + 14; // 7 px padding on each end
}

void DesktopPreview::drawItems(QPainter &p, const QList<Item> &list, const QRectF &r, bool vertical,
                               qreal spacing) const
{
    qreal pos = (vertical ? r.top() : r.left()) + 7;
    for (const auto &it : list) {
        const QRectF cell = vertical ? QRectF(r.left(), pos, r.width(), it.length)
                                     : QRectF(pos, r.top(), it.length, r.height());
        it.draw(p, cell, vertical);
        pos += it.length + spacing;
    }
}

void DesktopPreview::drawSurface(QPainter &p, const QRectF &bounds, const DockModuleStyle &a) const
{
    // As paintAppearance() in LUVAREK (panel/dockappearance.hpp), with Frost under it.
    p.save();
    const bool fill = a.background && a.backgroundOpacity > 0, edge = a.frame && a.frameOpacity > 0;
    const qreal radius = std::min<qreal>(a.radius, std::min(bounds.width(), bounds.height()) / 2);
    QPainterPath path;
    path.addRoundedRect(bounds.adjusted(.5, .5, -.5, -.5), radius, radius);
    if (fill && a.frost) {
        p.setClipPath(path);
        p.drawPixmap(bounds, frosted, bounds);
        p.setClipping(false);
    }
    p.setBrush(fill ? QBrush(alpha(state.palette.color(QPalette::Window), a.backgroundOpacity)) : QBrush(Qt::NoBrush));
    p.setPen(edge ? QPen(alpha(state.palette.color(a.frameColor == "accent" ? QPalette::Highlight : QPalette::WindowText),
                               a.frameOpacity),
                         1)
                  : QPen(Qt::NoPen));
    if (fill || edge)
        p.drawPath(path);
    p.restore();
}

void DesktopPreview::drawGlass(QPainter &p, const QRectF &r) const
{
    // glassStyle() in LUVAREK (panel/dockvisual.hpp): Complete Dock and the dock of Panel and dock.
    DockModuleStyle glass;
    glass.backgroundOpacity = 58;
    glass.frameOpacity = 25;
    glass.radius = 14;
    glass.frost = true;
    drawSurface(p, r, glass);
}

void DesktopPreview::drawPanel(QPainter &p, bool top) const
{
    const QRectF bar(0, top ? 0 : height() - thick * 0.9, width(), thick * 0.9);
    p.save();
    p.fillRect(bar, state.palette.color(QPalette::Window));
    p.setPen(state.palette.color(QPalette::Mid));
    p.drawLine(top ? bar.bottomLeft() : bar.topLeft(), top ? bar.bottomRight() : bar.topRight());
    QList<Item> left = items(0, false).mid(0, 1); // menu
    QList<Item> tasks = items(2, false), tray = items(3, false);
    drawItems(p, left, bar, false, 4);
    drawItems(p, tasks, QRectF(bar.left() + length(left, 4), bar.top(), length(tasks, 6), bar.height()), false, 6);
    const qreal trayLength = length(tray, 3);
    drawItems(p, tray, QRectF(bar.right() - trayLength, bar.top(), trayLength, bar.height()), false, 3);
    p.restore();
}

void DesktopPreview::drawComplete(QPainter &p, const DockTheme &d, bool top) const
{
    QList<Item> all;
    const bool showSystem = !(d.hasLayout && d.system == "hidden"), showTray = !(d.hasLayout && d.tray == "hidden");
    QList<int> modules;
    if (showSystem)
        modules << 0;
    modules << 1 << 2;
    if (showTray)
        modules << 3;
    for (int m : modules) {
        if (!all.isEmpty())
            all << Item{5, [this](QPainter &p, const QRectF &r, bool) {
                            p.setPen(state.palette.color(QPalette::Mid));
                            p.drawLine(QPointF(r.center().x(), r.top() + 6), QPointF(r.center().x(), r.bottom() - 6));
                        }};
        all << items(m, false);
    }
    const qreal len = length(all, 4);
    const QRectF r((width() - len) / 2, top ? 4 : height() - thick - 4, len, thick);
    p.save();
    fit(p, len + 8, top ? QStringLiteral("top") : QStringLiteral("bottom"));
    drawGlass(p, r);
    drawItems(p, all, r, false, 4);
    p.restore();
}

void DesktopPreview::drawModules(QPainter &p, const DockTheme &d, bool free) const
{
    const QString e = edgeOf();
    const bool vertical = e == "left" || e == "right";
    QList<int> shown;
    if (!(d.hasLayout && d.system == "hidden"))
        shown << 0;
    shown << 1 << 2;
    if (!(d.hasLayout && d.tray == "hidden"))
        shown << 3;
    QList<QList<Item>> content;
    QList<qreal> lengths;
    qreal total = 0;
    for (int m : shown) {
        content << items(m, vertical);
        lengths << length(content.last(), d.modules[m].spacing);
        total += lengths.last();
    }
    const qreal gap = 6, screen = vertical ? height() : width();
    total += gap * (shown.size() - 1);
    // When the dock is longer than the picture it is laid out on a longer virtual edge and
    // the whole picture of it is shrunk (fit()), so modules never overlap.
    const qreal span = std::max(screen, total + (free ? 60 : 8)), offset = (screen - span) / 2;
    QList<qreal> starts;
    if (free) {
        // The free layout: system and tray at the ends, the rest centred.
        qreal middle = 0;
        for (int k = 0; k < shown.size(); ++k)
            if (shown[k] == 1 || shown[k] == 2)
                middle += lengths[k] + gap;
        qreal mid = (span - (middle - gap)) / 2;
        for (int k = 0; k < shown.size(); ++k) {
            if (shown[k] == 0)
                starts << offset + 10;
            else if (shown[k] == 3)
                starts << offset + span - lengths[k] - 10;
            else {
                starts << offset + mid;
                mid += lengths[k] + gap;
            }
        }
    } else {
        qreal pos = offset + (span - total) / 2;
        for (int k = 0; k < shown.size(); ++k) {
            starts << pos;
            pos += lengths[k] + gap;
        }
    }
    QList<QRectF> rects;
    for (int k = 0; k < shown.size(); ++k) {
        const qreal cross = e == "top" || e == "left" ? 3 : (vertical ? width() : height()) - thick - 3;
        rects << (vertical ? QRectF(cross, starts[k], thick, lengths[k]) : QRectF(starts[k], cross, lengths[k], thick));
    }
    p.save();
    fit(p, span, e);
    for (int k = 0; k < shown.size(); ++k)
        drawSurface(p, rects[k], d.modules[shown[k]]);
    for (int k = 0; k < shown.size(); ++k)
        drawItems(p, content[k], rects[k], vertical, d.modules[shown[k]].spacing);
    p.restore();
}

void DesktopPreview::fit(QPainter &p, qreal total, const QString &e) const
{
    // A dock longer than the picture is shrunk towards the middle of its edge.
    const bool vertical = e == "left" || e == "right";
    const qreal span = vertical ? height() : width();
    if (total <= span)
        return;
    const qreal s = span / total;
    const QPointF anchor = e == "top" ? QPointF(width() / 2.0, 0)
                           : e == "left"   ? QPointF(0, height() / 2.0)
                           : e == "right"  ? QPointF(width(), height() / 2.0)
                                           : QPointF(width() / 2.0, height());
    p.translate(anchor);
    p.scale(s, s);
    p.translate(-anchor);
}

QString DesktopPreview::edgeOf() const
{
    const DockTheme d = state.dock.value_or(DockTheme{});
    const bool top = state.panelPosition == "top";
    if (!state.dock || !d.hasLayout || d.mode == "both" || d.presentation == "complete" || d.edge == "default")
        return top ? QStringLiteral("top") : QStringLiteral("bottom");
    return d.edge;
}

void DesktopPreview::paintEvent(QPaintEvent *)
{
    QPainter p(this);
    p.setRenderHint(QPainter::Antialiasing);
    p.setRenderHint(QPainter::SmoothPixmapTransform);
    p.drawPixmap(0, 0, background);
    const QString oldTheme = QIcon::themeName();
    if (!state.iconTheme.isEmpty())
        QIcon::setThemeName(state.iconTheme);
    const bool top = state.panelPosition == "top";
    if (!state.dock) {
        drawPanel(p, top);
    } else {
        const DockTheme &d = *state.dock;
        // A theme without a layout keeps the user's; the preview shows Luvarek's default one.
        const QString mode = d.hasLayout ? d.mode : QStringLiteral("dock");
        const QString presentation = d.hasLayout ? d.presentation : QStringLiteral("modular");
        if (mode == "both") {
            drawPanel(p, top);
            // The separate category dock sits at the other edge (extraDock in LUVAREK).
            const QList<Item> cats = items(1, false);
            const qreal len = length(cats, 5);
            const QRectF r((width() - len) / 2, top ? height() - thick - 7 : thick * 0.9 + 8, len, thick);
            drawGlass(p, r);
            drawItems(p, cats, r, false, 5);
        } else if (presentation == "complete") {
            drawComplete(p, d, top);
        } else {
            drawModules(p, d, presentation == "free");
        }
    }
    QIcon::setThemeName(oldTheme);
    p.setPen(QPen(state.palette.color(QPalette::Mid), 1));
    p.setBrush(Qt::NoBrush);
    p.drawRect(QRectF(rect()).adjusted(.5, .5, -.5, -.5));
}
} // namespace luvarek
