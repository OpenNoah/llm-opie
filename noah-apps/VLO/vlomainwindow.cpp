/* vlomainwindow.cpp -- VLOMainWindow, the 光学实验室 editor window
 * (vendor TU 0x52ED68..0x5363B0, static initialiser 0x53320C; the
 * source name is the vendor's, from closeEvent's debug line). See
 * vlomainwindow.h for the layout. Functions are in the vendor's
 * address order; GCC emits hasInstructor.. after the initialiser.
 *
 * Verification: checked against the disassembly only. */

#include "vlomainwindow.h"
#ifdef NOAH_HOST_RESIZE
#include <qpe/noahpage.h>
#include <qpe/noahresize.h>
#endif
#include <qpe/noahrootfs.h>
#include "vlocanvasview.h"
#ifdef NOAH_HOST_RESIZE
#include "vlodonghuapro.h"
#include "vlodotlamphousewidget.h"
#include "vlowhitescreenwidget.h"
#endif
#include "vlotoolbox.h"
#include "vlodefs.h"
#include "vloutensil.h"
#include "vlowhitescreen.h"
#include "vlinstructor.h"
#include "vlstorage.h"
#include "vlnmfilebrowser.h"
#include "nk2skinbutton.h"
#include "nk2messagebox.h"
#include "nk2waitdialog.h"
#include "mytoolbar.h"        /* the title-button widths */
#include "vldeps.h"           /* vloLoadPixmap, NMSaveFileDialog, addRecentItemToList */
#include <qpe/applnk.h>
#include <qpe/global.h>
#include <qpe/qpeapplication.h>
#include <qpopupmenu.h>
#include <qiconset.h>
#include <qtimer.h>
#include <qtextcodec.h>
#include <qcstring.h>
#include <qfile.h>
#include <qfileinfo.h>
#include <qapplication.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>           /* sync */
#include <qpe/noahfileops.h>   /* empty on the device */

extern QString VLO_DEFAULT_DIR;      /* vlfree.cpp, 0x5d7974 */
extern QString VLO_TEMP_DIR;         /* 0x5d797c */
extern QString FILE_EXTENDED_NAME;   /* 0x5d7980 (".vlo") */
extern QString CONFIG_PATH;          /* 0x5d7988 */
extern const char* VL_ERROR_MSG[];   /* vlstorage.cpp */

/* ------------------------------------------------------------------ */
/* createDefautDir @0x52ed68 (668 B): VLE's (notes 16 §9b) with the VLO
 * directories. The vendor's typo'd name is kept. */
/* ------------------------------------------------------------------ */
VLOMainWindow* g_pMainWindow;   /* 0x5d79a0 */

void createDefautDir()
{
#ifdef NOAH_HOST_ROOTFS
    noahMakeDirs(VLO_DEFAULT_DIR);
    noahMakeDirs(VLO_TEMP_DIR);
    noahMakeDirs(CONFIG_PATH);
#else
    QCString s = QTextCodec::codecForName("GBK", 0)->fromUnicode(VLO_DEFAULT_DIR);
    char buf[504];
    sprintf(buf, "mkdir -p %s", s.data());
    system(NOAH_SHELL_C( buf ));
    s = QTextCodec::codecForName("GBK", 0)->fromUnicode(VLO_TEMP_DIR);
    sprintf(buf, "mkdir -p %s", s.data());
    system(NOAH_SHELL_C( buf ));
    s = QTextCodec::codecForName("GBK", 0)->fromUnicode(CONFIG_PATH);
    sprintf(buf, "mkdir -p %s", s.data());
    system(NOAH_SHELL_C( buf ));
#endif
}

/* The TU's static initialiser 0x53320C builds these. s_nk2pubPath (nk2pub.h) is
 * the copy every NK2 TU gets and is unused here. s_titleSpace is the
 * width GetButtonWidth gives button 12 (the spacer). */
static int s_titleSpace = 320 - SYSTEM_BUTTON_WIDTH * 2 - TITLE_BUTTON_SPACE * 11
                        - USER_BUTTON_WIDTH * 8 - MENU_BUTTON_WIDTH * 2;          /* 0x5d79a8 */
