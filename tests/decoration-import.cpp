// SPDX-License-Identifier: GPL-3.0-or-later
#include "decorimport.hpp"
#include "native/decorations.hpp"
#include "native/decoration.hpp"
#include <QApplication>
#include <QTemporaryDir>
#include <QDir>
#include <QFile>
#include <QJsonDocument>
#include <QJsonArray>
#include <iostream>
static bool write(const QString& file,const QByteArray& b){QFile f(file);return f.open(QIODevice::WriteOnly)&&f.write(b)==b.size();}
int main(int argc,char** argv){QApplication app(argc,argv);QTemporaryDir tmp;if(!tmp.isValid())return 1;auto root=tmp.path();if(!QDir().mkpath(root+"/metacity-1"))return 2;
const QByteArray xml=R"XML(<metacity_theme><info><author>Test</author></info><constant name="a" value="#123456"/><draw_ops name="active"><rectangle x="0" y="0" width="width" height="height" filled="true" color="a"/></draw_ops><draw_ops name="inactive"><gradient type="vertical" x="0" y="0" width="width" height="height"><color value="#654321"/><color value="#987654"/></gradient></draw_ops><draw_ops name="text"><title color="#ffffff"/></draw_ops><draw_ops name="btn"><rectangle x="(width-10)/2" y="(height-10)/2" width="10" height="10" filled="true" color="#abcdef"/></draw_ops><frame_style name="normal_focused"><piece position="titlebar" draw_ops="active"/><piece position="title" draw_ops="text"/><button function="close" state="normal" draw_ops="btn"/><button function="maximize" state="normal" draw_ops="btn"/><button function="minimize" state="normal" draw_ops="btn"/></frame_style><frame_style name="normal_unfocused" parent="normal_focused"><piece position="titlebar" draw_ops="inactive"/></frame_style></metacity_theme>)XML";
if(!write(root+"/metacity-1/metacity-theme-1.xml",xml))return 3;auto d=importDecoration({"Fixture",root,"Metacity"},app.palette());if(!d.valid()||d.author!="Test"||QColor(d.active.pixel(100,10)).name()!="#123456"||d.active==d.inactive||d.buttons[0].width()!=288||qAlpha(d.buttons[0].pixel(24,24))==0)return 4;
QString native=root+"/fixture";QDir().mkpath(native);if(!d.active.save(native+"/title.png")||!d.inactive.save(native+"/inactive.png"))return 5;QJsonObject buttons;for(const auto& key:{"close","maximize","minimize"}){QString file=QString(key)+".png";if(!d.buttons[0].save(native+"/"+file))return 6;buttons[key]=file;}
QJsonObject manifest{{"format",1},{"name","Fixture"},{"id","fixture"},{"title",QJsonObject{{"background","title.png"},{"inactive_background","inactive.png"},{"slice",QJsonArray{0,0}},{"active_text","#ffffff"},{"inactive_text","#000000"}}},{"geometry",QJsonObject{{"title_height",32},{"border",2},{"corner_radius",8}}},{"buttons",buttons}};if(!write(native+"/decoration.json",QJsonDocument(manifest).toJson()))return 7;auto t=luvarek::loadDecoration(native);if(!t||!t->inactiveTitle.valid()||t->preferredHeight!=32)return 8;luvarek::Engine::Decoration g{};g.width=400;g.height=32;g.active=true;g.caption="Fixture";g.background=0x202020;g.foreground=0xffffff;g.outline=0x303030;g.hover=-1;g.pressed=-1;luvarek::applyDecorationGeometry(g,t.get());auto a=luvarek::renderDecoration(g,t.get());g.active=false;auto b=luvarek::renderDecoration(g,t.get());if(a.size()!=12800||a==b)return 9;return 0;}
