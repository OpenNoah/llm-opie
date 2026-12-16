/* VLMainWnd — round 3b reconstruction. Decoded from the vendor bin/VLE
 * (vendor addresses in comments; gp = 0x64c6e0; the qDebug trace macro
 * reproduces the vendor's source-path/line/function literals — its own
 * file was ../vlpublic/pkgbrowser/vlmainwnd.cpp).
 *
 * FIDELITY LEVELS:
 *  - INSTRUCTION-LEVEL: ctors, dtor, closeEvent, procDirectLoadFile,
 *    procFlashHelpClick, procNewClick, procOpenAllClick.
 *  - CALL-FLOW-LEVEL (APPROXIMATE — register detail pending, notes
 *    §12e): initUI, loadRecent, procRecentClicked. The control flow and
 *    the side-effect sequence are decoded; the exact widget/string
 *    arrangement inside initUI and the per-item loop body of loadRecent
 *    are reconstructed from the call skeleton and will be tightened in
 *    the next batch. */

#include "vlmainwnd.h"
#include "vldeps.h"

#include <qnamespace.h>   /* qDebug/qWarning */
#include <qfile.h>
#include <qlistview.h>
#include <qapplication.h>
#include <qtextcodec.h>

/* vlfile.cpp layer (round 2) — the vendor exports these as free
 * symbols; no header exists (app-internal), extern'd here. */
extern QString VLE_DEFAULT_DIR;
extern QString gs_Caption;
extern QString gs_flashHelp;
extern QString CONFIG_PATH;
void losetuploop();

/* the vendor's trace macro (every proc* starts with it):
 * qDebug("[%s:%d]%s", "../vlpublic/pkgbrowser/vlmainwnd.cpp", LINE, FUNC) */
#define VL_TRACE(line) \
    qDebug("[%s:%d]%s", "../vlpublic/pkgbrowser/vlmainwnd.cpp", line, __func__)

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

/* vendor @0x4c9d1c (704 B): same NK2Dialog call; m_path =
 * codecForName("GBK")->toUnicode(path) — path arrives GBK-encoded.
 * Quirk: the vendor's third parameter is typed QWidget* (mangled S1_ =
 * P7QWidget) yet lands in NK2Dialog's const char* name slot — type-
 * confused dead path; reproduced with the vendor's declared type. */
VLMainWnd::VLMainWnd(const char *path, QWidget *parent, QWidget *third)
    : NK2Dialog(parent, (const char*)third, 1, 1, 0)
{
    m_pkgBrowser = 0;              /* +252 */
    QTextCodec *gbk = QTextCodec::codecForName("GBK", 0);
    m_path = gbk->toUnicode(path); /* +256 */
    initUI();
}

