/* vlpackage.cpp — VLPackage, the package reader (VLE's vldeps.cpp holds
 * it together with the functions of other vendor units). */

#include "vldeps.h"
#include <qtextcodec.h>
#include <qarray.h>     /* Qt 2.3: QByteArray lives in qarray.h */
#include <qfileinfo.h>  /* QFileInfo */
#include <qdatetime.h>  /* QDateTime — lastModified().time() etc. */
#include <qdom.h>       /* QDomDocument/QDomElement/QDomNode — parseInfo */
#include <qregexp.h>    /* QRegExp — converRichText/string2img (round 8ag) */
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
/* VLPackage
 *
 * Ctor @0x4d77c8 (728 B): m_strPath = path (operator=); the tagPackag
 * member default-inits (vendor: 12× null + 12× operator=("") → the
 * same shared-null state); m_strMountDir = null; +56/+60/+64/+68/+72
 * zeroed; readPackageInfo() (@0x4d7884); if (isValidPkg() == 0)
 * (@0x4d789c) → m_file = fopen(gbk->fromUnicode(m_strPath).data(),
 * "rb") (@0x4d78dc-0x4d7930, codecForName("GBK") lowercase... the
 * string is "GBK" @0x5ccdf0); the QByteArray temporary destroyed
 * after. Invalid → m_file stays NULL. The tail (0x4d7994+) is the
 * exception-cleanup landing pad (tagPackag + path dtors, _Unwind).
 *
 * isValidPkg @0x4d0620 (136 B): the cache pattern with the delay-slot
 * trick — `li v0,2` sits in the bnez delay slot (executes on both
 * paths, overwriting operator!='s 1 before the store), i.e.:
 *   if (m_errCache) return m_errCache;
 *   if (m_tag.module != gs_PackageFlag) m_errCache = 2;
 *   return m_errCache;
 * gs_PackageFlag = "dx" (电学 — vlfile.cpp static init; the module
 * code must match or the package is 数据包格式错误). The +36 QString
 * is NOT destroyed by the dtor (vendor leak quirk — module data stays
 * shared with the parse result; documented).
 *
 * umountISO @0x4d06a8 (196 B): gbk->fromUnicode(m_strMountDir) →
 * sprintf(buf, "umount %s ", ba.data()) (@0x5cf9f0 — the trailing
 * space is the vendor's) → system(buf).
 *
 * D1 @0x4d076c (696 B): g_nodeTagList.clear() (the GOT slot 0x644d9c is
 * 0 in the file and bound to QGList::clear by ld.so — the "quirk #2 /
 * unresolved import" reading was wrong; corrected 2026-12-18); then delete m_pContentDoc/m_pInfoDoc/
 * m_pTagDoc (the vendor's `lw v0,0(p); lw t9,4(v0); jalr` = vtable[1]
 * = QDomDocument's DELETING dtor D0Ev — verified against the vendor
 * libqte _ZTV12QDomDocument relocations — i.e. plain `delete`, each
 * pointer nulled after); fclose(m_file) + null; umountISO()
 * UNCONDITIONALLY (@0x4d0858); member destruction order (compiler):
 * m_strMountDir → tagPackag → m_strPath ✓ (matches the vendor's
 * explicit sequence @0x4d0868/0x4d08b4/0x4d08c4).
 * ------------------------------------------------------------------ */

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
            m_errCache = 2;                 /* 0x47ddf4; parseInfo still runs */
        parseInfo();
        parseTagConfig();
    }
}

/* the remaining content methods — documented stubs (skeletons in
 * vldeps.h; full decodes pending their rounds): */
/* parseTagConfig @0x4d30e4 (7284 B) — decoded 2026-12-18 (was an empty
 * stub, so g_nodeTagList only ever held what loadDefaultTag supplied).
 * Reads <mountDir>/config.xml:
 *   <root ver=".."><taglist><tags type="<module>">
 *     <tag code=".." name=".." index=".." detail="true"/>...
 * The first <taglist> is used; inside it the first <tags> whose type
 * equals gs_ModuleFlag; every <tag> with detail="true" becomes a
 * nodeTag {code, name, index, detail}. One `tag` string is shared by
 * the three loops (operator= at 0x4d3a3c/0x4d3c8c); finishing a matched
 * level leaves all the loops. The document is deleted afterwards, and an
 * empty list falls back to loadDefaultTag(). */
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
            delete m_pTagDoc;
            m_pTagDoc = 0;
        }
        if (g_nodeTagList.count() == 0)
            loadDefaultTag();
    } else {
        puts("Error: open config.xml failed");
        loadDefaultTag();
    }
}

