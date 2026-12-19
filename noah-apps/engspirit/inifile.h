/*
 * inifile.h: a small .ini file reader/writer (vendor TU 0x486f40..0x489be0,
 * with its QList<IniSection> / QList<IniLine> instances).
 *
 *   IniLine     one "key=value" line.
 *   IniSection  one "[name]" section: the list of its lines.
 *   IniFile     the whole file: the list of its sections.
 *
 * None of these classes has virtual functions (no vtables in the vendor
 * binary), so IniSection holds its QList<IniLine> as a member, not as a base.
 */
#ifndef INIFILE_H
#define INIFILE_H

#include <qstring.h>
#include <qlist.h>

class QFile;

/* size 8 */
class IniLine
{
public:
    IniLine();
    ~IniLine();
    QString getValue();
    QString getKey();
    void setValue(QString value);
    void setKey(QString key);
private:
    QString key;                    /* +0x0 */
    QString value;                  /* +0x4 */
};

/* size 36 */
class IniSection
{
public:
    IniSection();
    ~IniSection();
    QString getName();
    void setName(char *name);
    IniLine *ini_file_create_string(char *key, char *value);
    bool ini_file_write_file(QFile *file);

    QList<IniLine> lines;           /* +0x0 */
private:
    QString name;                   /* +0x20 */
};

/* size 40 */
class IniFile
{
public:
    IniFile(QString file_name, bool create);
    ~IniFile();
    QString getIniFileName();
    IniLine *ini_file_find_string(IniSection *section, char *key);
    IniSection *ini_file_find_section(char *name);
    bool ini_file_read_string(char *section, char *key, QString &value);
    bool ini_file_read_bool(char *section, char *key, bool &value);  /* unreferenced */
    bool ini_file_read_int(char *section, char *key, unsigned int &value);
    bool ini_file_read_int(char *section, char *key, int &value);
    bool ini_file_write_file(char *file_name);
    IniSection *ini_file_create_section(char *name);
    void ini_file_write_string(char *section, char *key, QString value);
    void ini_file_write_bool(char *section, char *key, bool value);  /* unreferenced */
    void ini_file_write_int(char *section, char *key, unsigned int value);
private:
    QString file_name;              /* +0x0 never set (see the constructor) */
    QList<IniSection> sections;     /* +0x4 */
    bool modified;                  /* +0x24 set by ini_file_write_string */
    bool opened;                    /* +0x25 the file could be opened */
};

#endif
