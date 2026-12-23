/* vldeps.cpp: the lab package (VLPackage), its tag tables, the icon and
 * recent-file list items, and small text helpers. */
#include "vldeps.h"
#include <qtextcodec.h>
#include <qarray.h>     /* Qt 2.3: QByteArray lives in qarray.h */
#include <qfileinfo.h>  /* QFileInfo */
#include <qdatetime.h>  /* QDateTime — lastModified().time() etc. */
#include <qdom.h>       /* QDomDocument/QDomElement/QDomNode — parseInfo */
#include <qregexp.h>
#include <qapplication.h> /* QApplication::fontMetrics/active_window — string2img */
#include <qwidget.h>    /* QWidget::colorGroup */
#include <qpainter.h>   /* QPainter::drawText/setFont/setPen */
#include <qpixmap.h>    /* QPixmap fill/save/width/height */
#include <qfontmetrics.h> /* QFontMetrics */
#include <qcolor.h>     /* QColor::setRgb */
#include <qfile.h>      /* QFile::exists — string2img collision loop */
#include <stdlib.h>     /* system() */
#include <stdio.h>      /* fopen/fseek/ftell/fread/fclose — parseRubric */
#include <string.h>     /* memset */
#include <qpe/noahrootfs.h>
#ifdef NOAH_NO_LOOP_MOUNT
#include <qpe/noahfileops.h>
#endif

const char *VLPKG_ERROR_MSG[] = {
    "\xd5\xfd\xb3\xa3",                                            /* 正常 */
    "\xca\xfd\xbe\xdd\xb0\xfc\xce\xc4\xbc\xfe\xb2\xbb\xb4\xe6\xd4\xda", /* 数据包文件不存在 */
    "\xca\xfd\xbe\xdd\xb0\xfc\xb8\xf1\xca\xbd\xb4\xed\xce\xf3",    /* 数据包格式错误 */
    "\xce\xb4\xd6\xaa\xb4\xed\xce\xf3",                            /* 未知错误 */
    0
};

/* ------------------------------------------------------------------ */

extern QString gs_PackageFlag;   /* vlfile.cpp — "dx" */

VLPackage::VLPackage(const QString& path)
{
    m_errCache = 0;
    m_pContentDoc = 0;
    m_pInfoDoc = 0;
    m_pTagDoc = 0;
    m_strPath = path;
    m_file = 0;
    readPackageInfo();
    if (isValidPkg() == 0)
        m_file = fopen(NOAH_PATH_C( QTextCodec::codecForName("GBK", 0)
                       ->fromUnicode(m_strPath).data() ), "rb");
}

int VLPackage::isValidPkg()
{
    if (m_errCache != 0)
        return m_errCache;
    if (m_tag.module != gs_PackageFlag) {
        m_errCache = 2;              /* VLPKG_ERROR_MSG[2] = 数据包格式错误 */
        return m_errCache;
    }
    return m_errCache;
}

/* NOAH_NO_LOOP_MOUNT: the ISO courseware packages are unpacked, not loop-
 * mounted (mount, umount, losetup need root; host-native builds).  The files
 * stay until the program exits. */
void VLPackage::umountISO()
{
#ifndef NOAH_NO_LOOP_MOUNT
    char buf[500];
    sprintf(buf, "umount %s ",
            QTextCodec::codecForName("GBK", 0)->fromUnicode(m_strMountDir).data());
    system(NOAH_SHELL_C( buf ));
#endif
}

VLPackage::~VLPackage()
{
    g_nodeTagList.clear();
    if (m_pContentDoc) { delete m_pContentDoc; m_pContentDoc = 0; }
    if (m_pInfoDoc)    { delete m_pInfoDoc;    m_pInfoDoc = 0; }
    if (m_pTagDoc)     { delete m_pTagDoc;     m_pTagDoc = 0; }
    if (m_file) {
        fclose(m_file);
        m_file = 0;
    }
    umountISO();
}

extern QString gs_isonode;            /* vlfile.cpp — "/mnt/vlciso/" */
extern QString PACK_CONFIG_INFO_NAME; /* vlfile.cpp — "info.xml" */
extern QString PACK_CONFIG_TAG_NAME;  /* vlfile.cpp — "config.xml" */
extern QString gs_ModuleFlag;         /* vlfile.cpp — "hx" */
extern QString PACK_CONTENT_NAME;     /* vlfile.cpp — "content.xml" */