static QPoint s_menuPos[3] = { QPoint(0, 26), QPoint(30, 26), QPoint(64, 26) };   /* 0x5d79ac */
static QString s_strNoObject = "\xc7\xeb\xcf\xc8\xd4\xda\xb5\xe3\xb9\xe2\xd4\xb4\xc9\xcf"
                               "\xb9\xd8\xc1\xaa\xca\xb5\xce\xef!";
                                    /* 0x5d79c4 请先在点光源上关联实物! */
static QString s_strNoScreen = "\xc7\xeb\xcf\xc8\xd4\xda\xb9\xa4\xd7\xf7\xc7\xf8\xb7\xc5"
                               "\xd6\xc3\xb0\xd7\xc6\xc1!";
                                    /* 0x5d79c8 请先在工作区放置白屏! */

/* .data.rel.ro 0x5CDCE4 / 0x5CDD10: the title buttons' icons and tips. */
static const char* const s_btnIcons[11] = {
    "menu_file", "menu_edit", "", "direct", "attr", "copy", "cut", "paste", "del", "run", "stop"
};
static const char* const s_btnTips[11] = {
    "", "", "",
    "\xca\xb5\xd1\xe9\xd6\xb8\xb5\xbc",   /* 实验指导 */
    "\xca\xf4\xd0\xd4",                   /* 属性 */
    "\xb8\xb4\xd6\xc6",                   /* 复制 */
    "\xbc\xf4\xc7\xd0",                   /* 剪切 */
    "\xd5\xb3\xcc\xf9",                   /* 粘贴 */
    "\xc9\xbe\xb3\xfd",                   /* 删除 */
    "\xd4\xcb\xd0\xd0",                   /* 运行 */
    "\xcd\xa3\xd6\xb9"                    /* 停止 */
};

const char* VLOMainWindow::MENU_TEXTS[2][11] = {
    { "\xd0\xc2\xbd\xa8",                   /* 新建 */
      "\xb4\xf2\xbf\xaa",                   /* 打开 */
      "\xb1\xa3\xb4\xe6",                   /* 保存 */
      "" },
    { "\xca\xb5\xd1\xe9\xc9\xe8\xd6\xc3",   /* 实验设置 */
      "\xc6\xf7\xbc\xfe\xcf\xe4",           /* 器件箱 */
      "-",
      "\xca\xb5\xce\xef\xb4\xb0\xcc\xe5",   /* 实物窗体 */
      "\xb0\xd7\xc6\xc1\xb4\xb0\xcc\xe5",   /* 白屏窗体 */
      "-",
      "\xb6\xaf\xcc\xac\xd4\xcb\xd0\xd0",   /* 动态运行 */
      "" }
};

/* The canvas emits copied() after 复制: 粘贴 becomes available. */
void VLOMainWindow::procCopied()
{
    m_btn[7]->setEnabled(true);
}

#ifdef NOAH_HOST_RESIZE
/* Host resize: the canvas fills the window, except at the vendor's size,
 * where the device shows its top 214 rows (the frame overhangs the
 * screen) and the canvas is that; the floating boxes stay inside. */
/* The title's menus and buttons (all but the spacer) fit. */
QSize VLOMainWindow::minimumSizeHint() const
{
    return QSize(320 - s_titleSpace + 16, 120);    /* + a normal decoration's borders */
}

static void keepInside(QWidget* w, const QSize& s)
{
    if (!w)
        return;
    int x = QMAX(0, QMIN(w->x(), s.width() - w->width()));
    int y = QMAX(0, QMIN(w->y(), s.height() - w->height()));
    if (x != w->x() || y != w->y())
        w->move(x, y);
}

void VLOMainWindow::resizeEvent(QResizeEvent* e)
{
    NK2Dialog::resizeEvent(e);
    if (!m_canvas)
        return;
    m_canvas->setMinimumSize(0, 0);        /* the vendor's setFixedSize */
    m_canvas->setMaximumSize(QWIDGETSIZE_MAX, QWIDGETSIZE_MAX);
    if (size() == QSize(320, 240)) {
        m_canvas->resize(320, 214);
        return;                 /* as on the device */
    }
    m_canvas->resize(size());
    keepInside(m_toolBox, size());
    keepInside(m_canvas->m_dotWidget, size());
    keepInside(m_canvas->m_dhPro, size());
    for (int i = 0; i < 10; i++)
        keepInside(m_canvas->m_wsWidget[i], size());
}
#endif

