#include "globaltheme.hpp"
#include "archive.hpp"
#include <QCoreApplication>
#include <QFile>
#include <QJsonDocument>
#include <QTemporaryDir>
#include <iostream>
using namespace luvarek;
int main(int argc,char **argv){QCoreApplication app(argc,argv);if(argc!=3)return 1;QFile f(argv[1]);if(!f.open(QIODevice::ReadOnly))return 2;auto t=GlobalTheme::fromJson(QJsonDocument::fromJson(f.readAll()).object(),nullptr);if(!t||t->id!="marge"||!t->gpl3()||t->scheme().highlight.name()!="#1e9ab0")return 3;auto bad=t->toJson();bad["id"]="../bad";if(GlobalTheme::fromJson(bad,nullptr))return 4;QFile base(argv[2]);if(!base.open(QIODevice::ReadOnly))return 5;QString error;auto css=gtkThemeCss(t->scheme(),QString::fromUtf8(base.readAll()),&error);if(css.isEmpty()||!css.contains("@define-color window_bg_color #2c3746;"))return 6;QTemporaryDir dir;ThemeFiles files{{"theme.json",QJsonDocument(t->toJson()).toJson()},{"LICENSE","test"},{"source/notes.txt","test"}};auto file=dir.filePath("test.luvarek-theme");if(!writeThemeArchive(file,t->id,files,error)){std::cerr<<error.toStdString();return 7;}ThemeFiles result;if(!readThemeArchive(file,result,error)||result!=files)return 8;files["../escape"]="no";if(writeThemeArchive(file,t->id,files,error))return 9;return 0;}
