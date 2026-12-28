#ifndef IDEPROJ_H
#define IDEPROJ_H

#include <qstring.h>
#include <qstringlist.h>

class IdeProj
{
public:
    IdeProj()
    {
        m_name = m_version = m_path = m_lang = m_copt = m_bopt = m_auth = "";
        m_version = "1.0";
        m_pathType = 1;
        m_autoMake = false;
    }

    void reset()
    {
        m_name = m_version = m_path = m_lang = m_copt = m_bopt = m_auth = "";
        m_version = "1.0";
        m_pathType = 1;
        m_autoMake = false;
        m_files.clear();
    }

    int load( QString file );
    int save();
    int create( QString name, QString path, QString lang );
    int saveAs( QString path );
    int addFile( QString file );
    int removeFile( QString file );
    int isReadOnly();
    QString getAbsPath( QString file );
    void getRelativePath( QString file );

    QString getName() { return m_name; }
    QString getVersion() { return m_version; }
    QString getPath() { return m_path; }
    QString getLang() { return m_lang; }
    QString getCopt() { return m_copt; }
    QString getBopt() { return m_bopt; }
    QString getAuth() { return m_auth; }
    bool isAutoMake() { return m_autoMake; }
    QStringList &getFiles() { return m_files; }
    void setCopt( QString copt ) { m_copt = copt; }
    void setBopt( QString bopt ) { m_bopt = bopt; }
    void setAutoMake( bool on ) { m_autoMake = on; }

    QString m_name;
    QString m_version;
    QString m_path;
    QString m_lang;     // "C", "C++" or "Java"
    QString m_copt;     // options of the compiler
    QString m_bopt;     // options of the linker
    QString m_auth;
    int m_pathType;
    QStringList m_files;
    bool m_autoMake;    // the program writes the makefile
    QString m_relative; // result of getRelativePath
};

#endif
