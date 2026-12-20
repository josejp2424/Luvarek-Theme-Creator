# The `dock` section of a Luvarek global theme

Luvarek Theme Creator 1.2.0 adds an optional `dock` object to a format-2 `theme.json`.
Every value maps one to one to a key that LUVAREK 0.1.6-dev19 reads from
`~/.config/luvarek/panel.conf` (`core/docksettings.hpp`, `core/dockappearance.hpp`), with the
same choices, ranges and defaults. The format number stays 2: a Luvarek that does not know
`dock` ignores it.

**Status:** LUVAREK 0.1.6-dev19 validates, installs and lists themes with a `dock` section,
but does not apply it yet (`applyGlobalTheme()` has no Dock step). The last section lists
what Luvarek needs.

## Example

```json
"dock": {
  "icon_shape": "rounded",
  "category_layout": "fan",
  "overflow": "carousel",
  "indicators": "circular",
  "zoom": 150,
  "names": true,
  "animate": true,
  "genesis": { "enabled": false, "rotation": true, "duration": 3, "gravity": 65, "bounce": 45 },
  "modules": {
    "system":     { "background": true, "background_opacity": 58, "frame": true, "frame_opacity": 25,
                    "frame_color": "theme", "radius": 14, "spacing": 5, "magnify": true, "frost": true },
    "categories": { "...": "same keys" },
    "tasks":      { "...": "same keys" },
    "tray":       { "...": "same keys" }
  },
  "layout": { "mode": "dock", "presentation": "modular", "edge": "default",
              "system": "independent", "tray": "independent" }
}
```

All keys are optional; a missing key has the Luvarek default. Unknown choices fall back to the
default and numbers are clamped, as `DockSettings::read()` does. A value of the wrong JSON
type (text where a number goes, for example) makes the theme invalid.

## Look (applied whenever the theme carries a Dock)

| `dock` key | panel.conf key | Values | Default |
| --- | --- | --- | --- |
| `icon_shape` | `Dock/IconShape` | `native`, `square`, `rounded`, `marbles` | `native` |
| `category_layout` | `Dock/Layout` | `fan`, `grid`, `stack`, `arc` | `fan` |
| `overflow` | `Dock/Overflow` | `carousel`, `expand`, `nova` | `carousel` |
| `indicators` | `Dock/MetricsStyle` | `circular`, `text`, `marbles` | `circular` |
| `zoom` | `Dock/Zoom` | 100–200 | 150 |
| `names` | `Dock/Names` | true/false | true |
| `animate` | `Dock/Animate` | true/false | true |
| `genesis.enabled` | `Dock/Genesis` | true/false | false |
| `genesis.rotation` | `Dock/GenesisRotation` | true/false | true |
| `genesis.duration` | `Dock/GenesisDuration` | 2–5 | 3 |
| `genesis.gravity` | `Dock/GenesisGravity` | 10–100 | 65 |
| `genesis.bounce` | `Dock/GenesisBounce` | 0–100 | 45 |

`modules.<id>`, with `<id>` = `system`, `categories`, `tasks`, `tray`
→ `Dock/Appearance/<id>/…`:

| key | panel.conf key | Values | Default |
| --- | --- | --- | --- |
| `background` | `Background` | true/false | true |
| `background_opacity` | `BackgroundOpacity` | 0–100 | 58 |
| `frame` | `Frame` | true/false | true |
| `frame_opacity` | `FrameOpacity` | 0–100 | 25 |
| `frame_color` | `FrameColor` | `theme` (foreground), `accent` | `theme` |
| `radius` | `Radius` | 0–40 | 14 |
| `spacing` | `Spacing` | 0–24 | 5 |
| `magnify` | `Magnify` | true/false | true |
| `frost` | `Frost` | true/false | true |

Colors are never stored here: the Dock paints with the theme palette (`Window` for the
background, `WindowText` or `Highlight` for the frame), as dev17 requires.

## Layout (optional, applied only when the user asks)

Present only when the author included it. Like `panel`, it moves things on the desktop, so
it should follow the same rule as `luvarek-theme apply --panel`.

| `dock.layout` key | panel.conf key | Values | Default |
| --- | --- | --- | --- |
| `mode` | `Dock/Mode` | `dock`, `both` | `dock` |
| `presentation` | `Dock/Presentation` | `modular`, `complete`, `free` | `modular` |
| `edge` | `Dock/ModularEdge` | `default`, `top`, `bottom`, `left`, `right` | `default` |
| `system` | `Dock/Left` | `independent`, `integrated`, `hidden` | `independent` |
| `tray` | `Dock/Tray` | `independent`, `integrated`, `hidden` | `independent` |

`panel` is never a `mode` value: a theme without a Dock simply has no `dock` section.

## Never in a theme

Personal choices stay with the user: `Dock/Locked`, `Dock/Menu`, `Dock/Workspaces`,
`Dock/CPU`, `Dock/RAM`, `Dock/Temperature`, `Dock/TypeToSearch`, `Dock/TasksWhenEmpty`,
`Dock/PopupClose`, `Dock/PopupDelay`, `Dock/LogoutIcon` (a local path) and the module
geometry in `~/.config/luvarek/dock-layout/` (per screen and screen size).

## What LUVAREK needs to apply it

1. `GlobalTheme`: a `QJsonObject dock` read in `fromJson()` and written in `toJson()`. Today
   `toJson()` drops it, so a theme exported again from Config loses its Dock.
2. `applyGlobalTheme()`: with `dock` present and the new option, read `PanelSettings`,
   set the look keys above on `p.dock`, and the layout keys only with the layout option, then
   save with `DockSettings::write()`. `PanelSettings::write()` does not write the `[Dock]`
   group, so the Dock has to be written with its own writer.
3. `ApplyOptions`: `dock` (default on, it is appearance) and `dockLayout` (default off, as
   `panel`); `luvarek-theme apply --dock-layout`; a checkbox in Config → Global themes.
4. `globalThemeFromCurrent()`: include the Dock when `Dock/Mode` is `dock` or `both`.
5. `luvarek-theme info` and the Config list: say that the theme includes a Dock.