void VLOMainWindow::procPartsBox()
{
    if (m_toolBox->isHidden())
        m_toolBox->show();
    else
        m_toolBox->hide();
}

int VLOMainWindow::GetButtonIntervalWidth(WindowDecorationInterface::Button)
{
    return TITLE_BUTTON_SPACE;
}

int VLOMainWindow::GetButtonWidth(WindowDecorationInterface::Button b)
{
#ifdef NOAH_HOST_RESIZE
    /* the spacer keeps the menus at the left at any width */
    if (b == (WindowDecorationInterface::Button)12)
        return QMAX(0, s_titleSpace + width() - 320);
#endif
    if (b == (WindowDecorationInterface::Button)12)
        return s_titleSpace;
    return NK2Dialog::GetButtonWidth(b);
}

void VLOMainWindow::procPlayOrPause()
{
    qDebug("procPlayOrPause()");
    if (m_canvas->m_bPlaying && !m_canvas->m_bPaused)
        m_canvas->pause();
    else
        m_canvas->play();
}

void VLOMainWindow::procStopped()
{
    m_canvas->stop();
    m_canvas->redraw();
}

/* 属性/复制/剪切/删除 follow the selection; on an animation button they
 * are off while 动态运行 is on or the button runs by itself. */
void VLOMainWindow::procMousePressed()
{
    VLOUtensil* u = g_pSelectedOne;
    if (u && u->m_type == UT_BUTTON) {
        if (m_bAutoRun || m_canvas->getAutoRunFlag()) {
            m_btn[4]->setEnabled(false);
            m_btn[5]->setEnabled(false);
            m_btn[6]->setEnabled(false);
            m_btn[8]->setEnabled(false);
        } else {
            m_btn[4]->setEnabled(true);
            m_btn[5]->setEnabled(true);
            m_btn[6]->setEnabled(true);
            m_btn[8]->setEnabled(true);
        }
        return;
    }
    m_btn[4]->setEnabled(g_pSelectedOne != 0);
    m_btn[5]->setEnabled(g_pSelectedOne != 0);
    m_btn[6]->setEnabled(g_pSelectedOne != 0);
    m_btn[8]->setEnabled(g_pSelectedOne != 0);
}

void VLOMainWindow::keyPressEvent(QKeyEvent* e)
{
    if (!e)
        return;
    if (e->key() == Key_Escape || e->key() == Key_Return)
        close(false);
    else
        NK2Dialog::keyPressEvent(e);
}

VLOMainWindow::~VLOMainWindow()
{
    int i;
    for (i = 0; i < 2; i++) {
        if (m_menu[i]) {
            delete m_menu[i];
            m_menu[i] = 0;
        }
    }
    for (i = 0; i < 11; i++) {
        if (m_btn[i]) {
            delete m_btn[i];
            m_btn[i] = 0;
        }
    }
    for (i = 0; i < 10; i++)
        gnRelateNum[i] = 0;
    if (m_toolBox) {
        delete m_toolBox;
        m_toolBox = 0;
    }
    if (m_canvas) {
        delete m_canvas;
        m_canvas = 0;
    }
}

void VLOMainWindow::initTitleWidgets()
{
    m_menu[0] = 0;
    m_menu[1] = 0;
    QString normal;
    QString clicked;
    QString gray;
    for (int i = 0; i < 11; i++) {
        normal = clicked = gray = s_btnIcons[i];
        if (!normal.isEmpty()) {
            clicked += QString("_clk");
            gray += QString("_gry");
        }
        m_btn[i] = new NK2SkinButton(customBar(),
                                     vloLoadPixmap(normal),
                                     vloLoadPixmap(clicked),
                                     vloLoadPixmap(gray),
                                     tr(s_btnTips[i]));
        connect(m_btn[i], SIGNAL(clicked()),
                this, SLOT(procTitleButtonClicked()));
    }
    m_btn[7]->setEnabled(false);
    m_btn[3]->setEnabled(false);
}

/* Vendor quirk kept: the canvas's stopped() is connected to
 * procPlayed() (which only refreshes the play buttons); procStopped
 * is reached through the 停止 button. */
