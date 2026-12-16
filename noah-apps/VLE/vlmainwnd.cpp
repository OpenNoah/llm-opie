/* VLMainWnd — round 3b reconstruction. Decoded from the vendor bin/VLE
 * (vendor addresses in comments; gp = 0x64c6e0). The vendor's trace
 * lines name its own source file: ../vlpublic/pkgbrowser/vlmainwnd.cpp
 * (lines 160/171/178 for the three button procs — reproduced verbatim).
 *
 * FIDELITY LEVELS:
 *  - INSTRUCTION-LEVEL: ctors, dtor, closeEvent, procDirectLoadFile,
 *    procFlashHelpClick, procNewClick, procOpenAllClick, loadRecent,
 *    procRecentClicked (round 4 — the item field roles [caption, pkg,
 *    labfile] and the pkg-join + rejoin structure fully decoded).
 *  - CALL-FLOW-LEVEL (APPROXIMATE — marked in the body): initUI.
 *
 * GBK string literals are byte-exact from the vendor .rodata (the app
 * is GBK throughout; tr() receives the raw bytes like the vendor's). */

#include "vlmainwnd.h"
#include "vldeps.h"

#include <qnamespace.h>   /* Qt 2.3: qDebug/qWarning */
#include <qfile.h>
#include <qlistview.h>
#include <qapplication.h>
#include <qtextcodec.h>

/* vlfile.cpp layer (round 2) — app-internal free symbols, no header. */
extern QString VLE_DEFAULT_DIR;
extern QString gs_Caption;
extern QString gs_flashHelp;
extern QString CONFIG_PATH;
void losetuploop();

/* the vendor's trace macro (button procs):
 * qDebug("[%s:%d]%s", "../vlpublic/pkgbrowser/vlmainwnd.cpp", LINE, FUNC) */
#define VL_TRACE(line) \
    qDebug("[%s:%d]%s", "../vlpublic/pkgbrowser/vlmainwnd.cpp", line, __func__)

/* GBK literals (vendor .rodata addresses in comments) */
#define GBK_NEWLAB   "\xb4\xb4\xbd\xa8\xd0\xc2\xca\xb5\xd1\xe9"            /* 创建新实验 @0x5cf734 */
#define GBK_OPENEX   "\xb4\xf2\xbf\xaa\xca\xb5\xd1\xe9\xb7\xb6\xc0\xfd"    /* 打开实验范例 @0x5cf740 */
#define GBK_GUIDE    "\xd1\xa7\xcf\xb0\xd6\xb8\xd2\xfd"                    /* 学习指引   @0x5cf750 */
#define GBK_NOFILE   "\xca\xd4\xd1\xe9\xce\xc4\xbc\xfe\xb2\xbb\xb4\xe6\xd4\xda" /* 试验文件不存在 @0x5cf624 */
#define GBK_NOPKG    "\xca\xfd\xbe\xdd\xb0\xfc\xce\xc4\xbc\xfe\xb2\xbb\xb4\xe6\xd4\xda" /* 数据包文件不存在 @0x5cf610 */
#define GBK_NOHELP   "\xd1\xa7\xcf\xb0\xd6\xb8\xd2\xfd\xce\xc4\xbc\xfe\xb2\xbb\xb4\xe6\xd4\xda!" /* 学习指引文件不存在! @0x5cf5d4 */

/* ------------------------------------------------------------------ */
/* construction / destruction */
/* ------------------------------------------------------------------ */

/* vendor @0x4ca29c (368 B): NK2DialogC2(this, parent, name, 1, 1, 0)
 * → flags=1 (taskbar hidden), modal=1, f=0; m_path = QString("");
 * initUI(). */
VLMainWnd::VLMainWnd(QWidget *parent, const char *name)
    : NK2Dialog(parent, name, 1, 1, 0)
{
    m_pkgBrowser = 0;              /* +252 */
    m_path = QString("");          /* +256 */
    initUI();
}

/* vendor @0x4c9d1c (704 B): mangled C1EPKcP7QWidgetS1_ with S1_ = PKc
 * (the vendor's gcc substitutes the first param) → the signature is
 * (const char* path, QWidget* parent, const char* name). Same
 * NK2DialogC2(this, parent, name, 1, 1, 0); m_path =
 * codecForName("GBK")->toUnicode(param1) — path arrives GBK-encoded;
 * param3 = the dialog objectName. (An earlier notes §12a claim of a
 * "type-confused QWidget* name slot" was WRONG — corrected in §12h.) */
