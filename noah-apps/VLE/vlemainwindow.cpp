/* vlemainwindow.cpp -- VLEMainWindow, the 电学实验室 editor window
 * (vendor TU 0x51C0E0..0x522238). See vlemainwindow.h for the layout.
 * Functions are in the vendor's address order.
 *
 * Verification: checked against the disassembly only. The integrity
 * gate in main() exits before this window is built, so it has never
 * been run. */

#include "vlemainwindow.h"
#ifdef NOAH_HOST_RESIZE
#include <qpe/noahpage.h>
#include <qpe/noahresize.h>
#endif
#include <qpe/noahrootfs.h>
#include "vlecanvasview.h"
#include "vletoolbox.h"
#include "vlecurvewnd.h"
#include "vlevarbcurve.h"
#include "vlecurvesetup.h"
#include "vlcolordialog.h"
#include "vleprogramwnd.h"
#include "vlevariantwnd.h"
#include "vlinstructor.h"
#include "vlstorage.h"
#include "vlnmfilebrowser.h"
#include "nk2skinbutton.h"
#include "nk2messagebox.h"
#include "nk2waitdialog.h"
#include "mytoolbar.h"        /* the title-button widths */
#include "vldeps.h"           /* vleLoadPixmap, NMSaveFileDialog, addRecentItemToList */
#include <qpe/global.h>       /* Global::hideInputMethod */
#include <qpopupmenu.h>
#include <qiconset.h>
#include <qtimer.h>
#include <qtextcodec.h>
#include <qfile.h>
#include <qfileinfo.h>
#include <qapplication.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>           /* getenv */
#include <unistd.h>           /* sync */

extern QString VLE_DEFAULT_DIR;      /* vlfile.cpp, 0x6484a0 */
extern QString FILE_EXTENDED_NAME;   /* vlfile.cpp, 0x6484a8 (".vle") */
extern int draw_direct;              /* vlecanvasview.cpp, 0x6484c0 */

/* 0x647f10: the shared save dialog. procSave and
 * VLECurveWnd::procSaveClicked create it on first use. */
NMSaveFileDialog* m_pSaveFileDlg;

/* The TU's static initialiser 0x521DA4 (via the thunks 0x522120/
 * 0x522140) builds these. s_nk2PicDir is the copy every NK2 TU gets
 * and is unused here. s_titleSpace is the width GetButtonWidth gives
 * button 9 (the space between the menu buttons and the rest). */
static QString s_nk2PicDir = QString(getenv("OPIEDIR")) + "/pics/np1000/nk2pub/"; /* 0x647f14 */
static int s_titleSpace = 320 - SYSTEM_BUTTON_WIDTH * 2 - TITLE_BUTTON_SPACE * 9
                        - MENU_BUTTON_WIDTH * 3 - USER_BUTTON_WIDTH * 5;          /* 0x647f18 */
static QPoint s_menuPos[4] = {                                                     /* 0x647f1c */
    QPoint(0, 26), QPoint(30, 26), QPoint(64, 26), QPoint(98, 26)
};

/* .data.rel.ro 0x63C5CC / 0x63C5F0: the title buttons' icons and tips. */
static const char* const s_btnIcons[9] = {
    "menu_file", "menu_edit", "menu_chengxu", "", "direct", "lead", "blqx", "turn", "del"
};
static const char* const s_btnTips[9] = {
    "", "", "", "",
    "\xca\xd4\xd1\xe9\xd6\xb8\xb5\xbc",   /* 试验指导 */
    "\xb5\xbc\xcf\xdf",                   /* 导线 */
    "\xb1\xe4\xc1\xbf\xc7\xfa\xcf\xdf",   /* 变量曲线 */
    "\xb7\xad\xd7\xaa",                   /* 翻转 */
    "\xc9\xbe\xb3\xfd"                    /* 删除 */
};