void VLOMainWindow::initUI()
{
    m_pSaveDlg = 0;
    m_bAutoRun = false;
#ifdef NOAH_HOST_RESIZE
    m_canvas = 0;               /* resizeEvent */
    m_toolBox = 0;
#endif
    QFont f(font());
    f.setPointSize(12);
    setFont(f);
    initTitleWidgets();
    setFixedSize(320, 240);
    m_canvas = new VLOCanvasView(this, 0, 0);
    m_toolBox = new VLOToolBox(this, 0);
    m_toolBox->move(0, 0);
    connect(m_toolBox, SIGNAL(setKey(UTENSIL_TYPE)), m_canvas, SLOT(setKey(UTENSIL_TYPE)));
    m_canvas->move(0, 0);
    connect(m_canvas, SIGNAL(played()), this, SLOT(procPlayed()));
    connect(m_canvas, SIGNAL(stopped()), this, SLOT(procPlayed()));
    connect(m_canvas, SIGNAL(mousePressed()), this, SLOT(procMousePressed()));
    connect(m_canvas, SIGNAL(copied()), this, SLOT(procCopied()));
#ifdef NOAH_HOST_RESIZE
    /* opens at the start window's size; the layout: resizeEvent */
    new NoahPage(this, minimumSizeHint());
#endif
}

/* Both ctors pass the literal name "VLOMainWindow", not their name
 * argument (vendor quirk, as VLE). The path ctor opens the file 100 ms
 * later. */
VLOMainWindow::VLOMainWindow(const char* path, QWidget* parent, const char*)
    : NK2Dialog(parent, "VLOMainWindow", 9, true, 0)
{
    initUI();
    if (path) {
        strcpy(m_path, path);
        QTimer::singleShot(100, this, SLOT(openFromFile()));
    }
}

VLOMainWindow::VLOMainWindow(QWidget* parent, const char*)
    : NK2Dialog(parent, "VLOMainWindow", 9, true, 0)
{
    m_path[0] = 0;
    initUI();
}

/* 运行 turns into 暂停 while an animation plays. The argument is
 * unused. */
void VLOMainWindow::updatePlayButtons(bool)
{
    QString name("run");
    QString tip = tr("\xd4\xcb\xd0\xd0");   /* 运行 */
    long bAuto = m_canvas->m_bAutoRun;
    long bPlaying = m_canvas->m_bPlaying;
    long bPaused = m_canvas->m_bPaused;
    if (!bAuto && bPlaying && !bPaused) {
        name = "pause";
        tip = tr("\xd4\xdd\xcd\xa3");       /* 暂停 */
    }
    QString normal(name);
    QString clicked(name);
    QString gray(name);
    if (!normal.isEmpty()) {
        clicked += QString("_clk");
        gray += QString("_gry");
    }
    m_btn[9]->setIconSet(vloLoadPixmap(normal), vloLoadPixmap(clicked), vloLoadPixmap(gray));
    m_btn[9]->setText(tip);
    m_btn[9]->setEnabled(!bAuto);
    m_btn[10]->setEnabled(bAuto ? false : (bPlaying ? true : bPaused != 0));
}

void VLOMainWindow::procPlayed()
{
    updatePlayButtons(true);
}

/* Uncalled (no caller, no dynamic symbol): starts the scientific
 * calculator, by its desktop file or else by name. */
void VLOMainWindow::procCalculator()
{
    qDebug("procCalculator");
    AppLnk lnk(QPEApplication::qpeDir() + "apps/5Assistant/07SciCal.desktop");
    if (lnk.isValid()) {
        Global::xxExecute(lnk.exec(), QString::null);
    } else {
        char name[] = "SciCal";
        Global::xxExecute(QTextCodec::codecForName("gbk")->toUnicode(name), QString::null);
    }
}

/* Asks for a name (again after 否 to replacing), adds ".vlo" when it is
 * missing, and writes the canvas through two temporary files into a
 * VLStorage container (version 4). Vendor quirks kept: the dialog is
 * reparented to the window twice; the overwrite question is only asked
 * when ".vlo" had to be added. */