/* VLNodeItem::dirPath @0x4d7d78 (2444 B), identical to the vendor
 * (2026-12-19). The node's directory path, used for item paths
 * (mountDir + "/" + dirPath()):
 *   result = ""; an "item" node contributes its dir, another node
 *   its dir + "/" (if not empty); then walk up the parents until a
 *   null node, the "root" element, or a parent whose "dir" attribute
 *   is empty (the vendor stops there; until 2026-12-19 ours skipped
 *   such a parent and kept walking), prepending dir + "/" each time. */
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
/* VLNodeItem — round 4f: ctors/dtor/setNode INSTRUCTION-LEVEL,
 * dirPath documented stub (ancestor-path skeleton in vldeps.h).
 *
 * VLNodeItem() @0x4d0cdc (664 B): QDomNode() constructed IN PLACE at
 * `this` (the vendor calls QDomNode::QDomNode with a0 = this — the
 * +0 member); the three QStrings null-init via the lazy [0x6467d4]
 * global (ref ×3) then operator=(const char*, "") ×3 (@0x5cf380).
 *
 * VLNodeItem(QDomNode&) @0x4d1d9c (604 B): same in-place QDomNode() +
 * QDomNode::operator=(this, param) (@0x4d1e40) + the three members
 * NULL-init — **no "" assignment** (the vendor asymmetry vs the
 * default ctor — reproduced: the members stay QString::null here).
 *
 * ~VLNodeItem @0x4d120c (640 B): **qDebug("~VLNodeItem")** (@0x5cf9fc
 * — the vendor traces every node destruction) + the three QString
 * derefs (@+16/@+12/@+8) + QDomNode::~QDomNode tail call (@0x4d1320).
 * The C++ implicit member destruction matches the order.
 *
 * setNode(QDomNode&) @0x4d148c (1680 B): m_node = node; if
 * (m_node.isNull()) → the vendor's NO-OP PAIR: VLNodeItem() construct
 * + ~VLNodeItem destruct of a stack local
 * @sp+60 (@0x4d1798/0x4d17b0 — no observable effect beyond the dtor's
 * qDebug trace; reproduced literally); else: el = m_node.toElement(),
 * m_strTag = el.tagName() (@0x4d1528), m_strName = el.attribute
 * ("name") (@0x4d15c8), then — comparing the STORED tag member
 * (@0x4d1670) — m_strDir = el.attribute("dms_id") when tagName ==
 * "item" (@0x4d17e8) else el.attribute("dir") (@0x4d16d8). */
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
    /* ROUND 8ac CORRECTION (the 4f note incomplete): the vendor ctor
     * @0x4d1dcc-0x4d1e44 = the members ← shared_null (the [0x6467EC]
     * slot; the ref++ dance) THEN **setNode(node)** (@0x4d1e40 — the
     * [0x645BE0] slot = 0x4d148c) — the ctor DERIVES tag/name/dir
     * from the node. The 4f "members stay NULL" = only the missing ""
     * assignment (the C1 default-ctor sets "" — this one doesn't);
     * the setNode call fills them. The loadItem selection-restore
     * (round 8ac) depends on it: curNode(g_vlCurrentNode) carries the
     * tracker's derived properties. */
    setNode(node);
}
/* getItemListByNode @0x4d4d58 (3048 B) — decoded 2026-12-18 (was an
 * empty stub, so the file browser never listed anything). Returns
 * bool (li v0,1 / move v0,zero; loadItem tests it at 0x4da990).
 * On first use content.xml is loaded into m_pContentDoc and `node` is
 * set to its root element. Failures return FALSE and are literal: an
 * unopenable file or a failed parse leaves the (empty) document
 * allocated, so later calls do not retry; a non-"root" document is
 * deleted. Then the list is cleared (autoDelete) and every child of
 * `node` tagged grade/chapter/section/item is appended as a new
 * VLNodeItem. The node() calls are virtual (vptr+32 = firstChild). */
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

/* VLFileBrowser ctor stub REMOVED (round 6a): the class moved to
 * vlfilebrowser.{h,cpp} (ctor instruction-level; bodies pending 6b). */

/* VLPkgBrowser ctor stub REMOVED (round 8a): the class moved to
 * vlpkgbrowser.{h,cpp}. */

