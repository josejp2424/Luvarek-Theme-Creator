// SPDX-License-Identifier: GPL-3.0-or-later
#include "docktheme.hpp"
#include <QFileInfo>
#include <QJsonValue>
#include <QStandardPaths>
#include <QStringList>
#include <algorithm>

namespace luvarek
{
namespace
{
QString oneOf(const QString &v, const QStringList &allowed)
{
    return allowed.contains(v) ? v : allowed.first();
}
const QStringList kShapes{"native", "square", "rounded", "marbles"};
const QStringList kLayouts{"fan", "grid", "stack", "arc"};
const QStringList kOverflow{"carousel", "expand", "nova"};
const QStringList kIndicators{"circular", "text", "marbles"};
const QStringList kModes{"dock", "both"};
const QStringList kPresentations{"modular", "complete", "free"};
const QStringList kEdges{"default", "top", "bottom", "left", "right"};
const QStringList kPlacement{"independent", "integrated", "hidden"};

// Reads typed values from a JSON object and remembers the first type error.
struct Reader
{
    const QJsonObject &o;
    QString where, error;
    bool flag(const char *k, bool fallback)
    {
        const auto v = o.value(QLatin1String(k));
        if (v.isUndefined())
            return fallback;
        if (!v.isBool() && error.isEmpty())
            error = QStringLiteral("theme.json: %1.%2 must be true or false").arg(where, k);
        return v.toBool(fallback);
    }
    int number(const char *k, int fallback, int low, int high)
    {
        const auto v = o.value(QLatin1String(k));
        if (v.isUndefined())
            return fallback;
        if (!v.isDouble() && error.isEmpty())
            error = QStringLiteral("theme.json: %1.%2 must be a number").arg(where, k);
        return std::clamp(v.toInt(fallback), low, high);
    }
    QString text(const char *k, const QStringList &allowed, const QString &fallback)
    {
        const auto v = o.value(QLatin1String(k));
        if (v.isUndefined())
            return fallback;
        if (!v.isString() && error.isEmpty())
            error = QStringLiteral("theme.json: %1.%2 must be text").arg(where, k);
        return allowed.contains(v.toString()) ? v.toString() : fallback;
    }
    QJsonObject object(const char *k)
    {
        const auto v = o.value(QLatin1String(k));
        if (!v.isUndefined() && !v.isObject() && error.isEmpty())
            error = QStringLiteral("theme.json: %1.%2 must be an object").arg(where, k);
        return v.toObject();
    }
};
} // namespace

// ------------------------------------------------------------ DockModuleStyle

QJsonObject DockModuleStyle::toJson() const
{
    return {{"background", background},
            {"background_opacity", backgroundOpacity},
            {"frame", frame},
            {"frame_opacity", frameOpacity},
            {"frame_color", frameColor},
            {"radius", radius},
            {"spacing", spacing},
            {"magnify", magnify},
            {"frost", frost}};
}

DockModuleStyle DockModuleStyle::fromJson(const QJsonObject &o, QString *error, const QString &where)
{
    DockModuleStyle a;
    Reader r{o, where, {}};
    a.background = r.flag("background", a.background);
    a.backgroundOpacity = r.number("background_opacity", a.backgroundOpacity, 0, 100);
    a.frame = r.flag("frame", a.frame);
    a.frameOpacity = r.number("frame_opacity", a.frameOpacity, 0, 100);
    a.frameColor = r.text("frame_color", {"theme", "accent"}, a.frameColor);
    a.radius = r.number("radius", a.radius, 0, 40);
    a.spacing = r.number("spacing", a.spacing, 0, 24);
    a.magnify = r.flag("magnify", a.magnify);
    a.frost = r.flag("frost", a.frost);
    if (error)
        *error = r.error;
    return a;
}

DockModuleStyle DockModuleStyle::read(QSettings &s, int module)
{
    // Same keys, defaults and ranges as DockAppearance::read() in LUVAREK 0.1.6-dev19.
    DockModuleStyle a;
    const QString p = QStringLiteral("Dock/Appearance/%1/").arg(QLatin1String(dockModuleIds.at(module)));
    a.background = s.value(p + "Background", true).toBool();
    a.frame = s.value(p + "Frame", true).toBool();
    a.magnify = s.value(p + "Magnify", true).toBool();
    a.frost = s.value(p + "Frost", true).toBool();
    a.backgroundOpacity = std::clamp(s.value(p + "BackgroundOpacity", 58).toInt(), 0, 100);
    a.frameOpacity = std::clamp(s.value(p + "FrameOpacity", 25).toInt(), 0, 100);
    a.radius = std::clamp(s.value(p + "Radius", 14).toInt(), 0, 40);
    a.spacing = std::clamp(s.value(p + "Spacing", 5).toInt(), 0, 24);
    a.frameColor = s.value(p + "FrameColor", "theme").toString() == "accent" ? "accent" : "theme";
    return a;
}

// ------------------------------------------------------------ DockTheme

QJsonObject DockTheme::toJson() const
{
    QJsonObject mods;
    for (int i = 0; i < 4; ++i)
        mods.insert(QLatin1String(dockModuleIds[i]), modules[i].toJson());
    QJsonObject o{{"icon_shape", iconShape},
                  {"category_layout", categoryLayout},
                  {"overflow", overflow},
                  {"indicators", indicators},
                  {"zoom", zoom},
                  {"names", names},
                  {"animate", animate},
                  {"genesis",
                   QJsonObject{{"enabled", genesis},
                               {"rotation", genesisRotation},
                               {"duration", genesisDuration},
                               {"gravity", genesisGravity},
                               {"bounce", genesisBounce}}},
                  {"modules", mods}};
    if (hasLayout)
        o.insert("layout", QJsonObject{{"mode", mode},
                                       {"presentation", presentation},
                                       {"edge", edge},
                                       {"system", system},
                                       {"tray", tray}});
    return o;
}

std::optional<DockTheme> DockTheme::fromJson(const QJsonValue &v, QString *error)
{
    auto fail = [&](const QString &why) -> std::optional<DockTheme> {
        if (error)
            *error = why;
        return std::nullopt;
    };
    if (!v.isObject())
        return fail(QStringLiteral("theme.json: \"dock\" must be an object"));
    const QJsonObject o = v.toObject();
    DockTheme d;
    Reader r{o, QStringLiteral("dock"), {}};
    d.iconShape = r.text("icon_shape", kShapes, d.iconShape);
    d.categoryLayout = r.text("category_layout", kLayouts, d.categoryLayout);
    d.overflow = r.text("overflow", kOverflow, d.overflow);
    d.indicators = r.text("indicators", kIndicators, d.indicators);
    d.zoom = r.number("zoom", d.zoom, 100, 200);
    d.names = r.flag("names", d.names);
    d.animate = r.flag("animate", d.animate);
    const QJsonObject g = r.object("genesis");
    Reader gr{g, QStringLiteral("dock.genesis"), {}};
    d.genesis = gr.flag("enabled", d.genesis);
    d.genesisRotation = gr.flag("rotation", d.genesisRotation);
    d.genesisDuration = gr.number("duration", d.genesisDuration, 2, 5);
    d.genesisGravity = gr.number("gravity", d.genesisGravity, 10, 100);
    d.genesisBounce = gr.number("bounce", d.genesisBounce, 0, 100);
    const QJsonObject mods = r.object("modules");
    QString modError;
    for (int i = 0; i < 4; ++i) {
        const auto m = mods.value(QLatin1String(dockModuleIds[i]));
        if (m.isUndefined())
            continue;
        if (!m.isObject()) {
            modError = QStringLiteral("theme.json: dock.modules.%1 must be an object").arg(dockModuleIds[i]);
            break;
        }
        d.modules[i] = DockModuleStyle::fromJson(m.toObject(), &modError,
                                                 QStringLiteral("dock.modules.%1").arg(dockModuleIds[i]));
        if (!modError.isEmpty())
            break;
    }
    const auto layoutValue = o.value("layout");
    if (!layoutValue.isUndefined()) {
        const QJsonObject l = r.object("layout");
        Reader lr{l, QStringLiteral("dock.layout"), {}};
        d.hasLayout = layoutValue.isObject();
        d.mode = lr.text("mode", kModes, d.mode);
        d.presentation = lr.text("presentation", kPresentations, d.presentation);
        d.edge = lr.text("edge", kEdges, d.edge);
        d.system = lr.text("system", kPlacement, d.system);
        d.tray = lr.text("tray", kPlacement, d.tray);
        if (!lr.error.isEmpty())
            return fail(lr.error);
    }
    for (const QString &e : {r.error, gr.error, modError})
        if (!e.isEmpty())
            return fail(e);
    return d;
}

DockTheme DockTheme::read(QSettings &s)
{
    // Same keys, defaults and ranges as DockSettings::read() in LUVAREK 0.1.6-dev19.
    DockTheme d;
    d.iconShape = oneOf(s.value("Dock/IconShape", "native").toString(), kShapes);
    d.categoryLayout = oneOf(s.value("Dock/Layout", "fan").toString(), kLayouts);
    d.overflow = oneOf(s.value("Dock/Overflow", "carousel").toString(), kOverflow);
    const QString metrics = s.value("Dock/MetricsStyle", "circular").toString();
    d.indicators = metrics == "text" || metrics == "marbles" ? metrics : QStringLiteral("circular");
    d.zoom = std::clamp(s.value("Dock/Zoom", 150).toInt(), 100, 200);
    d.names = s.value("Dock/Names", true).toBool();
    d.animate = s.value("Dock/Animate", true).toBool();
    d.genesis = s.value("Dock/Genesis", false).toBool();
    d.genesisRotation = s.value("Dock/GenesisRotation", true).toBool();
    d.genesisDuration = std::clamp(s.value("Dock/GenesisDuration", 3).toInt(), 2, 5);
    d.genesisGravity = std::clamp(s.value("Dock/GenesisGravity", 65).toInt(), 10, 100);
    d.genesisBounce = std::clamp(s.value("Dock/GenesisBounce", 45).toInt(), 0, 100);
    for (int i = 0; i < 4; ++i)
        d.modules[i] = DockModuleStyle::read(s, i);
    const QString mode = s.value("Dock/Mode", "panel").toString();
    d.hasLayout = mode == "dock" || mode == "both";
    d.mode = d.hasLayout ? mode : QStringLiteral("dock");
    const QString presentation = s.value("Dock/Presentation", "modular").toString();
    d.presentation = presentation == "complete" || presentation == "free" ? presentation : QStringLiteral("modular");
    d.edge = oneOf(s.value("Dock/ModularEdge", "default").toString(), kEdges);
    d.system = oneOf(s.value("Dock/Left", "independent").toString(), kPlacement);
    d.tray = oneOf(s.value("Dock/Tray", "independent").toString(), kPlacement);
    return d;
}

// ------------------------------------------------------------ session

QString luvarekPanelConfig()
{
    // Same place as configDir() in LUVAREK (core/panelsettings.hpp).
    return QStandardPaths::writableLocation(QStandardPaths::ConfigLocation) + "/luvarek/panel.conf";
}

QString sessionDockMode()
{
    const QString file = luvarekPanelConfig();
    if (!QFileInfo(file).isFile())
        return {};
    QSettings s(file, QSettings::IniFormat);
    const QString mode = s.value("Dock/Mode", "panel").toString();
    return mode == "dock" || mode == "both" ? mode : QStringLiteral("panel");
}

std::optional<DockTheme> sessionDock()
{
    const QString mode = sessionDockMode();
    if (mode != "dock" && mode != "both")
        return std::nullopt;
    QSettings s(luvarekPanelConfig(), QSettings::IniFormat);
    return DockTheme::read(s);
}
} // namespace luvarek
