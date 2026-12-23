/* vlcmainwindow.cpp: VLCMainWindow, the 化学实验室 editor window. See vlcmainwindow.h. The
 * source name is the vendor's (closeEvent's debug line). */

#include "vlcmainwindow.h"
#include "vlccanvasview.h"
#include "vlctoolbox.h"
#include "vlcdefs.h"
#include "vlcexeset.h"
#include "vlcmeteedit.h"
#include "vlcequationedit.h"
#include "vlcprogramwnd.h"
#include "vlcvariantwnd.h"
#include "vlcypmanager.h"
#include "vlcolordialog.h"
#include "vlinstructor.h"
#include "vlstorage.h"
#include "vlnmfilebrowser.h"
#include "nk2skinbutton.h"
#include "nk2messagebox.h"
#include "nk2waitdialog.h"
#include "mytoolbar.h"        /* the title-button widths */
#include "vldeps.h"           /* vlcLoadPixmap, NMSaveFileDialog, addRecentItemToList */
#include <qpe/applnk.h>
#include <qpe/noahrootfs.h>
#ifdef NOAH_HOST_RESIZE
#include <qpe/noahpage.h>
#include <qpe/noahresize.h>
#endif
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

extern QString VLC_DEFAULT_DIR;      /* vlfree.cpp */
extern QString FILE_EXTENDED_NAME;   /* ".vlc" */
extern int g_bLoadYpFcsOK;
extern const char* VL_ERROR_MSG[];   /* vlstorage.cpp */

void free_all_data();

NMSaveFileDialog* m_pSaveFileDlg;

/* The copy every NK2 unit gets, unused here. */
static QString s_nk2pubPath = QString(getenv("OPIEDIR")) + "/pics/np1000/nk2pub/";
#include <iostream>
#include <qmessagebox.h>

/* The width of the spacer between the menus and the other buttons. */
static int s_titleSpace = 320 - SYSTEM_BUTTON_WIDTH * 2 - TITLE_BUTTON_SPACE * 9
                        - MENU_BUTTON_WIDTH * 4 - USER_BUTTON_WIDTH * 4;
static QPoint s_menuPos[4] = { QPoint(0, 26), QPoint(30, 26), QPoint(64, 26), QPoint(98, 26) };

static const char* const s_btnIcons[9] = {
    "menu_file", "menu_edit", "menu_chengxu", "menu_tool", "", "direct", "run", "stop", "del"
};
static const char* const s_btnTips[9] = {
    "",
    "",
    "",
    "",
    "",
    "\xca\xd4\xd1\xe9\xd6\xb8\xb5\xbc",   /* 试验指导 */
    "\xd4\xcb\xd0\xd0",   /* 运行 */
    "\xcd\xa3\xd6\xb9",   /* 停止 */
    "\xc9\xbe\xb3\xfd"   /* 删除 */
};

const char* VLCMainWindow::MENU_TEXTS[4][5] = {
    { "\xd0\xc2\xbd\xa8",   /* 新建 */
      "\xb4\xf2\xbf\xaa",   /* 打开 */
      "\xb1\xa3\xb4\xe6",   /* 保存 */
      "" },
    { "\xca\xb5\xd1\xe9\xc9\xe8\xd6\xc3",   /* 实验设置 */
      "\xc6\xf7\xbc\xfe\xcf\xe4",   /* 器件箱 */
      "\xca\xf4\xd0\xd4",   /* 属性 */
      "\xc9\xe8\xd6\xc3\xb5\xd7\xc9\xab",   /* 设置底色 */
      "" },
    { "\xb1\xe4\xc1\xbf\xb1\xe0\xbc\xad\xc6\xf7",   /* 变量编辑器 */
      "\xb3\xcc\xd0\xf2\xb1\xe0\xbc\xad\xc6\xf7",   /* 程序编辑器 */
      "" },
    { "\xd2\xa9\xc6\xb7\xb1\xe0\xbc\xad\xc6\xf7",   /* 药品编辑器 */
      "\xb7\xbd\xb3\xcc\xca\xbd\xb1\xe0\xbc\xad\xc6\xf7",   /* 方程式编辑器 */
      "\xbc\xc6\xcb\xe3\xc6\xf7",   /* 计算器 */
      "" }
};