VLMainWnd::VLMainWnd(const char *path, QWidget *parent, const char *name)
    : NK2Dialog(parent, name, 1, 1, 0)
{
    m_pkgBrowser = 0;              /* +252 */
    QTextCodec *gbk = QTextCodec::codecForName("GBK", 0);
    m_path = gbk->toUnicode(path); /* +256 */
    initUI();
}

/* vendor D0 @0x4c61d4 / D1 @0x4c6344 / D2 @0x4c64a0 (identical):
 * virtual-delete m_pkgBrowser (+252), release m_path (compiler),
 * NK2Dialog dtor. */
VLMainWnd::~VLMainWnd()
{
    if (m_pkgBrowser) {
        delete m_pkgBrowser;
        m_pkgBrowser = 0;
    }
}

/* ------------------------------------------------------------------ */
/* closeEvent @0x4c58a0 (28 B) — pure tail-call NK2Dialog::closeEvent */
/* ------------------------------------------------------------------ */

void VLMainWnd::closeEvent(QCloseEvent *e)
{
    NK2Dialog::closeEvent(e);
}

/* ------------------------------------------------------------------ */
/* procDirectLoadFile @0x4c58bc (924 B) — INSTRUCTION-LEVEL.
 * A moc SLOT (shared meta-string table @0x5d3cdc+: connected as the
 * listview's returnPressed target — see initUI). */
/* ------------------------------------------------------------------ */

void VLMainWnd::procDirectLoadFile()
{
    VLPackage *pkg = new VLPackage(m_path);
    int err = pkg->isValidPkg();
    if (err != 0) {
        /* message("", tr(VLPKG_ERROR_MSG[err]), QString::null, 0, 0) */
        NK2MessageBox::message(QString(""),
                               tr(VLPKG_ERROR_MSG[err]),
                               QString::null, 0, 0);
        delete pkg;
        return;
    }
    VLFileBrowser *b = new VLFileBrowser(pkg, this, "vlfilebrowser"); /* @0x5cf59c */
    b->exec(true);              /* NK2Dialog::exec(devirtualised target) */
    delete b;
    delete pkg;
    losetuploop();              /* vlfile.cpp: detach /dev/loop0..7 */
}

/* ------------------------------------------------------------------ */
/* procFlashHelpClick @0x4c5c58 (1404 B) — INSTRUCTION-LEVEL */
/* ------------------------------------------------------------------ */

void VLMainWnd::procFlashHelpClick()
{
    VL_TRACE(178);
    QString s = VLE_DEFAULT_DIR;
    s += gs_flashHelp;                 /* 电学帮助.nwf */
    QFile f(s);
    if (f.exists()) {
        QTextCodec *gbk = QTextCodec::codecForName("GBK", 0);
        QCString bytes = gbk->fromUnicode(s);
        execNEPlayer(bytes.data());
    } else {
        /* vendor: behind a TAUTOLOGICAL if (s == "") check (s was just
         * constructed from the empty string @0x5cf380) — reproduced. */
        QString t = QString("");
        if (t == QString("")) {
            NK2MessageBox::warning(this, QString(""),
                                   tr(GBK_NOHELP),
                                   QString::null, QString::null, 0, -1);
        }
    }
}

/* ------------------------------------------------------------------ */
/* procNewClick @0x4ca57c (120 B) — INSTRUCTION-LEVEL */
/* ------------------------------------------------------------------ */

void VLMainWnd::procNewClick()
{
    VL_TRACE(171);
    showMainWindow(0);
    loadRecent();
}

/* ------------------------------------------------------------------ */
/* procOpenAllClick @0x4ca5f4 (312 B) — INSTRUCTION-LEVEL */
/* ------------------------------------------------------------------ */

void VLMainWnd::procOpenAllClick()
{
    VL_TRACE(160);
    if (!m_pkgBrowser)
        m_pkgBrowser = new VLPkgBrowser(this, "vlpkgbrowser"); /* @0x5cf704 */
    m_pkgBrowser->exec(true);
    loadRecent();
    if (m_pkgBrowser) {
        delete m_pkgBrowser;
        m_pkgBrowser = 0;
    }
}

