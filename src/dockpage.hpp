// SPDX-License-Identifier: GPL-3.0-or-later
// 1.2.0: the "Luvarek Dock" page of the editor.
#pragma once
#include "docktheme.hpp"
#include <QWidget>
#include <functional>
#include <optional>

class QCheckBox;
class QComboBox;
class QGroupBox;
class QLabel;
class QPushButton;
class QSpinBox;

namespace luvarek
{
class DockEditor final : public QWidget
{
public:
    using Translate = std::function<QString(const char *)>;
    explicit DockEditor(Translate tr, QWidget *parent = nullptr);
    // nullopt: the theme has no Dock (the page keeps its last values, unchecked).
    void setDock(const std::optional<DockTheme> &dock);
    std::optional<DockTheme> dock() const; // nullopt when "Include the Luvarek Dock" is off
    // What the editor shows while the Dock is not included (for the preview).
    DockTheme values() const;
    void onChanged(std::function<void()> fn) { changed = std::move(fn); }
    // Re-reads the Dock mode of this session and says it on the page.
    void refreshSession();

private:
    Translate tr;
    std::function<void()> changed;
    std::array<DockModuleStyle, 4> modules{};
    int current = 0;
    bool loading = false;
    QLabel *session;
    QPushButton *fromSession;
    QCheckBox *include, *layoutIncluded;
    QGroupBox *look, *moduleBox, *animation, *layoutBox;
    QComboBox *shape, *categoryLayout, *overflow, *indicators;
    QSpinBox *zoom;
    QCheckBox *names, *animate;
    QComboBox *module, *preset, *frameColor;
    QCheckBox *background, *frame, *magnify, *frost;
    QSpinBox *backgroundOpacity, *frameOpacity, *radius, *spacing;
    QCheckBox *genesis, *rotation;
    QSpinBox *duration, *gravity, *bounce;
    QComboBox *mode, *presentation, *edge, *system, *tray;

    void apply(const DockTheme &d, bool included);
    void notify();
    void storeModule();
    void loadModule();
    void syncPreset();
    void syncEnabled();
};
} // namespace luvarek
