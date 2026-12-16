/* VLMainWnd — round 3b reconstruction. Decoded from the vendor bin/VLE
 * (vendor addresses in comments; gp = 0x64c6e0). The vendor's trace
 * lines name its own source file: ../vlpublic/pkgbrowser/vlmainwnd.cpp
 * (lines 160/171/178 for the three button procs — reproduced verbatim).
 *
 * FIDELITY LEVELS:
 *  - INSTRUCTION-LEVEL: ctors, dtor, closeEvent, procDirectLoadFile,
 *    procFlashHelpClick, procNewClick, procOpenAllClick, loadRecent
 *    (the per-item string→field order is the only pending detail).
 *  - CALL-FLOW-LEVEL (APPROXIMATE — marked in each body; register
 *    detail + the dependency classes' real members land in their
 *    rounds): initUI, procRecentClicked.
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
/* loadRecent @0x4c65fc (5692 B) — INSTRUCTION-LEVEL (the per-item
 * string→field order is the only pending register detail) */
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
        /* APPROXIMATE detail: which of the three stored strings is the
         * path — the vendor reads s2 (the QFile'd, contains("/mnt/mmc")
         * -checked one) from a specific node index; node→field order
         * pending the register pass. s2 = path below. */
        QString s1 = (*recent)[i * 3];
        QString s2 = (*recent)[i * 3 + 1];   /* the path (filter target) */
        QString s3 = (*recent)[i * 3 + 2];
        if (!sd && s2.contains("/mnt/mmc", true))
            continue;                        /* SD-only item, no card */
        QFile f(s2);
        if (!f.exists())
            continue;
        new VLRecentListItem(s2, s1, s3, m_recentView);
    }
    m_recentView->setCurrentItem(m_recentView->firstChild());
}

/* ------------------------------------------------------------------ */
/* procRecentClicked @0x4c7c38 (4848 B) — CALL-FLOW-LEVEL (APPROXIMATE) */
/* ------------------------------------------------------------------ */

void VLMainWnd::procRecentClicked(QListViewItem *item)
{
    /* the vendor's trace variant: the full signature literal @0x5cf5e8 */
    qDebug("procRecentClicked(QListViewItem *pItem)");
    if (!item)
        return;                      /* vendor @0x4c7c90 */

    /* APPROXIMATE: the vendor reads the item's three QString members
     * (VLRecentListItem +36/+40/+44 — s7 = item+36 @0x4c7c94); the
     * partial VLRecentListItem has no members yet → placeholders until
     * its round. The decoded check sequence (0x4c7ce8-0x4c8668):
     * isExistsSDCard + operator!=(QString,char*) + QFile.exists →
     * 试验文件不存在 message + loadRecent; contains("/mnt/mmc") +
     * QFile.exists → 数据包文件不存在 message + loadRecent (×2 sites);
     * VLPackage.isValidPkg != 0 → VLPKG_ERROR_MSG[code] message +
     * delete + loadRecent; then the success path:
     * addRecentItemToList(s1,s2,s3) @0x4c84c0 (promote the clicked
     * item), codecForName("GBK")->fromUnicode(path) →
     * showMainWindow(gbkPath) @0x4c85e8 (open the lab!), loadRecent,
     * VLPackage cleanup + losetuploop; a fromLatin1 + operator+= ×2
     * path-assembly block @0x4c86d4 (branch placement pending). */
    QString s1 = QString(""), s2 = QString(""), s3 = QString("");

    int sd = isExistsSDCard();
    if (sd && s2 != QString("") && !QFile(s2).exists()) {
        NK2MessageBox::message(QString(""), tr(GBK_NOFILE),
                               QString::null, 0, 0);
        loadRecent();
        return;
    }
    if (s2.contains("/mnt/mmc") && !QFile(s2).exists()) {
        NK2MessageBox::message(QString(""), tr(GBK_NOPKG),
                               QString::null, 0, 0);
        loadRecent();
        return;
    }
    VLPackage *pkg = new VLPackage(s2);
    int err = pkg->isValidPkg();
    if (err != 0) {
        NK2MessageBox::message(QString(""), tr(VLPKG_ERROR_MSG[err]),
                               QString::null, 0, 0);
        delete pkg;
        loadRecent();
        return;
    }
    delete pkg;

    addRecentItemToList(s1, s2, s3);
    QTextCodec *gbk = QTextCodec::codecForName("GBK", 0);
    QCString bytes = gbk->fromUnicode(s2);
    showMainWindow(bytes.data());
    loadRecent();
    losetuploop();
}

#include "vlmainwnd.moc"