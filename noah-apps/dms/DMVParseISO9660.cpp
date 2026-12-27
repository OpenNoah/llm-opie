// DMVParseISO9660: a package, an ISO 9660 image mounted on /tmp/imag/.
//
// Reconstructed from bin/dms.

#include "DMVParseISO9660.h"
#include <qfile.h>
#include <qdir.h>
#include <stdlib.h>
#include <unistd.h>
#include "DMVXmlParse.h"
#include <qpe/noahrootfs.h>
#ifdef NOAH_HOST_ROOTFS
#include <qtextcodec.h>
#include <qpe/noahfileops.h>
#endif

DMVParseISO9660::DMVParseISO9660(QString fileName, bool onlyInfo)
{
    m_onlyInfo = onlyInfo;
    m_fileName = fileName;
    m_ok = false;
    m_parse = 0;
    m_dirOk = false;
    m_file = 0;
    init();
    if (m_ok) {
#ifdef NOAH_HOST_ROOTFS
        if (QDir::setCurrent(m_mount))
#else
        if (QDir::setCurrent("/tmp/imag/"))
#endif
            m_dirOk = true;
        m_ok = loadPackageInfo();
        if (m_ok && !m_onlyInfo) {
            loadConfigInfo();
            m_parse = new DMVXmlParse("content.xml");
            m_ok = m_parse->isOk();
            m_file = fopen(NOAH_PATH_C(m_fileName.latin1()), "r");
        }
    }
}

DMVParseISO9660::~DMVParseISO9660()
{
    if (m_parse) {
        delete m_parse;
        m_parse = 0;
    }
    QDir::setCurrent("/tmp");
#ifdef NOAH_HOST_ROOTFS
    int r = noahRemove(m_mount);
#else
    int r = system("umount /tmp/imag/");
    if (r == 0) {
        umountAllLoop();
        system("rm -rf /tmp/imag");
    }
#endif
    if (m_file)
        fclose(m_file);
    qDebug(" --~DMVParseISO9660--r=%d", r);
}

#ifdef NOAH_HOST_ROOTFS
static const char imag[] = "/tmp/imag/";

QString DMVParseISO9660::deviceDir(QString dir)
{
    if (dir.find(imag) != 0)
        return dir;
    const int i = dir.find('/', sizeof(imag) - 1);
    return i < 0 ? QString(imag) : imag + dir.mid(i + 1);
}

void DMVParseISO9660::init()
{
    static QString base;
    static int count = 0;
    if (base.isNull()) {
        noahMakeDir(imag);
        base = noahUnpackBase(imag);
    }
    m_mount = base + QString::number(++count);
    if (noahMakeDir(m_mount) == 0)
        m_ok = noahUnpackIso(QTextCodec::codecForName("GBK")->toUnicode(m_fileName.latin1()), m_mount) == 0;
}
#else
void DMVParseISO9660::init()
{
    if (system("umount /tmp/imag/") == 0)
        umountAllLoop();
    if (system("cd /tmp/imag/") != 0) {
        if (system("mkdir /tmp/imag/") != 0)
            return;
    }
    // vendor: the file name is not quoted, a name with spaces does not open.
    if (system((QString("mount -t iso9660 -o loop ") + m_fileName + " " + "/tmp/imag/").latin1())
        == 0)
        m_ok = true;
}
#endif

int DMVParseISO9660::cdDir(QString name)
{
    if (m_onlyInfo || !m_ok)
        return 0;
    int count = m_nodeList.count();
    QDomNode node;
    for (int i = 0; i < count; i++) {
        node = m_nodeList.item(i);
        if (node.nodeName() == "root")
            return 1;
        if (node.nodeName() == "item") {
            QDomNamedNodeMap attr = node.attributes();
            QDomNode n = attr.namedItem("name");
            bool found = false;
            if (!n.isNull())
                found = n.nodeValue() == name;
            if (found) {
                n = attr.namedItem("dms_id");
                m_xmlName = n.nodeValue() + ".xml";
                return 2;
            }
        } else {
            QDomNamedNodeMap attr = node.attributes();
            QDomNode n = attr.namedItem("name");
            bool found = false;
            if (!n.isNull())
                found = n.nodeValue() == name;
            if (found) {
                m_parse->setCurrNode(node);
                QDomNode dir = attr.namedItem("dir");
                if (dir.isNull())
                    return 0;
                if (QDir::setCurrent(dir.nodeValue())) {
                    m_currDir = QDir::currentDirPath();
                    m_dirOk = true;
                } else
                    m_dirOk = false;
                return 1;
            }
        }
    }
    return 0;
}

