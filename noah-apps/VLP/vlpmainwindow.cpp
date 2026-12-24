/* VLPMainWindow, the 初中物理实验室 editor window (vendor TU 0x556E80..0x55D880; the source name is
 * the vendor's, from its debug lines). The functions are in the vendor's address order; GCC emits
 * hasInstructor and what follows after the static initialiser. */
#include "vlpmainwindow.h"
#ifdef NOAH_HOST_RESIZE
#include <qpe/noahpage.h>
#include <qpe/noahresize.h>
#endif
#include <qpe/noahrootfs.h>
#include "vlpcanvasview.h"
#include "vlptoolbox.h"
#include "vlpdefs.h"
#include "vlputensil.h"
#include "vlinstructor.h"
#include "vlstorage.h"
#include "vlnmfilebrowser.h"
#include "nk2skinbutton.h"
#include "nk2messagebox.h"
#include "nk2waitdialog.h"
#include "mytoolbar.h"
#include "vldeps.h"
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
#include <unistd.h>

extern QString VLP_DEFAULT_DIR;      /* vlfree.cpp */
extern QString VLP_TEMP_DIR;
extern QString FILE_EXTENDED_NAME;   /* ".vlp" */
extern const char* VL_ERROR_MSG[];   /* vlstorage.cpp */

VLPMainWindow* g_pMainWindow;

/* What the eleven title buttons leave free: the width of button 11, the spacer. */
static int s_titleSpace = 320 - SYSTEM_BUTTON_WIDTH * 2 - TITLE_BUTTON_SPACE * 11
                        - USER_BUTTON_WIDTH * 7 - MENU_BUTTON_WIDTH * 3;
static QPoint s_menuPos[3] = { QPoint(0, 26), QPoint(30, 26), QPoint(64, 26) };

static const char* const s_btnIcons[11] = {
    "menu_file", "menu_edit", "menu_tool", "", "direct", "attr", "copy", "cut", "paste", "del", "run"
};
static const char* const s_btnTips[11] = {
    "", "", "", "", "\xca\xb5\xd1\xe9\xd6\xb8\xb5\xbc"  /* 实验指导 */, "\xca\xf4\xd0\xd4"  /* 属性 */, "\xb8\xb4\xd6\xc6"  /* 复制 */, "\xbc\xf4\xc7\xd0"  /* 剪切 */, "\xd5\xb3\xcc\xf9"  /* 粘贴 */, "\xc9\xbe\xb3\xfd"  /* 删除 */, "\xd4\xcb\xd0\xd0"  /* 运行 */
};

const char* VLPMainWindow::MENU_TEXTS[3][11] = {
    { "\xd0\xc2\xbd\xa8"  /* 新建 */, "\xb4\xf2\xbf\xaa"  /* 打开 */, "\xb1\xa3\xb4\xe6"  /* 保存 */, "" },
    { "\xca\xb5\xd1\xe9\xc9\xe8\xd6\xc3"  /* 实验设置 */, "\xc9\xe8\xd6\xc3\xb5\xd7\xc9\xab"  /* 设置底色 */, "\xc6\xf7\xbc\xfe\xcf\xe4"  /* 器件箱 */, "\xcf\xd4\xca\xbe\xcd\xf8\xb8\xf1"  /* 显示网格 */, "-", "\xcd\xac\xca\xb1\xb5\xe3\xc8\xbc\xbe\xc6\xbe\xab\xb5\xc6"  /* 同时点燃酒精灯 */, "\xcd\xac\xca\xb1\xcf\xa8\xc3\xf0\xbe\xc6\xbe\xab\xb5\xc6"  /* 同时熄灭酒精灯 */, "" },
    { "\xbc\xc6\xcb\xe3\xc6\xf7"  /* 计算器 */, "" }
};

/* 属性 is for the kinds that have a dialog; 复制, 剪切 and 删除 are for every piece but a poise. */
void VLPMainWindow::procMousePressed()
{
    int type = g_pSelectedOne ? g_pSelectedOne->getType() : UT_NULL;
    switch (type) {
    case UT_GRADUATED_FLASK:
    case UT_PULLEY_GROUP:
    case UT_GRAPNEL:
    case UT_BEAKER:
    case UT_OVERFLOW_CUP:
    case UT_WOOD:
    case UT_STONE:
    case UT_MOVING_OBJECT:
    case UT_FIRE_BALLON:
    case UT_PIGBOAT:
    case UT_TEMP_CARD:
    case UT_NOTE:
    case UT_PICTURE:
        m_btn[5]->setEnabled(true);
        break;
    default:
        m_btn[5]->setEnabled(false);
    }
    if (type != UT_NULL && type != UT_POISE) {
        m_btn[6]->setEnabled(true);
        m_btn[7]->setEnabled(true);
        m_btn[9]->setEnabled(true);
    } else {
        m_btn[6]->setEnabled(false);
        m_btn[7]->setEnabled(false);
        m_btn[9]->setEnabled(false);
    }
}