const char* VLEMainWindow::MENU_TEXTS[3][7] = {
    { "\xd0\xc2\xbd\xa8",                                   /* 新建 */
      "\xb4\xf2\xbf\xaa",                                   /* 打开 */
      "\xb1\xa3\xb4\xe6",                                   /* 保存 */
      "" },
    { "\xcf\xd4\xca\xbe\xb5\xe7\xc1\xf7\xb7\xbd\xcf\xf2",   /* 显示电流方向 */
      "\xca\xb5\xce\xef\xcd\xbc/\xb5\xe7\xd1\xa7\xb7\xfb\xba\xc5", /* 实物图/电学符号 */
      "\xc6\xf7\xbc\xfe\xcf\xe4",                           /* 器件箱 */
      "\xd0\xde\xb8\xb4",                                   /* 修复 */
      "\xca\xf4\xd0\xd4",                                   /* 属性 */
      "\xc9\xe8\xd6\xc3\xb5\xd7\xc9\xab",                   /* 设置底色 */
      "" },
    { "\xb1\xe4\xc1\xbf\xb1\xe0\xbc\xad\xc6\xf7",           /* 变量编辑器 */
      "\xb3\xcc\xd0\xf2\xb1\xe0\xbc\xad\xc6\xf7",           /* 程序编辑器 */
      "" }
};

/* The canvas emits adjustObject(key) when the selection changes:
 * 翻转 (m_btn[7]) is enabled only for the kinds that can be turned,
 * and 删除 (m_btn[8]) whenever something is selected. */
void VLEMainWindow::procAdjustObject(int key)
{
    if (key == 0) {
        m_btn[7]->setEnabled(false);
        m_btn[8]->setEnabled(false);
        return;
    }
    switch (key) {
    case 1: case 2: case 6: case 7: case 8: case 13: case 14:
    case 21: case 22: case 23: case 24: case 25:
    case 61: case 62: case 82: case 83:
        m_btn[7]->setEnabled(true);
        break;
    default:
        m_btn[7]->setEnabled(false);
        break;
    }
    m_btn[8]->setEnabled(true);
}

#ifdef NOAH_HOST_RESIZE
/* Host resize: the canvas fills the window, except at the vendor's size,
 * where the device shows its top 214 rows (the frame overhangs the
 * screen) and the canvas is that; the tool box stays inside. */
/* The title's menus and buttons (all but the spacer) fit. */
QSize VLEMainWindow::minimumSizeHint() const
{
    return QSize(320 - s_titleSpace + 16, 120);    /* + a normal decoration's borders */
}

void VLEMainWindow::resizeEvent(QResizeEvent* e)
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

void VLEMainWindow::procPartsBox()
{
    if (m_toolBox->isHidden())
        m_toolBox->show();
    else
        m_toolBox->hide();
}

int VLEMainWindow::GetButtonIntervalWidth(WindowDecorationInterface::Button)
{
    return TITLE_BUTTON_SPACE;
}

void VLEMainWindow::run()
{
    m_canvas->run();
}

void VLEMainWindow::stop()
{
    m_canvas->stop();
}

int VLEMainWindow::GetButtonWidth(WindowDecorationInterface::Button b)
{
#ifdef NOAH_HOST_RESIZE
    /* the spacer keeps the menus at the left at any width */
    if (b == WindowDecorationInterface::ExtraF)
        return QMAX(0, s_titleSpace + width() - 320);
#endif
    if (b == WindowDecorationInterface::ExtraF)   /* 9 */
        return s_titleSpace;
    return NK2Dialog::GetButtonWidth(b);
}

/* vendor @0x51c2cc: never called (no caller, no GOT slot, so no dynamic
 * symbol either). It only prints its name. Dead vendor code, kept so the
 * code and the string match. */
void VLEMainWindow::procInsertPicture()
{
    qDebug("procInsertPicture()");
}

void VLEMainWindow::procProgramEditor()
{
    qDebug("procProgramEditor()");
    if (VLEProgramWnd::edit(0, this) == 1) {
        m_canvas->m_bgFlag = 1;
        m_canvas->redraw();
    }
}

void VLEMainWindow::procVariableEditor()
{
    qDebug("procVariableEditor()");
    if (VLEVariantWnd::show(this)) {
        m_canvas->m_bgFlag = 1;
        m_canvas->redraw();
    }
}

void VLEMainWindow::procRepair()
{
    qDebug("procRepair()");
    m_canvas->repairObject();
}

void VLEMainWindow::procPictureOrSymbol()
{
    m_canvas->changePictureOrSymbol();
}