QMap<int, DMVDirInfo> DMVParseISO9660::getShowList()
{
    QMap<int, DMVDirInfo> list;
    if (m_onlyInfo || !m_ok)
        return list;
    m_nodeList = m_parse->getCurrDirNodeList();
    QDomNode last = m_parse->getLastNode();
    QDomNamedNodeMap lastAttr = last.attributes();
    QDomNode lastNode = lastAttr.namedItem("name");
    QString lastName("");
    if (!lastNode.isNull())
        lastName = lastNode.nodeValue();
    int count = m_nodeList.count();
    QDomNode node;
    for (int i = 0; i < count; i++) {
        node = m_nodeList.item(i);
        if (node.nodeName() == "item") {
            QDomNamedNodeMap attr = node.attributes();
            QDomNode n = attr.namedItem("name");
            if (!n.isNull())
                list.insert(i, DMVDirInfo(n.nodeValue(), DMVDirInfo::Item));
        } else {
            QDomNamedNodeMap attr = node.attributes();
            QDomNode n = attr.namedItem("name");
            if (!n.isNull()) {
                if (n.nodeValue() == lastName)
                    list.insert(i, DMVDirInfo(n.nodeValue(), DMVDirInfo::LastDir));
                else
                    list.insert(i, DMVDirInfo(n.nodeValue(), DMVDirInfo::Dir));
            }
        }
    }
    return list;
}

bool DMVParseISO9660::backDir()
{
    if (m_onlyInfo || !m_ok)
        return false;
    if (!m_parse->backDir())
        return false;
    if (QDir::setCurrent("..")) {
        m_currDir = QDir::currentDirPath();
        m_dirOk = true;
    } else {
        m_dirOk = false;
        m_currDir = "";
    }
    return true;
}

void DMVParseISO9660::setRootDir()
{
    if (m_onlyInfo || !m_ok)
        return;
    m_parse->setRootDir();
#ifdef NOAH_HOST_ROOTFS
    if (QDir::setCurrent(m_mount))
#else
    if (QDir::setCurrent("/tmp/imag/"))
#endif
        m_dirOk = true;
    else
        m_dirOk = false;
}

QString DMVParseISO9660::getParentNodeName()
{
    QString name("选择文件");
    if (m_onlyInfo || !m_ok)
        return name;
    QDomNode node = m_parse->getCurrNode();
    if (node.nodeName() == "root")
        name = m_name;
    else {
        QDomNamedNodeMap attr = node.attributes();
        QDomNode n = attr.namedItem("name");
        if (!n.isNull())
            name = n.nodeValue();
    }
    return name;
}