/* The canvas emits copied() after 复制: 粘贴 becomes available. */
void VLPMainWindow::procCopied()
{
    m_btn[8]->setEnabled(true);
}

#ifdef NOAH_HOST_RESIZE
/* Host resize: the canvas fills the window, except at the vendor's size,
 * where the device shows its top 214 rows (the frame overhangs the
 * screen) and the canvas is that; the tool box stays inside. */
/* The title's menus and buttons (all but the spacer) fit. */
QSize VLPMainWindow::minimumSizeHint() const
{
    return QSize(320 - s_titleSpace + 16, 120);    /* + a normal decoration's borders */
}

void VLPMainWindow::resizeEvent(QResizeEvent* e)
{
    NK2Dialog::resizeEvent(e);
    if (!m_canvas)
        return;
    m_canvas->setMinimumSize(0, 0);        /* the vendor's setFixedSize */
    m_canvas->setMaximumSize(QWIDGETSIZE_MAX, QWIDGETSIZE_MAX);
    if (size() == QSize(320, 240))
        m_canvas->resize(320, 214);
    else
        m_canvas->resize(size());
    if (m_toolBox) {
        int x = QMAX(0, QMIN(m_toolBox->x(), width() - m_toolBox->width()));
        int y = QMAX(0, QMIN(m_toolBox->y(), height() - m_toolBox->height()));
        if (x != m_toolBox->x() || y != m_toolBox->y())
            m_toolBox->move(x, y);
    }
}
#endif

void VLPMainWindow::procPartsBox()
{
    if (m_toolBox->isHidden())
        m_toolBox->show();
    else
        m_toolBox->hide();
}

int VLPMainWindow::GetButtonIntervalWidth(WindowDecorationInterface::Button)
{
    return TITLE_BUTTON_SPACE;
}

int VLPMainWindow::GetButtonWidth(WindowDecorationInterface::Button b)
{
#ifdef NOAH_HOST_RESIZE
    /* the spacer keeps the menus at the left at any width */
    if (b == (WindowDecorationInterface::Button)11)
        return QMAX(0, s_titleSpace + width() - 320);
#endif
    if (b == (WindowDecorationInterface::Button)11)
        return s_titleSpace;
    return NK2Dialog::GetButtonWidth(b);
}

void VLPMainWindow::keyPressEvent(QKeyEvent* e)
{
    if (!e)
        return;
    if (e->key() == Key_Escape || e->key() == Key_Return)
        close(false);
    else
        NK2Dialog::keyPressEvent(e);
}

VLPMainWindow::~VLPMainWindow()
{
    int i;
    for (i = 0; i < 3; i++) {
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
    if (m_toolBox) {
        delete m_toolBox;
        m_toolBox = 0;
    }
    if (m_canvas) {
        delete m_canvas;
        m_canvas = 0;
    }
}

void VLPMainWindow::initTitleWidgets()
{
    m_menu[0] = 0;
    m_menu[1] = 0;
    m_menu[2] = 0;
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
                                     vlpLoadPixmap(normal),
                                     vlpLoadPixmap(clicked),
                                     vlpLoadPixmap(gray),
                                     tr(s_btnTips[i]));
        connect(m_btn[i], SIGNAL(clicked()),
                this, SLOT(procTitleButtonClicked()));
    }
    m_btn[8]->setEnabled(false);
    m_btn[4]->setEnabled(false);
}

void VLPMainWindow::initUI()
{
    m_pSaveDlg = 0;
    QFont f(font());
    f.setPointSize(12);
    setFont(f);
    initTitleWidgets();
    setFixedSize(320, 240);
    m_canvas = new VLPCanvasView(this, 0, 0);
    m_toolBox = new VLPToolBox(this, 0);
    m_toolBox->move(0, 0);
    connect(m_toolBox, SIGNAL(setKey(UTENSIL_TYPE)), m_canvas, SLOT(setKey(UTENSIL_TYPE)));
    m_canvas->move(0, 0);
    connect(m_canvas, SIGNAL(played()), this, SLOT(procPlayed()));
    connect(m_canvas, SIGNAL(stopped()), this, SLOT(procStopped()));
    connect(m_canvas, SIGNAL(mousePressed()), this, SLOT(procMousePressed()));
    connect(m_canvas, SIGNAL(copied()), this, SLOT(procCopied()));
#ifdef NOAH_HOST_RESIZE
    /* opens at the start window's size; the layout: resizeEvent */
    new NoahPage(this, minimumSizeHint());
#endif
}

