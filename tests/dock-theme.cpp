// SPDX-License-Identifier: GPL-3.0-or-later
// 1.2.0: the "dock" section of a global theme.
//
// tests/fixtures/session-dock/luvarek/panel.conf was written by LUVAREK 0.1.6-dev19's own
// DockSettings::write() (core/docksettings.hpp) with a value different from the default in
// every themed key, so this test fails if the editor reads a key under the wrong name.
#include "docktheme.hpp"
#include "globaltheme.hpp"
#include <QCoreApplication>
#include <QDir>
#include <QJsonArray>
#include <QJsonDocument>
#include <QSettings>
#include <QTemporaryDir>
#include <iostream>

using namespace luvarek;

namespace
{
int failures = 0;
void check(bool ok, const char *what)
{
    if (!ok) {
        std::cerr << "FAIL: " << what << "\n";
        ++failures;
    }
}
} // namespace

int main(int argc, char **argv)
{
    QCoreApplication app(argc, argv);
    if (argc != 2)
        return 2;
    const QString fixtures = QString::fromLocal8Bit(argv[1]);

    // ---- panel.conf written by Luvarek dev19
    {
        QSettings s(fixtures + "/session-dock/luvarek/panel.conf", QSettings::IniFormat);
        const DockTheme d = DockTheme::read(s);
        check(d.iconShape == "marbles" && d.categoryLayout == "arc" && d.overflow == "nova" &&
                  d.indicators == "marbles",
              "look keys from panel.conf");
        check(d.zoom == 180 && !d.names && !d.animate, "zoom, names, animate from panel.conf");
        check(d.genesis && !d.genesisRotation && d.genesisDuration == 4 && d.genesisGravity == 20 &&
                  d.genesisBounce == 90,
              "Genesis from panel.conf");
        check(d.hasLayout && d.mode == "dock" && d.presentation == "free" && d.edge == "left" &&
                  d.system == "hidden" && d.tray == "integrated",
              "layout from panel.conf");
        for (int i = 0; i < 4; ++i) {
            const auto &a = d.modules[i];
            check(a.background == bool(i % 2) && a.frame == (i != 2) && a.magnify == (i == 1) && a.frost == (i == 0) &&
                      a.backgroundOpacity == 10 + i && a.frameOpacity == 70 + i && a.radius == 3 + i &&
                      a.spacing == 9 + i && a.frameColor == (i == 3 ? "accent" : "theme"),
                  "module appearance from panel.conf");
        }
        // JSON round trip keeps everything.
        const auto back = DockTheme::fromJson(d.toJson());
        check(back && *back == d, "DockTheme JSON round trip");
    }

    // ---- defaults, clamping, wrong types
    {
        const auto empty = DockTheme::fromJson(QJsonObject{});
        check(empty && *empty == DockTheme{}, "empty dock gives Luvarek defaults");
        QJsonObject o{{"zoom", 999},
                      {"icon_shape", "blob"},
                      {"genesis", QJsonObject{{"duration", 9}}},
                      {"modules", QJsonObject{{"tray", QJsonObject{{"frame_color", "#ff0000"}, {"radius", 99}}}}}};
        const auto c = DockTheme::fromJson(o);
        check(c && c->zoom == 200 && c->iconShape == "native" && c->genesisDuration == 5 &&
                  c->modules[3].frameColor == "theme" && c->modules[3].radius == 40,
              "values are clamped and unknown choices fall back");
        QString why;
        check(!DockTheme::fromJson(QJsonObject{{"zoom", "big"}}, &why) && why.contains("dock.zoom"),
              "a text zoom is an error");
        check(!DockTheme::fromJson(QJsonObject{{"modules", QJsonObject{{"tasks", 3}}}}, &why) &&
                  why.contains("dock.modules.tasks"),
              "a module that is not an object is an error");
        check(!DockTheme::fromJson(QJsonValue(3), &why), "dock must be an object");
        check(!DockTheme::fromJson(QJsonObject{{"layout", QJsonObject{{"edge", 1}}}}, &why) &&
                  why.contains("dock.layout.edge"),
              "a numeric edge is an error");
        DockTheme noLayout;
        check(!noLayout.toJson().contains("layout"), "no layout unless included");
    }

    // ---- the global theme keeps the dock, gtk_theme and unknown keys
    {
        QJsonObject theme{{"format", 2},
                          {"id", "test-dock"},
                          {"name", "Test"},
                          {"license", "GPL-3.0-or-later"},
                          {"colors", QJsonObject{{"Window", "#202020"},
                                                 {"WindowText", "#eeeeee"},
                                                 {"Base", "#181818"},
                                                 {"Text", "#eeeeee"},
                                                 {"Button", "#2a2a2a"},
                                                 {"ButtonText", "#eeeeee"},
                                                 {"Highlight", "#3d8f6b"},
                                                 {"HighlightedText", "#ffffff"}}},
                          {"panel", QJsonObject{{"style", "essora"}, {"menu_icon_size", 40}, {"future_panel", 1}}},
                          {"gtk_theme", "Some-GTK"},
                          {"dock", QJsonObject{{"zoom", 170}, {"layout", QJsonObject{{"mode", "both"}}}}},
                          {"future_section", QJsonArray{1, 2, 3}}};
        QString why;
        const auto t = GlobalTheme::fromJson(theme, &why);
        check(bool(t), "theme with a dock loads");
        if (t) {
            const QJsonObject out = t->toJson();
            check(out.value("gtk_theme").toString() == "Some-GTK", "gtk_theme is kept");
            check(out.value("future_section").toArray().size() == 3, "unknown top-level keys are kept");
            check(out.value("panel").toObject().value("future_panel").toInt() == 1 &&
                      out.value("panel").toObject().value("style").toString() == "essora",
                  "panel keys are kept");
            const auto d = DockTheme::fromJson(out.value("dock"));
            check(d && d->zoom == 170 && d->hasLayout && d->mode == "both" && d->presentation == "modular",
                  "dock is kept and completed");
            const auto again = GlobalTheme::fromJson(out, &why);
            check(again && again->toJson() == out, "saving twice gives the same manifest");
        }
        theme["dock"] = "yes";
        check(!GlobalTheme::fromJson(theme, &why), "a dock that is not an object is rejected");
        theme.remove("dock");
        theme["decoration"] = QJsonObject{{"style", "../escape"}};
        check(!GlobalTheme::fromJson(theme, &why), "a bad decoration id is rejected, as in Luvarek");
    }

    // ---- the session's mode
    {
        qputenv("XDG_CONFIG_HOME", (fixtures + "/session-dock").toLocal8Bit());
        check(sessionDockMode() == "dock" && sessionDock().has_value(), "a Dock session is detected");
        qputenv("XDG_CONFIG_HOME", (fixtures + "/session-panel").toLocal8Bit());
        check(sessionDockMode() == "panel" && !sessionDock(), "a panel session has no Dock");
        QTemporaryDir empty;
        qputenv("XDG_CONFIG_HOME", empty.path().toLocal8Bit());
        check(sessionDockMode().isEmpty() && !sessionDock(), "no Luvarek configuration");
    }

    if (failures == 0)
        std::cout << "dock-theme: all checks passed\n";
    return failures ? 1 : 0;
}
