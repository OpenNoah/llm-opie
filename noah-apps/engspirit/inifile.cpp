/*
 * inifile.cpp: IniFile / IniSection / IniLine (vendor TU 0x486f40..0x489be0).
 * Function order follows the vendor's addresses.
 *
 * File format: "[section]" lines open a section, "key=value" lines add a
 * line to the current section, lines starting with '#' are comments. The
 * file is read word by word with fscanf("%s"), so neither keys nor values
 * can contain white space.
 *
 * Vendor quirks kept:
 * - The constructor never stores the file name: getIniFileName() always
 *   returns an empty string. Its bool argument is unused.
 * - The constructor reads with fscanf("%s") into a 260-byte buffer with no
 *   width limit (a longer word overflows the stack) and ignores fscanf's
 *   result. It tests feof() before reading, so when the file ends in white
 *   space the failed last fscanf leaves the previous word in the buffer and
 *   it is parsed again; that is harmless because the first pass already
 *   replaced its ']' or '=' with 0. For an empty file the uninitialised
 *   buffer is parsed once.
 * - Key/value lines before the first section are dropped.
 * - ini_file_write_string() sets the "modified" flag, which nothing reads.
 */
#include <qfile.h>
#include <qpe/noahrootfs.h>   /* NOAH_PATH_C: host builds */
#include <qtextstream.h>
#include <qtextcodec.h>
#include <qapplication.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "inifile.h"

IniSection::~IniSection()
{
}

QString IniSection::getName()
{
    return name;
}

IniSection::IniSection()
{
    name = "";
}

IniFile::~IniFile()
{
}

void IniSection::setName(char *name)
{
    QTextCodec *codec = qApp->defaultCodec();
    this->name = codec->toUnicode(name);
}

void IniFile::ini_file_write_int(char *section, char *key, unsigned int value)
{
    QString str("");

    str.sprintf("%d", value);
    ini_file_write_string(section, key, str);
}

QString IniLine::getKey()
{
    return key;
}

void IniLine::setKey(QString key)
{
    this->key = key;
}

IniLine *IniSection::ini_file_create_string(char *key, char *value)
{
    IniLine *line = new IniLine;
    QString str(key);

    line->setKey(str.simplifyWhiteSpace());
    str = value;
    line->setValue(str.simplifyWhiteSpace());
    lines.setAutoDelete(true);
    lines.append(line);
    return line;
}

bool IniFile::ini_file_read_int(char *section, char *key, int &value)
{
    QString str;

    if (!ini_file_read_string(section, key, str)) {
        value = 0;
        return false;
    }
    value = atoi(str.ascii());
    return true;
}

void IniLine::setValue(QString value)
{
    this->value = value;
}

IniSection *IniFile::ini_file_find_section(char *name)
{
    IniSection *section;
    QList<IniSection> *list = &sections;

    for (section = list->first(); section != NULL; section = list->next()) {
        if (section->getName().ascii() != NULL) {
            if (strcasecmp(section->getName().ascii(), name) == 0)
                return section;
        }
    }
    return NULL;
}

bool IniSection::ini_file_write_file(QFile *file)
{
    QTextStream stream(file);

    stream << "[" << name << "]" << endl;
    QList<IniLine> list;
    list = lines;
    for (IniLine *line = list.first(); line != NULL; line = list.next())
        stream << line->getKey() << "=" << line->getValue() << endl;
    return true;
}

IniLine::IniLine()
{
    key = "";
    value = "";
}

IniFile::IniFile(QString file_name, bool create)
{
    char buf[260];
    FILE *fp;
    char *p;
    IniSection *section;

    qWarning((const char *)file_name);
    opened = true;
    if ((fp = fopen(NOAH_PATH_C( file_name.ascii() ), "r")) == NULL) {
        opened = false;
        return;
    }
    section = NULL;
    while (!feof(fp)) {
#ifdef __mips__
        fscanf(fp, "%s", buf);
#else
        if (fscanf(fp, "%259s", buf) != 1)
            break;
#endif
        if (strlen(buf) == 0)
            continue;
        if (buf[0] == '[') {
            if ((p = strchr(buf, ']')) != NULL) {
                *p = 0;
                section = ini_file_create_section(buf + 1);
            }
        } else if (buf[0] != '#' && section != NULL) {
            if ((p = strchr(buf, '=')) != NULL) {
                *p = 0;
                p++;
                section->ini_file_create_string(buf, p);
            }
        }
    }
    fclose(fp);
}

bool IniFile::ini_file_read_string(char *section, char *key, QString &value)
{
    IniSection *sec;
    IniLine *line;

    if ((sec = ini_file_find_section(section)) == NULL)
        return false;
    if ((line = ini_file_find_string(sec, key)) == NULL)
        return false;
    value = line->getValue();
    return true;
}

IniLine *IniFile::ini_file_find_string(IniSection *section, char *key)
{
    IniLine *line;
    QList<IniLine> *list = &section->lines;

    for (line = list->first(); line != NULL; line = list->next()) {
        if (strcasecmp(line->getKey().ascii(), key) == 0)
            return line;
    }
    return NULL;
}

/* Not referenced anywhere in the vendor binary (no .dynsym entry); the name
 * is a guess. */
void IniFile::ini_file_write_bool(char *section, char *key, bool value)
{
    if (value)
        ini_file_write_string(section, key, QString("1"));
    else
        ini_file_write_string(section, key, QString("0"));
}

IniSection *IniFile::ini_file_create_section(char *name)
{
    IniSection *section = new IniSection;

    section->setName(name);
    sections.setAutoDelete(true);
    sections.append(section);
    return section;
}

QString IniLine::getValue()
{
    return value;
}

void IniFile::ini_file_write_string(char *section, char *key, QString value)
{
    IniSection *sec;
    IniLine *line;

    modified = true;
    sec = ini_file_find_section(section);
    if (sec == NULL)
        sec = ini_file_create_section(section);
    if ((line = ini_file_find_string(sec, key)) != NULL)
        line->setValue(value.simplifyWhiteSpace());
    else
        sec->ini_file_create_string(key, (char *)value.ascii());
}

IniLine::~IniLine()
{
}

bool IniFile::ini_file_write_file(char *file_name)
{
    QFile file((QString(file_name)));
    bool ok = false;

    if (!file.open(IO_WriteOnly | IO_Translate)) {
        printf("file write error!");
        return false;
    }
    QList<IniSection> list;
    list = sections;
    for (IniSection *section = list.first(); section != NULL; section = list.next()) {
        ok = section->ini_file_write_file(&file);
        if (!ok)
            break;
    }
    return ok;
}

bool IniFile::ini_file_read_int(char *section, char *key, unsigned int &value)
{
    QString str;

    if (!ini_file_read_string(section, key, str)) {
        value = 0;
        return false;
    }
    value = atoi(str.ascii());
    return true;
}

/* Not referenced anywhere in the vendor binary (no .dynsym entry); the name
 * is a guess. Any value other than "0" reads as true. */
bool IniFile::ini_file_read_bool(char *section, char *key, bool &value)
{
    QString str;

    if (!ini_file_read_string(section, key, str)) {
        value = false;
        return false;
    }
    if (strcmp(str.ascii(), "0") == 0)
        value = false;
    else
        value = true;
    return true;
}

QString IniFile::getIniFileName()
{
    return file_name;
}
