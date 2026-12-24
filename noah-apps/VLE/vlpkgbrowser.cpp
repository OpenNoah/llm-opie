/* vlpkgbrowser.cpp: the browser for the installed lab packages. */
#include <qdir.h>
#include "vlpainter.h"
#include "vlpkgbrowser.h"
#include <qnamespace.h>   /* qDebug */
#include <qiconview.h>    /* QIconView */
#include <qtimer.h>       /* QTimer::singleShot */
#include <qfontmetrics.h> /* QFontMetrics */
#include <qtextcodec.h>   /* QTextCodec */
#include <qstringlist.h>  /* QStringList — toProcSearchPkg */
#include <qfile.h>        /* QFile — procIconViewItemClicked */
#include <qregexp.h>      /* QRegExp — procIconViewItemClicked */
#include "nk2searchfiledialog.h" /* round 8h: the search dialog */
#include "vlfilebrowser.h" /* round 8i: the package's file browser */
#include "nk2skinbutton.h" /* round 8j: the 刷新 title button */


void losetuploop();   /* vlfile.cpp @0x4c26b8 — detach loop devices 0..7 */
extern QString gs_PackageExt; /* vlfile.cpp @0x647e34 = ".dtb" */

/* GBK literal (vendor .rodata): 没有发现数据包,请登录以下网站下载\n
 * www.noahedu.com @0x5cf910 (the ASCII ',' + real 0x0A verified in
 * the vendor bytes) */
#define GBK_NOPKGFOUND     "\xc3\xbb\xd3\xd0\xb7\xa2\xcf\xd6\xca\xfd\xbe\xdd\xb0\xfc," \
    "\xc7\xeb\xb5\xc7\xc2\xbc\xd2\xd4\xcf\xc2\xcd\xf8\xd5\xbe" \
    "\xcf\xc2\xd4\xd8\nwww.noahedu.com"

#define GBK_LOCALDISK  "\xb1\xbe\xb5\xd8\xb4\xc5\xc5\xcc:"               /* 本地磁盘: @0x5ccdf4 */
#define GBK_MEMCARD    "\xb4\xe6\xb4\xa2\xbf\xa8:"                     /* 存储卡:   @0x5cce00 */
#define GBK_QUOTE_L    "\xa1\xb0"                                     /* “       @0x5cf980 */
#define GBK_QUOTE_RNF  "\xa1\xb1\xce\xc4\xbc\xfe\xb2\xbb\xb4\xe6\xd4\xda" /* ”文件不存在 @0x5cf984 */
#define GBK_REFRESH   "\xcb\xa2\xd0\xc2"                        /* 刷新 @0x5cf8b4 */

/* the vendor's trace macro (procSearchPkg @line 180; the same scheme
 * as vlmainwnd.cpp's VL_TRACE) */
#define VL_TRACE(line) \
    qDebug("[%s:%d]%s", "../vlpublic/pkgbrowser/vlpkgbrowser.cpp", line, __func__)
extern QString CONFIG_PATH;      /* vlfile.cpp @0x648490 = "/mnt/Settings/VLE/" */
extern QString PACK_CONFIG_NAME; /* vlfile.cpp @0x647e14 = "package.cfg" */

/* C1 @0x4cd738 (248 B) — INSTRUCTION-LEVEL (header documents the
 * vendor sequence):
 *   NK2Dialog(parent, name, 1, true, 0)   (@0x4cd75c — the NK2Dialog
 *                                          C1 slot; the same 5-arg
 *                                          form as VLFileBrowser's)
 *   vtable stores ([this] = _ZTV+8, [this+36] = _ZTV+452,
 *   [this+168] = _ZTV+496) — compiler-generated for the conforming
 *   single-inheritance form (the nk2 MI pattern documented, not
 *   reproduced)
 *   m_config — the NK2Config member (vendor: NK2Config::C1 @0x4463e4
 *   constructed at this+244, @0x4cd784/0x4cd7a0 — the C++ member
 *   default-init is the equivalent)
 *   initUI()                             (@0x4cd7b0) */
VLPkgBrowser::VLPkgBrowser(QWidget* parent, const char* name)
    : NK2Dialog(parent, name, 1, true, 0)
{
    /* No member stores: initUI writes m_nested/m_flag276/m_iconView and
     * initTitleWidgets m_ownButton before any read; the vendor ctor is
     * NK2Dialog + the NK2Config member + initUI (2026-12-18). */
    initUI();
}

VLPkgBrowser::~VLPkgBrowser()
{
    losetuploop();
}