bool VLOMainWindow::procSave()
{
    createDefautDir();
    if (!m_pSaveDlg) {
        m_pSaveDlg = new NMSaveFileDialog(0, 0, true, 0);
        m_pSaveDlg->setDir(VLO_DEFAULT_DIR);
    }
    m_pSaveDlg->reparent(this, WType_Modal, QPoint(0, 0), false);
    m_pSaveDlg->reparent(this, WType_Modal, QPoint(0, 0), false);
    m_pSaveDlg->setDir(m_pSaveDlg->cd());
    m_pSaveDlg->setNameFilter("*" + FILE_EXTENDED_NAME);
    m_pSaveDlg->changeCaption(tr("\xb1\xa3\xb4\xe6\xca\xb5\xd1\xe9"));   /* 保存实验 */
    m_pSaveDlg->move(0, 0);
    m_pSaveDlg->setFixedSize(320, 214);
    while (m_pSaveDlg->exec(false) == 1) {
        QString name = m_pSaveDlg->GetSaveFileName();
        if (name.right(4) != FILE_EXTENDED_NAME) {
            name += FILE_EXTENDED_NAME;
            QFile f(name);
            if (f.exists()) {
                if (NK2MessageBox::information(this, QString(""),
                       tr("\xce\xc4\xbc\xfe\xd2\xd1\xb4\xe6\xd4\xda\xa3\xac\xca\xc7\xb7\xf1\xd2\xaa"
                          "\xcc\xe6\xbb\xbb\xcf\xd6\xd3\xd0\xce\xc4\xbc\xfe?"),
                                                 /* 文件已存在，是否要替换现有文件? */
                       tr("\xca\xc7"), tr("\xb7\xf1"),   /* 是 / 否 */
                       QString::null, 0, -1) != 0)
                    continue;
            }
        }
        m_pSaveDlg->reparent(0, WType_Modal, QPoint(0, 0), false);
        qApp->processEvents();
        NK2WaitDialog* wait = new NK2WaitDialog(
                tr("\xd5\xfd\xd4\xda\xb1\xa3\xb4\xe6\xca\xfd\xbe\xdd..."), this, 0); /* 正在保存数据... */
        wait->start();
        qApp->processEvents();
        char tmp[256];
        strcpy(tmp, (VLO_TEMP_DIR + "tmpfile.bin").latin1());
        char res[256];
        strcpy(res, (VLO_TEMP_DIR + "resfile.bin").latin1());
        m_canvas->saveToFile(QTextCodec::codecForName("GBK")->toUnicode(tmp), res);
        sync();
        VLStorage st;
        st.m_version = 4;
        int r = st.setDataURL(tmp);
        if (r != 0) {
            NK2MessageBox::message(QString(""), tr(VL_ERROR_MSG[r]), QString::null, 0, 0);
            wait->stop();
            delete wait;
            return false;
        }
        st.setResURL(res);
        QCString c = QTextCodec::codecForName("GBK")->fromUnicode(name);
        r = st.save(c.data());
        if (r != 0)
            NK2MessageBox::message(QString(""), tr(VL_ERROR_MSG[r]), QString::null, 0, 0);
        else
            addRecentItemToList(QString(name), QString(""), QString(""));
        remove(NOAH_PATH_C( tmp ));
        remove(NOAH_PATH_C( res ));
        wait->stop();
        delete wait;
        return r == 0;
    }
    m_pSaveDlg->reparent(0, WType_Modal, QPoint(0, 0), false);
    return false;
}

/* true = go on (saved, or 否); false = 取消 or the save failed. */
bool VLOMainWindow::saveCurrentFile()
{
    if (!m_canvas->m_bModified)
        return true;
    int r = NK2MessageBox::information(this, QString(""),
            tr("\xc4\xfa\xca\xc7\xb7\xf1\xb1\xa3\xb4\xe6\xb5\xb1\xc7\xb0\xb5\xc4\xca\xb5\xd1\xe9?"),
                                                    /* 您是否保存当前的实验? */
            tr("\xca\xc7"), tr("\xb7\xf1"), tr("\xc8\xa1\xcf\xfb"),   /* 是 / 否 / 取消 */
            0, -1);
    if (r == 0)
        return procSave();
    return r == 1;
}

void VLOMainWindow::procNew()
{
    qDebug("procNew");
    if (!saveCurrentFile())
        return;
    m_path[0] = 0;
    m_toolBox->show();
    m_canvas->newProject();
    m_btn[3]->setEnabled(false);
}

void VLOMainWindow::closeEvent(QCloseEvent* e)
{
    if (saveCurrentFile()) {
        qDebug("[%s:%d]%s", "vlomainwindow.cpp", 206, "closeEvent");
        NK2Dialog::closeEvent(e);
    }
}

/* ---- emitted after the static initialiser ---- */

