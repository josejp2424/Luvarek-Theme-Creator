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

Luvarek Theme Creator is a native C++20 and Qt6 application for creating, editing and sharing desktop themes. It brings GTK3 color import, Qt6 palettes and Luvarek global theme settings together in one editor, with a live preview using native Qt widgets.

The editor is an independent application developed by Essora Project. You can run it without installing LUVAREK itself. Applying a Luvarek global theme requires a compatible installation of [LUVAREK Desktop Environment](https://github.com/josejp2424/luvarek-desktop).

## Features

- Create a new theme or edit an existing format-2 manifest or `.luvarek-theme` archive.
- Import named colors from installed GTK3 themes using an isolated GTK3 probe.
- Customize 21 palette roles and preview buttons, lists, entries, sliders, progress bars and other native Qt controls.
- Select installed icon and cursor themes.
- Configure supported window decorations, panel layout, menu and notification settings.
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
apt install build-essential cmake qt6-base-dev libarchive-dev dpkg-dev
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
output/luvarek-theme-creator_1.0.0_<arch>.deb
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
5. Export the theme to share it, or install it for your current user. Open **Luvarek Config → Global themes** in a compatible LUVAREK session to apply it.

### Export formats

| Format | Purpose |
| --- | --- |
| `.luvarek-theme` | Luvarek format-2 global theme archive, including manifest, credits, license and preview. |
| Qt6 palette JSON | Format-1 palette for the Luvarek Qt theme loader. |
| GTK3 theme folder | Standalone adw-gtk3-based theme with source and license files. |
| Neon variant archive | Separately shareable icon variant that inherits from an installed Neon-Luvarek theme. |

## Compatibility and current limits

This first release uses the global theme model from LUVAREK 0.1.0-dev35. GTK3 import extracts named colors; it does not convert arbitrary GTK CSS into Qt styles. The preview illustrates the selected palette and is not a running copy of the desktop. Qt palette JSON requires a compatible loader, and GTK3 export does not generate GTK4 themes.

Global theme archives contain data only and are limited to 20 MiB of uncompressed content and 200 entries. Installed icon and cursor themes are referenced by name, not bundled. The original themes or separately exported variants must be installed on the destination system. Neon variants require an installed Neon-Luvarek with `LICENSE` and `AUTHORS` and recolor only supported Luvarek-green icons.

In LUVAREK dev35, the format-2 loader does not apply embedded wallpapers, independent widget or panel colors, logout backgrounds, cursor size or arbitrary Picom settings. The editor can share a wallpaper asset, but these other settings are not implemented as global theme controls. Panel and menu colors follow the main palette; inactive colors are derived from it.

## Languages

Main interface labels are available in English, Spanish, Portuguese, French, German, Italian, Catalan, Hungarian, Russian, Arabic, Japanese and Chinese. Some secondary warnings and technical errors still use English. Native Qt dialogs use the installed Qt translation catalogs when available.

## Tests

`./build.sh` runs CTest, including manifest, GTK CSS and archive round-trip checks and an offscreen UI smoke test. The original source preparation environment did not have Qt6 development libraries, so complete C++ compilation and desktop integration still require validation on a Qt6-equipped system.

## License and credits

Luvarek Theme Creator is licensed under [GNU GPL v3 or later](LICENSE).

The project includes adw-gtk3 by lassekongo83 and contributors (LGPL-2.1-or-later), and a test palette based on Marge by jomada (GPL-3.0-only). Neon variants preserve the credits and licensing of the separately installed Neon-Luvarek theme. See [LICENSES.md](LICENSES.md) and the original third-party license files for details.

When sharing a derivative theme, preserve the original authorship, licensing and attribution, and make sure you have redistribution rights for every included resource.

See [CHANGELOG.md](CHANGELOG.md) for release history.

---

<p align="center"><strong>Essora Project</strong><br>Freedom to Create. Freedom to Explore.</p>
