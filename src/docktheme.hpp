// SPDX-License-Identifier: GPL-3.0-or-later
// 1.2.0: the Luvarek Dock in a global theme ("dock" in theme.json).
//
// Every value maps one to one to a key that LUVAREK 0.1.6-dev19 reads from
// ~/.config/luvarek/panel.conf (core/docksettings.hpp, core/dockappearance.hpp), with the
// same ranges and defaults. The table is in docs/dock-theme-format.md.
//
// A theme carries how the Dock looks. Where it sits and which mode the desktop uses
// ("layout") is optional and, like the panel, is meant to be applied only when the user
// asks for it. Personal choices (lock, indicators shown, type to search, popup closing,
// a custom Logout icon) are never part of a theme.
#pragma once
#include <QJsonObject>
#include <QSettings>
#include <QString>
#include <array>
#include <optional>

namespace luvarek
{
inline constexpr std::array<const char *, 4> dockModuleIds{"system", "categories", "tasks", "tray"};

struct DockModuleStyle
{
    bool background = true, frame = true, magnify = true, frost = true;
    int backgroundOpacity = 58, frameOpacity = 25, radius = 14, spacing = 5;
    QString frameColor = "theme"; // "theme" (foreground) or "accent", never an RGB value
    bool operator==(const DockModuleStyle &) const = default;
    QJsonObject toJson() const;
    static DockModuleStyle fromJson(const QJsonObject &o, QString *error = nullptr,
                                    const QString &where = QStringLiteral("dock.modules"));
    static DockModuleStyle read(QSettings &s, int module);
};

struct DockTheme
{
    // Look
    QString iconShape = "native";     // Dock/IconShape: native, square, rounded, marbles
    QString categoryLayout = "fan";   // Dock/Layout: fan, grid, stack, arc
    QString overflow = "carousel";    // Dock/Overflow: carousel, expand, nova
    QString indicators = "circular";  // Dock/MetricsStyle: circular, text, marbles
    int zoom = 150;                   // Dock/Zoom: 100-200 %
    bool names = true, animate = true; // Dock/Names, Dock/Animate
    bool genesis = false, genesisRotation = true;
    int genesisDuration = 3, genesisGravity = 65, genesisBounce = 45;
    std::array<DockModuleStyle, 4> modules{};
    // Layout (optional)
    bool hasLayout = false;
    QString mode = "dock";             // Dock/Mode: dock or both (Panel + Dock)
    QString presentation = "modular";  // Dock/Presentation: complete, modular, free
    QString edge = "default";          // Dock/ModularEdge: default, top, bottom, left, right
    QString system = "independent";    // Dock/Left: independent, integrated, hidden
    QString tray = "independent";      // Dock/Tray: independent, integrated, hidden

    bool operator==(const DockTheme &) const = default;
    QJsonObject toJson() const;
    // Unknown values fall back to the defaults and numbers are clamped, as Luvarek does.
    // Fails only when "dock" is not an object or a value has the wrong JSON type.
    static std::optional<DockTheme> fromJson(const QJsonValue &v, QString *error = nullptr);
    // The Dock of a Luvarek session, from its panel.conf (read only).
    static DockTheme read(QSettings &s);
};

// The panel.conf of the current user ($XDG_CONFIG_HOME/luvarek/panel.conf).
QString luvarekPanelConfig();
// "panel", "dock" or "both"; empty when this user has no Luvarek configuration.
QString sessionDockMode();
// The current user's Dock, when the session uses it (Dock or Panel + Dock).
std::optional<DockTheme> sessionDock();
} // namespace luvarek