/* ------------------------------------------------------------------ */
/* initUI @0x4c8f28 (3572 B) — CALL-FLOW-LEVEL (APPROXIMATE) */
/* ------------------------------------------------------------------ */

void VLMainWnd::initUI()
{
    /* Decoded structure (notes §12g): caption = gs_Caption (电学实验室);
     * +252 = 0; three NK2SkinLabel toolbar buttons (three-state pixmaps
     * via vleLoadPixmap — the "labsmall" base @0x5cf590 with _clk/_gry
     * state fragments @0x5ccf34/0x5ccf40; exact path assembly pending
     * the register pass); connects → the three proc* slots; QListView
     * (+248, "mainwndbackground" @0x5cf634) with header items "icon"
     * (@0x5cb64c) / "name" (@0x5cf684) + setSelectionMode; connects
     * clicked(QListViewItem*) → procRecentClicked and returnPressed
     * (QListViewItem*) → procDirectLoadFile; loadRecent(); +256 member
     * handling. The widget construction ORDER below is the decoded
     * skeleton, not necessarily the vendor's exact sequence. */
    setCaption(gs_Caption);
    m_pkgBrowser = 0;

    static const char *names[3] = { "createnew", "openall", "flashhelp" };
    static const char *texts[3] = { GBK_NEWLAB, GBK_OPENEX, GBK_GUIDE };
    static const char *slotNames[3] = { "procNewClick()", "procOpenAllClick()",
                                    "procFlashHelpClick()" };
    for (int i = 0; i < 3; i++) {
        /* APPROXIMATE: the vendor assembles base+"_clk"/base+"_gry"
         * pixmap paths around "labsmall" (+ ".png" @0x5cf500) — the
         * exact QString sequence is pending; placeholders here. */
        NK2SkinLabel *b = new NK2SkinLabel(this,
                          vleLoadPixmap(QString("labsmall")),
                          vleLoadPixmap(QString("labsmall")),
                          vleLoadPixmap(QString("labsmall")),
                          tr(texts[i]), names[i]);
        connect(b, "clicked()", this, slotNames[i]);
    }

    m_recentView = new QListView(this, "mainwndbackground");
    /* header items "icon"/"name" + selection mode — APPROXIMATE
     * (the vendor uses header() @0x5c... and setSelectionMode @4c9618;
     * the mode value + item insertion sequence pending). */
    m_recentView->setSelectionMode(QListView::Single);
    connect(m_recentView, "clicked(QListViewItem *)",
            this, "procRecentClicked(QListViewItem *)");
    connect(m_recentView, "returnPressed(QListViewItem *)",
            this, "procDirectLoadFile()");

    loadRecent();
}

/* ------------------------------------------------------------------ */
/* loadRecent @0x4c65fc (5692 B) — INSTRUCTION-LEVEL (item layout
 * resolved in round 4: [caption, pkg, labfile] per item) */
/* ------------------------------------------------------------------ */

QStringList* getRecentList();   /* vlfile.cpp */