#ifdef NOAH_HOST_RESIZE
/* Host resize: the canvas fills the window, except at the vendor's size,
 * where the device shows its top 214 rows (the frame overhangs the
 * screen) and the canvas is that; the tool box stays inside. */
/* The title's menus and buttons (all but the spacer) fit. */
QSize VLCMainWindow::minimumSizeHint() const
{
    return QSize(320 - s_titleSpace + 16, 120);    /* + a normal decoration's borders */
}

void VLCMainWindow::resizeEvent(QResizeEvent* e)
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

void VLCMainWindow::procPartsBox()
{
    if (m_toolBox->isHidden())
        m_toolBox->show();
    else
        m_toolBox->hide();
}

int VLCMainWindow::GetButtonIntervalWidth(WindowDecorationInterface::Button)
{
    return TITLE_BUTTON_SPACE;
}

void VLCMainWindow::setUIClickEnable()
{
    m_btn[8]->setEnabled(adjust_key > 0);
}

/* The menus and 实验指导 are off while the experiment runs, 停止 is on. */
void VLCMainWindow::setWidgetUI(bool run)
{
    for (int i = 0; i < 5; i++)
        m_btn[i]->setEnabled(!run);
    m_btn[7]->setEnabled(run);
}

int VLCMainWindow::GetButtonWidth(WindowDecorationInterface::Button b)
{
#ifdef NOAH_HOST_RESIZE
    /* the spacer keeps the menus at the left at any width */
    if (b == (WindowDecorationInterface::Button)8)
        return QMAX(0, s_titleSpace + width() - 320);
#endif
    if (b == (WindowDecorationInterface::Button)8)
        return s_titleSpace;
    return NK2Dialog::GetButtonWidth(b);
}

void VLCMainWindow::procDelete()
{
    m_canvas->deleteObject();
}

int VLCMainWindow::procProgramEditor()
{
    qDebug("procProgramEditor()");
    VLCProgramWnd::edit(0, this);
    m_canvas->m_modified = 1;
    return 1;
}

int VLCMainWindow::procVariableEditor()
{
    qDebug("procVariableEditor()");
    VLCVariantWnd::show(this);
    m_canvas->m_modified = 1;
    return 1;
}

void VLCMainWindow::procEquationEditor()
{
    qDebug("procEquationEditor()");
    vlcEquationEdit dlg(this, "");
    if (dlg.exec(true) == 1)
        VLCYpManager::relateFcs();
}

void VLCMainWindow::procLeechdomEditor()
{
    qDebug("procLeechdomEditor()");
    vlcMeteEdit dlg(this, "");
    if (dlg.exec(true) == 1)
        VLCYpManager::relateFcs();
}

void VLCMainWindow::procBackgroundColor()
{
    vlColorDialog dlg(m_canvas->backgroundColor(), this, 0);
    if (dlg.exec() == 1)
        m_canvas->setBackgroundColor(dlg.getColor());
}

void VLCMainWindow::procObjectAttribute()
{
    m_canvas->procObjectAttribute();
}

void VLCMainWindow::procExperimentSetup()
{
    vlcExeSet dlg(this, 0);
    if (dlg.exec() == 1)
        m_canvas->reloadImages();
}

void VLCMainWindow::procToolBoxShowOrHide()
{
    if (m_menu[1])
        m_menu[1]->setItemChecked(1, !m_toolBox->isHidden());
}

VLCMainWindow::~VLCMainWindow()
{
    int i;
    for (i = 0; i < 4; i++) {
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
}

void VLCMainWindow::initTitleWidgets()
{
    m_menu[0] = 0;
    m_menu[1] = 0;
    m_menu[2] = 0;
    m_menu[3] = 0;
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
                                     vlcLoadPixmap(normal),
                                     vlcLoadPixmap(clicked),
                                     vlcLoadPixmap(gray),
                                     tr(s_btnTips[i]));
        connect(m_btn[i], SIGNAL(clicked()),
                this, SLOT(procTitleButtonClicked()));
    }
    m_btn[5]->setEnabled(false);
    m_btn[7]->setEnabled(false);
    m_btn[8]->setEnabled(false);
}