void VLEMainWindow::procObjectAttribute()
{
    m_canvas->procObjectAttribute();
}

void VLEMainWindow::procCurrentDirection()
{
    if (draw_direct == 0) {
        draw_direct = 1;
        m_menu[1]->setItemChecked(0, true);
    } else {
        draw_direct = 0;
        m_menu[1]->setItemChecked(0, false);
    }
    m_canvas->redraw();
}

void VLEMainWindow::procToolBoxShowOrHide()
{
    if (m_menu[1])
        m_menu[1]->setItemChecked(2, !m_toolBox->isHidden());
}

void VLEMainWindow::procBackgroundColor()
{
    vlColorDialog dlg(m_canvas->backgroundColor(), this, 0);
    if (dlg.exec() == 1)
        m_canvas->setBackgroundColor(dlg.getColor());
}

void VLEMainWindow::keyPressEvent(QKeyEvent* e)
{
    if (!e)
        return;
    if (e->key() == Key_Escape || e->key() == Key_Return)
        close(false);
    else
        NK2Dialog::keyPressEvent(e);
}

VLEMainWindow::~VLEMainWindow()
{
    int i;
    for (i = 0; i < 3; i++) {
        if (m_menu[i]) {
            delete m_menu[i];
            m_menu[i] = 0;
        }
    }
    for (i = 0; i < 9; i++) {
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
    if (m_curveWnd) {
        delete m_curveWnd;
        m_curveWnd = 0;
    }
}

/* Opens the curve window, or refuses while it is visible and recording. */
void VLEMainWindow::procVarbCurve()
{
    qDebug("procVarbCurve()");
    if (!m_curveWnd || !m_curveWnd->isVisible() || !m_curveWnd->m_recording) {
        VLECurveSetup dlg(this);
        if (dlg.exec() == 1) {
            if (!m_curveWnd) {
                m_curveWnd = new VLECurveWnd(this, 0);
                m_curveWnd->setGeometry(160, 0, 160, 120);
                connect(m_canvas, SIGNAL(stepRepaint()),
                        m_curveWnd->m_curve, SLOT(updateWindow()));
            } else {
                m_curveWnd->m_curve->loadSetting();
                m_curveWnd->m_curve->updateWindow();
            }
            m_curveWnd->show();
        }
    } else {
        NK2MessageBox::message(QString(""),
                tr("\xc7\xeb\xcf\xc8\xcd\xa3\xd6\xb9\xbc\xc7\xc2\xbc\xb1\xe4\xc1\xbf\xc7\xfa\xcf\xdf"),
                                                    /* 请先停止记录变量曲线 */
                QString::null, 0, 0);
    }
}

void VLEMainWindow::initTitleWidgets()
{
    m_menu[0] = 0;
    m_menu[1] = 0;
    m_menu[2] = 0;
    QString normal;
    QString clicked;
    QString gray;
    for (int i = 0; i < 9; i++) {
        normal = clicked = gray = s_btnIcons[i];
        if (!normal.isEmpty()) {
            clicked += QString("_clk");
            gray += QString("_gry");
        }
        m_btn[i] = new NK2SkinButton(customBar(),
                                     vleLoadPixmap(normal),
                                     vleLoadPixmap(clicked),
                                     vleLoadPixmap(gray),
                                     tr(s_btnTips[i]));
        connect(m_btn[i], SIGNAL(clicked()),
                this, SLOT(procTitleButtonClicked()));
    }
    m_btn[4]->setEnabled(false);
}

void VLEMainWindow::initUI()
{
    m_curveWnd = 0;
    draw_direct = 0;
    QFont f(font());
    f.setPointSize(12);
    setFont(f);
    initTitleWidgets();
    setFixedSize(320, 240);
    m_canvas = new VLECanvasView(this, 0, 0);
    m_toolBox = new VLEToolBox(this, 0);
    m_canvas->move(0, 0);
    connect(m_canvas, SIGNAL(adjustObject(int)), this, SLOT(procAdjustObject(int)));
    procAdjustObject(0);
    m_toolBox->move(0, 0);
    connect(m_toolBox, SIGNAL(showOrHide()), this, SLOT(procToolBoxShowOrHide()));
    connect(m_toolBox, SIGNAL(setKey(E_CREATE_KEY)), m_canvas, SLOT(setKey(E_CREATE_KEY)));
#ifdef NOAH_HOST_RESIZE
    /* opens at the start window's size; the layout: resizeEvent */
    new NoahPage(this, minimumSizeHint());
#endif
}

/* Both ctors pass the literal name "VLEMainWindow", not their name
 * argument (vendor quirk). The path ctor opens the file 100 ms later. */
VLEMainWindow::VLEMainWindow(const char* path, QWidget* parent, const char*)
    : NK2Dialog(parent, "VLEMainWindow", 9, true, 0)
{
    initUI();
    if (path) {
        strcpy(m_path, path);
        QTimer::singleShot(100, this, SLOT(openFromFile()));
    }
}

VLEMainWindow::VLEMainWindow(QWidget* parent, const char*)
    : NK2Dialog(parent, "VLEMainWindow", 9, true, 0)
{
    m_path[0] = 0;
    initUI();
}

/* Asks for a name, adds ".vle" when it is missing, and writes the
 * canvas through two temporary files into a VLStorage container.
 * Vendor quirks kept: the overwrite question is only asked when ".vle"
 * had to be added; the error path does not reparent the dialog back. */
int VLEMainWindow::procSave()
{
    qDebug("procSave");
    m_canvas->stop();
    createDefautDir();
    if (!m_pSaveFileDlg) {
        m_pSaveFileDlg = new NMSaveFileDialog(0, 0, true, 0);
        m_pSaveFileDlg->setDir(VLE_DEFAULT_DIR);
    }
    m_pSaveFileDlg->reparent(this, WType_Modal, QPoint(0, 0), false);
    m_pSaveFileDlg->setDir(m_pSaveFileDlg->cd());
    m_pSaveFileDlg->setNameFilter("*" + FILE_EXTENDED_NAME);
    m_pSaveFileDlg->changeCaption(tr("\xb1\xa3\xb4\xe6\xca\xb5\xd1\xe9"));   /* 保存实验 */
    m_pSaveFileDlg->setFixedSize(320, 214);
    m_pSaveFileDlg->move(0, 0);
    if (m_pSaveFileDlg->exec(false) != 1) {
        m_pSaveFileDlg->reparent(0, WType_Modal, QPoint(0, 0), false);
        m_canvas->run();
        return false;
    }
    Global::hideInputMethod();
    qApp->processEvents();
    QString name = m_pSaveFileDlg->GetSaveFileName();
    if (name.right(4) != FILE_EXTENDED_NAME) {
        name += FILE_EXTENDED_NAME;
        QFile f(name);
        if (f.exists()) {
            if (NK2MessageBox::information(this, QString(""),
                    tr("\xce\xc4\xbc\xfe\xd2\xd1\xb4\xe6\xd4\xda\xa3\xac\xca\xc7\xb7\xf1\xd2\xaa\xcc\xe6\xbb\xbb\xcf\xd6\xd3\xd0\xce\xc4\xbc\xfe?"),
                                                 /* 文件已存在，是否要替换现有文件? */
                    tr("\xca\xc7"), tr("\xb7\xf1"),   /* 是 / 否 */
                    QString::null, 0, -1) != 0) {
                m_pSaveFileDlg->reparent(0, WType_Modal, QPoint(0, 0), false);
                m_canvas->run();
                return false;
            }
        }
    }
    qApp->processEvents();
    NK2WaitDialog* wait = new NK2WaitDialog(
            tr("\xd5\xfd\xd4\xda\xb1\xa3\xb4\xe6\xca\xfd\xbe\xdd..."), this, 0);   /* 正在保存数据... */
    qApp->processEvents();
    wait->start();
    qApp->processEvents();
    char tmp[256] = "/tmp/vle/tmpfile.bin";
    char res[] = "/tmp/vle/resfile.bin";
    m_canvas->saveToFile(QTextCodec::codecForName("GBK")->toUnicode(tmp), res);
    sync();
    VLStorage st;
    st.m_version = 2;   /* the only version openFromFile accepts */
    int r = st.setDataURL(tmp);
    if (r != 0) {
        NK2MessageBox::message(QString(""), tr(VL_ERROR_MSG[r]), QString::null, 0, 0);
        wait->stop();
        delete wait;
        m_canvas->run();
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
    m_canvas->m_bgFlag = 0;
    m_pSaveFileDlg->reparent(0, WType_Modal, QPoint(0, 0), false);
    m_canvas->run();
    return r == 0;
}

/* true = go on (saved, or 否); false = 取消 or the save failed. */
bool VLEMainWindow::saveCurrentFile()
{
    bool ok = true;
    if (m_canvas->m_bgFlag != 0) {
        m_canvas->stop();
        int r = NK2MessageBox::information(this, QString(""),
                tr("\xc4\xfa\xca\xc7\xb7\xf1\xb1\xa3\xb4\xe6\xb5\xb1\xc7\xb0\xb5\xc4\xca\xb5\xd1\xe9?"),
                                                        /* 您是否保存当前的实验? */
                tr("\xca\xc7"), tr("\xb7\xf1"), tr("\xc8\xa1\xcf\xfb"),   /* 是 / 否 / 取消 */
                0, -1);
        if (r == 0)
            ok = procSave();
        else if (r == 1)
            ok = true;
        else
            ok = false;
        m_canvas->run();
    }
    return ok;
}

void VLEMainWindow::closeEvent(QCloseEvent* e)
{
    if (saveCurrentFile()) {
        m_canvas->stop();
        NK2Dialog::closeEvent(e);
    }
}

/* The instructions are the file's ".xml" twin: m_path with its last
 * three characters replaced. */
bool VLEMainWindow::hasInstructor()
{
    QString s = QTextCodec::codecForName("GBK")->toUnicode(m_path);
    if (s != "") {
        QString xml = s.left(s.length() - 3) + "xml";
        QFileInfo fi(xml);
        return fi.exists();
    }
    return false;
}

void VLEMainWindow::procInstructor()
{
    if (hasInstructor()) {
        QString s = QTextCodec::codecForName("GBK")->toUnicode(m_path);
        QString base = s.left(s.length() - 4);
        VLInstructor dlg(base, false, 0, this, "vlinstructor");
        dlg.exec();
    }
}

/* Loads m_path: only container version 2 is accepted. The data blob
 * and (when present) the res blob go through temporary files. */
void VLEMainWindow::openFromFile()
{
    qApp->processEvents();
    NK2WaitDialog* wait = new NK2WaitDialog(
            tr("\xd5\xfd\xd4\xda\xbc\xd3\xd4\xd8\xca\xfd\xbe\xdd..."), this, 0);   /* 正在加载数据... */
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
    if (st.m_version != 2) {
        wait->stop();
        delete wait;
        NK2MessageBox::message(QString(""),
                tr("\xce\xc4\xbc\xfe\xb8\xf1\xca\xbd\xb2\xbb\xd5\xfd\xc8\xb7"),   /* 文件格式不正确 */
                QString::null, 0, 0);
        return;
    }
    char tmp[256] = "/tmp/vle/tmpfile.bin";
    r = st.outputData(tmp);
    sync();
    if (r != 0) {
        wait->stop();
        delete wait;
        NK2MessageBox::message(QString(""), tr(VL_ERROR_MSG[r]), QString::null, 0, 0);
        return;
    }
    char res[] = "/tmp/vle/resfile.bin";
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
    m_toolBox->hide();
}

/* Vendor quirk: after openFromFile has set 试验指导 from
 * hasInstructor(), procOpen disables it again. */
void VLEMainWindow::procOpen()
{
    qDebug("procOpen");
    m_canvas->stop();
    if (saveCurrentFile()) {
        if (m_curveWnd) {
            delete m_curveWnd;
            m_curveWnd = 0;
        }
        createDefautDir();
        NMFileBrowser fb(this, 0, true, 0);
        fb.setFixedSize(320, 214);
        fb.setMultiSelection(false);
        fb.changeCaption(tr("\xb4\xf2\xbf\xaa\xca\xb5\xd1\xe9"));   /* 打开实验 */
        fb.setDir(VLE_DEFAULT_DIR);
        QString filter("*");
        filter += FILE_EXTENDED_NAME;
        fb.setNameFilter(filter);
        if (fb.exec(false) == 1) {
            QString path = ((NMFileItem*)fb.selectedItem())->getFilePath();
            strcpy(m_path, QTextCodec::codecForName("GBK")->fromUnicode(path).data());
            openFromFile();
            addRecentItemToList(QString(path), QString(""), QString(""));
            m_btn[4]->setEnabled(false);
        }
    }
    m_canvas->run();
}

/* Vendor dead code: the curve-window block after newProject() never
 * runs, because m_curveWnd was just deleted. */
void VLEMainWindow::procNew()
{
    qDebug("procNew");
    if (saveCurrentFile()) {
        if (m_curveWnd) {
            delete m_curveWnd;
            m_curveWnd = 0;
        }
        m_canvas->newProject();
        if (m_curveWnd) {
            if (m_curveWnd->m_recording)
                m_curveWnd->procStopClicked();
            m_curveWnd->m_curve->updateWindow();
        }
        m_path[0] = 0;
        m_btn[4]->setEnabled(hasInstructor());
        m_toolBox->show();
    }
}

/* Buttons 0..2 pop up the 文件/编辑/程序 menus. The menu result plus
 * 100 * menu selects the action. Buttons 4..8 act directly. Every
 * action runs with the canvas timer stopped. */
void VLEMainWindow::procTitleButtonClicked()
{
    char buf[20] = "";
    QPixmap pix;
    int i;
    for (i = 0; i < 9; i++)
        if (sender() == (QObject*)m_btn[i])
            break;
    if (i < 3) {
        if (!m_menu[i]) {
            m_menu[i] = new QPopupMenu(this);
            m_menu[i]->setFont(font());
            for (int j = 0; strcmp(MENU_TEXTS[i][j], "") != 0; j++) {
                if (i == 1 && j == 2) {
                    m_menu[1]->insertItem(tr(MENU_TEXTS[i][j]), 2);
                    m_menu[1]->setItemChecked(2, !m_toolBox->isHidden());
                } else if (i == 1 && j == 0) {
                    m_menu[1]->insertItem(tr(MENU_TEXTS[i][j]), 0);
                    m_menu[1]->setItemChecked(0, false);
                } else {
                    sprintf(buf, "menu_%ld_%ld", (long)(i + 1), (long)(j + 1));
                    pix = vleLoadPixmap(QString(buf));
                    m_menu[i]->insertItem(QIconSet(pix), tr(MENU_TEXTS[i][j]), j);
                }
            }
        }
#ifdef NOAH_HOST_RESIZE
        /* follow the window (the vendor's are for its device place) */
        switch (m_menu[i]->exec(s_menuPos[i] + noahWindowShift(this)) + i * 100) {
#else
        switch (m_menu[i]->exec(s_menuPos[i]) + i * 100) {
#endif
        case 0:   m_canvas->stop(); procNew();              m_canvas->run(); break;
        case 1:   m_canvas->stop(); procOpen();             m_canvas->run(); break;
        case 2:   m_canvas->stop(); procSave();             m_canvas->run(); break;
        case 100: m_canvas->stop(); procCurrentDirection(); m_canvas->run(); break;
        case 101: m_canvas->stop(); procPictureOrSymbol();  m_canvas->run(); break;
        case 102: m_canvas->stop(); procPartsBox();         m_canvas->run(); break;
        case 103: m_canvas->stop(); procRepair();           m_canvas->run(); break;
        case 104: m_canvas->stop(); procObjectAttribute();  m_canvas->run(); break;
        case 105: m_canvas->stop(); procBackgroundColor();  m_canvas->run(); break;
        case 200: m_canvas->stop(); procVariableEditor();   m_canvas->run(); break;
        case 201: m_canvas->stop(); procProgramEditor();    m_canvas->run(); break;
        }
    } else {
        switch (i) {
        case 4: m_canvas->stop(); procInstructor();                  m_canvas->run(); break;
        case 5: m_canvas->stop(); m_canvas->setKey((E_CREATE_KEY)-1); m_canvas->run(); break;
        case 6: m_canvas->stop(); procVarbCurve();                   m_canvas->run(); break;
        case 7: m_canvas->stop(); m_canvas->turnObject();            m_canvas->run(); break;
        case 8: m_canvas->stop(); m_canvas->deleteObject();          m_canvas->run(); break;
        }
    }
}

