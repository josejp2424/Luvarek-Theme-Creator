// SPDX-License-Identifier: GPL-3.0-or-later
// Pure manifest subset of LUVAREK 0.1.6-dev19 (plus the 1.2.0 "dock" section); no desktop
// service dependencies.
#include "globaltheme.hpp"
#include "docktheme.hpp"
#include "native/decorations.hpp"
#include <QRegularExpression>
#include <QHash>
#include <QFileInfo>
#include <QLocale>
#include <algorithm>
#include <cmath>
namespace luvarek { namespace {
const QRegularExpression &idPattern()
{
    static const QRegularExpression re(QStringLiteral("^[a-z0-9][a-z0-9-]{0,47}$"));
    return re;
}
const QRegularExpression &colorPattern()
{
    static const QRegularExpression re(QStringLiteral("^#[0-9a-fA-F]{6}$"));
    return re;
}
const QStringList &roleKeys()
{
    static const QStringList keys{
        "Window",      "WindowText", "Base",        "AlternateBase",   "Text",
        "Button",      "ButtonText", "Highlight",   "HighlightedText", "ToolTipBase",
        "ToolTipText", "Link",       "LinkVisited", "BrightText",      "Light",
        "Midlight",    "Mid",        "Dark",        "Shadow",          "PlaceholderText",
        "DisabledText"};
    return keys;
}
QColor mix(const QColor &a, const QColor &b, double t)
{
    return QColor(qRound(a.red() * (1 - t) + b.red() * t),
                  qRound(a.green() * (1 - t) + b.green() * t),
                  qRound(a.blue() * (1 - t) + b.blue() * t));
}
double luminance(const QColor &c)
{
    auto ch = [](double v)
    { return v <= 0.04045 ? v / 12.92 : std::pow((v + 0.055) / 1.055, 2.4); };
    return 0.2126 * ch(c.redF()) + 0.7152 * ch(c.greenF()) + 0.0722 * ch(c.blueF());
}
double contrast(const QColor &a, const QColor &b)
{
    const double x = luminance(a), y = luminance(b);
    return (std::max(x, y) + 0.05) / (std::min(x, y) + 0.05);
}
QJsonObject completeColors(QJsonObject c)
{
    auto get = [&](const char *k, const QColor &fallback)
    {
        const QColor v(c.value(k).toString());
        return v.isValid() ? v : fallback;
    };
    const QColor w = get("Window", QColor("#1b202c")), f = get("WindowText", QColor("#dbe0e7"));
    const QColor b = get("Base", w), t = get("Text", f), bt = get("Button", w),
                 bf = get("ButtonText", f);
    const QColor a = get("Highlight", QColor("#3d678d"));
    const bool darkTheme = luminance(w) < 0.25;
    QColor s = get("HighlightedText", contrast(a, Qt::white) >= contrast(a, QColor("#101318"))
                                          ? QColor(Qt::white)
                                          : QColor("#101318"));
    const QHash<QString, QColor> derived{
        {"Window", w},
        {"WindowText", f},
        {"Base", b},
        {"AlternateBase", get("AlternateBase", mix(b, t, 0.05))},
        {"Text", t},
        {"Button", bt},
        {"ButtonText", bf},
        {"Highlight", a},
        {"HighlightedText", s},
        {"ToolTipBase", get("ToolTipBase", bt)},
        {"ToolTipText", get("ToolTipText", bf)},
        {"Link", get("Link", mix(a, t, 0.35))},
        {"LinkVisited", get("LinkVisited", mix(a, t, 0.6))},
        {"BrightText", get("BrightText", darkTheme ? QColor(Qt::white) : QColor("#a52132"))},
        {"Light", get("Light", mix(w, f, 0.22))},
        {"Midlight", get("Midlight", mix(w, f, 0.17))},
        {"Mid", get("Mid", mix(w, f, 0.27))},
        {"Dark", get("Dark", mix(w, Qt::black, 0.30))},
        {"Shadow", get("Shadow", mix(w, Qt::black, 0.65))},
        {"PlaceholderText", get("PlaceholderText", mix(w, f, 0.55))},
        {"DisabledText", get("DisabledText", mix(w, f, 0.40))},
    };
    QJsonObject out;
    for (const auto &k : roleKeys())
        out.insert(k, derived.value(k).name());
    return out;
}
} // namespace

// ---------------------------------------------------------------- GlobalTheme

bool GlobalTheme::gpl3() const
{
    return license == "GPL-3.0-only" || license == "GPL-3.0-or-later";
}
bool GlobalTheme::dark() const
{
    return luminance(QColor(colors.value("Window").toString())) < 0.25;
}
QString GlobalTheme::gtkName() const
{
    // Keep generated themes distinct from built-ins and installed legacy GTK3 themes.
    QString out = "Luvarek-Global";
    for (const auto &part : id.split('-', Qt::SkipEmptyParts))
        out += "-" + part.left(1).toUpper() + part.mid(1);
    return out;
}
QString GlobalTheme::preview() const
{
    const QString p = dir + "/preview.png";
    return QFileInfo::exists(p) ? p : QString();
}
ColorScheme GlobalTheme::scheme() const
{
    const auto c = completeColors(colors);
    auto col = [&](const char *k) { return QColor(c.value(k).toString()); };
    ColorScheme s;
    s.key = "external:global-" + id;
    s.gtkTheme = gtkName();
    s.name = name;
    s.window = col("Window");
    s.windowText = col("WindowText");
    s.base = col("Base");
    s.alternateBase = col("AlternateBase");
    s.text = col("Text");
    s.button = col("Button");
    s.buttonText = col("ButtonText");
    s.highlight = col("Highlight");
    s.highlightedText = col("HighlightedText");
    s.toolTipBase = col("ToolTipBase");
    s.toolTipText = col("ToolTipText");
    s.link = col("Link");
    s.linkVisited = col("LinkVisited");
    s.brightText = col("BrightText");
    s.light = col("Light");
    s.midlight = col("Midlight");
    s.mid = col("Mid");
    s.dark = col("Dark");
    s.shadow = col("Shadow");
    s.placeholder = col("PlaceholderText");
    s.disabledText = col("DisabledText");
    s.disabledHighlight = col("Mid");
    return s;
}
QPalette GlobalTheme::palette() const
{
    return paletteFor(scheme());
}
namespace
{
// The translation for es_AR, then es; empty when there is none.
QString translated(const QJsonObject &tr, const QString &locale, const char *key)
{
    const QString l = locale.isEmpty() ? QLocale::system().name() : locale;
    for (const QString &k : {l, l.section('_', 0, 0)})
    {
        const QString v = tr.value(k).toObject().value(QLatin1String(key)).toString();
        if (!v.isEmpty())
            return v;
    }
    return {};
}
} // namespace
QString GlobalTheme::displayName(const QString &locale) const
{
    const QString v = translated(translations, locale, "name");
    return v.isEmpty() ? name : v;
}
QString GlobalTheme::displayDescription(const QString &locale) const
{
    const QString v = translated(translations, locale, "description");
    return v.isEmpty() ? description : v;
}
QJsonObject GlobalTheme::toJson() const
{
    // 1.2.0: keys this version does not know (a newer Luvarek, a hand-edited theme) are
    // written back unchanged; the known ones below take precedence.
    QJsonObject o = extra;
    for (const auto &[k, v] : std::initializer_list<std::pair<const char *, QJsonValue>>{
             {"format", 2},
             {"id", id},
             {"name", name},
             {"version", version},
             {"author", author},
             {"license", license},
             {"description", description},
             {"colors", completeColors(colors)}})
        o.insert(QLatin1String(k), v);
    if (!basedOn.isEmpty())
        o.insert("based_on", basedOn);
    if (!decoration.isEmpty())
        o.insert("decoration", decoration);
    if (!panel.isEmpty())
        o.insert("panel", panel);
    if (!menu.isEmpty())
        o.insert("menu", menu);
    if (!icons.isEmpty())
        o.insert("icons", icons);
    if (!cursor.isEmpty())
        o.insert("cursor", cursor);
    if (!gtkTheme.isEmpty())
        o.insert("gtk_theme", gtkTheme);
    if (!notifications.isEmpty())
        o.insert("notifications", notifications);
    if (!translations.isEmpty())
        o.insert("translations", translations);
    if (!dock.isEmpty())
        o.insert("dock", dock);
    return o;
}
std::optional<GlobalTheme> GlobalTheme::fromJson(const QJsonObject &o, QString *error)
{
    auto fail = [&](const QString &why) -> std::optional<GlobalTheme>
    {
        if (error)
            *error = why;
        return std::nullopt;
    };
    if (o.value("format").toInt() != 2)
        return fail("theme.json: \"format\" must be 2");
    GlobalTheme t;
    t.id = o.value("id").toString();
    if (!idPattern().match(t.id).hasMatch())
        return fail("theme.json: \"id\" must be lowercase letters, digits and dashes (max. 48)");
    t.name = o.value("name").toString().trimmed().left(80);
    if (t.name.isEmpty())
        return fail("theme.json: \"name\" is missing");
    t.license = o.value("license").toString().trimmed();
    if (t.license.isEmpty())
        return fail(
            "theme.json: \"license\" is missing (themes made with Luvarek use GPL-3.0-or-later)");
    t.version = o.value("version").toString("1.0.0").left(20);
    t.author = o.value("author").toString().left(120);
    t.description = o.value("description").toString().left(600);
    t.basedOn = o.value("based_on").toObject();
    // dev29: only language codes and short texts.
    {
        static const QRegularExpression code(QStringLiteral("^[a-z]{2,3}(_[A-Z]{2})?$"));
        const auto tr = o.value("translations").toObject();
        for (auto it = tr.begin(); it != tr.end(); ++it)
        {
            if (!code.match(it.key()).hasMatch() || !it.value().isObject())
                continue;
            const auto v = it.value().toObject();
            QJsonObject clean;
            if (v.value("name").isString() && !v.value("name").toString().trimmed().isEmpty())
                clean.insert("name", v.value("name").toString().left(80));
            if (v.value("description").isString())
                clean.insert("description", v.value("description").toString().left(600));
            if (!clean.isEmpty())
                t.translations.insert(it.key(), clean);
        }
    }
    t.colors = o.value("colors").toObject();
    for (const char *k : {"Window", "WindowText", "Base", "Text", "Button", "ButtonText",
                          "Highlight", "HighlightedText"})
        if (!colorPattern().match(t.colors.value(k).toString()).hasMatch())
            return fail(QStringLiteral("theme.json: colour \"%1\" missing or not #rrggbb").arg(k));
    for (auto it = t.colors.begin(); it != t.colors.end(); ++it)
        if (!colorPattern().match(it.value().toString()).hasMatch())
            return fail(QStringLiteral("theme.json: colour \"%1\" is not #rrggbb").arg(it.key()));
    t.decoration = o.value("decoration").toObject();
    // As LUVAREK 0.1.6-dev19: a theme with a bad decoration id is rejected there.
    if (t.decoration.contains("style") && !validDecorationId(t.decoration.value("style").toString()))
        return fail(QStringLiteral("theme.json: decoration.style must be a decoration id"));
    t.panel = o.value("panel").toObject();
    t.menu = o.value("menu").toObject();
    auto name = [](const QString &v)
    { return v.contains('/') || v.contains("..") ? QString() : v.left(80); };
    t.icons = name(o.value("icons").toString());
    t.cursor = name(o.value("cursor").toString());
    t.gtkTheme = name(o.value("gtk_theme").toString());
    t.notifications = o.value("notifications").toString().left(30);
    // 1.2.0: the Luvarek Dock, stored normalised (clamped, unknown choices replaced).
    if (o.contains("dock"))
    {
        QString why;
        const auto d = DockTheme::fromJson(o.value("dock"), &why);
        if (!d)
            return fail(why);
        t.dock = d->toJson();
    }
    static const QStringList known{"format", "id", "name", "version", "author", "license",
                                   "description", "based_on", "translations", "colors",
                                   "decoration", "panel", "menu", "icons", "cursor",
                                   "gtk_theme", "notifications", "dock"};
    for (auto it = o.begin(); it != o.end(); ++it)
        if (!known.contains(it.key()))
            t.extra.insert(it.key(), it.value());
    return t;
}

QString slugify(const QString &name)
{
    QString s = name.normalized(QString::NormalizationForm_KD).toLower();
    QString out;
    for (const QChar c : s)
        if (c.isLetterOrNumber() && c.unicode() < 128)
            out += c;
        else if (!out.endsWith('-') && !out.isEmpty())
            out += '-';
    while (out.endsWith('-'))
        out.chop(1);
    return out.left(48).isEmpty() ? QStringLiteral("theme") : out.left(48);
}


} // namespace luvarek