/* Both ctors pass the literal name "VLPMainWindow", not their name
 * argument (vendor quirk). The path ctor opens the file 100 ms
 * later. */
VLPMainWindow::VLPMainWindow(const char* path, QWidget* parent, const char*)
    : NK2Dialog(parent, "VLPMainWindow", 9, true, 0)
{
    initUI();
    if (path) {
        strcpy(m_path, path);
        QTimer::singleShot(100, this, SLOT(openFromFile()));
    }
}

VLPMainWindow::VLPMainWindow(QWidget* parent, const char*)
    : NK2Dialog(parent, "VLPMainWindow", 9, true, 0)
{
    m_path[0] = 0;
    initUI();
}

/* The last title button is 运行 or, while the pieces run, 停止. */
void VLPMainWindow::setRunAndStopButtonIcon(bool run)
{
    qDebug("[%s:%d]%s", "vlpmainwindow.cpp", 776, "setRunAndStopButtonIcon");
    QString name("run");
    QString tip = tr("\xd4\xcb\xd0\xd0"  /* 运行 */);
    if (!run) {
        name = "stop";
        tip = tr("\xcd\xa3\xd6\xb9"  /* 停止 */);
    }
    QString normal(name);
    QString clicked(name);
    QString gray(name);
    if (!normal.isEmpty()) {
        clicked += QString("_clk");
        gray += QString("_gry");
    }
    m_btn[10]->setIconSet(vlpLoadPixmap(normal), vlpLoadPixmap(clicked), vlpLoadPixmap(gray));
    m_btn[10]->setText(tip);
}

void VLPMainWindow::procPlayOrStop()
{
    qDebug("procPlayOrStop()");
    if (m_canvas->isPlaying()) {
        m_canvas->stop();
        setRunAndStopButtonIcon(true);
    } else {
        m_canvas->play();
        setRunAndStopButtonIcon(false);
    }
}

void VLPMainWindow::procStopped()
{
    setRunAndStopButtonIcon(true);
}

void VLPMainWindow::procPlayed()
{
    setRunAndStopButtonIcon(false);
}

/* The instructions are the file's ".xml" twin: m_path with its last
 * three characters replaced. */
long VLPMainWindow::hasInstructor()
{
    QString s = QTextCodec::codecForName("GBK")->toUnicode(m_path);
    if (s != "") {
        QString xml = s.left(s.length() - 3) + "xml";
        QFileInfo fi(xml);
        return fi.exists();
    }
    return false;
}

void VLPMainWindow::procInstructor()
{
    if (hasInstructor()) {
        QString s = QTextCodec::codecForName("GBK")->toUnicode(m_path);
        QString base = s.left(s.length() - 4);
        VLInstructor dlg(base, false, 0, this, "vlinstructor");
        dlg.exec();
    }
}

/* Loads m_path: only container version 3 is accepted. The data blob
 * and (when present) the res blob go through temporary files. */
void VLPMainWindow::openFromFile()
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
    if (st.m_version != 3) {
        wait->stop();
        delete wait;
        NK2MessageBox::message(QString(""),
                tr("\xce\xc4\xbc\xfe\xb8\xf1\xca\xbd\xb2\xbb\xd5\xfd\xc8\xb7"),   /* 文件格式不正确 */
                QString::null, 0, 0);
        return;
    }
    char tmp[256];
    strcpy(tmp, (VLP_TEMP_DIR + "tmpfile.bin").latin1());
    r = st.outputData(tmp);
    sync();
    if (r != 0) {
        wait->stop();
        delete wait;
        NK2MessageBox::message(QString(""), tr(VL_ERROR_MSG[r]), QString::null, 0, 0);
        return;
    }
    char res[256];
    strcpy(res, (VLP_TEMP_DIR + "resfile.bin").latin1());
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
    m_btn[4]->setEnabled(hasInstructor());
}

/* Starts the scientific calculator, by its desktop file or else by name. */
void VLPMainWindow::procCalculator()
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

/* Asks for a name (again after 否 to replacing), adds ".vlp" when it is
 * missing, and writes the canvas through two temporary files into a
 * VLStorage container (version 3). Vendor quirks kept: the dialog is
 * reparented to the window twice; the overwrite question is only asked
 * when ".vlp" had to be added. */
