// SPDX-License-Identifier: GPL-3.0-or-later
#include "dockpage.hpp"
#include <QCheckBox>
#include <QComboBox>
#include <QFormLayout>
#include <QGroupBox>
#include <QHBoxLayout>
#include <QLabel>
#include <QPushButton>
#include <QSpinBox>
#include <QVBoxLayout>

namespace luvarek
{
namespace
{
void choose(QComboBox *box, const QString &value)
{
    const int i = box->findData(value);
    box->setCurrentIndex(i < 0 ? 0 : i);
}
QString valueOf(const QComboBox *box) { return box->currentData().toString(); }
} // namespace

DockEditor::DockEditor(Translate translate, QWidget *parent) : QWidget(parent), tr(std::move(translate))
{
    auto *outer = new QVBoxLayout(this);
    outer->setContentsMargins(0, 0, 0, 0);
    outer->setSpacing(10);

    include = new QCheckBox(tr("Include the Luvarek Dock"), this);
    outer->addWidget(include);
    session = new QLabel(this);
    session->setWordWrap(true);
    session->setTextFormat(Qt::PlainText);
    outer->addWidget(session);
    auto *buttons = new QHBoxLayout;
    fromSession = new QPushButton(tr("Use the Dock of this session"), this);
    auto *defaults = new QPushButton(tr("Luvarek defaults"), this);
    buttons->addWidget(fromSession);
    buttons->addWidget(defaults);
    buttons->addStretch();
    outer->addLayout(buttons);

    auto group = [&](const char *title) {
        auto *g = new QGroupBox(tr(title), this);
        auto *f = new QFormLayout(g);
        f->setFieldGrowthPolicy(QFormLayout::AllNonFixedFieldsGrow);
        outer->addWidget(g);
        return std::pair{g, f};
    };
    auto combo = [&](QFormLayout *f, const char *label,
                     std::initializer_list<std::pair<const char *, const char *>> items) {
        auto *b = new QComboBox(this);
        for (const auto &[text, value] : items)
            b->addItem(QString::fromUtf8(text).startsWith("Luvarek ") ? QString::fromUtf8(text) : tr(text),
                       QString::fromLatin1(value));
        f->addRow(tr(label), b);
        connect(b, qOverload<int>(&QComboBox::currentIndexChanged), this, [this] { notify(); });
        return b;
    };
    auto spin = [&](QFormLayout *f, const char *label, int low, int high, const QString &suffix) {
        auto *b = new QSpinBox(this);
        b->setRange(low, high);
        b->setSuffix(suffix);
        f->addRow(tr(label), b);
        connect(b, qOverload<int>(&QSpinBox::valueChanged), this, [this] { notify(); });
        return b;
    };
    auto check = [&](QFormLayout *f, const char *label) {
        auto *b = new QCheckBox(tr(label), this);
        f->addRow(b);
        connect(b, &QCheckBox::toggled, this, [this] { notify(); });
        return b;
    };

    // ---- Icons and categories
    auto [lookGroup, lf] = group("Icons and categories");
    look = lookGroup;
    shape = combo(lf, "Icon shape",
                  {{"Original icons", "native"}, {"Square icons", "square"}, {"Rounded icons", "rounded"},
                   {"Marbles", "marbles"}});
    zoom = spin(lf, "Icon magnification", 100, 200, " %");
    zoom->setSingleStep(10);
    categoryLayout = combo(lf, "Category layout",
                           {{"Fan", "fan"}, {"Grid", "grid"}, {"Vertical list", "stack"}, {"Arc", "arc"}});
    overflow = combo(lf, "Dock overflow",
                     {{"Luvarek Carousel", "carousel"}, {"Luvarek Expand", "expand"}, {"Luvarek Nova", "nova"}});
    indicators = combo(lf, "System indicators",
                       {{"Circular indicators", "circular"}, {"Text", "text"}, {"Marbles", "marbles"}});
    names = check(lf, "Show category names");
    animate = check(lf, "Animate icons (needs the compositor, XRender or OpenGL)");

    // ---- Module appearance (as Luvarek's DockAppearanceEditor)
    auto [modGroup, mf] = group("Module appearance");
    moduleBox = modGroup;
    module = new QComboBox(this);
    for (const char *m : {"System", "Categories", "Open applications module", "System tray"})
        module->addItem(tr(m));
    mf->addRow(tr("Module"), module);
    preset = new QComboBox(this);
    for (const char *p : {"Background and frame", "Background only", "Fully transparent", "Frame only"})
        preset->addItem(tr(p));
    mf->addRow(tr("Appearance"), preset);
    background = check(mf, "Show background");
    backgroundOpacity = spin(mf, "Background opacity", 0, 100, " %");
    frame = check(mf, "Show frame");
    frameOpacity = spin(mf, "Frame opacity", 0, 100, " %");
    frameColor = new QComboBox(this);
    frameColor->addItem(tr("Theme foreground"), "theme");
    frameColor->addItem(tr("Theme accent"), "accent");
    mf->addRow(tr("Frame color"), frameColor);
    connect(frameColor, qOverload<int>(&QComboBox::currentIndexChanged), this, [this] { notify(); });
    radius = spin(mf, "Corner radius", 0, 40, " px");
    spacing = spin(mf, "Icon spacing", 0, 24, " px");
    magnify = check(mf, "Icon magnification");
    frost = check(mf, "Luvarek Frost");
    auto *all = new QPushButton(tr("Use for all modules"), this);
    mf->addRow(all);
    auto *note = new QLabel(tr("Module appearance is used by the Modular Dock and the free layout. The Complete Dock and Panel and dock keep one glass surface."),
                            this);
    note->setWordWrap(true);
    mf->addRow(note);

    // ---- Genesis
    auto [animGroup, af] = group("Animations");
    animation = animGroup;
    genesis = check(af, "Luvarek Genesis");
    rotation = check(af, "Rotate icons");
    duration = spin(af, "Startup animation duration (seconds)", 2, 5, {});
    gravity = spin(af, "Gravity", 10, 100, {});
    bounce = spin(af, "Bounce", 0, 100, {});

    // ---- Layout (optional)
    auto [layGroup, yf] = group("Dock layout");
    layoutBox = layGroup;
    layoutIncluded = new QCheckBox(tr("Include the layout (mode, presentation and position)"), this);
    yf->addRow(layoutIncluded);
    connect(layoutIncluded, &QCheckBox::toggled, this, [this] { notify(); });
    auto *layoutNote = new QLabel(tr("Like the panel, the layout changes where things are on the desktop, so it should be applied only when the user chooses it."),
                                  this);
    layoutNote->setWordWrap(true);
    yf->addRow(layoutNote);
    mode = combo(yf, "Desktop mode", {{"Dock only", "dock"}, {"Panel and dock", "both"}});
    presentation = combo(yf, "Dock presentation",
                         {{"Modular Dock", "modular"}, {"Complete Dock", "complete"}, {"Free layout", "free"}});
    edge = combo(yf, "Position",
                 {{"Default", "default"}, {"Bottom", "bottom"}, {"Top", "top"}, {"Left", "left"}, {"Right", "right"}});
    system = combo(yf, "Left module", {{"Independent", "independent"}, {"Integrated", "integrated"}, {"Hidden", "hidden"}});
    tray = combo(yf, "System tray", {{"Independent", "independent"}, {"Integrated", "integrated"}, {"Hidden", "hidden"}});
    outer->addStretch();

    connect(include, &QCheckBox::toggled, this, [this] { notify(); });
    connect(module, qOverload<int>(&QComboBox::currentIndexChanged), this, [this](int i) {
        if (loading)
            return;
        storeModule();
        current = i;
        loadModule();
    });
    connect(preset, qOverload<int>(&QComboBox::currentIndexChanged), this, [this](int i) {
        if (loading)
            return;
        loading = true;
        background->setChecked(i == 0 || i == 1);
        frame->setChecked(i == 0 || i == 3);
        loading = false;
        notify();
    });
    connect(all, &QPushButton::clicked, this, [this] {
        storeModule();
        for (int i = 0; i < 4; ++i) {
            const bool keepMagnify = modules[i].magnify;
            modules[i] = modules[current];
            modules[i].magnify = keepMagnify; // only categories and tasks magnify
        }
        notify();
    });
    connect(fromSession, &QPushButton::clicked, this, [this] {
        if (auto d = sessionDock())
            setDock(d);
        refreshSession();
    });
    connect(defaults, &QPushButton::clicked, this, [this] {
        const bool keepLayout = layoutIncluded->isChecked();
        DockTheme d;
        d.hasLayout = keepLayout;
        setDock(d);
    });

    apply(DockTheme{}, false);
    refreshSession();
}

void DockEditor::refreshSession()
{
    const QString m = sessionDockMode();
    if (m.isEmpty())
        session->setText(tr("No Luvarek configuration was found for this user. The Dock is edited from the Luvarek defaults."));
    else if (m == "panel")
        session->setText(tr("This session uses the panel only. Include the Dock to share a theme for Dock users."));
    else
        session->setText(m == "both" ? tr("This session uses the panel and the dock. New themes include its Dock.")
                                     : tr("This session uses the Dock. New themes include its Dock."));
    fromSession->setEnabled(m == "dock" || m == "both");
}

void DockEditor::notify()
{
    if (loading)
        return;
    storeModule();
    syncPreset();
    syncEnabled();
    if (changed)
        changed();
}

void DockEditor::storeModule()
{
    if (loading)
        return;
    auto &a = modules[current];
    a.background = background->isChecked();
    a.frame = frame->isChecked();
    a.magnify = magnify->isChecked();
    a.frost = frost->isChecked();
    a.backgroundOpacity = backgroundOpacity->value();
    a.frameOpacity = frameOpacity->value();
    a.radius = radius->value();
    a.spacing = spacing->value();
    a.frameColor = valueOf(frameColor);
}

void DockEditor::loadModule()
{
    loading = true;
    const auto &a = modules[current];
    background->setChecked(a.background);
    frame->setChecked(a.frame);
    magnify->setChecked(a.magnify);
    frost->setChecked(a.frost);
    backgroundOpacity->setValue(a.backgroundOpacity);
    frameOpacity->setValue(a.frameOpacity);
    radius->setValue(a.radius);
    spacing->setValue(a.spacing);
    choose(frameColor, a.frameColor);
    loading = false;
    syncPreset();
    syncEnabled();
    if (changed)
        changed();
}

void DockEditor::syncPreset()
{
    const bool before = loading;
    loading = true;
    preset->setCurrentIndex(background->isChecked() ? (frame->isChecked() ? 0 : 1) : (frame->isChecked() ? 3 : 2));
    loading = before;
}

void DockEditor::syncEnabled()
{
    const bool on = include->isChecked();
    for (auto *w : {look, moduleBox, animation, layoutBox})
        w->setEnabled(on);
    backgroundOpacity->setEnabled(background->isChecked());
    frameOpacity->setEnabled(frame->isChecked());
    frameColor->setEnabled(frame->isChecked());
    // As in Luvarek: only the category and open application modules magnify.
    magnify->setEnabled(current == 1 || current == 2);
    // Fully transparent surfaces opt out of Frost (dev17).
    frost->setEnabled(background->isChecked());
    rotation->setEnabled(genesis->isChecked());
    duration->setEnabled(genesis->isChecked());
    gravity->setEnabled(genesis->isChecked());
    bounce->setEnabled(genesis->isChecked());
    const bool layout = layoutIncluded->isChecked();
    for (auto *w : {mode, presentation, edge, system, tray})
        w->setEnabled(layout);
    edge->setEnabled(layout && valueOf(mode) == "dock" && valueOf(presentation) != "complete");
}

void DockEditor::setDock(const std::optional<DockTheme> &value)
{
    apply(value.value_or(values()), value.has_value());
}

void DockEditor::apply(const DockTheme &d, bool included)
{
    loading = true;
    include->setChecked(included);
    choose(shape, d.iconShape);
    zoom->setValue(d.zoom);
    choose(categoryLayout, d.categoryLayout);
    choose(overflow, d.overflow);
    choose(indicators, d.indicators);
    names->setChecked(d.names);
    animate->setChecked(d.animate);
    genesis->setChecked(d.genesis);
    rotation->setChecked(d.genesisRotation);
    duration->setValue(d.genesisDuration);
    gravity->setValue(d.genesisGravity);
    bounce->setValue(d.genesisBounce);
    layoutIncluded->setChecked(d.hasLayout);
    choose(mode, d.mode);
    choose(presentation, d.presentation);
    choose(edge, d.edge);
    choose(system, d.system);
    choose(tray, d.tray);
    modules = d.modules;
    loading = false;
    loadModule();
}

DockTheme DockEditor::values() const
{
    DockTheme d;
    d.iconShape = valueOf(shape);
    d.zoom = zoom->value();
    d.categoryLayout = valueOf(categoryLayout);
    d.overflow = valueOf(overflow);
    d.indicators = valueOf(indicators);
    d.names = names->isChecked();
    d.animate = animate->isChecked();
    d.genesis = genesis->isChecked();
    d.genesisRotation = rotation->isChecked();
    d.genesisDuration = duration->value();
    d.genesisGravity = gravity->value();
    d.genesisBounce = bounce->value();
    d.modules = modules;
    d.hasLayout = layoutIncluded->isChecked();
    d.mode = valueOf(mode);
    d.presentation = valueOf(presentation);
    d.edge = valueOf(edge);
    d.system = valueOf(system);
    d.tray = valueOf(tray);
    return d;
}

std::optional<DockTheme> DockEditor::dock() const
{
    if (!include->isChecked())
        return std::nullopt;
    return values();
}
} // namespace luvarek
