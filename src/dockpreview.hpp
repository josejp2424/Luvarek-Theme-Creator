// SPDX-License-Identifier: GPL-3.0-or-later
// 1.2.0: a small picture of the desktop with the theme's panel or Luvarek Dock.
// It follows how LUVAREK 0.1.6-dev19 draws them (panel/dockappearance.hpp,
// panel/iconshape.hpp, panel/dockindicators.hpp); it is an illustration, not the panel.
#pragma once
#include "docktheme.hpp"
#include <QPalette>
#include <QStyle>
#include <functional>
#include <QPixmap>
#include <QWidget>
#include <optional>

namespace luvarek
{
struct DesktopPreviewState
{
    QPalette palette;
    QPixmap wallpaper;                // empty: a gradient from the theme colors
    QString iconTheme;                // empty: the current icon theme
    std::optional<DockTheme> dock;    // empty: the traditional panel
    QString panelPosition = "bottom"; // top or bottom
    QString panelStyle = "classic";   // classic or essora
};

class DesktopPreview final : public QWidget
{
public:
    explicit DesktopPreview(QWidget *parent = nullptr);
    void setState(const DesktopPreviewState &state);
    QSize sizeHint() const override { return {400, 225}; }
    QSize minimumSizeHint() const override { return {280, 158}; }
    bool hasHeightForWidth() const override { return true; }
    int heightForWidth(int w) const override { return w * 9 / 16; }

protected:
    void paintEvent(QPaintEvent *) override;
    void resizeEvent(QResizeEvent *) override;

private:
    struct Item
    {
        qreal length = 0;
        std::function<void(QPainter &, const QRectF &, bool vertical)> draw;
    };
    DesktopPreviewState state;
    QPixmap background, frosted;
    qreal thick = 36, icon = 22;

    void renderBackground();
    QPixmap shaped(const QString &name, QStyle::StandardPixmap fallback, int size) const;
    QList<Item> items(int module, bool vertical) const;
    qreal length(const QList<Item> &list, qreal spacing) const;
    void drawItems(QPainter &p, const QList<Item> &list, const QRectF &r, bool vertical, qreal spacing) const;
    void drawSurface(QPainter &p, const QRectF &r, const DockModuleStyle &a) const;
    void drawGlass(QPainter &p, const QRectF &r) const;
    void drawPanel(QPainter &p, bool top) const;
    void drawModules(QPainter &p, const DockTheme &d, bool free) const;
    void drawComplete(QPainter &p, const DockTheme &d, bool top) const;
    QString edgeOf() const; // top, bottom, left or right
    void fit(QPainter &p, qreal total, const QString &edge) const;
};
} // namespace luvarek
