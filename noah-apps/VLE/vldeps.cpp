/* vldeps.cpp: the lab package (VLPackage) and its tag tables. The list items are inline in the headers of the
 * files that use them, parseRubric and the text helpers in vlinstructor.cpp, as in the vendor's program. */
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

/* VLPKG_ERROR_MSG — the vendor's exported table (0x6444a0 .data, size
 * 20): {正常, 数据包文件不存在, 数据包格式错误, 未知错误} (GBK).
 * Non-const array → .data like the vendor's. */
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
    /* body assignments in the vendor's store order (2026-12-18) */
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
        return m_errCache;           /* separate return: the vendor's block
                                        order (2026-12-18) */
    }
    return m_errCache;
}

/* NOAH_NO_LOOP_MOUNT: the ISO courseware packages are unpacked, not loop-
 * mounted (mount, umount, losetup need root; host-native builds).  The files
 * stay until the program exits. */
void VLPackage::umountISO()
{
#ifndef NOAH_NO_LOOP_MOUNT
    /* the encoded name is a temporary, freed before system(); a 500-B
     * buffer (the vendor frame) (2026-12-18) */
    char buf[500];
    sprintf(buf, "umount %s ",                /* @0x5cf9f0 — vendor literal */
            QTextCodec::codecForName("GBK", 0)->fromUnicode(m_strMountDir).data());
    system(NOAH_SHELL_C( buf ));
#endif
}

VLPackage::~VLPackage()
{
    /* vendor @0x4d0790: g_nodeTagList.clear() — the GOT slot 0x644d9c
     * is 0 in the file and bound to QGList::clear by ld.so (corrected
     * 2026-12-18; it was called an unresolved import). */
    g_nodeTagList.clear();
    if (m_pContentDoc) { delete m_pContentDoc; m_pContentDoc = 0; }
    if (m_pInfoDoc)    { delete m_pInfoDoc;    m_pInfoDoc = 0; }
    if (m_pTagDoc)     { delete m_pTagDoc;     m_pTagDoc = 0; }
    if (m_file) {
        fclose(m_file);
        m_file = 0;
    }
    umountISO();                   /* unconditional @0x4d0858 */
}

/* ------------------------------------------------------------------ */
/* mountISO @0x4d2bb8 (1324 B) — INSTRUCTION-LEVEL (round 4b).
 *
 *   infoPath = m_strMountDir + QString::fromLatin1("/") +
 *              PACK_CONFIG_INFO_NAME ("info.xml");
 *   if (QFileInfo(infoPath).exists())  return;   [already mounted]
 *   pkg = codecForName("GBK")->fromUnicode(m_strPath);   (this = &first
 *   member — the vendor passes `this` as the QString&)
 *   dir = codecForName("GBK")->fromUnicode(m_strMountDir);  (the vendor
 *   calls codecForName a SECOND time — reproduced literally)
 *   sprintf(buf, "mount -t iso9660 \"%s\" %s -o loop ", pkg.data(),
 *           dir.data());                              [@0x5cfa24]
 *   printf("[%s:%d]%s\n", "../vlpublic/pkgbrowser/vlpackage.cpp", 609,
 *          buf);                              [LINE 609 recovered]
 *   if (system(buf) == -1) {                 [QUIRK: only -1 (spawn
 *       puts("mount error");                 [failure) triggers the
 *       dir2 = codecForName("GBK")->fromUnicode(m_strMountDir);
 *       sprintf(buf, "umount %s ", dir2.data());   [@0x5cf9f0]
 *       system(buf);                         [rollback]
 *   }
 * The rollback re-converts (third codecForName) rather than reusing
 * dir. The conversions are temporaries inside the sprintf calls, and
 * the path is one expression (2026-12-19: identical). buf is 500 B. */
/* ------------------------------------------------------------------ */

extern QString gs_isonode;            /* vlfile.cpp — "/mnt/vleiso/" */
extern QString PACK_CONFIG_INFO_NAME; /* vlfile.cpp — "info.xml" */
extern const QString PACK_CONFIG_TAG_NAME;  /* vlfile.cpp — "config.xml" */
extern QString gs_ModuleFlag;         /* vlfile.cpp — "wl" */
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

/* ------------------------------------------------------------------ */
/* readPackageInfo @0x4d70f4 (1748 B) — INSTRUCTION-LEVEL (round 4b).
 *
 *  - errCache short-circuit at the head (@0x4d7128 — same cache shape
 *    as isValidPkg).
 *  - !isExistsSDCard() && m_strPath.contains("/mnt/mmc", true) →
 *    errCache = 1 (数据包文件不存在 — SD package, no card) + return.
 *  - !QFileInfo(m_strPath).exists() → errCache = 1 + return.
 *  - timestamp cache key: char tsbuf[256] zeroed (the vendor splits it
 *    as leading rodata-zero byte + memset(255));
 *    sprintf(tsbuf, "%d_%02d%02d%02d%03d" @0x5cfb80, fi.size(),
 *    lastModified().hour(), .minute(), .second(), .msec() — the vendor
 *    calls lastModified() FOUR times, one temporary per field).
 *  - m_strMountDir = gs_isonode ("/mnt/vleiso/") + operator+=
 *    (QString(tsbuf)) → "/mnt/vleiso/<size>_<hh><mm><ss><mmm>".
 *  - sprintf(buf, "mkdir -p %s", m_strMountDir.latin1()) + system(buf)
 *    (@0x4d73e8-0x4d7408 — the same latin1()-into-%s shape as
 *    losetuploop's umount/rm/mkdir lines).
 *  - mountISO() (@0x4d7428).
 *  - infoPath = m_strMountDir + "/" + PACK_CONFIG_INFO_NAME;
 *    !QFileInfo(infoPath).exists() → errCache = 2; parsing goes on.
 *  - parseInfo(); parseTagConfig();
 *  - returns nothing: no exit sets v0 (the ctor validates via
 *    isValidPkg). */
