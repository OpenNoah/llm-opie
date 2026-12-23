#include <qapplication.h>
#include <qiconview.h>
#include "vlcpub.h"
#include <qiconset.h>
#include <qbitmap.h>
#include <qlabel.h>
#include <qtextcodec.h>
#include <qheader.h>      /* QListView::header()->hide() */
#include "vlfilebrowser.h"  /* round 6a: VLFileBrowser class */
#include "vlmainwnd.h"
#include <qfile.h>
#include <qlistview.h>
#include <qmap.h>
#include <qpushbutton.h>
#include <qtimer.h>       /* ctor2's deferred procDirectLoadFile */
#include "vlpkgbrowser.h"   /* round 8a: VLPkgBrowser class */

#include <qpe/qpeapplication.h>
#ifdef NOAH_HOST_RESIZE
#include <qimage.h>
#include <qpixmap.h>
#include <qpe/noahresize.h>
#endif

extern QString VLC_DEFAULT_DIR;
extern QString gs_Caption;
extern QString gs_flashHelp;
extern QString CONFIG_PATH;
void losetuploop();

/* the vendor's trace macro (button procs):
 * qDebug("[%s:%d]%s", "../vlpublic/pkgbrowser/vlmainwnd.cpp", LINE, FUNC) */
#define VL_TRACE(line) \
    qDebug("[%s:%d]%s", "../vlpublic/pkgbrowser/vlmainwnd.cpp", line, __func__)

/* GBK literals (vendor .rodata addresses in comments) */
#define GBK_NEWLAB   "\xb4\xb4\xbd\xa8\xd0\xc2\xca\xb5\xd1\xe9"            /* 创建新实验 */
#define GBK_OPENEX   "\xb4\xf2\xbf\xaa\xca\xb5\xd1\xe9\xb7\xb6\xc0\xfd"    /* 打开实验范例 */
#define GBK_GUIDE    "\xd1\xa7\xcf\xb0\xd6\xb8\xd2\xfd"                    /* 学习指引 */
#define GBK_NOFILE   "\xca\xd4\xd1\xe9\xce\xc4\xbc\xfe\xb2\xbb\xb4\xe6\xd4\xda" /* 试验文件不存在 */
#define GBK_NOPKG    "\xca\xfd\xbe\xdd\xb0\xfc\xce\xc4\xbc\xfe\xb2\xbb\xb4\xe6\xd4\xda" /* 数据包文件不存在 */
#define GBK_NOHELP   "\xd1\xa7\xcf\xb0\xd6\xb8\xd2\xfd\xce\xc4\xbc\xfe\xb2\xbb\xb4\xe6\xd4\xda!" /* 学习指引文件不存在! */

/* ------------------------------------------------------------------ */
/* construction / destruction */
/* ------------------------------------------------------------------ */

VLMainWnd::VLMainWnd(QWidget *parent, const char *name)
    : NK2Dialog(parent, name, 1, 1, 0)
{
    m_path = "";                   /* +256 — operator=(const char*) */
    initUI();
}

VLMainWnd::VLMainWnd(const char *path, QWidget *parent, const char *name)
    : NK2Dialog(parent, name, 1, 1, 0)
{
    QTextCodec *gbk = QTextCodec::codecForName("GBK", 0);
    m_path = gbk->toUnicode(path);
    initUI();
    if (m_path != "")
        QTimer::singleShot(0, this, SLOT(procDirectLoadFile()));
}

VLMainWnd::~VLMainWnd()
{
    if (m_pkgBrowser) {
        delete m_pkgBrowser;
        m_pkgBrowser = 0;
    }
}

void VLMainWnd::closeEvent(QCloseEvent *e)
{
    NK2Dialog::closeEvent(e);
}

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

void VLMainWnd::procFlashHelpClick()
{
    VL_TRACE(178);
    QString s = VLC_DEFAULT_DIR;
    s += gs_flashHelp;                 /* 化学帮助.nwf */
    QFile f(s);
    if (!f.exists()) {
        /* vendor dead code: t is always "", so this warns and returns;
         * the s = t fallback never runs */
        QString t("");
        if (t == "") {
            NK2MessageBox::warning(this, QString(""), tr(GBK_NOHELP),
                                   QString::null, QString::null,
                                   QString::null, 0, -1);
            return;
        }
        s = t;
    }
    execNEPlayer(QTextCodec::codecForName("GBK", 0)->fromUnicode(s).data());
}

