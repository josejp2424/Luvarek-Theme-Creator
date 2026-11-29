// SPDX-License-Identifier: GPL-3.0-or-later
#pragma once
#include <QMap>
#include <QString>
#include <QByteArray>
using ThemeFiles = QMap<QString,QByteArray>;
bool readThemeArchive(const QString &path, ThemeFiles &files, QString &error);
bool writeThemeArchive(const QString &path, const QString &id, const ThemeFiles &files, QString &error);