void VLPkgBrowser::showFileBrowser()
{
    if (m_nested->exec(true) != 1) {
        accept();
        if (m_nested) {
            delete m_nested;
            m_nested = 0;
        }
    } else {
        if (m_nested) {
            delete m_nested;
            m_nested = 0;
        }
    }
    losetuploop();
}

void VLPkgBrowser::procTitleButtonClicked()
{
    qDebug("%s", "procTitleButtonClicked");
    /* vendor [this+32] = QObject::sigSender: the inline sender()
     * (2026-12-18; was a never-set m_titleClicked, so this never fired) */
    /* The vendor calls through a pointer-to-member-function held in
     * .data.rel.ro (8 B, no symbol: {&VLPkgBrowser::procSearchPkg, 0}) and tests its
     * virtual bit at run time; a function-local static const PMF gives
     * that (2026-12-18). The vendor branches to a shared epilogue where
     * ours duplicates it (block layout only). */
    typedef void (VLPkgBrowser::*Fn)();
    static Fn fn[] = { &VLPkgBrowser::procSearchPkg };
    for (int i = 0; i < 1; i++) {
        if (sender() == m_ownButton) {
            (this->*fn[i])();
            break;
        }
    }
}

void VLPkgBrowser::initUI()
{
    m_nested = 0;
    m_flag276 = 0;
    setCaption(tr("\xca\xb5\xd1\xe9\xb7\xb6\xc0\xfd\xe4\xaf\xc0\xc0"));  /* GBK "实验范例浏览" */
    setFixedSize(320, 240);
    initTitleWidgets();
    m_config.load(CONFIG_PATH + PACK_CONFIG_NAME);
    m_iconView = new QIconView(this, 0, 0);
    m_iconView->move(0, 0);
    m_iconView->setFixedSize(320, 214);
    initIconView();
}


void VLPkgBrowser::initIconView()
{
    setFocusProxy(m_iconView);
    m_iconView->setFrameStyle(0);              /* NoFrame */
    m_iconView->setShowToolTips(FALSE);
    m_iconView->setUpdatesEnabled(TRUE);
    m_iconView->setItemsMovable(FALSE);
    m_iconView->setAutoArrange(TRUE);
    m_iconView->setSelectionMode(QIconView::Single);
    m_iconView->setMargin(0);
    m_iconView->setSpacing(8);
    m_iconView->setSorting(FALSE, TRUE);
    m_iconView->setWordWrapIconText(TRUE);
    QFontMetrics fm(m_iconView->font());
    int w = fm.width(QTextCodec::codecForName("GBK")
                         ->toUnicode("\xb9\xfa"),  /* GBK "国" */
                     -1);
    m_iconView->setMaxItemWidth(w * 5);
    connect(m_iconView, "2clicked(QIconViewItem *)",
            this, "1procIconViewItemClicked(QIconViewItem *)");
    connect(m_iconView, "2returnPressed(QIconViewItem *)",
            this, "1procIconViewItemClicked(QIconViewItem *)");
}

void VLPkgBrowser::initTitleWidgets()
{
    static const char* names[] = { "fresh" };
    static const char* texts[] = { GBK_REFRESH };
    QString normal, clicked, gray;
    for (int i = 0; i < 1; i++) {
        normal = clicked = gray = names[i];
        if (!normal.isEmpty()) {
            clicked += QString("_clk");
            gray += QString("_gry");
        }
        m_ownButton = new NK2SkinButton(customBar(), vleLoadPixmap(normal), vleLoadPixmap(clicked), vleLoadPixmap(gray), tr(texts[i]));
        connect(m_ownButton, SIGNAL(clicked()), this, SLOT(procTitleButtonClicked()));
    }
}

int VLPkgBrowser::addPackageToView(const QString& path)
{
    VLPackage* pkg = new VLPackage(path);
    if (pkg->isValidPkg() != 0) {
        delete pkg;
        return 0;
    }
    PKGIconViewItem* item = new PKGIconViewItem(pkg, m_iconView);
    m_iconView->ensureItemVisible(item);
    return 1;
}

void VLPkgBrowser::addOnePackage(const QString& path)
{
    if (!addPackageToView(path))
        return;
    int count = m_iconView->count();
    QString key = QString("PACK%1").arg((unsigned long)(count - 1), 0, 10);
    m_config.writeEntry(key, path);
    m_config.writeEntry(QString("PACK_NUM"),
                        QString("%1").arg((unsigned long)count, 0, 10));
}

