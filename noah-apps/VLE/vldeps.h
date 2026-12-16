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
 * 10 QStrings + 2 ints; vendor WEAK inline ctor @0x4d91e8 (1856 B) /
 * dtor @0x4d8868 (1712 B): 10× operator=("") + the int slots zeroed →
 * shared-null state). Member names/offsets from parseInfo's dispatch
 * (round 4c): the info.xml tree <root ver="..."><name>..</name>
 * <stage>..</stage><subject>..</subject><data_size>N</data_size>
 * <index_size>N</index_size><publisher code=".." name=".."/>
 * <module code=".." name=".."/><tags_type code=".." name=".."/>…
 * Inline definitions keep our linkage weak/COMDAT like the vendor's. */
class tagPackag
{
public:
    inline tagPackag() { data_size = 0; index_size = 0; }
                                        /* null QStrings + 0 ints = vendor state */
    inline ~tagPackag() { }
    QString ver;            /* +0  (obj +4)  root.attribute("ver") */
    QString name;           /* +4  (obj +8)  <name> text */
    QString stage;          /* +8  (obj +12) <stage> text */
    QString subject;        /* +12 (obj +16) <subject> text */
    int data_size;          /* +16 (obj +20) <data_size> text.toInt(0, 10) */
    int index_size;         /* +20 (obj +24) <index_size> text.toInt(0, 10) */
    QString publisher_code; /* +24 (obj +28) <publisher> attribute("code") */
    QString publisher_name; /* +28 (obj +32) <publisher> attribute("name") */
    QString module;         /* +32 (obj +36) <module> attribute("code") —
                             * isValidPkg compares with gs_PackageFlag
                             * ("dx" = 电学); the +36 QString is never
                             * destroyed (vendor leak quirk) */
    QString module_name;    /* +36 (obj +40) <module> attribute("name") */
    QString tags_type_code; /* +40 (obj +44) <tags_type> attribute("code") */
    QString tags_type_name; /* +44 (obj +48) <tags_type> attribute("name") */
};

class QDomDocument;
class QDomNode;
class VLNodeItem;
template <class T> class QList;

/* ---- VLNodeItem — the package content-tree node (QDom-backed).
 * Layout RESOLVED (round 4f): +0 QDomNode m_node (constructed IN PLACE
 * at `this` — the vendor calls QDomNode::QDomNode(this)), +8/+12/+16
 * QStrings. Ctor @0x4d0cdc: members = "" (null-init + operator=
 * (const char*) ×3). Ctor(QDomNode&) @0x4d1d9c: m_node = node +
 * members stay NULL (no "" assignment — vendor asymmetry, reproduced).
 * Dtor @0x4d120c: **qDebug("~VLNodeItem") trace** (@0x5cf9fc) + the
 * three QStrings + ~QDomNode tail call. setNode @0x4d148c: m_node =
 * node; isNull → the vendor's no-op pair (construct + destruct a stack
 * VLNodeItem @0x4d1798 — only observable via the dtor trace;
 * reproduced); else tagName → +8, attribute("name") → +12, and +16 =
 * attribute("dms_id") when tagName == "item" ELSE attribute("dir").
 * dirPath @0x4d7d78 (2444 B): the ancestor dir-path builder — walks
 * parentNode() up, prepending attribute("dir") + "/" per level,
 * "root"-terminated, "item"-special-cased at the head; body pending. */