void VLPackage::mountISO()
{
#ifndef NOAH_NO_LOOP_MOUNT
    QString infoPath = m_strMountDir + "/" + PACK_CONFIG_INFO_NAME;
    QFileInfo fi(infoPath);
    if (!fi.exists()) {
        char buf[500];
        sprintf(buf, "mount -t iso9660 \"%s\" %s -o loop ",
                QTextCodec::codecForName("GBK", 0)->fromUnicode(m_strPath).data(),
                QTextCodec::codecForName("GBK", 0)->fromUnicode(m_strMountDir).data());
        printf("[%s:%d]%s\n", "../vlpublic/pkgbrowser/vlpackage.cpp", 609, buf);
        if (system(NOAH_SHELL_C( buf )) == -1) {
            puts("mount error");
            sprintf(buf, "umount %s ",
                    QTextCodec::codecForName("GBK", 0)->fromUnicode(m_strMountDir).data());
            system(NOAH_SHELL_C( buf ));
        }
    }
#else
    if (!QFileInfo(m_strMountDir + "/" + PACK_CONFIG_INFO_NAME).exists())
        noahUnpackIso(m_strPath, m_strMountDir);
#endif
}

void VLPackage::readPackageInfo()
{
    if (m_errCache != 0)
        return;
    if (!isExistsSDCard() && m_strPath.contains("/mnt/mmc", true) > 0) {
        m_errCache = 1;                 /* 数据包文件不存在 */
        return;
    }
    QFileInfo fi(m_strPath);            /* vendor: QFileInfo(this) */
    if (!fi.exists()) {
        m_errCache = 1;
    } else {
        char tsbuf[256] = "";               /* vendor: "" byte copy + memset 255 */
        sprintf(tsbuf, "%d_%02d%02d%02d%03d", (int)fi.size(),
                fi.lastModified().time().hour(),
                fi.lastModified().time().minute(),
                fi.lastModified().time().second(),
                fi.lastModified().time().msec());
        m_strMountDir = gs_isonode;         /* "/mnt/vlciso/" */
        m_strMountDir += QString(tsbuf);
        {
            char buf[500];
            sprintf(buf, "mkdir -p %s", m_strMountDir.latin1());
            system(NOAH_SHELL_C( buf ));
        }
        mountISO();
        QString infoPath = m_strMountDir + "/" + PACK_CONFIG_INFO_NAME;
        QFileInfo fi2(infoPath);
        if (!fi2.exists())
            m_errCache = 2;
        parseInfo();
        parseTagConfig();
    }
}

void VLPackage::parseInfo()
{
    QString infoPath = m_strMountDir + "/" + PACK_CONFIG_INFO_NAME;   /* Qt 2 inline operator+ */

    if (!m_pInfoDoc)
        m_pInfoDoc = new QDomDocument("info");

    QTextCodec *gbk = QTextCodec::codecForName("GBK", 0);
    FILE *f = fopen(NOAH_PATH_C( gbk->fromUnicode(infoPath).data() ), "rb");
    if (!f)
        return;
    fseek(f, 0, SEEK_END);
    int size = (int)ftell(f);
    fseek(f, 0, SEEK_SET);
    char *buf = new char[size + 1];
    fread(buf, 1, size, f);
    buf[size] = 0;
    fclose(f);
    if (!m_pInfoDoc->setContent(QString::fromUtf8(buf, size))) {
        if (buf)
            delete[] buf;
        return;
    }
    if (buf)
        delete[] buf;

    QDomElement root = m_pInfoDoc->documentElement();
    if (root.tagName() == "root") {
        m_tag.ver = root.attribute("ver");
        QDomNode child = root.firstChild();
        while (!child.isNull()) {
            QDomElement el = child.toElement();
            QString tag = el.tagName();
            if (tag == "name")
                m_tag.name = el.text();
            else if (tag == "stage")
                m_tag.stage = el.text();
            else if (tag == "subject")
                m_tag.subject = el.text();
            else if (tag == "data_size")
                m_tag.data_size = el.text().toInt(0, 10);
            else if (tag == "index_size")
                m_tag.index_size = el.text().toInt(0, 10);
            else if (tag == "publisher") {
                m_tag.publisher_code = el.attribute("code");
                m_tag.publisher_name = el.attribute("name");
            } else if (tag == "module") {
                m_tag.module = el.attribute("code");
                m_tag.module_name = el.attribute("name");
            } else if (tag == "tags_type") {
                m_tag.tags_type_code = el.attribute("code");
                m_tag.tags_type_name = el.attribute("name");
            } else if (tag == "grade") {
            }
            child = child.nextSibling();
        }
    }
    if (m_pInfoDoc) {
        delete m_pInfoDoc;
        m_pInfoDoc = 0;
    }
}

