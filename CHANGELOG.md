# 1.2.0 — Luvarek Dock

- New **Luvarek Dock** page: icon shape, magnification, category layout, overflow, system indicators, names, animation, Genesis, the appearance of each module (background, frame, opacities, frame color, radius, spacing, magnification, Frost, "Use for all modules") and an optional layout (Dock only or Panel and dock, Modular/Complete/Free, position, left module and tray). Same keys, ranges and defaults as LUVAREK 0.1.6-dev19 (`docs/dock-theme-format.md`).
- **New** takes the Dock of the current session when it uses the Dock or Panel and dock (read only from `~/.config/luvarek/panel.conf`); a panel session starts without one. "Use the Dock of this session" and "Luvarek defaults" reload it.
- The live preview now shows a small desktop with the wallpaper and the theme's panel or Dock: module backgrounds, frames, Frost, transparent modules, icon shapes, magnification, indicators, the four edges, Complete Dock and Panel and dock. `preview.png` includes it.
- Panel page: panel style (classic/Essora) and menu icon size, as in LUVAREK dev19. GTK3 page: an installed GTK3 theme for applications (`gtk_theme`).
- Opening and saving a theme no longer loses data: unknown top-level keys and unknown panel keys are written back unchanged; `gtk_theme` is kept. `decoration.style` is validated as in Luvarek.
- Wallpaper note updated: Luvarek applies it when "Apply theme wallpaper" is checked.
- Translations: 100 new strings, all 11 catalogs complete, including the warnings that were still in English. `tools/i18n.py` builds and checks them.
- Tests: `dock-theme` (fixture written by Luvarek dev19's own `DockSettings::write()`), `i18n`, `ui-session-dock`, `ui-session-panel`. Built and tested with Qt 6.4.2.
- Known limit: LUVAREK 0.1.6-dev19 installs and validates these themes but does not apply the Dock yet, and its Config export drops the section.

# 1.1.0 — Decoration Studio

- Installed theme gallery with Metacity first, XFWM4 and GTK3 fallback sources.
- Native LUVAREK preview and editable active/inactive artwork, button states and geometry.
- Separate export/install with source attribution; preserve global theme decoration.style.
- 11 translated catalogs and local illustrated help using the current preview.
- Partial Metacity XML importer, not a complete emulator. Emerald conversion and embedded global-theme decoration assets remain pending.
- Add Qt6 Svg and Xml, and importer/renderer tests. Full Qt6 build pending.

# Changelog

## 1.0.0 — Initial release

- Standalone native C++20 / Qt6 visual theme editor with live preview.
- GTK3 named-color import and editing of 21 palette roles.
- Create, open, export and install Luvarek format-2 global themes.
- Export format-1 Qt6 palettes and standalone GTK3 themes.
- Select icon and cursor themes and generate optional Neon-Luvarek variants.
- Preserve author information, licenses and credits when adapting themes.
- Main interface labels in 12 languages.
- Portable Qt6 SDK detection, automated build, CTest suite and optional DEB packaging.

Complete Qt6 compilation and desktop integration still require validation.