void VLCMainWindow::initUI()
{
    QFont f(font());
    f.setPointSize(12);
    setFont(f);
    initTitleWidgets();
    setFixedSize(320, 240);
    m_canvas = new VLCCanvasView(this);
    m_toolBox = new VLCToolBox(this);
    m_canvas->move(0, 0);
    connect(m_canvas, SIGNAL(stoped()), this, SLOT(procStop()));
    m_toolBox->move(0, 0);
    connect(m_toolBox, SIGNAL(showOrHide()), this, SLOT(procToolBoxShowOrHide()));
    connect(m_toolBox, SIGNAL(setKey(E_CREATE_KEY, OBJECT_MODEL_NO)),
            m_canvas, SLOT(setKey(E_CREATE_KEY, OBJECT_MODEL_NO)));
#ifdef NOAH_HOST_RESIZE
    /* opens at the start window's size; the layout: resizeEvent */
    new NoahPage(this, minimumSizeHint());
#endif
}

/* Both constructors pass the literal name "VLCMainWindow", not their name argument. The path
 * constructor opens the file 100 ms later. */
VLCMainWindow::VLCMainWindow(const char* path, QWidget* parent, const char*)
    : NK2Dialog(parent, "VLCMainWindow", 9, true, 0)
{
    initUI();
    if (path) {
        strcpy(m_path, path);
        QTimer::singleShot(100, this, SLOT(openFromFile()));
    }
}

VLCMainWindow::VLCMainWindow(QWidget* parent, const char*)
    : NK2Dialog(parent, "VLCMainWindow", 9, true, 0)
{
    m_path[0] = 0;
    initUI();
}

/* The 运行 button shows what a click does next: 运行, 继续运行 (while paused) or 暂停运行. */
void VLCMainWindow::setRunAndPauseButtonIcon(bool run)
{
    QString name("run");
    QString tip = tr("\xd4\xcb\xd0\xd0");                 /* 运行 */
    if (!run) {
        name = "pause";
        tip = tr("\xd4\xdd\xcd\xa3\xd4\xcb\xd0\xd0");      /* 暂停运行 */
    } else if (m_paused) {
        tip = tr("\xbc\xcc\xd0\xf8\xd4\xcb\xd0\xd0");      /* 继续运行 */
    }
    QString normal(name);
    QString clicked(name);
    QString gray(name);
    if (!normal.isEmpty()) {
        clicked += QString("_clk");
        gray += QString("_gry");
    }
    m_btn[6]->setIconSet(vlcLoadPixmap(normal), vlcLoadPixmap(clicked), vlcLoadPixmap(gray));
    m_btn[6]->setText(tip);
}

void VLCMainWindow::play()
{
    if (doing_key) {
        if (m_paused) {
            m_paused = false;
            setRunAndPauseButtonIcon(false);
            m_canvas->keepOn();
        }
    } else {
        m_paused = false;
        setRunAndPauseButtonIcon(false);
        setWidgetUI(true);
        m_canvas->play();
    }
}

void VLCMainWindow::pause()
{
    if (doing_key && !m_paused) {
        m_paused = true;
        setRunAndPauseButtonIcon(true);
        m_canvas->pause();
    }
}

void VLCMainWindow::stop()
{
    if (doing_key) {
        m_canvas->stop();
        setRunAndPauseButtonIcon(true);
        setWidgetUI(false);
        if (m_paused)
            m_paused = false;
    }
}

void VLCMainWindow::procStop()
{
    stop();
}

void VLCMainWindow::keyPressEvent(QKeyEvent* e)
{
    if (!e)
        return;
    if (e->key() == Key_Escape || e->key() == Key_Return) {
        if (doing_key) {
            procStop();
            return;
        }
        close(false);
    } else {
        NK2Dialog::keyPressEvent(e);
    }
}

void VLCMainWindow::procRunAndPause()
{
    qDebug("procRunAndPause()");
    if (doing_key) {
        if (m_paused) {
            m_paused = false;
            setRunAndPauseButtonIcon(false);
            m_canvas->keepOn();
        } else {
            m_paused = true;
            setRunAndPauseButtonIcon(true);
            m_canvas->pause();
        }
    } else {
        m_paused = false;
        setRunAndPauseButtonIcon(false);
        setWidgetUI(true);
        m_canvas->play();
    }
}

void VLCMainWindow::procCalculator()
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

/* Asks for a name (again after 否 to replacing) and writes the canvas through two temporary
 * files into a VLStorage container (version 1). The dialog is reparented to the window twice,
 * and the overwrite question comes only when ".vlc" had to be added. */