void VLMainWnd::procNewClick()
{
    VL_TRACE(171);
    showMainWindow(0);
    loadRecent();
}

void VLMainWnd::procOpenAllClick()
{
    VL_TRACE(160);
    if (!m_pkgBrowser)
        m_pkgBrowser = new VLPkgBrowser(this, "vlpkgbrowser");
    m_pkgBrowser->exec(true);
    loadRecent();
    if (m_pkgBrowser) {
        delete m_pkgBrowser;
        m_pkgBrowser = 0;
    }
}

void VLMainWnd::initUI()
{
    m_pkgBrowser = 0;
    setCaption(gs_Caption);                 /* 化学实验室 */
    QString base, clk, gry;
    setBackgroundPixmap(vlcLoadPixmap(QString("mainwndbackground")));

    static const char *names[3] = { "createnew", "openall", "flashhelp" };
    static const char *texts[3] = { GBK_NEWLAB, GBK_OPENEX, GBK_GUIDE };

    for (int i = 0; i < 3; i++) {
        base = clk = gry = names[i];        /* vendor: one chained assignment
                                             * (gry first, from the const char*) */
        if (!base.isEmpty()) {
            clk += QString("_clk");
            gry += QString("_gry");
        }
        m_btn[i] = new NK2SkinLabel(this,
                        vlcLoadPixmap(base), vlcLoadPixmap(clk),
                        vlcLoadPixmap(gry), tr(texts[i]), 0);
        m_btn[i]->setGeometry(15, 40 + 55 * i, 123, 35);
    }

    connect(m_btn[0], SIGNAL(clicked()), this, SLOT(procNewClick()));
    connect(m_btn[1], SIGNAL(clicked()), this, SLOT(procOpenAllClick()));
    connect(m_btn[2], SIGNAL(clicked()), this, SLOT(procFlashHelpClick()));

    m_recentView = new QListView(this, 0);  /* 196 B — name = 0! */
    m_recentView->setGeometry(160, 72, 130, 100);
    m_recentView->header()->hide();
    m_recentView->addColumn(QString("icon"), -1);
    m_recentView->addColumn(QString("name"), -1);
    m_recentView->setAllColumnsShowFocus(1);
    m_recentView->setHScrollBarMode(QScrollView::AlwaysOff);   /* 1 */
    m_recentView->setVScrollBarMode(QScrollView::AlwaysOff);   /* 1 */
    m_recentView->setColumnWidth(0, 10);    /* icon column */
    m_recentView->setColumnWidth(1, 100);   /* name column */
    m_recentView->setSelectionMode(QListView::Single);
    m_recentView->setSorting(-1, 1);
    m_recentView->setItemMargin(1);
    m_recentView->setFrameStyle(0);         /* QFrame::NoFrame */
    m_recentView->setBackgroundPixmap(
        vlcLoadPixmap(QString("mainwndbackground")));

    setFocusProxy(m_recentView);

    connect(m_recentView, SIGNAL(clicked(QListViewItem *)),
            this, SLOT(procRecentClicked(QListViewItem *)));
#ifdef NOAH_HOST_RESIZE
    noahOwnLayout(this);        /* resizeEvent */
#endif
    connect(m_recentView, SIGNAL(returnPressed(QListViewItem *)),
            this, SLOT(procRecentClicked(QListViewItem *)));

    loadRecent();
}

QStringList* getRecentList();   /* vlfile.cpp */