/* ------------------------------------------------------------------ */

void VLPackage::readPackageInfo()
{
    if (m_errCache != 0)
        return;
    if (!isExistsSDCard() && m_strPath.contains("/mnt/mmc", true) > 0) {   /* blez @0x4d7198 */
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
        m_strMountDir = gs_isonode;         /* "/mnt/vleiso/" */
        m_strMountDir += QString(tsbuf);
#ifdef NOAH_HOST_ROOTFS
        noahMakeDirs(m_strMountDir);
#else
        {
            char buf[500];
            sprintf(buf, "mkdir -p %s", m_strMountDir.latin1());
            system(NOAH_SHELL_C( buf ));
        }
#endif
        mountISO();
        QString infoPath = m_strMountDir + "/" + PACK_CONFIG_INFO_NAME;
        QFileInfo fi2(infoPath);
        if (!fi2.exists())
            m_errCache = 2;                 /* 0x4d7614; parseInfo still runs */
        parseInfo();
        parseTagConfig();
    }
}

/* ------------------------------------------------------------------ */

void VLPackage::parseInfo()
{
    QString infoPath = m_strMountDir + "/" + PACK_CONFIG_INFO_NAME;   /* Qt 2 inline operator+ */

    /* 0x4d5a88 / 0x4d6068: created only when missing (corrected
     * 2026-12-18; ours created a new document on every call) */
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
    /* 0x4d5bc0-0x4d5c58: a failed parse returns (after freeing the
     * buffer); both paths test buf before delete[] (corrected
     * 2026-12-18). */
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
            QString tag = el.tagName();     /* read once (0x4d5f08) */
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
                /* compared but nothing stored (0x4d6890 → the
                 * nextSibling tail) */
            }
            child = child.nextSibling();
        }
    }
    /* 0x4d5cc4-0x4d5cf0, reached from the non-root branch and from the
     * loop exit (0x4d68d4): the document is deleted and the pointer
     * cleared once the fields are copied (added 2026-12-18) */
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

/* ------------------------------------------------------------------ */

VLNodeItem::VLNodeItem()
{
    m_strTag = "";
    m_strName = "";
    m_strDir = "";
}

VLNodeItem::VLNodeItem(QDomNode& node)
    /* m_node is default-constructed (QDomNode() @0x4d1dcc); setNode
     * below assigns it, as in the vendor */
{
    setNode(node);
}

VLNodeItem::~VLNodeItem()
{
    qDebug("~VLNodeItem");       /* @0x5cf9fc — vendor trace */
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
        VLNodeItem tmp;          /* vendor no-op pair @0x4d1798 — the
                                  * ctor+dtor of a stack local; only
                                  * observable via the dtor trace */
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

/* NK2Config moved to the end of nk2inputdialog.cpp (2026-12-18): it
 * follows NK2InputDialog in the vendor (0x446140-0x44d0c4), and its
 * QMap-heavy members match only when compiled in that unit. */

/* ------------------------------------------------------------------ */

/* addRecentItemToList: IMPLEMENTED in vlfree.cpp (round 4,
 * instruction-level — the MRU writer with the 15-node/5-item cap). */

/* ------------------------------------------------------------------ */
/* g_nodeTagList / DEFAULT_TAG / loadDefaultTag — round 4g.
 * See vldeps.h for the layout decode (QGList 32 B, setAutoDelete
 * inline, count()==0 → default tags). loadDefaultTag @0x4d2254:
 * clear (vendor: via the ld.so-bound zero GOT slot — we call the
 * real clear) → 6 iterations over DEFAULT_TAG: new(16) item (the
 * vendor inlines the four QString default ctors — nullData ref ×4),
 * f0 = QObject::tr(code), f4 = QObject::tr(name), f8 = f12 =
 * QObject::tr("true"), QGList::append(void*) (&g_nodeTagList, item).
 * The 实验默认标签: 实验目的/实验器材/实验步骤/相关知识/同步练习/
 * 答疑解惑 with the pinyin-style codes symd/syqc/syzb... (exact
 * strings below — GBK byte-exact from 0x5cfba4-0x5cfc10). */
/* ------------------------------------------------------------------ */

QList<nodeTag> g_nodeTagList;   /* 0x647e70 .bss 32 B */

const char *DEFAULT_TAG[] = {   /* 0x6444b4 .data 48 B — 6 {code,name} */
    "symd", "\xca\xb5\xd1\xe9\xc4\xbf\xb5\xc4",             /* 实验目的 */
    "syqc", "\xca\xb5\xd1\xe9\xc6\xf7\xb2\xc4",             /* 实验器材 */
    "sybz", "\xca\xb5\xd1\xe9\xb2\xbd\xd6\xe8",             /* 实验步骤 */
    "xgzs", "\xcf\xe0\xb9\xd8\xd6\xaa\xca\xb6",             /* 相关知识 */
    "tblx", "\xcd\xac\xb2\xbd\xc1\xb7\xcf\xb0",             /* 同步练习 */
    "dyjh", "\xb4\xf0\xd2\xc9\xbd\xe2\xbb\xf3"              /* 答疑解惑 */
};

void loadDefaultTag()
{
    g_nodeTagList.clear();
    for (int i = 0; i < 12; i += 2) {
        nodeTag *it = new nodeTag;
        it->code = QObject::tr(DEFAULT_TAG[i]);
        it->name = QObject::tr(DEFAULT_TAG[i + 1]);
        it->f8   = QObject::tr("true");
        it->f12  = QObject::tr("true");
        g_nodeTagList.append(it);
    }
}
