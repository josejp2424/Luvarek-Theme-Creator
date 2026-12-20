// SPDX-License-Identifier: GPL-3.0-or-later
#pragma once
#include <QColor>
#include <QImage>
#include <QList>
#include <QPalette>
#include <QStringList>
#include <array>
struct DecorSource { QString name, path, kind; };
struct DecorDraft {
    QString name, author, source, kind;
    QImage active, inactive;
    std::array<QImage,4> buttons;
    QColor activeText, inactiveText;
    int height=32, border=2, radius=8, slot=30, margin=0;
    QStringList notes;
    bool valid() const { return !active.isNull() && !inactive.isNull() && !buttons[0].isNull() && !buttons[1].isNull() && !buttons[2].isNull(); }
};
QList<DecorSource> discoverDecorations();
DecorDraft importDecoration(const DecorSource&, const QPalette&);
QImage generatedButtons(int button, int style, QColor ink, QColor accent);
