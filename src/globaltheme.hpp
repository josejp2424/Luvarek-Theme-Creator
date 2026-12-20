// SPDX-License-Identifier: GPL-3.0-or-later
// dev27: Luvarek global themes. A theme is data only —
// JSON and images, never code — in a folder with theme.json, LICENSE and an optional
// preview.png, shared as a .luvarek-theme file (tar.gz). Applying one sets colours
// (Qt, window frames, panel, menu and a generated GTK3 theme), window decoration,
// menu, icons, cursor, notification theme and optionally the panel layout.
//
//   ~/.local/share/luvarek/global-themes/<id>/   (user, installed or created)
//   /usr/share/luvarek/global-themes/<id>/       (packages, e.g. luvarek-extra-themes)
#pragma once
#include "colorschemes.hpp"
#include <QJsonObject>
#include <QList>
#include <QString>
#include <optional>

namespace luvarek
{
struct GlobalTheme
{
    QString id, name, version = "1.0.0", author, license, description;
    QJsonObject basedOn;    // {name, author, license, url} of the work it adapts, if any
    QJsonObject colors;     // the palette roles of format 1: Window, WindowText, Base, …
    QJsonObject decoration; // title_height, border, buttons ("left"/"right"), corner_radius
    QJsonObject panel;      // position, height, icon_size (optional)
    QJsonObject menu;       // a menu preset: name, layout, window, colors (optional)
    QString icons, cursor, notifications;
    // LUVAREK 0.1.4+: an installed GTK3 theme used instead of the one generated from colors.
    QString gtkTheme;
    // 1.2.0: the Luvarek Dock (see docktheme.hpp), empty when the theme has none.
    QJsonObject dock;
    // 1.2.0: top-level keys this version does not know, kept so saving never loses them.
    QJsonObject extra;
    // dev29: {"es": {"name": "…", "description": "…"}, "pt_BR": {…}}; name and description
    // above are the English (or original) text.
    QJsonObject translations;
    QString displayName(const QString &locale = {}) const;        // system language by default
    QString displayDescription(const QString &locale = {}) const;
    QString dir;         // where it was loaded from
    bool system = false; // under /usr/share: cannot be removed from Config

    bool gpl3() const; // GPL-3.0-only or GPL-3.0-or-later
    bool dark() const;
    QString gtkName() const; // GTK3 theme generated from the colours: "Luvarek-Global-Marge"
    QString preview() const; // preview.png, empty if there is none
    QPalette palette() const;
    ColorScheme scheme() const;
    QJsonObject toJson() const;
    static std::optional<GlobalTheme> fromJson(const QJsonObject &o, QString *error);
};

// Licence of everything created with Luvarek's own tools (Config, luvarek-theme).
inline constexpr const char *kCreatedThemeLicense = "GPL-3.0-or-later";

QString slugify(const QString &name);
} // namespace luvarek