void VLMainWnd::loadRecent()
{
    /* Decoded structure:
     *  - view->clear() — QListView vtable slot 139 = clear() (verified
     *    against the vendor libqte's _ZTV9QListView relocations);
     *  - recent = getRecentList() (QStringList — Qt2 QValueList COW);
     *    itemCount = QValueListPrivate.nodes / 3 (3 QStrings per item;
     *    the 0xaaaaaaab magic = divide-by-3);
     *  - sd = isExistsSDCard(); itemCount <= 0 → return (the vendor
     *    jumps past the loop AND the trailing setCurrentItem);
     *  - per item: the vendor's repeated new(12)/circular-link blocks
     *    are QValueList copy/detach semantics inlined by the compiler
     *    at its source-level copy sites — read-only indexing is
     *    behaviourally identical;
     *  - filter: skip when (!sd && path.contains("/mnt/mmc", true))
     *    (SD-only item, no card) or !QFile(path).exists();
     *  - survivor: new VLRecentListItem(path, s6, s3, view) — 48-byte
     *    object (@0x4c75bc);
     *  - after the loop: view->setCurrentItem(view->firstChild()) —
     *    vtable slot 151 (verified).
     * The QValueList ASSERT warnings the vendor carries ("i <= nodes"
     * @qvaluelist.h:284, "it.node != node" :226, from
     * /home/1500/source/np1500_sdk/qt-2.3.10/include/qvaluelist.h)
     * come from the same header our build uses. */
    m_recentView->clear();

    QStringList* recent = getRecentList();
    int itemCount = recent->count() / 3;
    int sd = isExistsSDCard();
    if (itemCount <= 0)
        return;

    for (int i = 0; i < itemCount; i++) {
        /* Item layout RESOLVED (round 4): the ctor call passes
         * (list[3k+2], list[3k+1], list[3k]) → m_str1/m_str2/m_str3,
         * and procRecentClicked's re-append is field-identity only
         * under [caption, pkg, labfile]:
         *   [i*3]   = caption (m_str3 — display name; the ctor derives
         *             one from the labfile path when empty)
         *   [i*3+1] = package path (m_str2 — VLPackage's source)
         *   [i*3+2] = lab-file path (m_str1 — the QFile'd/contains-
         *             checked filter target, @0x4c7570) */
        QString caption = (*recent)[i * 3];
        QString pkgPath = (*recent)[i * 3 + 1];
        QString labfile = (*recent)[i * 3 + 2];
        if (!sd && labfile.contains("/mnt/mmc", true))
            continue;                        /* SD-only item, no card */
        QFile f(labfile);
        if (!f.exists())
            continue;
        new VLRecentListItem(labfile, pkgPath, caption, m_recentView);
    }
    m_recentView->setCurrentItem(m_recentView->firstChild());
}

/* ------------------------------------------------------------------ */
/* procRecentClicked @0x4c7c38 (4848 B) — INSTRUCTION-LEVEL (fully
 * decoded 2026-12-16, round 4).
 *
 * The recent-item click handler — opens the clicked lab. Role analysis
 * (cross-referencing the ctor, addRecentItemToList's identity re-append
 * and VLPackage's construction source): the three item fields are
 *   item+36 = m_str1 = 试验文件 lab-file path (list field [i*3+2])
 *   item+40 = m_str2 = 数据包 package path     (list field [i*3+1])
 *   item+44 = m_str3 = caption                 (list field [i*3])
 * so the recent.cfg item layout is [caption, pkg, labfile] and the
 * re-append (addRecentItemToList(p1,p2,p3) storing [p3,p2,p1]) is
 * field-IDENTITY when called with (m_str1, m_str2, m_str3) — as the
 * vendor does (@0x4c8468 copies item+36/+40/+44 into the three
 * by-value temporaries).
 *
 * Decoded flow:
 *  - qDebug trace literal @0x5cf5e8; !item → plain return (@0x4c7c90).
 *  - three member copies (@0x4c7c98-0x4c7cdc); sd = isExistsSDCard()
 *    (@0x4c7ce8).
 *  - pkg != "" branch (@0x4c7d1c → 0x4c7fb4):
 *      * !sd && pkg.contains("/mnt/mmc", true) (@0x4c7fc0) →
 *        message(tr(数据包文件不存在)) + loadRecent + return;
 *      * !QFile(pkg).exists() (@0x4c80e0) → same message + loadRecent;
 *      * pkg = new VLPackage(pkg) (@0x4c8210, 76 B); err =
 *        isValidPkg() (@0x4c8244); err != 0 → message(tr
 *        (VLPKG_ERROR_MSG[err])) + delete + return — **NO loadRecent**
 *        (@0x4c8380 → 0x4c7e94 skips the call — corrects §12g);
 *      * success (@0x4c8698): labfile = pkg->m_strMountDir (vendor
 *        member +52) + "/" + labfile (@0x4c869c-0x4c8780 — copy L1 =
 *        pkg+52, L2 = L1, L3 = L2, L3 += fromLatin1("/"), L3 +=
 *        labfile, labfile = L3), then the vendor destroys QFile(pkg)
 *        and REJOINS the shared check at 0x4c7d34 (delay-slot s8 =
 *        sp+120) — the joined path gets the labfile existence check.
 *  - pkg == "" branch (@0x4c7d24): !sd && labfile.contains
 *    ("/mnt/mmc", true) (@0x4c8388) → message(tr(试验文件不存在)) +
 *    loadRecent; else fall into the shared check.
 *  - shared QFile(labfile).exists() (@0x4c7d30/0x4c7d34): !exists →
 *    delete pkg first (@0x4c7d70 beqz s2 — pkg-path cleanup) +
 *    message(tr(试验文件不存在)) + loadRecent + return.
 *  - success (@0x4c8468): addRecentItemToList(m_str1, m_str2, m_str3)
 *    (the ORIGINAL members — identity re-append); shared tail
 *    (@0x4c85a0): gbk = codecForName("GBK", 0);
 *    showMainWindow(gbk->fromUnicode(labfile).data()) — the MODAL
 *    call that opens the lab (the joined path for pkg items);
 *    loadRecent(); if (pkg) delete pkg (@0x4c8630); losetuploop()
 *    (@0x4c8668 = 0x4c26b8, 140 B — the loop-mount teardown).
 *
 * VENDOR QUIRKS reproduced: the isValidPkg error path skips
 * loadRecent; VLPKG_ERROR_MSG[err] is indexed WITHOUT bounds check
 * (sll err*4 — err > 3 reads past the 5-entry table); the tr() calls
 * go through the vendor's own VLMainWnd::tr symbol (@0x5c05d4, 92 B —
 * the same QObject::tr machinery our inherited static uses); message's
 * third arg = the shared-null QString slot [0x6451bc]. */