bool DMVParseISO9660::loadPackageInfo()
{
    QFile file("info.xml");
    if (!file.open(IO_ReadOnly))
        return false;
    QDomDocument doc;
    doc.setContent(&file);
    QDomNode root = doc.documentElement();
    if (!root.isNull()) {
        QDomNodeList list = root.childNodes();
        QDomNode node;
        for (uint i = 0; i < list.length(); i++) {
            node = list.item(i);
            if (node.nodeName() == "name") {
                if (node.firstChild().isText())
                    m_name = getNodeText(node);
            } else if (node.nodeName() == "stage") {
                m_stage = getNodeText(node);
            } else if (node.nodeName() == "subject") {
                m_subject = getNodeText(node);
            } else if (node.nodeName() == "data_size") {
                m_dataSize = getNodeText(node);
            } else if (node.nodeName() == "index_size") {
                m_indexSize = getNodeText(node);
            } else if (node.nodeName() == "publisher") {
                QDomNamedNodeMap attr = node.attributes();
                QDomNode n = attr.namedItem("code");
                if (!n.isNull())
                    m_publisherCode = getNodeText(n);
                n = attr.namedItem("name");
                if (!n.isNull())
                    m_publisherName = getNodeText(n);
            } else if (node.nodeName() == "module") {
                QDomNamedNodeMap attr = node.attributes();
                QDomNode n = attr.namedItem("code");
                if (!n.isNull())
                    m_moduleCode = getNodeText(n);
                n = attr.namedItem("name");
                if (!n.isNull())
                    m_moduleName = getNodeText(n);
            } else if (node.nodeName() == "tags_type") {
                QDomNamedNodeMap attr = node.attributes();
                QDomNode n = attr.namedItem("code");
                if (!n.isNull())
                    m_tagsCode = getNodeText(n);
                n = attr.namedItem("name");
                if (!n.isNull())
                    m_tagsName = getNodeText(n);
            }
        }
    }
    file.close();
    if (m_name != "" && QFile::exists("icon.png"))
        return true;
    return false;
}

QString DMVParseISO9660::getNodeText(QDomNode node)
{
    QString text;
    for (QDomNode n = node.firstChild(); !n.isNull(); n = n.nextSibling()) {
        if (n.isText()) {
            text = n.nodeValue();
            break;
        }
    }
    return text;
}

void DMVParseISO9660::loadConfigInfo()
{
    uint i;
    QFile file("config.xml");
    if (file.open(IO_ReadOnly)) {
        QDomDocument doc;
        doc.setContent(&file);
        QDomNodeList list = doc.elementsByTagName("publishers");
        if (list.length() == 1) {
            QDomNodeList items = list.item(0).childNodes();
            QDomNamedNodeMap attr;
            QDomNode name;
            QDomNode code;
            for (i = 0; i < items.length(); i++) {
                attr = items.item(i).attributes();
                code = attr.namedItem("code");
                name = attr.namedItem("name");
                if (!code.isNull() && !name.isNull())
                    m_publishers.insert(code.nodeValue(), name.nodeValue());
            }
        }
        list = doc.elementsByTagName("modules");
        if (list.length() == 1) {
            QDomNodeList items = list.item(0).childNodes();
            QDomNamedNodeMap attr;
            QDomNode name;
            QDomNode code;
            for (i = 0; i < items.length(); i++) {
                attr = items.item(i).attributes();
                code = attr.namedItem("code");
                name = attr.namedItem("name");
                if (!code.isNull() && !name.isNull())
                    m_modules.insert(code.nodeValue(), name.nodeValue());
            }
        }
        list = doc.elementsByTagName("tags");
        for (uint n = 0; n < list.length(); n++) {
            if (list.item(n).nodeName() == tagsCode()) {
                QDomNodeList items = list.item(n).childNodes();
                QDomNamedNodeMap attr;
                QDomNode name;
                QDomNode code;
                for (i = 0; i < items.length(); i++) {
                    attr = items.item(i).attributes();
                    code = attr.namedItem("code");
                    name = attr.namedItem("name");
                    if (!code.isNull() && !name.isNull())
                        m_tags.insert(code.nodeValue(), name.nodeValue());
                }
            }
        }
        qDebug("------load config.xml success!!!");
        file.close();
    }
}

#ifndef NOAH_HOST_ROOTFS
void DMVParseISO9660::umountAllLoop()
{
    char cmd[500];
    for (int i = 0; i < 8; i++) {
        sprintf(cmd, "losetup -d /dev/loop%d &", i);
        system(cmd);
    }
}
#endif

bool DMVParseISO9660::setDir(QString dir)
{
#ifdef NOAH_HOST_ROOTFS
    if (dir.find(imag) == 0)
        dir = m_mount + "/" + dir.mid(sizeof(imag) - 1);
#endif
    return QDir::setCurrent(dir);
}