void VLPkgBrowser::loadPkgFromConfig()
{
    m_iconView->clear();
    /* Ghidra (2026-12-18): the value string is reused for each entry;
     * ok pre-set TRUE; one key string ("") reused by the loop. */
    QString value = m_config.readEntry(QString("PACK_NUM")); /* one arg: the const overload */
    bool ok = TRUE;
    int num = value.toInt(&ok, 10);
    QString key("");
    if (ok && num > 0) {
        for (int i = 0; i < num; i++) {
            key = QString("PACK%1").arg((long)i, 0, 10);
            value = m_config.readEntry(key);
            if (!value.isEmpty())
                addPackageToView(value);
        }
    }
}

void VLPkgBrowser::procSearchPkg()
{
    VL_TRACE(180);
    m_iconView->clear();
    /* Ghidra (2026-12-18): one value string, ok pre-set TRUE, one key
     * string ("") reused by the loop. */
    QString value = m_config.readEntry(QString("PACK_NUM")); /* one arg: the const overload */
    bool ok = TRUE;
    uint num = value.toUInt(&ok, 10);
    QString key("");
    if (ok) {
        for (uint i = 0; i < num; i++) {
            key = QString("PACK%1").arg((ulong)i, 0, 10);
            m_config.removeEntry(key);
        }
        m_config.removeEntry(QString("PACK_NUM"));
    }
    m_config.write(QString::null);
    QTimer::singleShot(10, this, SLOT(toProcSearchPkg()));
}

void VLPkgBrowser::toProcSearchPkg()
{
    NK2SearchFileDialog* dlg = new NK2SearchFileDialog(this, 0);
    connect(dlg, SIGNAL(oneFileHaveFound(const QString &)),
            this, SLOT(addOnePackage(const QString &)));   /* vendor spelling */
    QStringList paths;
    paths.append("/mnt/mmc");
    paths.append("/mnt/UsrDisk");
    dlg->start(paths, gs_PackageExt);
    dlg->exec();
    delete dlg;
    if (m_iconView->count() == 0) {
        QString msg = tr(GBK_NOPKGFOUND);
        NK2MessageBox::information(this, QString::null, msg, QString::null,
                                   QString::null, QString::null, 0, -1);
        close(FALSE);
    } else {
        m_iconView->setCurrentItem(m_iconView->firstItem());
        m_iconView->verticalScrollBar()->setValue(0);
    }
}

void VLPkgBrowser::procLoadPkg()
{
    loadPkgFromConfig();
    if (m_iconView->count() == 0) {
        procSearchPkg();
    } else {
        m_iconView->setCurrentItem(m_iconView->firstItem());
        m_iconView->verticalScrollBar()->setValue(0);
    }
}


void VLPkgBrowser::showEvent(QShowEvent* e)
{
    if (m_nested) {
        QIconViewItem* item = m_iconView->currentItem();
        if (item) {
            /* the vendor reads PKGIconViewItem::m_pkg at +112; pkg()
             * on non-32-bit builds (the inline accessor itself changes
             * gcc 4.1's output for this file) */
            ((PKGIconViewItem*)item)->pkg()->mountISO();
            ((PKGIconViewItem*)item)->pkg()->parseTagConfig();
        }
        QTimer::singleShot(0, this, SLOT(showFileBrowser()));
    }
    if (m_iconView->count() == 0)
        QTimer::singleShot(50, this, SLOT(procLoadPkg()));
    QWidget::showEvent(e);   /* direct .got import (2026-12-19: was a
                                _ZTV7QWidget slot read; same target) */
}

void VLPkgBrowser::procIconViewItemClicked(QIconViewItem* item)
{
    qDebug("procIconViewItemClicked()");
    if (item == 0)
        return;
    QString path = ((PKGIconViewItem*)item)->pkg()->m_strPath;
    QFile f(path);
    if (!f.exists()) {
        /* the path shown with drive names and backslashes */
        path.replace(QRegExp(QString("/mnt/UsrDisk"), TRUE, FALSE), tr(GBK_LOCALDISK));
        path.replace(QRegExp(QString("/mnt/mmc"), TRUE, FALSE), tr(GBK_MEMCARD));
        path.replace(QRegExp(QString("/"), TRUE, FALSE), QString("\\"));
        NK2MessageBox::setCloseTime(4000);
        NK2MessageBox::warning(this, QString(""),
                               tr(GBK_QUOTE_L) + path + tr(GBK_QUOTE_RNF),
                               QString::null, QString::null, QString::null, 0, -1);
        NK2MessageBox::setCloseTime(2000);
        m_flag276 = 1;
        accept();
    } else {
        ((PKGIconViewItem*)item)->pkg()->mountISO();
        if (m_nested == 0)
            m_nested = new VLFileBrowser(((PKGIconViewItem*)item)->pkg(), this,
                                         "vlfilebrowser");
        showFileBrowser();
    }
}

