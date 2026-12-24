// DMVParseISO9660: a package (.mtb), an ISO 9660 image that is loop-mounted on /tmp/imag/.
// info.xml says what it is, content.xml has the tree of its pages, config.xml the names of
// publishers, modules and tags.
#ifndef DMVPARSEISO9660_H
#define DMVPARSEISO9660_H

#include <qstring.h>
#include <qdom.h>
#include <qmap.h>
#include <stdio.h>

class DMVXmlParse;

// An entry of the current directory of a package.
class DMVDirInfo
{
public:
    enum { Dir = 1, Item = 2, LastDir = 3 };    // LastDir: the directory left with backDir()

    DMVDirInfo() {}
    DMVDirInfo(QString name, int type)
    {
        m_name = name;
        m_type = type;
    }
    QString name() const { return m_name; }
    int type() const { return m_type; }

private:
    QString m_name;
    int m_type;
};

class DMVParseISO9660
{
public:
    DMVParseISO9660(QString fileName, bool onlyInfo);
    ~DMVParseISO9660();
    QMap<int, DMVDirInfo> getShowList();
    int cdDir(QString name);        // 0: not found, 1: directory, 2: page, see xmlName()
    bool backDir();
    void setRootDir();
    bool setDir(QString dir);
#ifdef NOAH_HOST_ROOTFS
    // The package is unpacked into a directory of this object's own; the
    // settings keep the device's name for it.
    static QString deviceDir(QString dir);
#endif
    QString getParentNodeName();

    bool isOk() const { return m_ok; }
    bool isDirOk() const { return m_dirOk; }
    QString fileName() const { return m_fileName; }
    QString xmlName() const { return m_xmlName; }
    QString currDir() const { return m_currDir; }
    QString name() const { return m_name; }
    QString stage() const { return m_stage; }
    QString subject() const { return m_subject; }
    QString publisherCode() const { return m_publisherCode; }
    QString publisherName() const { return m_publisherName; }
    QString moduleCode() const { return m_moduleCode; }
    QString moduleName() const { return m_moduleName; }
    QString tagsCode() const { return m_tagsCode; }
    QString tagsName() const { return m_tagsName; }
    QMap<QString, QString> &tags() { return m_tags; }

private:
    void init();
    bool loadPackageInfo();
    void loadConfigInfo();
    QString getNodeText(QDomNode node);
    void umountAllLoop();
#ifdef NOAH_HOST_ROOTFS
    QString m_mount;
#endif

    bool m_ok;
    bool m_onlyInfo;
    bool m_dirOk;
    QString m_fileName;
    QString m_xmlName;
    QString m_currDir;
    FILE *m_file;               // keeps the image open
    DMVXmlParse *m_parse;
    QDomNodeList m_nodeList;    // of the current directory
    QString m_name;
    QString m_stage;
    QString m_subject;
    QString m_dataSize;
    QString m_indexSize;
    QString m_publisherCode;
    QString m_publisherName;
    QString m_moduleCode;
    QString m_moduleName;
    QString m_tagsCode;
    QString m_tagsName;
    QMap<QString, QString> m_publishers;
    QMap<QString, QString> m_modules;
    QMap<QString, QString> m_tags;
};

#endif