void VLPackage::parseTagConfig()
{
    if (m_errCache)                         /* +68: an invalid package */
        return;
    g_nodeTagList.setAutoDelete(TRUE);
    g_nodeTagList.clear();

    QString cfgPath = m_strMountDir + "/" + PACK_CONFIG_TAG_NAME;
    if (!m_pTagDoc)
        m_pTagDoc = new QDomDocument("taginfo");

    QTextCodec *gbk = QTextCodec::codecForName("GBK", 0);
    FILE *f = fopen(NOAH_PATH_C( gbk->fromUnicode(cfgPath).data() ), "rb");
    if (f) {
        fseek(f, 0, SEEK_END);
        int size = (int)ftell(f);
        fseek(f, 0, SEEK_SET);
        char *buf = new char[size + 1];
        fread(buf, 1, size, f);
        buf[size] = 0;
        fclose(f);
        if (!m_pTagDoc->setContent(QString::fromUtf8(buf, size))) {
            delete[] buf;
            puts("Error: parse config.xml failed");
            loadDefaultTag();
            return;
        }
        if (buf)
            delete[] buf;

        QDomElement root = m_pTagDoc->documentElement();
        if (root.tagName() == "root") {
            QString ver = root.attribute("ver");    /* read, unused */
            QDomNode n = root.firstChild();
            while (!n.isNull()) {
                QDomElement e = n.toElement();
                QString tag = e.tagName();
                if (tag == "taglist") {
                    QDomNode n2 = n.firstChild();
                    while (!n2.isNull()) {
                        QDomElement e2 = n2.toElement();
                        tag = e2.tagName();
                        /* Nested ifs, not &&: with && GCC keeps a normalised
                         * bool across the attribute() temporary (601 -> 63). */
                        if (tag == "tags") {
                            if (e2.attribute("type") == gs_ModuleFlag) {
                                QDomNode n3 = n2.firstChild();
                                while (!n3.isNull()) {
                                    QDomElement e3 = n3.toElement();
                                    tag = e3.tagName();
                                    if (tag == "tag") {
                                        if (e3.attribute("detail") == "true") {
                                            nodeTag *it = new nodeTag;
                                            it->code = e3.attribute("code");
                                            it->name = e3.attribute("name");
                                            it->f8   = e3.attribute("index");
                                            it->f12  = e3.attribute("detail");
                                            g_nodeTagList.append(it);
                                        }
                                    }
                                    n3 = n3.nextSibling();
                                }
                                break;
                            }
                        }
                        n2 = n2.nextSibling();
                    }
                    break;
                }
                n = n.nextSibling();
            }
        }
        if (m_pTagDoc) {
            if (m_pTagDoc) {
                delete m_pTagDoc;
                m_pTagDoc = 0;
            }
        }
        if (g_nodeTagList.count() == 0)
            loadDefaultTag();
    } else {
        puts("Error: open config.xml failed");
        loadDefaultTag();
    }
}
bool VLPackage::getItemListByNode(VLNodeItem& node, QList<VLNodeItem>& list)
{
    if (!m_pContentDoc) {
        QString path = m_strMountDir + "/" + PACK_CONTENT_NAME;
        m_pContentDoc = new QDomDocument("content");
        QTextCodec *gbk = QTextCodec::codecForName("GBK", 0);
        FILE *f = fopen(NOAH_PATH_C( gbk->fromUnicode(path).data() ), "rb");
        if (!f)
            return FALSE;
        fseek(f, 0, SEEK_END);
        int size = (int)ftell(f);
        fseek(f, 0, SEEK_SET);
        char *buf = new char[size + 1];
        fread(buf, 1, size, f);
        buf[size] = 0;
        fclose(f);
        if (!m_pContentDoc->setContent(QString::fromUtf8(buf, size))) {
            if (buf)
                delete[] buf;
            return FALSE;
        }
        if (buf)
            delete[] buf;
        QDomElement root = m_pContentDoc->documentElement();
        if (root.tagName() != "root") {
            if (m_pContentDoc) {
                delete m_pContentDoc;
                m_pContentDoc = 0;
            }
            return FALSE;
        }
        node.setNode(root);
    }

    list.setAutoDelete(TRUE);
    list.clear();
    if (node.node().isNull()) {
        QDomElement root = m_pContentDoc->documentElement();
        node.setNode(root);
    }
    QDomNode n = node.node().firstChild();
    while (!n.isNull()) {
        QDomElement e = n.toElement();
        QString tag = e.tagName();
        if (tag == "grade" || tag == "chapter" || tag == "section" || tag == "item")
            list.append(new VLNodeItem(e));
        n = n.nextSibling();
    }
    return TRUE;
}

