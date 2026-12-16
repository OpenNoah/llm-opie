#ifndef VLDEPS_H
#define VLDEPS_H

/* PARTIAL dependency declarations for the VL/NK2 framework classes and
 * free functions that VLMainWnd (round 3b) references. Each is a later
 * reconstruction round of its own; the bodies here are DOCUMENTED STUBS
 * (dead behind the integrity gate). Signatures are taken from the
 * vendor's mangled names / call sites — all verified against dynsym.
 * Vendor addresses in the comments = bin/VLE .text VAs. */

#include <qstring.h>
#include <qwidget.h>
#include <qdialog.h>
#include <qpixmap.h>
#include <stdio.h>       /* VLPackage::m_file */
#include "nk2dialog.h"   /* VLFileBrowser/VLPkgBrowser are NK2Dialog descendants (Thn168 thunks) */

/* ---- tagPackag — the embedded package-metadata tag struct (48 B =
 * 12 QStrings; vendor WEAK inline ctor @0x4d91e8 (1856 B) / dtor
 * @0x4d8868 (1712 B): the ctor null-inits all 12 then operator=("")
 * ×12 → shared-null state; subject = tagPackag+12, module =
 * tagPackag+32 per parseInfo's stores (obj+16 / obj+36). Inline
 * definitions keep our linkage weak/COMDAT like the vendor's. */
class tagPackag
{
public:
    inline tagPackag() { }              /* 12 null QStrings = vendor state */
    inline ~tagPackag() { }
    QString f0, f1, f2;                 /* +0/+4/+8   (obj +4/+8/+12) */
    QString subject;                    /* +12        (obj +16 — parseInfo
                                         * 'subject' tag → QDomElement::text) */
    QString f4, f5, f6, f7;             /* +16..+28   (obj +20..+32) */
    QString module;                     /* +32        (obj +36 — parseInfo
                                         * 'module' tag → attribute("code");
                                         * isValidPkg compares it with
                                         * gs_PackageFlag ("dx" = 电学) */
    QString f9, f10, f11;               /* +36..+44   (obj +40..+48) */
};

class QDomDocument;
class QDomNode;
class VLNodeItem;
template <class T> class QList;

/* ---- VLNodeItem — the package content-tree node (QDom-backed).
 * Exports: VLNodeItem() @0x4d0cdc (664 B), VLNodeItem(QDomNode&)
 * @0x4d1d9c (604 B), ~VLNodeItem @0x4d120c (640 B), setNode(QDomNode&)
 * @0x4d148c (1680 B), dirPath() @0x4d7d78 (2444 B). Layout/members
 * pending the VLNodeItem round. */
class VLNodeItem
{
public:
    VLNodeItem();
    VLNodeItem(QDomNode& node);
    ~VLNodeItem();
    void setNode(QDomNode& node);
    QString dirPath();
};

/* ---- VLPackage — the courseware package loader. 76-byte object;
 * layout RESOLVED (round 4):
 *   +0   QString m_strPath        (the package file path)
 *   +4   tagPackag m_tag          (48 B — subject @+16, module @+36)
 *   +52  QString m_strMountDir    (loop-mount point; procRecentClicked
 *                                  joins mountDir + "/" + labfile)
 *   +56  QDomDocument* m_pContentDoc  (getItemListByNode: QDomDocument
 *                                  ("content") + the content.xml parse)
 *   +60  QDomDocument* m_pInfoDoc     (parseInfo: QDomDocument ("info"))
 *   +64  QDomDocument* m_pTagDoc      (parseTagConfig: QDomDocument
 *                                  ("taginfo") — config.xml)
 *   +68  int m_errCache           (isValidPkg's cached error code)
 *   +72  FILE* m_file             (fopen(path_gbk, "rb") in the ctor —
 *                                  only when isValidPkg() == 0) */
