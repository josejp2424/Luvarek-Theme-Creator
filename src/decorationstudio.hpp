// SPDX-License-Identifier: GPL-3.0-or-later
#pragma once
#include <QString>
#include <QPalette>
#include <functional>
class QWidget;
struct DecorationChoice {QString id; int height=32,border=2,radius=8; bool left=false;};
DecorationChoice openDecorationStudio(QWidget* parent,const QPalette& palette,const std::function<QString(const char*)>& translate);