VLNodeItem::VLNodeItem()
{
    m_strTag = "";
    m_strName = "";
    m_strDir = "";
}

VLNodeItem::VLNodeItem(QDomNode& node)
{
    setNode(node);
}

VLNodeItem::~VLNodeItem()
{
    qDebug("~VLNodeItem");
}

void VLNodeItem::setNode(QDomNode& node)
{
    m_node = node;
    if (!m_node.isNull()) {      /* vendor block order */
        QDomElement el = m_node.toElement();
        m_strTag = el.tagName();
        m_strName = el.attribute("name");
        if (m_strTag == "item")
            m_strDir = el.attribute("dms_id");
        else
            m_strDir = el.attribute("dir");
    } else {
        VLNodeItem tmp;
    }
}

QString VLNodeItem::dirPath()
{
    QString result("");
    if (m_strTag == "item")
        result = m_strDir;
    else if (m_strDir != "")
        result = m_strDir + "/";
    if (!m_node.isNull()) {
        QDomNode n = m_node.parentNode();
        while (!n.isNull()) {
            QDomElement el = n.toElement();
            if (el.tagName() == "root")
                break;
            QString dir = el.attribute(QString("dir"), QString::null);
            if (dir == "")
                break;
            result = dir + "/" + result;
            n = n.parentNode();
        }
    }
    return result;
}

/* ------------------------------------------------------------------ */

VLRecentListItem::VLRecentListItem(QString& s1, QString& s2, QString& s3,
                                   QListView* view)
    : QListViewItem(view)
{
    m_str1 = s1;
    m_str2 = s2;
    m_str3 = s3;

    QString name;
    if (m_str3 != "") {
        name = m_str3;
    } else {
        name = m_str1;                /* vendor dead assignment */
        name = m_str1.right(m_str1.length()
                            - m_str1.findRev('/', -1, 1) - 1);
        name = name.left(name.findRev('.', -1, 1));
    }
    QFontMetrics fm(view->font());       /* vendor: QFont(view+104); lives
                                            to the end, as in the vendor */
    if (fm.width(name, -1) >= 101) {
        int dw = fm.width("...", -1);
        QString res;
        uint i = 0;
        while (dw + fm.width(res, -1) < 101 && i < name.length()) {
            res.append(name.at(i));
            i++;
        }
        res += "...";
        name = res;
    }
    setText(1, name);
    setPixmap(0, vlcLoadPixmap("labsmall"));
}
VLRecentListItem::~VLRecentListItem() { }   /* vendor D1 544 B: ~QListViewItem
                                             + the three QString derefs —
                                             the implicit body is equivalent */

extern QString PICS_PATH;


/* ------------------------------------------------------------------ */
tagRubric::tagRubric()
{
    str1 = "";
    str2 = "";
    str3 = "";
    str4 = "";
    str5 = "";
    items.setAutoDelete(TRUE);
    items.clear();
}