void VLMainWnd::loadRecent()
{
    /* Fills the recent view from the recent list (3 strings per item:
     * [caption, package path, lab-file path]). An item is checked on
     * its package path if it has one, else on its lab-file path: on
     * an SD path ("/mnt/mmc") with no card, or when the file does not
     * exist, the item's three strings are REMOVED from the list
     * (saveRecentToFile later writes the shorter list). Otherwise a
     * VLRecentListItem(labfile, pkg, caption, view) is added. Then the
     * first item is made current (skipped when the list is empty).
     * Each (*recent)[k] and at(k) detaches the shared list, as in the
     * vendor (the inlined new(12) copy loops). */
    m_recentView->clear();

    QStringList* recent = getRecentList();
    int count = recent->count() / 3;
    if (count > 0) {
        int sd = isExistsSDCard();
        for (int i = 0; i < count; i++) {
            QString caption = (*recent)[i * 3];
            QString pkg = (*recent)[i * 3 + 1];
            QString labfile = (*recent)[i * 3 + 2];
            bool ok = FALSE;
            if (pkg != "") {
                if (sd || pkg.contains("/mnt/mmc") <= 0) {
                    QFile f(pkg);
                    ok = f.exists();
                }
            } else {
                if (sd || labfile.contains("/mnt/mmc") <= 0) {
                    QFile f(labfile);
                    ok = f.exists();
                }
            }
            if (ok) {
                new VLRecentListItem(labfile, pkg, caption, m_recentView);
            } else {
                recent->remove(recent->at(i * 3));
                recent->remove(recent->at(i * 3));
                recent->remove(recent->at(i * 3));
                i--;
                count--;
            }
        }
        m_recentView->setCurrentItem(m_recentView->firstChild());
    }
}

void VLMainWnd::procRecentClicked(QListViewItem *item)
{
    qDebug("procRecentClicked(QListViewItem *pItem)");
    if (!item)
        return;

    VLRecentListItem *ri = (VLRecentListItem *)item;
    QString labfile = ri->m_str1;        /* lab file (item+36) */
    QString pkgPath = ri->m_str2;        /* package  (item+40) */
    QString caption = ri->m_str3;        /* caption  (item+44) */

    int sd = isExistsSDCard();
    VLPackage *pkg = 0;

    if (pkgPath != "") {
        if (!sd && pkgPath.contains("/mnt/mmc", true) > 0) {
            NK2MessageBox::message(QString(""), tr(GBK_NOPKG),
                                   QString::null, 0, 0);
            loadRecent();
            return;
        }
        QFile f(pkgPath);
        if (!f.exists()) {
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
        /* the lab file is relative to the package's mount dir */
        labfile = pkg->mountDir() + "/" + labfile;
    } else if (!sd && labfile.contains("/mnt/mmc", true) > 0) {
        NK2MessageBox::message(QString(""), tr(GBK_NOFILE),
                               QString::null, 0, 0);
        loadRecent();
        return;
    }

    /* shared lab-file existence check (both paths rejoin here) */
    QFile f(labfile);
    if (!f.exists()) {
        delete pkg;
        NK2MessageBox::message(QString(""), tr(GBK_NOFILE),
                               QString::null, 0, 0);
        loadRecent();
        return;
    }

    /* success: re-promote the clicked item (the item's own strings) */
    addRecentItemToList(ri->m_str1, ri->m_str2, ri->m_str3);
    showMainWindow(QTextCodec::codecForName("GBK", 0)->fromUnicode(labfile).data());
    loadRecent();
    delete pkg;
    losetuploop();
}

#ifdef NOAH_HOST_RESIZE
/* Host resize.  The background (320x214) carries the recent list's panel
 * and caption, so it is stretched to the window, and the children follow
 * it: the list fills its panel, the buttons keep their size, centred
 * where they fall.  At the vendor's size, the vendor's layout. */
void VLMainWnd::resizeEvent(QResizeEvent *)
{
    static QImage bg;
    const int W = 320, H = 214;
    if (!m_btn[0] || !m_recentView)
        return;
    if (bg.isNull())
        bg = vlcLoadPixmap(QString("mainwndbackground")).convertToImage();
    QPixmap pm;
    if (size() == QSize(W, H) || bg.isNull())
        pm = vlcLoadPixmap(QString("mainwndbackground"));
    else
        pm.convertFromImage(bg.smoothScale(width(), height()));
    setBackgroundPixmap(pm);
    m_recentView->setBackgroundPixmap(pm);

    for (int i = 0; i < 3; i++) {
        int cx = (15 + 123 / 2) * width() / W;
        int cy = (40 + 55 * i + 35 / 2) * height() / H;
        m_btn[i]->setGeometry(cx - 123 / 2, cy - 35 / 2, 123, 35);
    }
    QRect r(160 * width() / W, 72 * height() / H,
            130 * width() / W, 100 * height() / H);
    m_recentView->setGeometry(r);
    m_recentView->setColumnWidth(1, QMAX(10, 100 + r.width() - 130));
}
#endif