#include <qdom.h>
class VLNodeItem
{
public:
    VLNodeItem();
    VLNodeItem(QDomNode& node);
    ~VLNodeItem();
    void setNode(QDomNode& node);
    QString dirPath();
    QDomNode m_node;     /* +0  the XML node */
    QString  m_strTag;   /* +8  el.tagName() */
    QString  m_strName;  /* +12 el.attribute("name") */
    QString  m_strDir;   /* +16 attribute("dms_id") for "item" nodes,
                          *    else attribute("dir") */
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
    void parseInfo();                        /* @0x4d5940 (6068 B) — IMPLEMENTED
                                                (round 4c): new QDomDocument
                                                ("info") → info.xml whole-file
                            read (new char[size+1], buf[size]=0) →
                                                fromUtf8 → setContent → root
                                                check → ver attribute + the
                                                name/stage/subject/data_size/
                                                index_size/publisher/module/
                                                tags_type child dispatch */
    void parseTagConfig();                   /* @0x4d30e4 (7284 B) — structure
                                                decoded (round 4e), body pending
                                                the VLNodeItem round:
          entry: g_nodeTagList.byte@+4 = 1; [zero slot](clear)(&g_nodeTagList)
          configPath = mountDir + "/" + PACK_CONFIG_TAG_NAME ("config.xml")
          f = fopen(GBK(configPath), "rb")
          if (!f) { puts("Error: open config.xml failed"); loadDefaultTag(); return; }
          whole-file read (parseInfo pattern) → m_pTagDoc = new QDomDocument
          ("taginfo") (+64) → fromUtf8 → setContent → delete[]
          root = documentElement(); if (root.tagName() != "root") {
              puts("Error: parse config.xml failed"); loadDefaultTag(); return; }
          if (g_nodeTagList.@+24 == 0) loadDefaultTag();   [slot 0x644dac
              → loadDefaultTag @0x4d2254 (1432 B)]
          ver = root.attribute("ver")
          <taglist> search loop (firstChild/isNull/toElement/nextSibling)
            <tags type=".."> loop:  type = attribute("type")
              <tag> loop: detail = attribute("detail"); if (detail == "true") …
                code/name/index/detail = attribute("code"/"name"/"index"/"detail")
                → operator= ×4 (destinations = VLNodeItem fields — pending)
                [slot 0x64631C](&g_nodeTagList, item)   [per-tag append]
          The config.xml shape: <root ver=".."><taglist><tags type="..">
          <tag detail code index name/>…</tags></taglist></root> */
    void getItemListByNode(VLNodeItem& node, QList<VLNodeItem>& list);
                                             /* @0x4d4d58 (3048 B) — the
                                                content tree builder,
                                                structure decoded (round
                                                4g), body pending (its
                                                recursion reads best with
                                                the VLFileBrowser round):
                                                1. child loop @0x4d4da0:
                                                   isNull-guarded walk —
                                                   new VLNodeItem(child)
                                                   (the QDomNode ctor slot
                                                   @0x4d4e1c) → append to
                                                   the QList<VLNodeItem>&
                                                   param → nextSibling →
                                                   loop; branches back from
                                                   the tail (@0x4d55b4).
                                                2. tagName dispatch chain:
                                                   "grade"/"chapter"/
                                                   "section"/"item"
                                                   (@0x4d4f4c-0x4d4fb0).
                                                3. documentElement() +
                                                   node.setNode(...)
                                                   (@0x4d5010/0x4d502c —
                                                   the setNode slot).
                                                4. contentPath = mountDir +
                                                   "/" + ... (copy +
                                                   fromLatin1("/") + += ×2)
                                                   ; m_pContentDoc = new
                                                   QDomDocument("content")
                                                   (+56 @0x4d51ac);
                                                   fopen(GBK,"rb") +
                                                   whole-file read (new
                                                   char[size+1], fread,
                                                   buf[size]=0, fclose) +
                                                   fromUtf8 + setContent.
                                                5. cleanup + loop-back. */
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
 * + NULL terminator; strings at 0x5cdb94/0x5cf610/0x5cfb94/0x5cdc9c).
 * Vendor places it in .data (0x6444a0 — writable pointer array, NOT
 * .rodata): declared non-const-array to match the section. */
extern const char *VLPKG_ERROR_MSG[];

/* ------------------------------------------------------------------ */
/* g_nodeTagList / loadDefaultTag / VLTagItem / DEFAULT_TAG — round 4g.
 *
 * g_nodeTagList — vendor .bss 0x647e70, size 32 = **QGList** exactly
 * (vptr@0, del_item@4, firstNode@8, lastNode@12, curNode@16,
 * curIndex@20, numNodes@24, iterators@28). parseTagConfig's entry
 * `sb 1,4(v1)` = the inlined **setAutoDelete(TRUE)** (QCollection's
 * del_item bool — qcollection.h), then clear() via the unresolved
 * zero-slot (quirk #2 — we call the real clear); its @0x4d354c check
 * `lw 24(a0); bnez` = the inlined **count() == 0** → loadDefaultTag.
 *
 * VLTagItem — the 16-byte heap item the list holds (NOT VLNodeItem:
 * loadDefaultTag inlines FOUR QString null-inits at +0/+4/+8/+12 —
 * no QDomNode ctor). Consumer rounds name the fields; the defaults:
 *   +0 code, +4 name, +8/+12 = tr("true") flags.
 *
 * loadDefaultTag @0x4d2254 (1432 B, GLOBAL): clear → per DEFAULT_TAG
 * entry: new(16) item, f0 = QObject::tr(code), f4 = QObject::tr(name),
 * f8 = f12 = QObject::tr("true"), QGList::append(void*). The tr
 * context is QObject itself (not a class tr).
 *
 * DEFAULT_TAG — vendor .data 0x6444b4 (right after VLPKG_ERROR_MSG),
 * size 48 = 12 pointers = 6 {code, name} pairs (实验默认标签): */