int parseRubric(QString& xmlPath, tagRubric& rubric)
{
    QDomDocument doc("rubric");
    QTextCodec* codec = QTextCodec::codecForName("GBK", FALSE);
    FILE* f = fopen(NOAH_PATH_C( codec->fromUnicode(xmlPath).data() ), "rb");
    if (!f)
        return 0;
    fseek(f, 0, SEEK_END);
    long size = ftell(f);
    fseek(f, 0, SEEK_SET);
    char* buf = new char[size + 1];
    fread(buf, 1, size, f);
    buf[size] = 0;
    fclose(f);
    if (!doc.setContent(QString::fromUtf8(buf, size))) {
        delete[] buf;
        return 0;
    }
    delete[] buf;
    QDomElement root = doc.documentElement();
    if (!(root.tagName() == "root"))
        return 0;
    rubric.str1 = root.attribute("ver", QString::null);
    QDomNode node = root.firstChild();
    while (!node.isNull()) {
        QDomElement elem = node.toElement();
        QString tag = elem.tagName();
        if (tag == "row_id") {
            rubric.str2 = elem.text();
        } else if (tag == "dms_id") {
            rubric.str3 = elem.text();
        } else if (tag == "title") {
            rubric.str4 = elem.text();
        } else if (tag == "kp") {
            rubric.str5 = elem.text();
        } else {
            if (g_nodeTagList.count() == 0)
                loadDefaultTag();
            for (int i = 0; i < g_nodeTagList.count(); i++) {
                if (tag == g_nodeTagList.at(i)->code && elem.text() != "") {
                    tagDetail* ri = new tagDetail;
                    ri->idx = i;
                    ri->str = elem.text();
                    rubric.items.append(ri);
                    break;
                }
            }
        }
        node = node.nextSibling();
    }
    return 1;
}

extern QString VLC_TEMP_DIR;

/* ------------------------------------------------------------------ */
QString converRichText(QString& rich)
{
    QString s = rich;

    int open = s.find(QRegExp(QString("<sub>"), TRUE, FALSE), 0);
    while (open != -1) {
        int close = s.find("</sub>", open + 1);
        if (close == -1)
            break;
        QString content = s.mid(open + QString("<sub>").length(),
                                close - open - QString("<sub>").length());
        QString img = string2img(content, VLC_TEMP_DIR, 0);
        s.replace(open, (close - open) + QString("</sub>").length(), img);
        open = s.find(QRegExp(QString("<sub>"), TRUE, FALSE), open + img.length());
    }

    int open2 = s.find(QRegExp(QString("<sup>"), TRUE, FALSE), 0);
    while (open2 != -1) {
        int close = s.find("</sup>", open2 + 1);
        if (close == -1)
            break;
        QString content = s.mid(open2 + QString("<sup>").length(),
                                close - open2 - QString("<sup>").length());
        QString img = string2img(content, VLC_TEMP_DIR, 1);
        s.replace(open2, (close - open2) + QString("</sup>").length(), img);
        open2 = s.find(QRegExp(QString("<sup>"), TRUE, FALSE), open2 + img.length());
    }

    return s;
}