/* ------------------------------------------------------------------ */

void VLMainWnd::procRecentClicked(QListViewItem *item)
{
    qDebug("procRecentClicked(QListViewItem *pItem)");
    if (!item)
        return;

    VLRecentListItem *ri = (VLRecentListItem *)item;
    QString labfile = ri->m_str1;        /* 试验文件 (item+36) */
    QString pkgPath = ri->m_str2;        /* 数据包   (item+40) */
    QString caption = ri->m_str3;        /* caption  (item+44) */

    int sd = isExistsSDCard();
    VLPackage *pkg = 0;

    if (pkgPath != "") {
        if (!sd && pkgPath.contains("/mnt/mmc", true)) {
            NK2MessageBox::message(QString(""), tr(GBK_NOPKG),
                                   QString::null, 0, 0);
            loadRecent();
            return;
        }
        if (!QFile(pkgPath).exists()) {
            NK2MessageBox::message(QString(""), tr(GBK_NOPKG),
                                   QString::null, 0, 0);
            loadRecent();
            return;
        }
        pkg = new VLPackage(pkgPath);
        int err = pkg->isValidPkg();
        if (err != 0) {
            NK2MessageBox::message(QString(""), tr(VLPKG_ERROR_MSG[err]),
                                   QString::null, 0, 0);
            delete pkg;              /* vendor: NO loadRecent on this path */
            return;
        }
        /* package-backed: the labfile is package-relative — join with
         * the package's mount dir (vendor member +52). */
        labfile = pkg->m_strMountDir + "/" + labfile;
    } else if (!sd && labfile.contains("/mnt/mmc", true)) {
        NK2MessageBox::message(QString(""), tr(GBK_NOFILE),
                               QString::null, 0, 0);
        loadRecent();
        return;
    }

    /* shared labfile existence check (both paths rejoin here) */
    if (!QFile(labfile).exists()) {
        if (pkg)
            delete pkg;              /* @0x4c7d70 — cleanup before message */
        NK2MessageBox::message(QString(""), tr(GBK_NOFILE),
                               QString::null, 0, 0);
        loadRecent();
        return;
    }

    /* success: re-promote the clicked item (original members — the
     * re-append is field-identity: [caption, pkg, labfile]) */
    addRecentItemToList(ri->m_str1, ri->m_str2, ri->m_str3);

    QTextCodec *gbk = QTextCodec::codecForName("GBK", 0);
    QByteArray ba = gbk->fromUnicode(labfile);  /* joined for pkg items */
    showMainWindow(ba.data());                  /* modal — opens the lab */
    loadRecent();
    if (pkg)
        delete pkg;                             /* @0x4c8630 */
    losetuploop();
}

#include "vlmainwnd.moc"