/* The instructions are the file's ".xml" twin: m_path with its last
 * three characters replaced. */
long VLOMainWindow::hasInstructor()
{
    QString s = QTextCodec::codecForName("GBK")->toUnicode(m_path);
    if (s != "") {
        QString xml = s.left(s.length() - 3) + "xml";
        QFileInfo fi(xml);
        return fi.exists();
    }
    return false;
}

void VLOMainWindow::procInstructor()
{
    if (hasInstructor()) {
        QString s = QTextCodec::codecForName("GBK")->toUnicode(m_path);
        QString base = s.left(s.length() - 4);
        VLInstructor dlg(base, false, 0, this, "vlinstructor");
        dlg.exec();
    }
}

/* Loads m_path: only container version 4 is accepted. The data blob
 * and (when present) the res blob go through temporary files. */
void VLOMainWindow::openFromFile()
{
    qApp->processEvents();
    NK2WaitDialog* wait = new NK2WaitDialog(
            tr("\xd5\xfd\xd4\xda\xb4\xf2\xbf\xaa\xce\xc4\xbc\xfe..."), this, 0);   /* 正在打开文件... */
    wait->start();
    qApp->processEvents();
    VLStorage st;
    int r = st.open(m_path);
    if (r != 0) {
        wait->stop();
        delete wait;
        NK2MessageBox::message(QString(""), tr(VL_ERROR_MSG[r]), QString::null, 0, 0);
        return;
    }
    if (st.m_version != 4) {
        wait->stop();
        delete wait;
        NK2MessageBox::message(QString(""),
                tr("\xce\xc4\xbc\xfe\xb8\xf1\xca\xbd\xb2\xbb\xd5\xfd\xc8\xb7"),   /* 文件格式不正确 */
                QString::null, 0, 0);
        return;
    }
    char tmp[256];
    strcpy(tmp, (VLO_TEMP_DIR + "tmpfile.bin").latin1());
    r = st.outputData(tmp);
    sync();
    if (r != 0) {
        wait->stop();
        delete wait;
        NK2MessageBox::message(QString(""), tr(VL_ERROR_MSG[r]), QString::null, 0, 0);
        return;
    }
    char res[256];
    strcpy(res, (VLO_TEMP_DIR + "resfile.bin").latin1());
    r = st.outputRes(res);
    sync();
    if (r != 0)
        m_canvas->openFromFile(QString(tmp), 0);
    else
        m_canvas->openFromFile(QString(tmp), res);
    remove(NOAH_PATH_C( tmp ));
    remove(NOAH_PATH_C( res ));
    wait->stop();
    delete wait;
    m_btn[3]->setEnabled(hasInstructor());
}

void VLOMainWindow::procOpen()
{
    qDebug("procOpen");
    if (!saveCurrentFile())
        return;
    createDefautDir();
    NMFileBrowser fb(this, 0, true, 0);
    fb.setMultiSelection(false);
    fb.changeCaption(tr("\xb4\xf2\xbf\xaa\xca\xb5\xd1\xe9"));   /* 打开实验 */
    fb.setDir(VLO_DEFAULT_DIR);
    fb.setNameFilter("*" + FILE_EXTENDED_NAME);
    if (fb.exec(true) == 1) {
        QString path = ((NMFileItem*)fb.selectedItem())->getFilePath();
        strcpy(m_path, QTextCodec::codecForName("GBK")->fromUnicode(path).data());
        openFromFile();
        addRecentItemToList(QString(path), QString(""), QString(""));
    }
}

/* Buttons 0 and 1 pop up the 文件/编辑 menus (the result plus 100 *
 * menu selects the action); buttons 3..10 act directly. */