/* ------------------------------------------------------------------ */
QString string2img(QString src, QString dir, int flag)
{
    QString s = src;             /* the vendor works on a local copy */
    s.replace(QRegExp("<br/>", TRUE, FALSE), QString::null);
    s.replace(QRegExp("&nbsp", TRUE, FALSE), QString::null);
    s.replace(QRegExp(";", TRUE, FALSE), QString::null);
    if (s.stripWhiteSpace() == QString::null || s.stripWhiteSpace() == "")
        return QString::null;

    int h = QApplication::fontMetrics().height() + 4;
    int w = QApplication::fontMetrics().width(s, -1);

    QPixmap pm(w, h, -1);

    if (qApp->activeWindow())
        pm.fill(qApp->activeWindow()->colorGroup().background());
    else {
        pm.fill(QColor(240, 243, 248));
    }
    QPainter p(&pm);
    QFont f = p.font();
    f.setPointSize(12);
    p.setFont(f);
    if (qApp->activeWindow())
        p.setPen(qApp->activeWindow()->colorGroup().foreground());
    else {
        p.setPen(QColor(0, 0, 0));
    }
    if (flag == 0)
        p.drawText(0, 0, pm.width(), pm.height(), Qt::AlignBottom | Qt::AlignHCenter, s);
    else
        p.drawText(0, 0, pm.width(), pm.height(), Qt::AlignTop | Qt::AlignHCenter, s);

    QString path;
    QString name = QString("%1%1%1%1%1%1")
        .arg((long)QDateTime::currentDateTime().date().year(), 0, 10)
        .arg((long)QDateTime::currentDateTime().date().month(), 0, 10)
        .arg((long)QDateTime::currentDateTime().date().day(), 0, 10)
        .arg((long)QDateTime::currentDateTime().time().hour(), 0, 10)
        .arg((long)QDateTime::currentDateTime().time().minute(), 0, 10)
        .arg((long)QDateTime::currentDateTime().time().second(), 0, 10)
        .arg((long)QDateTime::currentDateTime().time().msec(), 0, 10);
    do {
        path = dir + name + "-"
             + QString::number((unsigned long)(rand() * 1000000000), 10)
             + ".png";
    } while (QFile::exists(path) && QFileInfo(path).isFile());

    pm.save(path, "PNG");
    QString r("<img src = \"");
    r = r + path + "\" />";
    return r;
}

extern QString PACK_ICON_NAME;
void losetuploop();

PKGIconViewItem::PKGIconViewItem(VLPackage* pkg, QIconView* view)
    : QIconViewItem(view)
{
    m_pkg = pkg;                                  /* vendor +112 */
    setText(pkg->m_tag.name);
    QString iconPath = m_pkg->m_strMountDir;
    iconPath += "/" + PACK_ICON_NAME;             /* Qt's inline fromLatin1 + += */
    QPixmap pm(iconPath, 0, QPixmap::Auto);
    if (pm.isNull())                              /* the [pm+12]/[data+4] pair */
        pm = vlcLoadPixmap(QString("folder"));
    if (!pm.isNull())
        setPixmap(pm);
    m_pkg->umountISO();
    losetuploop();
}

PKGIconViewItem::~PKGIconViewItem()
{
    qDebug("~PKGIconViewItem");
    if (m_pkg) {
        delete m_pkg;
        m_pkg = 0;
    }
}

FileIconItem::FileIconItem(VLNodeItem* node, QListView* view,
                           QListViewItem* after)
    : QListViewItem(view, after)
{
    m_nodeItem = node;                    /* vendor +36 */
    setText(0, node->name());
    if (m_nodeItem->tag() == "item")
        setPixmap(0, vlcLoadPixmap(QString("labsmall")));
    else
        setPixmap(0, vlcLoadPixmap(QString("foldersmall")));
}

QList<nodeTag> g_nodeTagList;

const char *DEFAULT_TAG[] = {
    "syyl", "\xca\xb5\xd1\xe9\xd4\xad\xc0\xed",             /* 实验原理 */
    "syqc", "\xca\xb5\xd1\xe9\xc6\xf7\xb2\xc4",             /* 实验器材 */
    "sybz", "\xca\xb5\xd1\xe9\xb2\xbd\xd6\xe8",             /* 实验步骤 */
    "syxx", "\xca\xb5\xd1\xe9\xcf\xd6\xcf\xf3",             /* 实验现象 */
    "syjl", "\xca\xb5\xd1\xe9\xbd\xe1\xc2\xdb",             /* 实验结论 */
    "zysx", "\xd7\xa2\xd2\xe2\xca\xc2\xcf\xee",             /* 注意事项 */
    "tblx", "\xcd\xac\xb2\xbd\xc1\xb7\xcf\xb0",             /* 同步练习 */
    "dyjh", "\xb4\xf0\xd2\xc9\xbd\xe2\xbb\xf3"              /* 答疑解惑 */
};

void loadDefaultTag()
{
    g_nodeTagList.clear();
    for (int i = 0; i < 16; i += 2) {
        nodeTag *it = new nodeTag;
        it->code = QObject::tr(DEFAULT_TAG[i]);
        it->name = QObject::tr(DEFAULT_TAG[i + 1]);
        it->f8   = QObject::tr("true");
        it->f12  = QObject::tr("true");
        g_nodeTagList.append(it);
    }
}