class VLPackage
{
public:
    VLPackage(const QString& path);          /* @0x4d77c8 (728 B) — IMPLEMENTED */
    ~VLPackage();                            /* @0x4d076c (696 B) — IMPLEMENTED */
    int  isValidPkg();                       /* @0x4d0620 (136 B) — IMPLEMENTED:
                                                cached; module != gs_PackageFlag
                                                → 2 (数据包格式错误); callers
                                                index VLPKG_ERROR_MSG WITHOUT
                                                bounds check */
    void umountISO();                        /* @0x4d06a8 (196 B) — IMPLEMENTED:
                                                system("umount <mountDir> ") */
    void mountISO();                         /* @0x4d2bb8 (1324 B) — IMPLEMENTED
                                                (round 4b): info.xml exists →
                                                return; mount -t iso9660 "%s"
                                                %s -o loop; printf trace line
                                                609; system() == -1 → puts
                                                ("mount error") + umount
                                                rollback */
    int  readPackageInfo();                  /* @0x4d70f4 (1748 B) — IMPLEMENTED
                                                (round 4b): errCache gate →
                                                SD//mnt/mmc + exists gates
                                                (err 1) → timestamp cache key
                                                → m_strMountDir = gs_isonode +
                                                key → mkdir -p → mountISO →
                                                parseInfo + parseTagConfig */
    void parseInfo();                        /* @0x4d5940 (6068 B) — info.xml:
                                                root/ver/name/info/stage/subject/
                                                data_size/index_size/publisher/
                                                code/module/tags_type; 'subject'
                                                → text → obj+16; 'module' →
                                                attribute("code") → obj+36 */
    void parseTagConfig();                   /* @0x4d30e4 (7284 B) — config.xml:
                                                taginfo/ver/taglist/tags/type/tag/
                                                detail/'true'; g_nodeTagList
                                                interactions; 'Error: parse
                                                config.xml failed' /
                                                'Error: open config.xml failed' */
    void getItemListByNode(VLNodeItem& node, QList<VLNodeItem>& list);
                                             /* @0x4d4d58 (3048 B) — the
                                                content tree: grade/chapter/
                                                section/item/content */
    QString m_strPath;          /* +0 */
    tagPackag m_tag;            /* +4 */
    QString m_strMountDir;      /* +52 */
    QDomDocument *m_pContentDoc;/* +56 */
    QDomDocument *m_pInfoDoc;   /* +60 */
    QDomDocument *m_pTagDoc;    /* +64 */
    int m_errCache;             /* +68 */
    FILE* m_file;               /* +72 */
};

/* Exported error-message table (vendor dynsym OBJECT, size 20 = 4 ptrs
 * + NULL terminator; strings at 0x5cdb94/0x5cf610/0x5cfb94/0x5cdc9c). */
extern const char *const VLPKG_ERROR_MSG[];

/* ---- VLFileBrowser @0x44ffxx — the package file browser dialog
 * (NK2Dialog descendant; procDirectLoadFile creates it with
 * objectName "vlfilebrowser" and exec(true)s it). Full round pending. */
class VLFileBrowser : public NK2Dialog
{
public:
    VLFileBrowser(VLPackage* pkg, QWidget* parent, const char* name);
    /* later round: showFileBrowser-side methods */
};

/* ---- VLPkgBrowser — the "open all" package browser (procOpenAllClick
 * creates it lazily with objectName "all", 280-byte object). Vendor
 * surface (~15 methods, 12 KB): initIconView, initTitleWidgets,
 * addOnePackage(QString const&), addPackageToView, procSearchPkg,
 * toProcSearchPkg, loadPkgFromConfig, procLoadPkg, showFileBrowser,
 * procIconViewItemClicked(QIconViewItem*), procTitleButtonClicked + moc
 * (signals: clicked(QIconViewItem*), oneFileHaveFound(QString const&),
 * ...). Full round pending. */
class VLPkgBrowser : public NK2Dialog
{
public:
    VLPkgBrowser(QWidget* parent, const char* name);
};