int VLCMainWindow::procSave()
{
    createDefautDir();
    if (!m_pSaveFileDlg) {
        m_pSaveFileDlg = new NMSaveFileDialog(0, 0, true, 0);
        m_pSaveFileDlg->setDir(VLC_DEFAULT_DIR);
    }
    m_pSaveFileDlg->reparent(this, WType_Modal, QPoint(0, 0), false);
    m_pSaveFileDlg->reparent(this, WType_Modal, QPoint(0, 0), false);
    m_pSaveFileDlg->setDir(m_pSaveFileDlg->cd());
    m_pSaveFileDlg->setNameFilter("*" + FILE_EXTENDED_NAME);
    m_pSaveFileDlg->changeCaption(tr("\xb1\xa3\xb4\xe6\xca\xb5\xd1\xe9"));   /* 保存实验 */
    m_pSaveFileDlg->move(0, 0);
    m_pSaveFileDlg->setFixedSize(320, 240);
    while (m_pSaveFileDlg->exec(false) == 1) {
        QString name = m_pSaveFileDlg->GetSaveFileName();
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
        m_pSaveFileDlg->reparent(0, WType_Modal, QPoint(0, 0), false);
        qApp->processEvents();
        NK2WaitDialog* wait = new NK2WaitDialog(
                tr("\xd5\xfd\xd4\xda\xb1\xa3\xb4\xe6\xca\xfd\xbe\xdd..."), this, 0); /* 正在保存数据... */
        wait->start();
        qApp->processEvents();
        char tmp[256] = "/tmp/vlc/tmpfile.bin";
        char res[] = "/tmp/vlc/resfile.bin";
        m_canvas->saveToFile(QTextCodec::codecForName("GBK")->toUnicode(tmp), res);
        sync();
        VLStorage st;
        st.m_version = 1;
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
    m_pSaveFileDlg->reparent(0, WType_Modal, QPoint(0, 0), false);
    return false;
}

/* true: go on (saved, or 否), false: 取消, or the save failed */
int VLCMainWindow::saveCurrentFile()
{
    if (!m_canvas->m_modified)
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

void VLCMainWindow::closeEvent(QCloseEvent* e)
{
    if (doing_key) {
        NK2MessageBox::warning(this, QString(""),
                tr("\xd2\xaa\xcd\xcb\xb3\xf6\xa3\xac\xc7\xeb\xcf\xc8\xcd\xa3\xd6\xb9\xca\xb5\xd1\xe9\xa3\xa1"),   /* 要退出，请先停止实验！ */
                QString::null, QString::null, QString::null, 0, -1);
    } else if (saveCurrentFile()) {
        qDebug("[%s:%d]%s", "vlcmainwindow.cpp", 225, "closeEvent");
        NK2Dialog::closeEvent(e);
    }
}

/* The instructions are the file's ".xml" twin. */
bool VLCMainWindow::hasInstructor()
{
    QString s = QTextCodec::codecForName("GBK")->toUnicode(m_path);
    if (s != "") {
        QString xml = s.left(s.length() - 3) + "xml";
        QFileInfo fi(xml);
        return fi.exists();
    }
    return false;
}

void VLCMainWindow::procInstructor()
{
    if (hasInstructor()) {
        QString s = QTextCodec::codecForName("GBK")->toUnicode(m_path);
        QString base = s.left(s.length() - 4);
        VLInstructor dlg(base, false, 0, this, "vlinstructor");
        dlg.exec();
    }
}

/* Opens m_path once the reagent and equation tables are loaded (tries again every 100 ms). Only
 * container version 1 is accepted. */
void VLCMainWindow::openFromFile()
{
    if (!g_bLoadYpFcsOK) {
        QTimer::singleShot(100, this, SLOT(openFromFile()));
        return;
    }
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
    if (st.m_version != 1) {
        wait->stop();
        delete wait;
        NK2MessageBox::message(QString(""),
                tr("\xce\xc4\xbc\xfe\xb8\xf1\xca\xbd\xb2\xbb\xd5\xfd\xc8\xb7"),   /* 文件格式不正确 */
                QString::null, 0, 0);
        return;
    }
    char tmp[256] = "/tmp/vlc/tmpfile.bin";
    r = st.outputData(tmp);
    sync();
    if (r != 0) {
        wait->stop();
        delete wait;
        NK2MessageBox::message(QString(""), tr(VL_ERROR_MSG[r]), QString::null, 0, 0);
        return;
    }
    char res[] = "/tmp/vlc/resfile.bin";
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
    m_btn[5]->setEnabled(hasInstructor());
}

void VLCMainWindow::procOpen()
{
    qDebug("procOpen");
    if (!saveCurrentFile())
        return;
    createDefautDir();
    NMFileBrowser fb(this, 0, true, 0);
    fb.setMultiSelection(false);
    fb.changeCaption(tr("\xb4\xf2\xbf\xaa\xca\xb5\xd1\xe9"));   /* 打开实验 */
    fb.setDir(VLC_DEFAULT_DIR);
    fb.setNameFilter("*" + FILE_EXTENDED_NAME);
    if (fb.exec(true) == 1) {
        QString path = ((NMFileItem*)fb.selectedItem())->getFilePath();
        strcpy(m_path, QTextCodec::codecForName("GBK")->fromUnicode(path).data());
        openFromFile();
        addRecentItemToList(QString(path), QString(""), QString(""));
    }
}

void VLCMainWindow::procNew()
{
    qDebug("procNew");
    if (!saveCurrentFile())
        return;
    free_all_data();
    m_canvas->newProject();
    m_path[0] = 0;
    m_btn[5]->setEnabled(hasInstructor());
    m_toolBox->show();
    m_btn[5]->setEnabled(false);
}

/* Buttons 0..3 pop up the menus (100 * menu + item selects the action), 5..8 act directly. 属性
 * is in the 编辑 menu only while an object is selected. */
void VLCMainWindow::procTitleButtonClicked()
{
    char buf[20] = "";
    QPixmap pix;
    int i;
    for (i = 0; i < 9; i++)
        if (sender() == (QObject*)m_btn[i])
            break;
    if (i < 4) {
        if (!m_menu[i]) {
            m_menu[i] = new QPopupMenu(this);
            m_menu[i]->setFont(font());
            for (int j = 0; strcmp(MENU_TEXTS[i][j], "") != 0; j++) {
                if (i == 1 && j == 1) {
                    m_menu[1]->insertItem(tr(MENU_TEXTS[i][j]), 1);
                    m_menu[1]->setItemChecked(1, !m_toolBox->isHidden());
                } else {
                    sprintf(buf, "menu_%ld_%ld", (long)(i + 1), (long)(j + 1));
                    pix = vlcLoadPixmap(QString(buf));
                    m_menu[i]->insertItem(QIconSet(pix), tr(MENU_TEXTS[i][j]), j);
                }
            }
        }
        if (i == 1) {
            if ((adjust_key > 100 && adjust_key < 300) || adjust_key == 1000
                || adjust_key == 2000 || adjust_key == 3000) {
                if (!m_menu[1]->findItem(2)) {
                    sprintf(buf, "menu_%ld_%ld", 2L, 3L);
                    pix = vlcLoadPixmap(QString(buf));
                    m_menu[1]->insertItem(QIconSet(pix), tr(MENU_TEXTS[1][2]), 2, 2);
                }
            } else {
                if (m_menu[1]->findItem(2))
                    m_menu[1]->removeItem(2);
            }
        }
#ifdef NOAH_HOST_RESIZE
        /* follow the window (the vendor's are for its device place) */
        switch (m_menu[i]->exec(s_menuPos[i] + noahWindowShift(this)) + i * 100) {
#else
        switch (m_menu[i]->exec(s_menuPos[i]) + i * 100) {
#endif
        case 0:   procNew();             break;
        case 1:   procOpen();            break;
        case 2:   procSave();            break;
        case 100: procExperimentSetup(); break;
        case 101: procPartsBox();        break;
        case 102: procObjectAttribute(); break;
        case 103: procBackgroundColor(); break;
        case 200: procVariableEditor();  break;
        case 201: procProgramEditor();   break;
        case 300: procLeechdomEditor();  break;
        case 301: procEquationEditor();  break;
        case 302: procCalculator();      break;
        }
    } else {
        switch (i) {
        case 5: procInstructor();  break;
        case 6: procRunAndPause(); break;
        case 7: procStop();        break;
        case 8: procDelete();      break;
        }
    }
}