#include <qglist.h>
#include <qlist.h>
struct VLTagItem            /* working name — consumer rounds finalize */
{
    QString code;           /* +0  tr(DEFAULT_TAG[2i])   — "symd"… */
    QString name;           /* +4  tr(DEFAULT_TAG[2i+1]) — 实验目的… */
    QString f8;             /* +8  tr("true") */
    QString f12;            /* +12 tr("true") */
};
/* QList<VLTagItem> (32 B — QList adds nothing to QGList): its PUBLIC
 * inline wrappers explain the vendor's call sites — clear() →
 * QGList::clear (UND import 193; the vendor linker anomalously routed
 * it through the zero GOT slot — quirk #2; we call the real one),
 * append(const T*) → QGList::append(void*) (the vendor's stub call),
 * count() inlined from numNodes@+24, setAutoDelete public (QCollection)
 * — parseTagConfig's `sb 1,4` entry store. */
extern QList<VLTagItem> g_nodeTagList;   /* 0x647e70 (.bss, 32 B) */
extern const char *DEFAULT_TAG[];        /* 0x6444b4 (.data, 48 B) */
void loadDefaultTag();                   /* 0x4d2254 (1432 B) */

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

/* ---- NK2MessageBox — the NK2 message-box DIALOG class (round 4g
 * decoded the static family; the class round is pending). Exports:
 * ctor @0x440b34 (704 B — (QString const&, QString const&, Icon, int,
 * int, int, QWidget*, char const*, bool, uint)), D0/D1, init(int,int,int)
 * @0x43fd50 (3556 B), standardIcon(Icon,Qt::GUIStyle) @0x43f308 (1520 B),
 * setText/setIcon/setBackgroundColor/setBackgroundPixmap,
 * keyPress/mousePress/resizeEvent, staticMetaObject @0x5af504.
 *
 * The static family (all decoded, round 4g):
 *  - message @0x441460 (388 B): btn = button.isEmpty() ?
 *    NK2MessageBox::tr("OK") (@0x5af698, "OK" @0x5cb7a0 — the tr data
 *    len@+12 check @0x441490) : button; then
 *    **information(parent, caption, text, btn, null, null, 0, -1)**
 *    (the name param is DISCARDED). The tr/QString sret pattern: the
 *    vendor's per-class tr symbols (NK2MessageBox::tr, VLMainWnd::tr —
 *    92 B each) take the destination buffer in a0.
 *  - information @0x441270 (108 B) / warning @0x441204 (108 B): twins —
 *    both tail into the LOCAL common impl **@0x440DF4** (1040 B; right
 *    after C1; the call = [0x644704]=0x440000 + addiu 0xDF4 —
 *    page-anchor + offset scheme) with a1 = TYPE CODE (information=1,
 *    warning=2) and the params shuffled (parent, type, Q1, Q2, Q3, Q4,
 *    i1, i2, X). The common impl, decoded so far:
 *      - Q3.len / Q4.len (data len@+12) → a 3-entry flag array
 *        {(Q3.len>0), (Q4.len>0)*2, 0} @sp+60 + a 3-iteration
 *        selection loop comparing the flags against i2 and X (branches
 *        @0x4410c4/0x4410d8) — the button-slot selection;
 *      - i1 is a **QString\* type-punned through the mangled int slot**:
 *        the common impl derefs it ([[i1]+12] = len — non-empty →
 *        0x441098 alternate layout). Real call sites (e.g.
 *        VLNoteEdit::saveData @0x46aaf0) pass the [0x6451bc] shared-
 *        null value and place -1 in the EXTRA stack slot, which
 *        warning/information read as their 9th (X) arg;
 *      - qt_check_pointer(bool, "../nk2public/src/nk2messagebox.cpp",
 *        LINE) — the vendor source path (@0x5cb5f8) + the assert;
 *      - "OK" @0x5cb7a0 + "information" @0x5cb794 (the objectName);
 *      - **new(188)** NK2MessageBox @0x440ecc → ... → **QDialog::exec**
 *        (@0x441034 — modal) → delete @0x441170.
 *    The class round decodes the rest (C1's 704 B, init's 3556 B,
 *    standardIcon's 1520 B, the button layout).
 *  - query @0x4412dc (388 B) — the third static (message-shaped).
 * Call sites: procRecentClicked/procDirectLoadFile pass
 * ("", tr(text), QString::null, 0, 0) to message; procFlashHelpClick
 * passes (this, "", tr(text), null, null, 0, -1) to warning. */
class NK2MessageBox
{
public:
    static void message(const QString&, const QString&, const QString&,
                        QWidget* = 0, const char* = 0);
    static void warning(QWidget*, const QString&, const QString&,
                        const QString&, const QString&, int, int);
    /* the class round adds: information/query statics, the ctor,
     * Icon enum, init/standardIcon/setText/setIcon/... members */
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