/* vendor D0 @0x4c61d4 / D1 @0x4c6344 / D2 @0x4c64a0 (identical):
 * virtual-delete m_pkgBrowser, release m_path (compiler), NK2Dialog dtor. */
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
/* procDirectLoadFile @0x4c58bc (924 B) — INSTRUCTION-LEVEL */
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
    VLFileBrowser *b = new VLFileBrowser(pkg, this, "vlfilebrowser");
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
         * constructed from the empty string) — reproduced verbatim. */
        QString t = QString("");
        if (t == QString("")) {
            NK2MessageBox::warning(this, QString(""),
                                   tr("学习指导文件不存在!"),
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
        m_pkgBrowser = new VLPkgBrowser(this, "all");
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
    /* skeleton (notes §12g): caption = gs_Caption; +252 = 0; toolbar
     * buttons = NK2SkinLabel with three-state pixmaps (vleLoadPixmap of
     * base/_clk/_gry paths) + connects to procNewClick/procOpenAllClick/
     * procFlashHelpClick; +248 = QListView (header "icon"/"name",
     * setSelectionMode, clicked/returnPressed(QListViewItem*) connects →
     * procRecentClicked); one more vleLoadPixmap; loadRecent(); +256
     * member handling. Register-level detail pending — the widget
     * arrangement below is the decoded structure, not the vendor's
     * exact construction order. */
    setCaption(gs_Caption);
    m_pkgBrowser = 0;

    /* three toolbar buttons (paths assembled with _clk/_gry suffixes) */
    struct { const char *path; const char *slot; } buttons[3] = {
        { "_clk", "procNewClick()" },       /* placeholder paths — the
                                               vendor builds them from
                                               anchor strings + suffixes
                                               (PICS_PATH cluster) */
        { "_gry", "procOpenAllClick()" },
        { "",    "procFlashHelpClick()" },
    };
    /* NOTE: the placeholder table above documents the APPROXIMATION;
     * the vendor's exact path strings/members land with the register-
     * level pass. Buttons + connects: */
    for (int i = 0; i < 3; i++) {
        NK2SkinLabel *b = new NK2SkinLabel(this,
                          vleLoadPixmap(QString(buttons[i].path)),
                          vleLoadPixmap(QString(buttons[i].path)),
                          vleLoadPixmap(QString(buttons[i].path)),
                          tr(buttons[i].path), "vlbtn");
        connect(b, "clicked()", this, buttons[i].slot);
    }

    m_recentView = new QListView(this, "recent");
    m_recentView->setSelectionMode(QListView::Single);
    connect(m_recentView, "clicked(QListViewItem *)",
            this, "procRecentClicked(QListViewItem *)");
    connect(m_recentView, "returnPressed(QListViewItem *)",
            this, "procRecentClicked(QListViewItem *)");

    loadRecent();
}

/* ------------------------------------------------------------------ */
/* loadRecent @0x4c65fc (5692 B) — CALL-FLOW-LEVEL (APPROXIMATE) */
/* ------------------------------------------------------------------ */

QStringList* getRecentList();   /* vlfile.cpp */

void VLMainWnd::loadRecent()
{
    /* skeleton (notes §12d/§12f): clear the view (vtable[139] =
     * QListView clear-family); recent = getRecentList() (QStringList,
     * Qt2 QValueList COW); item count = nodes/3 (3 QStrings per item);
     * isExistsSDCard() gate; per item: SD-path check (contains
     * "/mnt/mmc") + QFile.exists → keep; new VLRecentListItem(s1, s2,
     * s3, view) for survivors; QValueList ASSERT warnings ("i <=
     * nodes", "it.node != node") on index overflow. Register-level
     * loop detail pending — structure below is the decoded control
     * flow. */
    if (m_recentView)
        m_recentView->clear();

    QStringList *recent = getRecentList();
    int items = recent->count() / 3;
    int sd = isExistsSDCard();
    if (items <= 0)
        return;

    for (int i = 0; i < items; i++) {
        QString caption = (*recent)[i * 3];
        QString path    = (*recent)[i * 3 + 1];
        QString icon    = (*recent)[i * 3 + 2];
        if (sd && path.contains("/mnt/mmc")) {
            QFile f(path);
            if (!f.exists())
                continue;
        }
        new VLRecentListItem(caption, path, icon, m_recentView);
    }
}

/* ------------------------------------------------------------------ */
/* procRecentClicked @0x4c7c38 (4848 B) — CALL-FLOW-LEVEL (APPROXIMATE) */
/* ------------------------------------------------------------------ */

void VLMainWnd::procRecentClicked(QListViewItem *item)
{
    /* skeleton: VL_TRACE; item → the three strings (caption/path/icon);
     * isExistsSDCard + path checks; missing file →
     * NK2MessageBox::message("", tr("试验文件不存在"), null, ...) +
     * loadRecent() + return; missing package → tr("数据包文件不存在")
     * message; present → VLPackage flow like procDirectLoadFile
     * (browser + exec + losetuploop). Register-level detail pending. */
    VL_TRACE(0);   /* vendor line number unconfirmed */
    if (!item)
        return;
    /* the decoded check sequence (abbreviated — full detail pending): */
    QString path = QString("");   /* placeholder for item->text(1) */
    if (!isExistsSDCard() || !QFile(path).exists()) {
        NK2MessageBox::message(QString(""),
                               tr("试验文件不存在"),
                               QString::null, 0, 0);
        loadRecent();
        return;
    }
    VLPackage *pkg = new VLPackage(path);
    if (pkg->isValidPkg() != 0) {
        NK2MessageBox::message(QString(""),
                               tr(VLPKG_ERROR_MSG[pkg->isValidPkg()]),
                               QString::null, 0, 0);
        delete pkg;
        loadRecent();
        return;
    }
    VLFileBrowser *b = new VLFileBrowser(pkg, this, "vlfilebrowser");
    b->exec(true);
    delete b;
    delete pkg;
    losetuploop();
    loadRecent();
}

#include "vlmainwnd.moc"