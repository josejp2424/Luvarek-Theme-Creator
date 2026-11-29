// SPDX-License-Identifier: GPL-3.0-or-later
#include "archive.hpp"
#include <archive.h>
#include <archive_entry.h>
#include <QFile>
#include <QFileInfo>
#include <QRegularExpression>
#include <QSaveFile>
#include <QTemporaryFile>
#include <memory>
namespace {
constexpr qint64 Limit=20*1024*1024;
bool validId(const QString &s) {return QRegularExpression("^[a-z0-9][a-z0-9-]{0,47}$").match(s).hasMatch();}
bool allowed(const QString &s){return QRegularExpression("^(theme\\.json|LICENSE|CREDITS(\\.md)?|README(\\.md)?|preview\\.png|wallpaper\\.(png|jpg|svg)|source/[A-Za-z0-9._ -]+)$").match(s).hasMatch() && !s.split('/').contains("..");}
}
bool readThemeArchive(const QString &path, ThemeFiles &files, QString &error){
 files.clear(); ThemeFiles result; QString root; qint64 total=0; int count=0;
 auto a=std::unique_ptr<archive,decltype(&archive_read_free)>(archive_read_new(),archive_read_free);
 archive_read_support_filter_gzip(a.get()); archive_read_support_format_tar(a.get());
 if(QFileInfo(path).size()>Limit || archive_read_open_filename(a.get(),QFile::encodeName(path).constData(),16384)!=ARCHIVE_OK){error="Cannot open theme archive";return false;}
 archive_entry *e=nullptr; int rc;
 while((rc=archive_read_next_header(a.get(),&e))==ARCHIVE_OK){
  QString p=QString::fromUtf8(archive_entry_pathname(e)); while(p.endsWith('/'))p.chop(1);
  QString top=p.section('/',0,0), rel=p.section('/',1); auto type=archive_entry_filetype(e); qint64 size=archive_entry_size(e);
  if(++count>200 || !validId(top) || (!root.isEmpty() && root!=top) || archive_entry_symlink(e)||archive_entry_hardlink(e)||size<0||size>Limit-total){error="Unsafe or oversized theme archive";return false;} root=top;
  if(type==AE_IFDIR && (rel.isEmpty()||rel=="source"))continue;
  if(type!=AE_IFREG||!allowed(rel)||result.contains(rel)){error="Unsupported or duplicate archive entry: "+p;return false;}
  QByteArray bytes; char buffer[16384]; la_ssize_t n; while((n=archive_read_data(a.get(),buffer,sizeof buffer))>0){if(n>Limit-total-bytes.size()){error="Archive too large";return false;}bytes.append(buffer,n);} if(n<0||bytes.size()!=size){error="Invalid archive data";return false;}total+=bytes.size(); result.insert(rel,bytes);
 }
 if(rc!=ARCHIVE_EOF||!result.contains("theme.json")){error="Invalid theme archive";return false;}files=result;return true;
}
bool writeThemeArchive(const QString &path,const QString &id,const ThemeFiles &files,QString &error){
 if(!validId(id)||!files.contains("theme.json")||files.size()>198){error="Invalid theme manifest";return false;}qint64 total=0;for(auto i=files.begin();i!=files.end();++i){total+=i.value().size();if(!allowed(i.key())||total>Limit){error="Theme exceeds archive limits";return false;}}
 QTemporaryFile tmp; if(!tmp.open()){error=tmp.errorString();return false;} const QString name=tmp.fileName(); tmp.close();
 auto a=std::unique_ptr<archive,decltype(&archive_write_free)>(archive_write_new(),archive_write_free);
 archive_write_set_format_pax_restricted(a.get());archive_write_add_filter_gzip(a.get());
 if(archive_write_open_filename(a.get(),QFile::encodeName(name).constData())!=ARCHIVE_OK){error="Cannot create archive";return false;}
 auto entry=[&](const QString &p,const QByteArray &bytes,bool dir){auto e=std::unique_ptr<archive_entry,decltype(&archive_entry_free)>(archive_entry_new(),archive_entry_free);auto b=p.toUtf8();archive_entry_set_pathname(e.get(),b.constData());archive_entry_set_filetype(e.get(),dir?AE_IFDIR:AE_IFREG);archive_entry_set_perm(e.get(),dir?0755:0644);archive_entry_set_size(e.get(),bytes.size());return archive_write_header(a.get(),e.get())==ARCHIVE_OK && (bytes.isEmpty()||archive_write_data(a.get(),bytes.constData(),bytes.size())==bytes.size());};
 if(!entry(id,{},true)){error="Cannot write archive";return false;}bool source=false;
 for(auto i=files.begin();i!=files.end();++i){if(i.key().startsWith("source/")&&!source){if(!entry(id+"/source",{},true)){error="Cannot write archive";return false;}source=true;}if(!entry(id+"/"+i.key(),i.value(),false)){error="Cannot write archive";return false;}}
 if(archive_write_close(a.get())!=ARCHIVE_OK){error="Cannot close archive";return false;} QFile in(name);QSaveFile out(path);if(!in.open(QIODevice::ReadOnly)||!out.open(QIODevice::WriteOnly)){error="Cannot save archive";return false;}while(!in.atEnd()){auto b=in.read(65536);if(b.isEmpty()||out.write(b)!=b.size()){error="Cannot save archive";return false;}}if(!out.commit()){error=out.errorString();return false;}return true;
}
