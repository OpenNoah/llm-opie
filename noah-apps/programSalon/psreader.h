#ifndef PSREADER_H
#define PSREADER_H

#include <stdio.h>
#include <qpixmap.h>
#include <qstring.h>

// An image of a CD-ROM, mounted below TEMP_DIR
class ISOReader
{
public:
    ISOReader(const QString &path);
    virtual ~ISOReader();

    void mount();
    void umount();
    QString fileName() { return m_fileName; }
    QString mountPoint() { return m_mountPoint; }

protected:
    void createNode();
    void deleteNode();

    int m_error;            // 1: no such file, 2: no package
    QString m_fileName;
    QString m_mountPoint;
    bool m_mounted;
    FILE *m_file;           // kept open, never read
};

// A package: config.txt has its name (名称) and kind (标识), icon.png is its picture
class PSReader : public ISOReader
{
public:
    PSReader(const QString &path);
    virtual ~PSReader();

    QString name() { return m_name; }
    QString id() { return m_id; }

protected:
    void readPackageInfo();

    QString m_name;
    QString m_id;
public:
    QPixmap m_icon;
};

class PSTReader : public PSReader
{
public:
    PSTReader(const QString &path);
    virtual ~PSTReader();
    int isValid();
};

class PSCReader : public PSReader
{
public:
    PSCReader(const QString &path);
    virtual ~PSCReader();
    int isValid();
};

#endif