void VLOMainWindow::procTitleButtonClicked()
{
    char buf[20] = "";
    QPixmap pix;
    int i;
    for (i = 0; i < 11; i++)
        if (sender() == (QObject*)m_btn[i])
            break;
    if (i < 2) {
        if (!m_menu[i]) {
            m_menu[i] = new QPopupMenu(this, 0);
            m_menu[i]->setFont(font());
            for (int j = 0; strcmp(MENU_TEXTS[i][j], "") != 0; j++) {
                if (strcmp(MENU_TEXTS[i][j], "-") == 0) {
                    m_menu[i]->insertSeparator();
                } else if (i == 1 && (j == 1 || j == 6)) {
                    m_menu[1]->insertItem(tr(MENU_TEXTS[i][j]), j);
                } else if (i == 0) {
                    sprintf(buf, "menu_%ld_%ld", (long)(i + 1), (long)(j + 1));
                    pix = vloLoadPixmap(QString(buf));
                    m_menu[0]->insertItem(QIconSet(pix), tr(MENU_TEXTS[i][j]), j);
                } else if (i == 1) {
                    m_menu[1]->insertItem(tr(MENU_TEXTS[i][j]), j);
                }
            }
        }
        if (i == 1) {
            m_menu[1]->setItemChecked(1, !m_toolBox->isHidden());
            m_menu[1]->setItemChecked(6, m_canvas->m_bAutoRun != 0);
        }
        if (m_canvas->judgeShowHideDotWidget())
            m_menu[i]->setItemChecked(3, true);
        else
            m_menu[i]->setItemChecked(3, false);
        /* 白屏窗体 is checked when a related white screen's window shows. */
        int k;
        for (k = 0; k < 10; k++) {
            if (gnRelateNum[k] != 0) {
                if (m_canvas->getShowHideWSWidget(k)) {
                m_menu[i]->setItemChecked(4, true);
                break;
                }
            }
        }
        if (k == 10)
            m_menu[i]->setItemChecked(4, false);
#ifdef NOAH_HOST_RESIZE
        /* follow the window (the vendor's are for its device place) */
        switch (m_menu[i]->exec(s_menuPos[i] + noahWindowShift(this), 0) + i * 100) {
#else
        switch (m_menu[i]->exec(s_menuPos[i], 0) + i * 100) {
#endif
        case 0:
            procNew();
            break;
        case 1:
            procOpen();
            break;
        case 2:
            procSave();
            break;
        case 100:
            m_canvas->procExperimentSetup();
            break;
        case 101:
            procPartsBox();
            break;
        case 103:
            if (m_menu[i]->isItemChecked(3)) {
                m_menu[i]->setItemChecked(3, false);
                m_canvas->hideDotLampHouseWidget();
            } else if (gnCheckNum == 0) {
                NK2MessageBox::warning(this, QString(""), tr(s_strNoObject.latin1()),
                                       QString::null, QString::null,
                                       QString::null, 0, -1);
            } else if (gnCheckNum == 1) {
                m_canvas->showDotLampHouseWidget();
                m_menu[i]->setItemChecked(3, true);
            }
            break;
        case 104:
            if (m_menu[i]->isItemChecked(4)) {
                m_menu[i]->setItemChecked(4, false);
                m_canvas->hideWhiteScreenWidget();
            } else if (VLOWhiteScreen::s_iNum == 0) {
                NK2MessageBox::warning(this, QString(""), tr(s_strNoScreen.latin1()),
                                       QString::null, QString::null,
                                       QString::null, 0, -1);
            } else {
                for (int n = 0; n < 10; n++)
                    if (gnRelateNum[n])
                        m_canvas->showWhiteScreenWidget(n);
                m_menu[i]->setItemChecked(4, true);
            }
            break;
        case 106: {
            long on = !m_menu[1]->isItemChecked(6);
            m_bAutoRun = on;
            m_canvas->setAutoRun(on);
            m_canvas->stop();
            if (on && g_pSelectedOne && g_pSelectedOne->getType() == UT_BUTTON) {
                m_btn[4]->setEnabled(false);
                m_btn[5]->setEnabled(false);
                m_btn[6]->setEnabled(false);
                m_btn[8]->setEnabled(false);
            } else {
                m_btn[4]->setEnabled(g_pSelectedOne != 0);
                m_btn[5]->setEnabled(g_pSelectedOne != 0);
                m_btn[6]->setEnabled(g_pSelectedOne != 0);
                m_btn[8]->setEnabled(g_pSelectedOne != 0);
            }
            break;
        }
        }
    } else {
        switch (i) {
        case 3:
            procInstructor();
            break;
        case 4:
            m_canvas->procObjectAttribute();
            break;
        case 5:
            m_canvas->copy();
            break;
        case 6:
            m_canvas->cut();
            break;
        case 7:
            m_canvas->paste();
            break;
        case 8:
            m_canvas->deleteObject(1);
            break;
        case 9:
            procPlayOrPause();
            break;
        case 10:
            procStopped();
            break;
        }
    }
}