/* NK2Config moved to the end of nk2inputdialog.cpp (2026-12-18): it
 * follows NK2InputDialog in the vendor (0x446140-0x44d0c4), and its
 * QMap-heavy members match only when compiled in that unit. */

/* NK2MessageBox::message/warning stubs REMOVED (round 5a): the class
 * now lives in nk2messagebox.{h,cpp} (Q_OBJECT dialog, full static
 * family + common impl at call-flow level). */

/* NK2SkinLabel's stub ctor REMOVED (round 8eP): the class now lives in
 * nk2skinlabel.{h,cpp} (the full reconstruction — QLabel base, the three
 * pixmap members, drawContents, the mouse handlers, clicked, m_iMargin). */

/* ------------------------------------------------------------------ */

/* VLE's vleLoadPixmap is here in VLE; VLO's vloLoadPixmap is a
 * different function (nk2LoadPixmap's body) in vlomainwindow.cpp. */

/* ROUND 8ai CONSOLIDATION: the round-8k `tabNameList g_tabNames`
 * global is REMOVED — it and the round-4g `QList<nodeTag>
 * g_nodeTagList` (@1116 below) were two rebuild globals for the ONE
 * vendor object @0x647e70 (symtab g_nodeTagList; the [0x6468bc] slot
 * = its address). initTabBar now reads g_nodeTagList too. */

/* ------------------------------------------------------------------ */



/* ------------------------------------------------------------------ */


/* FileIconItem @0x4dc6b4 (1076 B) — PENDING [skeleton]: the vendor ctor
 * stores the VLNodeItem* and does setText(0)/setPixmap via the
 * zero-GOT-slot family (item rounds decode). The base chains (view,
 * after) — a top-level item after `after`. */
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

/* ------------------------------------------------------------------ */
/* parseInfo @0x4d5940 (6068 B) — INSTRUCTION-LEVEL (round 4c).
 *
 * Execution order (the linear address layout is scrambled by gcc —
 * the document-creation block @0x4d6068 jumps BACK to the fopen
 * region @0x4d5a98):
 *  1. m_pInfoDoc = new QDomDocument("info") (+60) — the 8-byte
 *     polymorphic wrapper; the vendor's `addiu a0,s1,1` delay-slot
 *     trick below shows how carefully gcc scheduled this function.
 *  2. infoPath = m_strMountDir + fromLatin1("/") +
 *     PACK_CONFIG_INFO_NAME ("info.xml").
 *  3. FILE* f = fopen(gbk->fromUnicode(infoPath).data(), "rb");
 *     null → cleanup+return (@0x4d5d08).
 *  4. Whole-file read: fseek(0, SEEK_END) → ftell → fseek(0,
 *     SEEK_SET) → buf = new char[size + 1] → fread(buf, 1, size, f)
 *     → **buf[size] = 0** (NUL-termination @0x4d5b9c) → fclose.
 *  5. xml = QString::fromUtf8(buf, size); m_pInfoDoc->setContent(xml)
 *     (the content is UTF-8 — the GBK codec is only for PATHS);
 *     delete[] buf.
 *  6. root = documentElement(); if (root.tagName() == "root"):
 *       ver = root.attribute("ver")                       → tagPackag+0
 *       child loop (firstChild/isNull/toElement/nextSibling):
 *         "name"       → text()            → tagPackag+4
 *         "stage"      → text()            → tagPackag+8
 *         "subject"    → text()            → tagPackag+12
 *         "data_size"  → text().toInt(0,10)→ tagPackag+16 (int)
 *         "index_size" → text().toInt(0,10)→ tagPackag+20 (int)
 *         "publisher"  → attribute("code") → tagPackag+24
 *                      + attribute("name") → tagPackag+28
 *         "module"     → attribute("code") → tagPackag+32  (the "dx"
 *                       check field) + attribute("name") → +36
 *         "tags_type"  → attribute("code") → tagPackag+40
 *                      + attribute("name") → tagPackag+44
 *     (toInt args verified: a1 = 0 null bool*, a2 = 10.)
 *  7. Cleanup: ~QDomNode/~QDomElement + temporaries (0x4d6890-
 *     0x4d6a34 + _Unwind pads). The 'grade' string @0x5cfb18 appears
 *     at 0x4d689c in the cleanup region with no member destination —
 *     dispatch tail detail pending. */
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