/* ---- NK2MessageBox — the NK2 message-box helper (static message/
 * warning). Parameter semantics unconfirmed (vendor call sites pass
 * ("", tr(text), QString::null, parent-or-0, 0) for message and
 * (parent, "", tr(text), null, null, 0, -1) for warning). Full round
 * pending. */
class NK2MessageBox
{
public:
    static void message(const QString&, const QString&, const QString&,
                        QWidget* = 0, const char* = 0);
    static void warning(QWidget*, const QString&, const QString&,
                        const QString&, const QString&, int, int);
};

/* ---- NK2SkinLabel — three-state pixmap label/button (initUI's
 * toolbar): ctor(QWidget*, QPixmap, QPixmap, QPixmap, QString const&,
 * char const*) — normal/_clk/_gry pixmaps. Full round pending. */
class NK2SkinLabel : public QWidget
{
public:
    NK2SkinLabel(QWidget* parent, const QPixmap& n, const QPixmap& c,
                 const QPixmap& g, const QString& text, const char* name = 0);
};

/* ---- VLRecentListItem — QListViewItem-family recent-file view item
 * holding THREE QStrings (the recent list stores 3 QString nodes per
 * item; recent.cfg = 3 lines/item). Ctor
 * (QString&, QString&, QString&, QListView*) @0x4cac54 (2764 B),
 * D1 @0x4cb720, D0 @0x4caa20, _ZTV 104 B, 48-byte object. The vendor's
 * three QString members sit at +36/+40/+44 (+36 = the path —
 * procRecentClicked reads it; loadRecent passes the path first).
 * Round 4: ctor INSTRUCTION-LEVEL — display name = m_str3 or derived
 * from the path (findRev('/')+right, findRev('.')+left), elided to
 * 101 px with "...", setText(1, name) + setPixmap(0,
 * vleLoadPixmap("labsmall")) — notes §16. */
class QListView;
class QListViewItem;
#include <qlistview.h>
class VLRecentListItem : public QListViewItem
{
public:
    VLRecentListItem(QString& s1, QString& s2, QString& s3, QListView* view);
    ~VLRecentListItem();
    QString m_str1;   /* +36: 试验文件 lab-file path (list field [i*3+2]
                         — loadRecent's QFile filter target; the ctor
                         derives the display name from it when m_str3
                         is empty) */
    QString m_str2;   /* +40: 数据包 package path (list field [i*3+1] —
                         procRecentClicked's VLPackage source) */
    QString m_str3;   /* +44: caption (list field [i*3]); when non-empty
                         it IS the display name (setText column 1) */
};

/* ---- VLEMainWindow — the VLE app main window (showMainWindow
 * creates it: 552-byte object). Ctors verified from showMainWindow's
 * call sites: C1EP7QWidgetPKc (QWidget* parent, char* name) and
 * C1EPKcP7QWidgetS1_ = (char* path, QWidget* parent, char* name)
 * (S1_ = PKc — the vendor gcc substitutes the first param). Full
 * reconstruction (32 funcs/22.5 KB) = a later round. */
class VLEMainWindow : public NK2Dialog
{
public:
    VLEMainWindow(QWidget* parent = 0, const char* name = 0);
    VLEMainWindow(const char* path, QWidget* parent, const char* name);
};

/* ---- VL free functions (round-2 inventory; full rounds pending) ---- */
QPixmap vleLoadPixmap(const QString&);   /* @? — toolbar icon loader */
void    showMainWindow(const char*);     /* @0x55c3d0 — IMPLEMENTED (vlfree.cpp) */
void    execNEPlayer(const char*);       /* @0x4c388c (2508 B — the flash
                                            help player launcher) */
int     isExistsSDCard();                /* @0x4643c8 — IMPLEMENTED (vlfree.cpp) */
void    addRecentItemToList(QString, QString, QString); /* @0x4c4258
                                            (5696 B) — IMPLEMENTED
                                            (vlfree.cpp, round 4:
                                            instruction-level) */

#endif /* VLDEPS_H */