bool VLPMainWindow::procSave()
{
    createDefautDir();
    if (!m_pSaveDlg) {
        m_pSaveDlg = new NMSaveFileDialog(0, 0, true, 0);
        m_pSaveDlg->setDir(VLP_DEFAULT_DIR);
    }
    m_pSaveDlg->reparent(this, WType_Modal, QPoint(0, 0), false);
    m_pSaveDlg->reparent(this, WType_Modal, QPoint(0, 0), false);
    m_pSaveDlg->setDir(m_pSaveDlg->cd());
    m_pSaveDlg->setNameFilter("*" + FILE_EXTENDED_NAME);
    m_pSaveDlg->changeCaption(tr("\xb1\xa3\xb4\xe6\xca\xb5\xd1\xe9"));   /* 保存实验 */
    m_pSaveDlg->move(0, 0);
    m_pSaveDlg->setFixedSize(320, 240);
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
        strcpy(tmp, (VLP_TEMP_DIR + "tmpfile.bin").latin1());
        char res[256];
        strcpy(res, (VLP_TEMP_DIR + "resfile.bin").latin1());
        m_canvas->saveToFile(QTextCodec::codecForName("GBK")->toUnicode(tmp), res);
        sync();
        VLStorage st;
        st.m_version = 3;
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
bool VLPMainWindow::saveCurrentFile()
{
    if (!m_canvas->isModified())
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

void VLPMainWindow::procOpen()
{
    qDebug("procOpen");
    if (!saveCurrentFile())
        return;
    createDefautDir();
    NMFileBrowser fb(this, 0, true, 0);
    fb.setMultiSelection(false);
    fb.changeCaption(tr("\xb4\xf2\xbf\xaa\xca\xb5\xd1\xe9"));   /* 打开实验 */
    fb.setDir(VLP_DEFAULT_DIR);
    fb.setNameFilter("*" + FILE_EXTENDED_NAME);
    if (fb.exec(true) == 1) {
        QString path = ((NMFileItem*)fb.selectedItem())->getFilePath();
        strcpy(m_path, QTextCodec::codecForName("GBK")->fromUnicode(path).data());
        openFromFile();
        addRecentItemToList(QString(path), QString(""), QString(""));
    }
}

void VLPMainWindow::procNew()
{
    qDebug("procNew");
    if (!saveCurrentFile())
        return;
    m_path[0] = 0;
    m_toolBox->show();
    m_canvas->newProject();
    m_btn[4]->setEnabled(false);
}

void VLPMainWindow::closeEvent(QCloseEvent* e)
{
    if (saveCurrentFile()) {
        qDebug("[%s:%d]%s", "vlpmainwindow.cpp", 199, "closeEvent");
        NK2Dialog::closeEvent(e);
    }
}

/* Buttons 0..2 pop up the 文件, 实验 and 工具 menus (the result plus 100 * menu selects the action);
 * buttons 4..10 act directly. */
void VLPMainWindow::procTitleButtonClicked()
{
    char buf[20] = "";
    QPixmap pix;
    int i;
    for (i = 0; i < 11; i++)
        if (sender() == (QObject*)m_btn[i])
            break;
    if (i < 3) {
        if (!m_menu[i]) {
            m_menu[i] = new QPopupMenu(this, 0);
            m_menu[i]->setFont(font());
            for (int j = 0; strcmp(MENU_TEXTS[i][j], "") != 0; j++) {
                if (strcmp(MENU_TEXTS[i][j], "-") == 0) {
                    m_menu[i]->insertSeparator();
                } else if (i == 1 && (j == 2 || j == 3)) {
                    m_menu[1]->insertItem(tr(MENU_TEXTS[i][j]), j);
                } else {
                    sprintf(buf, "menu_%ld_%ld", (long)(i + 1), (long)(j + 1));
                    pix = vlpLoadPixmap(QString(buf));
                    m_menu[i]->insertItem(QIconSet(pix), tr(MENU_TEXTS[i][j]), j);
                }
            }
        }
        if (i == 1) {
            m_menu[1]->setItemChecked(2, !m_toolBox->isHidden());
            m_menu[1]->setItemChecked(3, m_canvas->isGridShown() != 0);
        }
#ifdef NOAH_HOST_RESIZE
        /* follow the window (the vendor's are for its device place) */
        switch (m_menu[i]->exec(s_menuPos[i] + noahWindowShift(this)) + i * 100) {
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
            m_canvas->procBackgroundColor();
            break;
        case 102:
            procPartsBox();
            break;
        case 103:
            m_canvas->setShowGrid(!m_canvas->isGridShown());
            break;
        case 105:
            m_canvas->lightAllBurner();
            break;
        case 106:
            m_canvas->blackAllBurner();
            break;
        case 200:
            procCalculator();
            break;
        }
    } else {
        switch (i) {
        case 4:
            procInstructor();
            break;
        case 5:
            m_canvas->procObjectAttribute();
            break;
        case 6:
            m_canvas->copy();
            break;
        case 7:
            m_canvas->cut();
            break;
        case 8:
            m_canvas->paste();
            break;
        case 9:
            m_canvas->deleteObject(1);
            break;
        case 10:
            procPlayOrStop();
            break;
        }
    }
}
