<h1 align="center">Luvarek Theme Creator</h1>

<p align="center">
  <img src="resources/luvarek-theme-creator.png" alt="Luvarek Theme Creator icon" width="96">
</p>

<p align="center">A standalone visual theme editor for LUVAREK Desktop Environment.</p>

<p align="center">
  <a href="https://github.com/josejp2424/luvarek-desktop">LUVAREK Desktop</a> ·
  <a href="https://essora.org">Essora Project</a> ·
  <a href="LICENSE">GPL-3.0-or-later</a>
</p>

<p align="center">
  <img src="screenshots/luvarek-theme-creator.webp" alt="Luvarek Theme Creator with live theme preview" width="100%">
</p>

## About

Luvarek Theme Creator is a native C++20 and Qt6 application for creating, editing and sharing desktop themes. It brings GTK3 color import, Qt6 palettes, Luvarek global theme settings and the Luvarek Dock together in one editor, with a live preview using native Qt widgets and a picture of the desktop with its panel or Dock.

The editor is an independent application developed by Essora Project. You can run it without installing LUVAREK itself. Applying a Luvarek global theme requires a compatible installation of [LUVAREK Desktop Environment](https://github.com/josejp2424/luvarek-desktop).

## Features

- Create a new theme or edit an existing format-2 manifest or `.luvarek-theme` archive.
- Import named colors from installed GTK3 themes using an isolated GTK3 probe.
- Customize 21 palette roles and preview buttons, lists, entries, sliders, progress bars and other native Qt controls.
- Select installed icon and cursor themes.
- Configure supported window decorations, panel layout and style, menu and notification settings.
- Include the **Luvarek Dock** (1.2.0): icon shape, magnification, categories, indicators, Genesis, the appearance of each module (background, frame, opacity, radius, spacing, magnification, Frost) and, optionally, its layout (mode, presentation, position). A new theme takes the Dock of a session that uses it.
- Choose an installed GTK3 theme for applications instead of the one generated from the colors.
- Keep every part of an opened theme that this version does not edit (unknown keys, panel keys).
- Include an optional wallpaper asset when sharing a global theme.
- Export global theme archives and install them for the current user without overwriting existing theme IDs.
- Export standalone GTK3 themes based on adw-gtk3, or format-1 Qt6 palette JSON files.
- Generate and export Neon-Luvarek icon variants from an existing installation.
- Preserve theme authorship, original licensing and source URLs when adapting existing work.

## Building from source

Requirements:

- A C++20 compiler and CMake 3.22 or later.
- Qt 6.4 or later (Core, Gui and Widgets).
- libarchive development headers.
- Optional: GTK3 runtime for color import, Python 3 for Neon variants, and tar for icon archive export.

On Debian or Devuan with system Qt, install the build dependencies as root:

```bash
apt install build-essential cmake qt6-base-dev qt6-svg-dev libarchive-dev dpkg-dev
```

Then build from the project directory:

```bash
./build.sh
```

The script prefers the Essora Qt6 SDK at `/opt/essora/qt6` when available and otherwise uses system Qt6. It builds the application, runs the tests and, on Debian-based systems, can generate a DEB package.

### Selecting a Qt6 SDK

```bash
QT_MODE=essora ./build.sh
QT_MODE=system ./build.sh
QT_ROOT=/opt/Qt/6.8.3/gcc_64 ./build.sh
```

To build without Debian packaging, including on other distributions:

```bash
PACKAGE_DEB=0 ./build.sh
```

The build also accepts `Qt6_DIR`, `CMAKE_PREFIX_PATH`, `QT_PREFIX`, `BUILD_DIR`, `JOBS` and `INSTALL_PREFIX`. Use a separate `BUILD_DIR` when changing SDKs. For a private SDK, disable DEB packaging or set `QT_DEB_DEPENDS` to the actual runtime package name. The installed `essora-qt6` package is detected automatically.

### Installation

Successful Debian builds place the package in:

```text
output/luvarek-theme-creator_1.1.0_<arch>.deb
```

Alternatively, after building, install with appropriate permissions:

```bash
./install.sh --prefix /usr/local
```

For a local user installation:

```bash
./install.sh --prefix "$HOME/.local"
```

Run `luvarek-theme-creator` from the application menu or terminal (use the full path if its installation directory is not in `PATH`). Building does not install anything or elevate privileges.

## Creating a theme

1. Start with **New**, or use **Open theme** to edit an existing theme.
2. Enter its name, ID, author, version, description and license. For derivative work, retain the original credits, license and source URL.
3. Import an installed GTK3 theme's named colors or edit the palette manually. The Qt preview updates as you work.
4. Select icons and cursors, adjust the supported desktop settings and optionally choose a wallpaper.
   If your Luvarek session uses the Dock (Dock only, or Panel and dock), **New** already includes it; review it on the **Luvarek Dock** page.
5. Export the theme to share it, or install it for your current user. Open **Luvarek Config → Global themes** in a compatible LUVAREK session to apply it.

### Export formats

| Format | Purpose |
| --- | --- |
| `.luvarek-theme` | Luvarek format-2 global theme archive, including manifest, credits, license and preview. |
| Qt6 palette JSON | Format-1 palette for the Luvarek Qt theme loader. |
| GTK3 theme folder | Standalone adw-gtk3-based theme with source and license files. |
| Neon variant archive | Separately shareable icon variant that inherits from an installed Neon-Luvarek theme. |

## Compatibility and current limits

This release follows the global theme format of LUVAREK 0.1.6-dev19 and adds the `dock` section described in [docs/dock-theme-format.md](docs/dock-theme-format.md). GTK3 import extracts named colors; it does not convert arbitrary GTK CSS into Qt styles. The preview illustrates the selected palette, panel and Dock; it is not a running copy of the desktop. Qt palette JSON requires a compatible loader, and GTK3 export does not generate GTK4 themes.

**The Dock is not applied by LUVAREK 0.1.6-dev19.** That version validates, installs and lists a theme with a `dock` section (verified with its `luvarek-theme validate --catalog`, `install` and `apply`), but its apply step has no Dock part, so the Dock settings stay as they were. Exporting such a theme again from Luvarek Config also drops the section. The list of what Luvarek needs is at the end of docs/dock-theme-format.md.

Global theme archives contain data only and are limited to 20 MiB of uncompressed content and 200 entries. Installed icon and cursor themes are referenced by name, not bundled. The original themes or separately exported variants must be installed on the destination system. Neon variants require an installed Neon-Luvarek with `LICENSE` and `AUTHORS` and recolor only supported Luvarek-green icons.

LUVAREK applies the theme wallpaper only when "Apply theme wallpaper" is checked in Config → Global themes. Independent widget or panel colors, logout backgrounds, cursor size and compositor settings are not global theme controls. Panel, Dock and menu colors follow the main palette; inactive colors are derived from it.

## Languages

The interface is available in English, Spanish, Portuguese, French, German, Italian, Catalan, Hungarian, Russian, Arabic, Japanese and Chinese. The Dock page uses the same terms as Luvarek Config. Technical errors from theme validation (theme.json messages) use English. `resources/strings.tsv` is the source of the translations: `python3 tools/i18n.py update` regenerates `resources/translations.json` and `python3 tools/i18n.py check` (also a CTest test) reports missing strings. Native Qt dialogs use the installed Qt translation catalogs when available.

## Tests

`./build.sh` runs CTest: manifest, GTK CSS and archive round trips; the decoration importer; the `dock` section (read from a `panel.conf` written by LUVAREK 0.1.6-dev19's own `DockSettings::write()`, JSON round trip, clamping, type errors, preservation of unknown keys); the translations; and offscreen UI tests, including that a new theme carries the Dock of a Dock session and none in a panel session. Version 1.2.0 was built and tested with Qt 6.4.2.

## License and credits

Luvarek Theme Creator is licensed under [GNU GPL v3 or later](LICENSE).

The project includes adw-gtk3 by lassekongo83 and contributors (LGPL-2.1-or-later), and a test palette based on Marge by jomada (GPL-3.0-only). Neon variants preserve the credits and licensing of the separately installed Neon-Luvarek theme. See [LICENSES.md](LICENSES.md) and the original third-party license files for details.

When sharing a derivative theme, preserve the original authorship, licensing and attribution, and make sure you have redistribution rights for every included resource.

See [CHANGELOG.md](CHANGELOG.md) for release history.

---

<p align="center"><strong>Essora Project</strong><br>Freedom to Create. Freedom to Explore.</p>

## Decoration Studio (1.1.0)

Open **Window decorations → Decoration Studio**. Installed themes are grouped Metacity first, then XFWM4 and GTK3, from XDG data roots and `~/.themes`. A generated gallery is cached for the lifetime of the dialog. Select a theme and inspect the active/inactive preview; customize button styles, replacement SVG/PNG images (square or 3/6-frame strips), caption colors, tinted backgrounds, button position, width/margin and frame geometry. Preview title bars use the LUVAREK renderer, not Metacity.

Metacity support is a bounded subset of XML draw operations (rectangle, line, arc, gradient, image, include, clip, title), frame styles and simple arithmetic; unsupported operations and expressions are reported. This is not a complete Metacity interpreter: GTK custom colors fall back to the XML default when no literal CSS definition is found, frame sides and complex gradients/alpha/tiled elements may differ. XFWM4 is a partial image import; GTK3 is a palette approximation using literal CSS definitions or the current palette. Emerald import is not implemented in this release.

Install a new native decoration into the current user's XDG data directory, or export a separate directory. Never overwrites an existing decoration or the original theme. Enter original author/license and confirm rights; export requires a source license file. Global themes keep the decoration ID and metrics, but do not embed decoration files; distribute the folder separately. LUVAREK 0.1.4-45 is recommended for separate inactive images, fixed caption colors and preferred metrics. Version 44 ignores these optional fields.

Qt6 Svg and Xml are required in addition to the existing Qt6 SDK; no Metacity, XFWM4, Emerald, Picom or Compiz executables are needed. The independent importer and renderer tests run through CTest.
