/* vlmmainwindow.cpp -- VLMMainWindow (vendor unit @0x56a5c0..0x57faa0;
 * static initialiser @0x56d5e0, moc code @0x630940). VLE's
 * vlemainwindow.cpp (notes 16) adapted to VLM: eleven title buttons, four
 * menus, the 力学 actions, the run/pause/stop logic, a QString path and the
 * background picture. See vlmmainwindow.h for the layout.
 *
 * One unit: the dispatcher at the end reads s_menuPos, which the static
 * initialiser builds, through local GOT entries, and the class's weak
 * thunks follow procTitleButtonClicked. gcc placed the initialiser
 * mid-unit (@0x56d5e0, after read_qstring_from_file). vlmLoadPixmap, which
 * follows the thunks, is a separate unit (vldeps.cpp, as in VLE).
 */

#include "vlmmainwindow.h"
#ifdef NOAH_HOST_RESIZE
#include <qpe/noahpage.h>
#include <qpe/noahresize.h>
#endif
#include <qpe/noahrootfs.h>
#include "vlmcanvasview.h"
#include "vlmtoolbox.h"
#include "vlmcurvesetup.h"
#include "vlmcurvewnd.h"
#include "vlmvarbcurve.h"
#include "vlmflashdata.h"
#include "vlmelewin.h"
#include "vlmdengshimian.h"
#include "vlmlabsetclass.h"
#include "vlmprogramwnd.h"
#include "vlmvariantwnd.h"
#include "vlmkernel.h"
#include "vlmdraw.h"
#include "vlmcoordscalesetupdlg.h"
#include "vlmbackpixmapset.h"
#include "vlinstructor.h"
#include "vlnmfilebrowser.h"
#include "nk2messagebox.h"
#include "nk2waitdialog.h"
#include "vlcolordialog.h"
#include "vlstorage.h"
#include "nk2skinbutton.h"
#include "mytoolbar.h"        /* the title-button widths */
#include "vldeps.h"           /* vlmLoadPixmap */
#include <qpe/global.h>       /* Global::hideInputMethod */
#include <qpopupmenu.h>
#include <qiconset.h>
#include <qfile.h>
#include <qfileinfo.h>
#include <qapplication.h>
#include <qtimer.h>
#include <qtextcodec.h>
#include <qstringlist.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>           /* getenv */
#include <unistd.h>           /* sync */

/* The model's drawing switches (the 实验设置 dialog sets them). */

extern QString VLM_DEFAULT_DIR;      /* vlfree.cpp */
extern QString FILE_EXTENDED_NAME;   /* vlfree.cpp (".vlm") */

/* 0x6de7f0: the shared save dialog, created by procSave on first use. */
NMSaveFileDialog* m_pSaveFileDlg;

/* The unit's static initialiser @0x56d5e0 builds these. s_nk2pubPath is
 * the copy every NK2 unit gets and is unused here. s_titleSpace is the
 * width of the spacer button (m_btn[4]) between the menu buttons and the
 * rest: four menu buttons, six user buttons, eleven gaps. */
static int s_titleSpace = 320 - SYSTEM_BUTTON_WIDTH * 2 - TITLE_BUTTON_SPACE * 11
                        - MENU_BUTTON_WIDTH * 4 - USER_BUTTON_WIDTH * 6;          /* 0x6de7f8 */
static QPoint s_menuPos[4] = {                                                     /* 0x6de7fc */
    QPoint(0, 26), QPoint(30, 26), QPoint(64, 26), QPoint(98, 26)
};

/* .data.rel.ro 0x6d0fe4 / 0x6d1010: the title buttons' icons and tips. */
static const char* const s_btnIcons[11] = {
    "menu_file", "menu_edit", "menu_liang", "menu_chengxu", "",
    "direct", "blqx", "sjsc", "run", "stop", "del"
};
static const char* const s_btnTips[11] = {
    "", "", "", "", "",
    "\xca\xb5\xd1\xe9\xd6\xb8\xb5\xbc",                   /* 实验指导 */
    "\xb1\xe4\xc1\xbf\xc7\xfa\xcf\xdf",                   /* 变量曲线 */
    "\xca\xb5\xca\xb1\xca\xfd\xbe\xdd\xca\xe4\xb3\xf6",   /* 实时数据输出 */
    "\xd4\xcb\xd0\xd0",                                   /* 运行 */
    "\xcd\xa3\xd6\xb9",                                   /* 停止 */
    "\xc9\xbe\xb3\xfd"                                    /* 删除 */
};

/* The canvas emits adjustObject(key) when the selection changes: 删除
 * (m_btn[10]) is enabled when something other than kind 52 is selected.
 * (VLE's 翻转 button has no counterpart here.) */
void VLMMainWindow::procAdjustObject(int key)
{
    if (key <= 0 || key == 52)
        m_btn[10]->setEnabled(false);
    else
        m_btn[10]->setEnabled(true);
}

#ifdef NOAH_HOST_RESIZE
/* Host resize: the canvas fills the window, except at the vendor's size,
 * where the device shows its top 214 rows (the frame overhangs the
 * screen) and the canvas is that; the tool box stays inside. */
/* The title's menus and buttons (all but the spacer) fit. */
QSize VLMMainWindow::minimumSizeHint() const
{
    return QSize(320 - QMAX(0, s_titleSpace) + 16, 120);    /* + a normal decoration's borders */
}

void VLMMainWindow::resizeEvent(QResizeEvent* e)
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

void VLMMainWindow::procPartsBox()
{
    if (m_toolBox->isHidden())
        m_toolBox->show();
    else
        m_toolBox->hide();
}

/* No gaps when the spacer would be narrower than one gap. */
int VLMMainWindow::GetButtonIntervalWidth(WindowDecorationInterface::Button)
{
    return s_titleSpace < TITLE_BUTTON_SPACE ? 0 : TITLE_BUTTON_SPACE;
}

/* Nobody calls these two, the names are ours. */
void VLMMainWindow::unused1()
{
}

void VLMMainWindow::unused2()
{
}

int VLMMainWindow::GetButtonWidth(WindowDecorationInterface::Button b)
{
#ifdef NOAH_HOST_RESIZE
    /* the spacer keeps the menus at the left at any width */
    if (b == WindowDecorationInterface::ExtraG)
        return QMAX(1, QMAX(TITLE_BUTTON_SPACE, s_titleSpace) + width() - 320);
#endif
    if (b == WindowDecorationInterface::ExtraG)   /* 10: the spacer */
        return s_titleSpace < TITLE_BUTTON_SPACE ? TITLE_BUTTON_SPACE : s_titleSpace;
    return NK2Dialog::GetButtonWidth(b);
}

/* 清除底图 */
void VLMMainWindow::procClearBackgroundPicture()
{
    qDebug("procClearBackgroundPicture()");
    bmp_have = 0;
    m_canvas->setBackgroundPixmap(QPixmap(), (BACKGROUND_PIXMAP_STYLE)2);
}

/* 删除 */
void VLMMainWindow::procDelete()
{
    m_canvas->deleteObject();
}

/* 实时数据输出, 角度, 距离, 辅助点参数, 运动对象参数: the canvas's pick
 * modes 60, 103, 102, 104, 101. */
void VLMMainWindow::procDatumOutput()
{
    qDebug("procDatumOutput()");
    m_canvas->setKey(60, 0, 0);
}

void VLMMainWindow::procAngle()
{
    qDebug("procAngle()");
    m_canvas->setKey(103, 0, 0);
}

void VLMMainWindow::procDistance()
{
    qDebug("procDistance()");
    m_canvas->setKey(102, 0, 0);
}

void VLMMainWindow::procParametersOfAssistantPoint()
{
    qDebug("procParametersOfAssistantPoint()");
    m_canvas->setKey(104, 0, 0);
}

void VLMMainWindow::procParametersOfObject()
{
    qDebug("procParametersOfObject()");
    m_canvas->setKey(101, 0, 0);
}

/* 变量曲线: VLE's procVarbCurve without the "still recording" refusal. */
void VLMMainWindow::procDatumCurve()
{
    qDebug("procDatumCurve()");
    VLMCurveSetup dlg(this);
    if (dlg.exec() == 1) {
        if (!m_curveWnd) {
            m_curveWnd = new VLMCurveWnd(this, 0);
            m_curveWnd->move(160, 0);
            connect(m_canvas, SIGNAL(stepRepaint()),
                    m_curveWnd->m_curve, SLOT(updateWindow()));
        } else {
            m_curveWnd->m_curve->loadSetting();
            m_curveWnd->m_curve->updateWindow();
        }
        m_curveWnd->show();
    }
}

void VLMMainWindow::procProgramEditor()
{
    qDebug("procProgramEditor()");
    if (VLMProgramWnd::edit(0, this) == 1) {
        m_canvas->m_modified = 1;
        m_canvas->redrawAll();
    }
}

void VLMMainWindow::procVariableEditor()
{
    qDebug("procVariableEditor()");
    VLMVariantWnd::show(this);
    m_canvas->m_modified = 1;
    m_canvas->redrawAll();
}

/* 闪照实验数据 */
void VLMMainWindow::procFlashExperimentDatum()
{
    qDebug("procFlashExperimentDatum()");
    VLMFlashData dlg(this);
    dlg.exec();
}

/* 绘制电场线 */
void VLMMainWindow::procElectricPowerLine()
{
    vlmEleWin dlg(this, 0, true, 1, false);
    if (dlg.exec(false) == 1)
        m_canvas->drawElectricPowerLine();
}

/* 绘制等势面 */
void VLMMainWindow::procEqualForceFace()
{
    vlmDengShiMian dlg(this, 0, true, 1, false);
    if (dlg.exec(false) == 1)
        m_canvas->drawEqualForceFace();
}

void VLMMainWindow::procBackgroundColor()
{
    vlColorDialog dlg(m_canvas->backgroundColor(), this, 0);
    if (dlg.exec() == 1)
        m_canvas->setBackgroundColor(dlg.getColor());
}

void VLMMainWindow::procObjectAttribute()
{
    m_canvas->procObjectAttribute();
}

/* 实验设置: the result is ignored; the canvas is always redrawn. */
void VLMMainWindow::procExperimentSetup()
{
    vlmLabSetClass dlg(this, 0, true, 1, false);
    dlg.exec();
    qDebug("setup:%d,%d,%d,%d", draw_line, draw_sub_line, draw_xi_sub_line,
           draw_line_color);
    m_canvas->redrawAll();
}

void VLMMainWindow::procToolBoxShowOrHide()
{
    if (m_menu[1])
        m_menu[1]->setItemChecked(2, !m_toolBox->isHidden());
}

void VLMMainWindow::keyPressEvent(QKeyEvent* e)
{
    if (!e)
        return;
    if (e->key() == Key_Escape || e->key() == Key_Return)
        close(false);
    else
        NK2Dialog::keyPressEvent(e);
}

void write_qstring_to_file(FILE* f, QString& s)
{
    QCString c = QTextCodec::codecForName("GBK")->fromUnicode(s);
    const char* p = c.data();
    int len = strlen(p);
    fwrite(&len, 4, 1, f);
    fwrite(p, 1, len, f);
}

void write_qstringlist_to_file(FILE* f, QStringList& list)
{
    int n = list.count();
    fwrite(&n, 4, 1, f);
    for (int i = 0; i < n; i++)
        write_qstring_to_file(f, list[i]);
}

VLMMainWindow::~VLMMainWindow()
{
    int i;
    for (i = 0; i < 4; i++) {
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
    if (m_unused296) {
        delete m_unused296;
        m_unused296 = 0;
    }
    if (m_storage) {
        delete m_storage;
        m_storage = 0;
    }
}

void VLMMainWindow::initTitleWidgets()
{
    for (int j = 0; j < 4; j++)
        m_menu[j] = 0;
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
                                     vlmLoadPixmap(normal),
                                     vlmLoadPixmap(clicked),
                                     vlmLoadPixmap(gray),
                                     tr(s_btnTips[i]));
        connect(m_btn[i], SIGNAL(clicked()),
                this, SLOT(procTitleButtonClicked()));
    }
    m_btn[9]->setEnabled(false);    /* 停止 */
    m_btn[5]->setEnabled(false);    /* 实验指导, until a package is open */
}

void VLMMainWindow::initUI()
{
    m_storage = 0;
    m_paused = false;
    m_curveWnd = 0;
    QFont f(font());
    f.setPointSize(12);
    setFont(f);
    initTitleWidgets();
    setFixedSize(320, 240);
    m_unused296 = 0;
    m_canvas = new VLMCanvasView(this, 0, 0);
    m_toolBox = new VLMToolBox(this, 0);
    m_canvas->move(0, 0);
    connect(m_canvas, SIGNAL(adjustObject(int)), this, SLOT(procAdjustObject(int)));
    procAdjustObject(0);
    connect(m_canvas, SIGNAL(stoped()), this, SLOT(procStop()));
    connect(m_canvas, SIGNAL(paused()), this, SLOT(procPlayAndPause()));
    m_toolBox->move(0, 0);
    connect(m_toolBox, SIGNAL(showOrHide()), this, SLOT(procToolBoxShowOrHide()));
    connect(m_toolBox, SIGNAL(setKey(int, int, int)), m_canvas, SLOT(setKey(int, int, int)));
#ifdef NOAH_HOST_RESIZE
    /* opens at the start window's size; the layout: resizeEvent */
    new NoahPage(this, minimumSizeHint());
#endif
}

/* Both constructors pass the literal name "mainwindow", not their name
 * argument (vendor quirk, as VLE). The path constructor loads the file
 * 100 ms later; it does not check path for null. */
VLMMainWindow::VLMMainWindow(const char* path, QWidget* parent, const char*)
    : NK2Dialog(parent, "mainwindow", 9, true, 0)
{
    m_path = QTextCodec::codecForName("GBK")->toUnicode(path);
    initUI();
    QTimer::singleShot(100, this, SLOT(procDirectLoadFile()));
}

VLMMainWindow::VLMMainWindow(QWidget* parent, const char*)
    : NK2Dialog(parent, "mainwindow", 9, true, 0)
{
    m_path = "";
    initUI();
}

/* The in-memory form of read_qstring_from_file: reads at data + *pos
 * and advances *pos. Neither checks len against the buffer (vendor). */
void read_qstring_from_array(char* data, int* pos, QString& s)
{
    int len = 0;
    char buf[2000];
    memcpy(&len, data + *pos, 4);
    *pos += 4;
    memcpy(buf, data + *pos, len);
    *pos += len;
    buf[len] = 0;
    s = QTextCodec::codecForName("GBK")->toUnicode(buf);
}

void read_qstring_from_file(FILE* f, QString& s)
{
    int len = 0;
    char buf[2000];
    fread(&len, 4, 1, f);
    fread(buf, 1, len, f);
    buf[len] = 0;
    s = QTextCodec::codecForName("GBK")->toUnicode(buf);
}

/* .data 0x6da420: rows 文件, 编辑, 力学, 程序; each ended by "". */
const char* VLMMainWindow::MENU_TEXTS[4][9] = {
    { "\xd0\xc2\xbd\xa8",                                   /* 新建 */
      "\xb4\xf2\xbf\xaa",                                   /* 打开 */
      "\xb1\xa3\xb4\xe6",                                   /* 保存 */
      "" },
    { "\xca\xb5\xd1\xe9\xc9\xe8\xd6\xc3",                   /* 实验设置 */
      "\xb6\xd4\xcf\xf3\xca\xf4\xd0\xd4",                   /* 对象属性 */
      "\xc6\xf7\xbc\xfe\xcf\xe4",                           /* 器件箱 */
      "\xc9\xe8\xd6\xc3\xb5\xd7\xc9\xab",                   /* 设置底色 */
      "\xc9\xe8\xd6\xc3\xb5\xd7\xcd\xbc",                   /* 设置底图 */
      "\xc7\xe5\xb3\xfd\xb5\xd7\xcd\xbc",                   /* 清除底图 */
      "\xbb\xe6\xd6\xc6\xb5\xc8\xca\xc6\xc3\xe6",           /* 绘制等势面 */
      "\xbb\xe6\xd6\xc6\xb5\xe7\xb3\xa1\xcf\xdf",           /* 绘制电场线 */
      "" },
    { "\xd4\xcb\xb6\xaf\xb6\xd4\xcf\xf3\xb2\xce\xca\xfd",   /* 运动对象参数 */
      "\xb8\xa8\xd6\xfa\xb5\xe3\xb2\xce\xca\xfd",           /* 辅助点参数 */
      "\xbe\xe0\xc0\xeb",                                   /* 距离 */
      "\xbd\xc7\xb6\xc8",                                   /* 角度 */
      "\xc9\xc1\xd5\xd5\xca\xb5\xd1\xe9\xca\xfd\xbe\xdd",   /* 闪照实验数据 */
      "" },
    { "\xb1\xe4\xc1\xbf\xb1\xe0\xbc\xad\xc6\xf7",           /* 变量编辑器 */
      "\xb3\xcc\xd0\xf2\xb1\xe0\xbc\xad\xc6\xf7",           /* 程序编辑器 */
      "" }
};

/* @0x56d99c. Nobody calls it, the name is ours: the list form of read_qstring_from_file. */
void read_qstringlist_from_file(FILE* f, QStringList& list)
{
    list.clear();
    int n;                                  // vendor: not set when the file ends here
#ifndef __mips__
    n = 0;
#endif
    QString s;
    fread(&n, 4, 1, f);
    for (int i = 0; i < n; i++) {
        read_qstring_from_file(f, s);
        list.append(s);
    }
}

/* 设置底图: the dialog's style is kept in bmp_have (0 = no picture). */
void VLMMainWindow::procAddBackgroundPicture()
{
    qDebug("procAddBackgroundPicture()");
    QString name;
    vlmBackPixmapSet dlg(this, 0);
    if (dlg.exec() == 1) {
        name = dlg.getFileName();
        int type = dlg.getType();
        QPixmap pm = vlmLoadPixmap(name);
        bmp_have = type;
        m_canvas->setBackgroundPixmap(pm, (BACKGROUND_PIXMAP_STYLE)type);
    }
}

/* 运行 shows "run" while stopped or paused, "pause" while running. */
void VLMMainWindow::setRunAndPauseButtonIcon(bool run)
{
    QString name("run");
    QString tip = tr("\xd4\xcb\xd0\xd0");          /* 运行 */
    if (!run) {
        name = "pause";
        tip = tr("\xd4\xdd\xcd\xa3");              /* 暂停 */
    }
    QString normal(name);
    QString clicked(name);
    QString gray(name);
    if (!normal.isEmpty()) {
        clicked += QString("_clk");
        gray += QString("_gry");
    }
    m_btn[8]->setIconSet(vlmLoadPixmap(normal), vlmLoadPixmap(clicked),
                         vlmLoadPixmap(gray));
    m_btn[8]->setText(tip);
}

void VLMMainWindow::pause()
{
    if (start_key) {
        if (!m_paused) {
            m_paused = true;
            setRunAndPauseButtonIcon(true);
            m_canvas->pause();
        }
    }
}

/* VLE's procSave, with the writing moved into save(). Vendor quirks kept
 * (as VLE): the overwrite question is only asked when ".vlm" had to be
 * added. */
int VLMMainWindow::procSave()
{
    qDebug("procSave");
    createDefautDir();
    if (!m_pSaveFileDlg) {
        m_pSaveFileDlg = new NMSaveFileDialog(0, 0, true, 0);
        m_pSaveFileDlg->setDir(VLM_DEFAULT_DIR);
    }
    m_pSaveFileDlg->reparent(this, WType_Modal, QPoint(0, 0), false);
    m_pSaveFileDlg->setDir(m_pSaveFileDlg->cd());
    m_pSaveFileDlg->setNameFilter("*" + FILE_EXTENDED_NAME);
    m_pSaveFileDlg->changeCaption(tr("\xb1\xa3\xb4\xe6\xca\xb5\xd1\xe9"));   /* 保存实验 */
    m_pSaveFileDlg->setFixedSize(320, 214);
    m_pSaveFileDlg->move(0, 0);
    if (m_pSaveFileDlg->exec(false) != 1) {
        m_pSaveFileDlg->reparent(0, WType_Modal, QPoint(0, 0), false);
        return false;
    }
    Global::hideInputMethod();
    qApp->processEvents();
    QString name = m_pSaveFileDlg->GetSaveFileName();
    if (name.right(4) != FILE_EXTENDED_NAME) {
        name += FILE_EXTENDED_NAME;
        QFile f(name);
        if (f.exists()) {
            qApp->processEvents();
            if (NK2MessageBox::information(this, QString(""),
                    tr("\xce\xc4\xbc\xfe\xd2\xd1\xb4\xe6\xd4\xda\xa3\xac\xca\xc7\xb7\xf1\xd2\xaa\xcc\xe6\xbb\xbb\xcf\xd6\xd3\xd0\xce\xc4\xbc\xfe?"),
                                                 /* 文件已存在，是否要替换现有文件? */
                    tr("\xca\xc7"), tr("\xb7\xf1"),   /* 是 / 否 */
                    QString::null, 0, -1) != 0) {
                m_pSaveFileDlg->reparent(0, WType_Modal, QPoint(0, 0), false);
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
    int r = save(QTextCodec::codecForName("GBK")->fromUnicode(name).data());
    if (r)
        addRecentItemToList(QString(name), QString(""), QString(""));
    wait->stop();
    delete wait;
    m_canvas->m_modified = 0;
    m_pSaveFileDlg->reparent(0, WType_Modal, QPoint(0, 0), false);
    return r;
}

/* true = go on (saved, or 否); false = 取消 or the save failed. */
int VLMMainWindow::saveCurrentFile()
{
    int ok = 1;
    if (m_canvas->m_modified != 0) {
        int r = NK2MessageBox::information(this, QString(""),
                tr("\xc4\xfa\xca\xc7\xb7\xf1\xb1\xa3\xb4\xe6\xb5\xb1\xc7\xb0\xb5\xc4\xca\xb5\xd1\xe9?"),
                                                        /* 您是否保存当前的实验? */
                tr("\xca\xc7"), tr("\xb7\xf1"), tr("\xc8\xa1\xcf\xfb"),   /* 是 / 否 / 取消 */
                0, -1);
        if (r == 0)
            ok = procSave();
        else
            ok = r == 1;
    }
    return ok;
}

/* 打开: the file is loaded 50 ms later by procDirectLoadFile. */
void VLMMainWindow::procOpen()
{
    qDebug("procOpen");
    if (!saveCurrentFile())
        return;
    createDefautDir();
    NMFileBrowser fb(this, 0, true, 0);
    fb.setFixedSize(320, 214);
    fb.move(0, 0);
    fb.setMultiSelection(false);
    fb.changeCaption(tr("\xb4\xf2\xbf\xaa\xca\xb5\xd1\xe9"));   /* 打开实验 */
    fb.setDir(VLM_DEFAULT_DIR);
    fb.setNameFilter("*" + FILE_EXTENDED_NAME);
    if (fb.exec(false) == 1) {
        if (m_curveWnd) {
            delete m_curveWnd;
            m_curveWnd = 0;
        }
        qApp->processEvents();
        QString path = ((NMFileItem*)fb.selectedItem())->getFilePath();
        m_canvas->newProject();
        m_path = path;
        addRecentItemToList(QString(path), QString(""), QString(""));
        QTimer::singleShot(50, this, SLOT(procDirectLoadFile()));
    }
}

/* 新建: asks for the coordinate scale, then sets PHY_S from ENLARGE. */
void VLMMainWindow::procNew()
{
    qDebug("procNew");
    if (!saveCurrentFile())
        return;
    deal_new_all();
    if (m_curveWnd) {
        delete m_curveWnd;
        m_curveWnd = 0;
    }
    VLMCoordScaleSetupDlg* dlg = new VLMCoordScaleSetupDlg(0);
    dlg->exec();
    double scale = dlg->scale();
    qDebug("CoordScale: %f", scale);
    delete dlg;
    m_canvas->setCoordScale(scale);
    m_canvas->newProject();
    if (ENLARGE <= 1000.0)
        PHY_S = ENLARGE / 50.0;
    else if (ENLARGE > 1000.0)
        PHY_S = ENLARGE / 50000.0;
    if (m_storage) {
        delete m_storage;
        m_storage = 0;
    }
    m_canvas->m_modified = 0;
    m_toolBox->show();
    m_path = "";
    m_btn[5]->setEnabled(false);
}

/* 保存: the experiment as text-headed binary data (format 7, the order
 * load() reads), then the resources: the picture of each object that has
 * its own, and the background. true when both parts and the container are
 * written. */
int VLMMainWindow::save(const char* path)
{
    if (!path) {
        NK2MessageBox::message("", tr("\xba\xaf\xca\xfd\xb2\xce\xca\xfd\xb4\xed\xce\xf3"), QString::null, 0, 0);   /* 函数参数错误 */
        return false;
    }
    if (!m_storage)
        m_storage = new VLStorage;
    m_storage->m_version = 0;
    char tmp[256] = "/tmp/vlm/tmpfile.bin";
    FILE* fp = fopen(NOAH_PATH_C( tmp ), "wb");
    if (!fp) {
        NK2MessageBox::message("", tr("\xb2\xd9\xd7\xf7\xce\xc4\xbc\xfe\xca\xa7\xb0\xdc"), QString::null, 0, 0);   /* 操作文件失败 */
        return false;
    }
    int n, cnt, i, k, size;
    for (n = 0; n < 100; n++) {
        if (zhu_shi[n].i40 == 0)
            break;
    }
    myallcx.num = n + 1;
    char head[12];
    sprintf(head, "%f", 7.0);
    fwrite(head, 1, 10, fp);
    fwrite(&pass_p, sizeof(int), 1, fp);
    fwrite(&CENTRX, sizeof(int), 1, fp);
    fwrite(&ENLARGE, sizeof(double), 1, fp);
    fwrite(&PHY_S, sizeof(double), 1, fp);
    fwrite(&CENTRY, sizeof(int), 1, fp);
    fwrite(&text_out_bit, sizeof(int), 1, fp);
    fwrite(&draw_line, sizeof(char), 1, fp);
    fwrite(&draw_sub_line, sizeof(char), 1, fp);
    fwrite(&draw_xi_sub_line, sizeof(char), 1, fp);
    fwrite(&draw_line_color, sizeof(int), 1, fp);
    fwrite(&draw_width, sizeof(int), 1, fp);
    fwrite(&gndcolor, sizeof(unsigned int), 1, fp);
    fwrite(&vector_v_bili, sizeof(double), 1, fp);
    fwrite(&vector_a_bili, sizeof(double), 1, fp);
    fwrite(&vector_v_color, sizeof(int), 1, fp);
    fwrite(&vector_a_color, sizeof(int), 1, fp);
    fwrite(&vector_f_bili, sizeof(double), 1, fp);
    fwrite(&vectot_f0_color, sizeof(int), 1, fp);
    fwrite(&vectot_fh_color, sizeof(int), 1, fp);
    fwrite(&vectot_g_color, sizeof(int), 1, fp);
    fwrite(&vectot_kulun_color, sizeof(int), 1, fp);
    fwrite(&vectot_wanyouyinli_color, sizeof(int), 1, fp);
    fwrite(&vectot_luolunzi_color, sizeof(int), 1, fp);
    fwrite(&vectot_zunili_color, sizeof(int), 1, fp);
    fwrite(&vectot_tanli_color, sizeof(int), 1, fp);
    fwrite(&vectot_zhichili_color, sizeof(int), 1, fp);
    fwrite(&vectot_mocali_color, sizeof(int), 1, fp);
    fwrite(&vectot_layali_color, sizeof(int), 1, fp);
    fwrite(&STOP_T, sizeof(double), 1, fp);
    fwrite(&PHY_GG, sizeof(double), 1, fp);
    fwrite(&G_N, sizeof(double), 1, fp);
    fwrite(&E_K, sizeof(double), 1, fp);
    fwrite(&PHY_C, sizeof(double), 1, fp);
    fwrite(&EARTH_G, sizeof(char), 1, fp);
    fwrite(&EACH_NEWTON, sizeof(char), 1, fp);
    fwrite(&EACH_E, sizeof(char), 1, fp);
    fwrite(&RELATIVITY, sizeof(char), 1, fp);
    fwrite(&BUMP, sizeof(char), 1, fp);
    fwrite(&DATA_OUT, sizeof(int), 1, fp);

    for (n = 0; n < 20; n++) {
        if (ZZ_name[n] == "")
            break;
    }
    fwrite(&n, sizeof(int), 1, fp);
    fwrite(ZZ, sizeof(double), n * 7, fp);
    fwrite(&zz_no, sizeof(int), 1, fp);
    for (n = 0; n < 20; n++) {
        if (MMM_name[n] == "")
            break;
    }
    fwrite(&n, sizeof(int), 1, fp);
    fwrite(MMM, sizeof(double), n * 3, fp);
    fwrite(&MMM_no, sizeof(int), 1, fp);
    for (n = 0; n < 20; n++) {
        if (EE_name[n] == "")
            break;
    }
    fwrite(&n, sizeof(int), 1, fp);
    fwrite(EE, sizeof(double), n * 3, fp);
    fwrite(&ee_no, sizeof(int), 1, fp);
    for (n = 0; n < 20; n++) {
        if (EA_name[n] == "")
            break;
    }
    fwrite(&n, sizeof(int), 1, fp);
    fwrite(EA, sizeof(double), n * 6, fp);
    fwrite(&ea_no, sizeof(int), 1, fp);
    for (n = 0; n < 20; n++) {
        if (BA_name[n] == "")
            break;
    }
    fwrite(&n, sizeof(int), 1, fp);
    fwrite(BA, sizeof(double), n * 6, fp);
    fwrite(&ba_no, sizeof(int), 1, fp);
    for (n = 0; n < 20; n++) {
        if (TH_name[n] == "")
            break;
    }
    fwrite(&n, sizeof(int), 1, fp);
    fwrite(TH, sizeof(double), n * 6, fp);
    fwrite(&th_no, sizeof(int), 1, fp);
    for (n = 0; n < 20; n++) {
        if (E_TH_name[n] == "")
            break;
    }
    fwrite(&n, sizeof(int), 1, fp);
    fwrite(E_TH, sizeof(double), n * 5, fp);
    fwrite(&e_th_no, sizeof(int), 1, fp);
    for (n = 0; n < 20; n++) {
        if (TB_name[n] == "")
            break;
    }
    fwrite(&n, sizeof(int), 1, fp);
    fwrite(TB, sizeof(double), n * 11, fp);
    fwrite(&tb_no, sizeof(int), 1, fp);
    for (n = 0; n < 20; n++) {
        if (CT_name[n] == "")
            break;
    }
    fwrite(&n, sizeof(int), 1, fp);
    fwrite(CT, sizeof(double), n * 7, fp);
    fwrite(&ct_no, sizeof(int), 1, fp);
    for (n = 0; n < 20; n++) {
        if (SH_name[n] == "")
            break;
    }
    fwrite(&n, sizeof(int), 1, fp);
    fwrite(SH, sizeof(double), n * 6, fp);
    fwrite(&sh_no, sizeof(int), 1, fp);
    /* the hanging ropes' pulley tables, one per rope row */
    for (i = 0; i < n; i++) {
        fwrite(sh_ding[i].i0, sizeof(int), 100, fp);
        fwrite(&sh_ding[i].i400, sizeof(int), 1, fp);
        fwrite(&sh_ding[i].d408, sizeof(double), 1, fp);
        fwrite(sh_ding[i].d416, sizeof(double), 20, fp);
        fwrite(sh_ding[i].d576, sizeof(double), 20, fp);
        fwrite(&sh_ding[i].d736, sizeof(double), 1, fp);
        fwrite(sh_ding[i].d744, sizeof(double), 20, fp);
        fwrite(sh_ding[i].d904, sizeof(double), 20, fp);
        fwrite(sh_ding[i].d1064, sizeof(double), 100, fp);
    }
    for (n = 0; n < 20; n++) {
        if (E_SH_name[n] == "")
            break;
    }
    fwrite(&n, sizeof(int), 1, fp);
    fwrite(E_SH, sizeof(double), n * 5, fp);
    fwrite(&e_sh_no, sizeof(int), 1, fp);
    for (i = 0; i < n; i++) {
        fwrite(e_sh_hua_lun[i].i0, sizeof(int), 20, fp);
        fwrite(&e_sh_hua_lun[i].i80, sizeof(int), 1, fp);
        fwrite(&e_sh_hua_lun[i].i84, sizeof(int), 1, fp);
        fwrite(&e_sh_hua_lun[i].i88, sizeof(int), 1, fp);
        fwrite(&e_sh_hua_lun[i].i92, sizeof(int), 1, fp);
        fwrite(&e_sh_hua_lun[i].d96, sizeof(double), 1, fp);
        fwrite(&e_sh_hua_lun[i].d104, sizeof(double), 1, fp);
        fwrite(&e_sh_hua_lun[i].d112, sizeof(double), 1, fp);
    }
    for (n = 0; n < 20; n++) {
        if (GAN_name[n] == "")
            break;
    }
    fwrite(&n, sizeof(int), 1, fp);
    fwrite(GAN, sizeof(double), n * 6, fp);
    fwrite(&gan_no, sizeof(int), 1, fp);
    for (n = 0; n < 20; n++) {
        if (E_GAN_name[n] == "")
            break;
    }
    fwrite(&n, sizeof(int), 1, fp);
    fwrite(E_GAN, sizeof(double), n * 5, fp);
    fwrite(&e_gan_no, sizeof(int), 1, fp);

    for (n = 0; n < 100; n++) {
        if (du_liang[n].i0 == 0)
            break;
    }
    fwrite(&n, sizeof(int), 1, fp);
    for (i = 0; i < n; i++) {
        fwrite(&du_liang[i].i0, sizeof(int), 1, fp);
        fwrite(&du_liang[i].i4, sizeof(int), 1, fp);
        fwrite(&du_liang[i].i8, sizeof(int), 1, fp);
        fwrite(&du_liang[i].i12, sizeof(int), 1, fp);
        fwrite(&du_liang[i].i16, sizeof(int), 1, fp);
        fwrite(&du_liang[i].i20, sizeof(int), 1, fp);
        fwrite(&du_liang[i].i24, sizeof(int), 1, fp);
        fwrite(&du_liang[i].d32, sizeof(double), 1, fp);
        fwrite(&du_liang[i].i40, sizeof(int), 1, fp);
        fwrite(&du_liang[i].i44, sizeof(int), 1, fp);
        fwrite(&du_liang[i].i48, sizeof(int), 1, fp);
        fwrite(&du_liang[i].i52, sizeof(int), 1, fp);
        fwrite(&du_liang[i].i56, sizeof(int), 1, fp);
        fwrite(&du_liang[i].i60, sizeof(int), 1, fp);
        write_qstring_to_file(fp, du_liang[i].s64);
        write_qstring_to_file(fp, du_liang[i].s68);
        write_qstring_to_file(fp, du_liang[i].s72);
        write_qstring_to_file(fp, du_liang[i].s76);
        write_qstring_to_file(fp, du_liang[i].s80);
        write_qstring_to_file(fp, du_liang[i].s84);
    }
    for (n = 0; n < 100; n++) {
        if (zhu_shi_s[n].i0 == 0)
            break;
    }
    fwrite(&n, sizeof(int), 1, fp);
    for (i = 0; i < n; i++) {
        fwrite(&zhu_shi_s[i].i0, sizeof(int), 1, fp);
        fwrite(&zhu_shi_s[i].i4, sizeof(int), 1, fp);
        fwrite(&zhu_shi_s[i].i8, sizeof(int), 1, fp);
        fwrite(&zhu_shi_s[i].i12, sizeof(int), 1, fp);
        fwrite(&zhu_shi_s[i].i16, sizeof(int), 1, fp);
        write_qstring_to_file(fp, zhu_shi_s[i].s20);
        fwrite(&zhu_shi_s[i].i24, sizeof(int), 1, fp);
        fwrite(&zhu_shi_s[i].i28, sizeof(int), 1, fp);
        write_qstring_to_file(fp, zhu_shi_s[i].s32);
        fwrite(&zhu_shi_s[i].i36, sizeof(int), 1, fp);
        write_qstring_to_file(fp, zhu_shi_s[i].s40);
        write_qstring_to_file(fp, zhu_shi_s[i].s44);
        write_qstringlist_to_file(fp, zhu_shi_s[i].l48);
        write_qstring_to_file(fp, zhu_shi_s[i].s52);
    }
    fwrite(&zhu_shi_s_no, sizeof(int), 1, fp);

    for (n = 0; n < 50; n++) {
        if (s_obj[n].i0 == 0)
            break;
    }
    fwrite(&n, sizeof(int), 1, fp);
    for (i = 0; i < n; i++) {
        fwrite(&s_obj[i].i0, sizeof(int), 1, fp);
        fwrite(&s_obj[i].d8, sizeof(double), 1, fp);
        fwrite(&s_obj[i].d16, sizeof(double), 1, fp);
        fwrite(&s_obj[i].d24, sizeof(double), 1, fp);
        fwrite(&s_obj[i].d32, sizeof(double), 1, fp);
        fwrite(&s_obj[i].d40, sizeof(double), 1, fp);
        fwrite(&s_obj[i].d48, sizeof(double), 1, fp);
        fwrite(&s_obj[i].d56, sizeof(double), 1, fp);
        fwrite(&s_obj[i].d64, sizeof(double), 1, fp);
        fwrite(&s_obj[i].i72, sizeof(int), 1, fp);
        fwrite(&s_obj[i].i76, sizeof(int), 1, fp);
        fwrite(&s_obj[i].i80, sizeof(int), 1, fp);
        fwrite(&s_obj[i].i84, sizeof(int), 1, fp);
        fwrite(&s_obj[i].i88, sizeof(int), 1, fp);
        fwrite(&s_obj[i].i92, sizeof(int), 1, fp);
        fwrite(&s_obj[i].d96, sizeof(double), 1, fp);
        fwrite(&s_obj[i].d104, sizeof(double), 1, fp);
        fwrite(&s_obj[i].i112, sizeof(int), 1, fp);
        fwrite(&s_obj[i].i116, sizeof(int), 1, fp);
        fwrite(&s_obj[i].i120, sizeof(int), 1, fp);
        fwrite(&s_obj[i].d128, sizeof(double), 1, fp);
        fwrite(&s_obj[i].d136, sizeof(double), 1, fp);
        fwrite(&s_obj[i].d144, sizeof(double), 1, fp);
        fwrite(&s_obj[i].d152, sizeof(double), 1, fp);
        fwrite(&s_obj[i].d160, sizeof(double), 1, fp);
        fwrite(&s_obj[i].d168, sizeof(double), 1, fp);
        fwrite(&s_obj[i].d176, sizeof(double), 1, fp);
        fwrite(&s_obj[i].d184, sizeof(double), 1, fp);
        fwrite(&s_obj[i].d192, sizeof(double), 1, fp);
        fwrite(&s_obj[i].d200, sizeof(double), 1, fp);
        fwrite(&s_obj[i].d208, sizeof(double), 1, fp);
        fwrite(&s_obj[i].d216, sizeof(double), 1, fp);
        fwrite(&s_obj[i].d224, sizeof(double), 1, fp);
        fwrite(&s_obj[i].d232, sizeof(double), 1, fp);
        fwrite(&s_obj[i].d240, sizeof(double), 1, fp);
        fwrite(&s_obj[i].d248, sizeof(double), 1, fp);
        fwrite(&s_obj[i].d256, sizeof(double), 1, fp);
        fwrite(&s_obj[i].d264, sizeof(double), 1, fp);
        fwrite(&s_obj[i].d272, sizeof(double), 1, fp);
        fwrite(&s_obj[i].d280, sizeof(double), 1, fp);
        fwrite(&s_obj[i].d288, sizeof(double), 1, fp);
        fwrite(&s_obj[i].d296, sizeof(double), 1, fp);
        fwrite(&s_obj[i].d304, sizeof(double), 1, fp);
        fwrite(&s_obj[i].d312, sizeof(double), 1, fp);
        fwrite(&s_obj[i].d320, sizeof(double), 1, fp);
        fwrite(&s_obj[i].d328, sizeof(double), 1, fp);
        fwrite(&s_obj[i].d336, sizeof(double), 1, fp);
        fwrite(&s_obj[i].c344, sizeof(char), 1, fp);
        fwrite(&s_obj[i].i348, sizeof(int), 1, fp);
        fwrite(&s_obj[i].i352, sizeof(int), 1, fp);
        fwrite(&s_obj[i].i356, sizeof(int), 1, fp);
        fwrite(&s_obj[i].i360, sizeof(int), 1, fp);
        fwrite(s_obj[i].i364, sizeof(int), 3, fp);
        fwrite(&s_obj[i].i376, sizeof(int), 1, fp);
        fwrite(&s_obj[i].i380, sizeof(int), 1, fp);
        fwrite(&s_obj[i].i384, sizeof(int), 1, fp);
        fwrite(&s_obj[i].i388, sizeof(int), 1, fp);
        fwrite(&s_obj[i].i392, sizeof(int), 1, fp);
        fwrite(&s_obj[i].i396, sizeof(int), 1, fp);
        fwrite(&s_obj[i].i400, sizeof(int), 1, fp);
        fwrite(&s_obj[i].i404, sizeof(int), 1, fp);
        fwrite(&s_obj[i].i408, sizeof(int), 1, fp);
        fwrite(&s_obj[i].c412, sizeof(char), 1, fp);
        fwrite(&s_obj[i].d416, sizeof(double), 1, fp);
        fwrite(&s_obj[i].d424, sizeof(double), 1, fp);
        fwrite(&s_obj[i].c432, sizeof(char), 1, fp);
        fwrite(&s_obj[i].c433, sizeof(char), 1, fp);
        fwrite(&s_obj[i].c434, sizeof(char), 1, fp);
        fwrite(&s_obj[i].c435, sizeof(char), 1, fp);
        fwrite(&s_obj[i].c436, sizeof(char), 1, fp);
        fwrite(&s_obj[i].c437, sizeof(char), 1, fp);
        fwrite(&s_obj[i].c438, sizeof(char), 1, fp);
        fwrite(&s_obj[i].c439, sizeof(char), 1, fp);
        fwrite(&s_obj[i].c440, sizeof(char), 1, fp);
        fwrite(&s_obj[i].c441, sizeof(char), 1, fp);
        fwrite(&s_obj[i].c442, sizeof(char), 1, fp);
        fwrite(&s_obj[i].c443, sizeof(char), 1, fp);
        fwrite(&s_obj[i].c444, sizeof(char), 1, fp);
        fwrite(&s_obj[i].c445, sizeof(char), 1, fp);
        fwrite(&s_obj[i].c446, sizeof(char), 1, fp);
        fwrite(&s_obj[i].c447, sizeof(char), 1, fp);
        fwrite(&s_obj[i].c448, sizeof(char), 1, fp);
        fwrite(&s_obj[i].c449, sizeof(char), 1, fp);
        fwrite(&s_obj[i].c450, sizeof(char), 1, fp);
        fwrite(&s_obj[i].c451, sizeof(char), 1, fp);
        fwrite(&s_obj[i].c452, sizeof(char), 1, fp);
        fwrite(&s_obj[i].c453, sizeof(char), 1, fp);
        fwrite(&s_obj[i].c454, sizeof(char), 1, fp);
        fwrite(&s_obj[i].c455, sizeof(char), 1, fp);
        fwrite(&s_obj[i].c456, sizeof(char), 1, fp);
        fwrite(&s_obj[i].c457, sizeof(char), 1, fp);
        fwrite(&s_obj[i].c458, sizeof(char), 1, fp);
        fwrite(&s_obj[i].c459, sizeof(char), 1, fp);
        fwrite(&s_obj[i].c460, sizeof(char), 1, fp);
        fwrite(&s_obj[i].c461, sizeof(char), 1, fp);
        fwrite(&s_obj[i].c462, sizeof(char), 1, fp);
        fwrite(&s_obj[i].c463, sizeof(char), 1, fp);
        fwrite(&s_obj[i].c464, sizeof(char), 1, fp);
        fwrite(&s_obj[i].c465, sizeof(char), 1, fp);
        fwrite(&s_obj[i].c466, sizeof(char), 1, fp);
        fwrite(&s_obj[i].c467, sizeof(char), 1, fp);
        fwrite(&s_obj[i].c468, sizeof(char), 1, fp);
        fwrite(&s_obj[i].c469, sizeof(char), 1, fp);
        fwrite(&s_obj[i].c470, sizeof(char), 1, fp);
        fwrite(&s_obj[i].c471, sizeof(char), 1, fp);
        fwrite(&s_obj[i].c472, sizeof(char), 1, fp);
        fwrite(&s_obj[i].c473, sizeof(char), 1, fp);
        fwrite(&s_obj[i].c474, sizeof(char), 1, fp);
        fwrite(&s_obj[i].c475, sizeof(char), 1, fp);
        fwrite(&s_obj[i].c476, sizeof(char), 1, fp);
        write_qstring_to_file(fp, s_obj[i].s480);
        write_qstring_to_file(fp, s_obj[i].s484);
    }
    fwrite(&s_obj_no, sizeof(int), 1, fp);

    for (n = 0; n < 100; n++) {
        if (gu_ding_dian[n].i0 == 0)
            break;
    }
    fwrite(&n, sizeof(int), 1, fp);
    for (i = 0; i < n; i++) {
        fwrite(&gu_ding_dian[i].i0, sizeof(int), 1, fp);
        fwrite(&gu_ding_dian[i].d8, sizeof(double), 1, fp);
        fwrite(&gu_ding_dian[i].d16, sizeof(double), 1, fp);
        fwrite(&gu_ding_dian[i].i24, sizeof(int), 1, fp);
        fwrite(&gu_ding_dian[i].i28, sizeof(int), 1, fp);
        fwrite(&gu_ding_dian[i].d32, sizeof(double), 1, fp);
        fwrite(&gu_ding_dian[i].i40, sizeof(int), 1, fp);
        fwrite(&gu_ding_dian[i].i44, sizeof(int), 1, fp);
        fwrite(&gu_ding_dian[i].i48, sizeof(int), 1, fp);
        fwrite(&gu_ding_dian[i].i52, sizeof(int), 1, fp);
        fwrite(&gu_ding_dian[i].i56, sizeof(int), 1, fp);
        write_qstring_to_file(fp, gu_ding_dian[i].s60);
        fwrite(&gu_ding_dian[i].i64, sizeof(int), 1, fp);
        fwrite(&gu_ding_dian[i].i68, sizeof(int), 1, fp);
        write_qstring_to_file(fp, gu_ding_dian[i].s72);
        fwrite(&gu_ding_dian[i].i76, sizeof(int), 1, fp);
        write_qstring_to_file(fp, gu_ding_dian[i].s80);
        fwrite(&gu_ding_dian[i].c84, sizeof(char), 1, fp);
        fwrite(&gu_ding_dian[i].c85, sizeof(char), 1, fp);
        write_qstring_to_file(fp, gu_ding_dian[i].s88);
        write_qstring_to_file(fp, gu_ding_dian[i].s92);
        write_qstring_to_file(fp, gu_ding_dian[i].s96);
        write_qstring_to_file(fp, gu_ding_dian[i].s100);
        write_qstring_to_file(fp, gu_ding_dian[i].s104);
    }
    fwrite(&gu_ding_dian_no, sizeof(int), 1, fp);

    for (n = 0; n < 100; n++) {
        if (zhu_shi[n].i40 == 0)
            break;
    }
    fwrite(&n, sizeof(int), 1, fp);
    for (i = 0; i < n; i++) {
        fwrite(&zhu_shi[i].i0, sizeof(int), 1, fp);
        fwrite(&zhu_shi[i].i4, sizeof(int), 1, fp);
        fwrite(&zhu_shi[i].i8, sizeof(int), 1, fp);
        fwrite(&zhu_shi[i].i12, sizeof(int), 1, fp);
        write_qstring_to_file(fp, zhu_shi[i].s16);
        fwrite(&zhu_shi[i].i20, sizeof(int), 1, fp);
        fwrite(&zhu_shi[i].i24, sizeof(int), 1, fp);
        write_qstring_to_file(fp, zhu_shi[i].s28);
        fwrite(&zhu_shi[i].i32, sizeof(int), 1, fp);
        write_qstring_to_file(fp, zhu_shi[i].s36);
        fwrite(&zhu_shi[i].i40, sizeof(int), 1, fp);
        write_qstring_to_file(fp, zhu_shi[i].s44);
        write_qstring_to_file(fp, zhu_shi[i].s48);
        write_qstring_to_file(fp, zhu_shi[i].s52);
    }
    fwrite(&zhu_shi_no, sizeof(int), 1, fp);
    fwrite(graph_obj, sizeof(char), 50, fp);

    fwrite(&myallbl.num, sizeof(int), 1, fp);
    for (i = 0; i < myallbl.num; i++) {
        fwrite(&myallbl.b[i].i0, sizeof(int), 1, fp);
        fwrite(&myallbl.b[i].i4, sizeof(int), 1, fp);
        fwrite(&myallbl.b[i].i8, sizeof(int), 1, fp);
        fwrite(&myallbl.b[i].i12, sizeof(int), 1, fp);
        fwrite(&myallbl.b[i].i16, sizeof(int), 1, fp);
        fwrite(&myallbl.b[i].i20, sizeof(int), 1, fp);
        fwrite(&myallbl.b[i].i24, sizeof(int), 1, fp);
        fwrite(&myallbl.b[i].i28, sizeof(int), 1, fp);
        fwrite(&myallbl.b[i].i32, sizeof(int), 1, fp);
        fwrite(&myallbl.b[i].i36, sizeof(int), 1, fp);
        write_qstring_to_file(fp, myallbl.b[i].s40);
        write_qstring_to_file(fp, myallbl.b[i].s44);
        write_qstring_to_file(fp, myallbl.b[i].s48);
        write_qstring_to_file(fp, myallbl.b[i].name);
        write_qstring_to_file(fp, myallbl.b[i].text);
        write_qstring_to_file(fp, myallbl.b[i].value);
        write_qstring_to_file(fp, myallbl.b[i].s64);
    }
    fwrite(&myallcx.num, sizeof(int), 1, fp);
    for (i = 0; i < myallcx.num; i++) {
        fwrite(&myallcx.c[i].n, sizeof(int), 1, fp);
        fwrite(&myallcx.c[i].i4, sizeof(int), 1, fp);
        fwrite(&myallcx.c[i].i8, sizeof(int), 1, fp);
        fwrite(&myallcx.c[i].i12, sizeof(int), 1, fp);
        for (k = 0; k < 500; k++)
            write_qstring_to_file(fp, myallcx.c[i].line[k]);
    }

    write_qstring_to_file(fp, graph_set.s0);
    fwrite(&graph_set.d8, sizeof(double), 1, fp);
    fwrite(&graph_set.d16, sizeof(double), 1, fp);
    fwrite(&graph_set.c24, sizeof(char), 1, fp);
    fwrite(&graph_set.d32, sizeof(double), 1, fp);
    fwrite(&graph_set.d40, sizeof(double), 1, fp);
    fwrite(&graph_set.c48, sizeof(char), 1, fp);
    fwrite(&graph_set.d56, sizeof(double), 1, fp);
    fwrite(&graph_set.d64, sizeof(double), 1, fp);
    for (n = 0; n < 10; n++) {
        if (fun_graph[n].i0 == 0)
            break;
    }
    fwrite(&n, sizeof(int), 1, fp);
    for (i = 0; i < n; i++) {
        fwrite(&fun_graph[i].i0, sizeof(int), 1, fp);
        fwrite(&fun_graph[i].i4, sizeof(int), 1, fp);
        fwrite(&fun_graph[i].i8, sizeof(int), 1, fp);
        fwrite(&fun_graph[i].d16, sizeof(double), 1, fp);
        fwrite(&fun_graph[i].d24, sizeof(double), 1, fp);
        fwrite(&fun_graph[i].d32, sizeof(double), 1, fp);
        fwrite(&fun_graph[i].d40, sizeof(double), 1, fp);
        fwrite(&fun_graph[i].i48, sizeof(int), 1, fp);
        fwrite(&fun_graph[i].i52, sizeof(int), 1, fp);
        fwrite(&fun_graph[i].i56, sizeof(int), 1, fp);
        fwrite(fun_graph[i].i60, sizeof(int), 5, fp);
        fwrite(fun_graph[i].i80, sizeof(int), 5, fp);
        fwrite(fun_graph[i].d104, sizeof(double), 5, fp);
        fwrite(fun_graph[i].d144, sizeof(double), 5, fp);
        fwrite(fun_graph[i].i184, sizeof(int), 5, fp);
        fwrite(fun_graph[i].d208, sizeof(double), 5, fp);
        fwrite(fun_graph[i].d248, sizeof(double), 5, fp);
        for (k = 0; k < 5; k++)
            write_qstring_to_file(fp, fun_graph[i].s288[k]);
        for (k = 0; k < 5; k++)
            write_qstring_to_file(fp, fun_graph[i].s308[k]);
    }
    cnt = 0;
    for (n = 0; n < 20; n++) {
        if (ZZ_name[n] == "")
            break;
        cnt++;
    }
    fwrite(&cnt, sizeof(int), 1, fp);
    for (n = 0; n < cnt; n++)
        write_qstring_to_file(fp, ZZ_name[n]);
    cnt = 0;
    for (n = 0; n < 20; n++) {
        if (MMM_name[n] == "")
            break;
        cnt++;
    }
    fwrite(&cnt, sizeof(int), 1, fp);
    for (n = 0; n < cnt; n++)
        write_qstring_to_file(fp, MMM_name[n]);
    cnt = 0;
    for (n = 0; n < 20; n++) {
        if (EE_name[n] == "")
            break;
        cnt++;
    }
    fwrite(&cnt, sizeof(int), 1, fp);
    for (n = 0; n < cnt; n++)
        write_qstring_to_file(fp, EE_name[n]);
    cnt = 0;
    for (n = 0; n < 20; n++) {
        if (EA_name[n] == "")
            break;
        cnt++;
    }
    fwrite(&cnt, sizeof(int), 1, fp);
    for (n = 0; n < cnt; n++)
        write_qstring_to_file(fp, EA_name[n]);
    cnt = 0;
    for (n = 0; n < 20; n++) {
        if (BA_name[n] == "")
            break;
        cnt++;
    }
    fwrite(&cnt, sizeof(int), 1, fp);
    for (n = 0; n < cnt; n++)
        write_qstring_to_file(fp, BA_name[n]);
    cnt = 0;
    for (n = 0; n < 20; n++) {
        if (TH_name[n] == "")
            break;
        cnt++;
    }
    fwrite(&cnt, sizeof(int), 1, fp);
    for (n = 0; n < cnt; n++)
        write_qstring_to_file(fp, TH_name[n]);
    cnt = 0;
    for (n = 0; n < 20; n++) {
        if (E_TH_name[n] == "")
            break;
        cnt++;
    }
    fwrite(&cnt, sizeof(int), 1, fp);
    for (n = 0; n < cnt; n++)
        write_qstring_to_file(fp, E_TH_name[n]);
    cnt = 0;
    for (n = 0; n < 20; n++) {
        if (TB_name[n] == "")
            break;
        cnt++;
    }
    fwrite(&cnt, sizeof(int), 1, fp);
    for (n = 0; n < cnt; n++)
        write_qstring_to_file(fp, TB_name[n]);
    cnt = 0;
    for (n = 0; n < 20; n++) {
        if (CT_name[n] == "")
            break;
        cnt++;
    }
    fwrite(&cnt, sizeof(int), 1, fp);
    for (n = 0; n < cnt; n++)
        write_qstring_to_file(fp, CT_name[n]);
    cnt = 0;
    for (n = 0; n < 20; n++) {
        if (SH_name[n] == "")
            break;
        cnt++;
    }
    fwrite(&cnt, sizeof(int), 1, fp);
    for (n = 0; n < cnt; n++)
        write_qstring_to_file(fp, SH_name[n]);
    cnt = 0;
    for (n = 0; n < 20; n++) {
        if (E_SH_name[n] == "")
            break;
        cnt++;
    }
    fwrite(&cnt, sizeof(int), 1, fp);
    for (n = 0; n < cnt; n++)
        write_qstring_to_file(fp, E_SH_name[n]);
    cnt = 0;
    for (n = 0; n < 20; n++) {
        if (GAN_name[n] == "")
            break;
        cnt++;
    }
    fwrite(&cnt, sizeof(int), 1, fp);
    for (n = 0; n < cnt; n++)
        write_qstring_to_file(fp, GAN_name[n]);
    cnt = 0;
    for (n = 0; n < 20; n++) {
        if (E_GAN_name[n] == "")
            break;
        cnt++;
    }
    fwrite(&cnt, sizeof(int), 1, fp);
    for (n = 0; n < cnt; n++)
        write_qstring_to_file(fp, E_GAN_name[n]);

    cnt = 0;
    for (n = 0; n < 20; n++) {
        if (ding_zi[n].i0 == 0)
            break;
        cnt++;
    }
    fwrite(&cnt, sizeof(int), 1, fp);
    for (i = 0; i < cnt; i++) {
        fwrite(&ding_zi[i].i0, sizeof(int), 1, fp);
        fwrite(&ding_zi[i].d8, sizeof(double), 1, fp);
        fwrite(&ding_zi[i].d16, sizeof(double), 1, fp);
        write_qstring_to_file(fp, ding_zi[i].s24);
    }
    fwrite(&ding_zi_no, sizeof(int), 1, fp);
    cnt = 0;
    for (n = 0; n < 20; n++) {
        if (hua_lun[n].i0 == 0)
            break;
        cnt++;
    }
    fwrite(&cnt, sizeof(int), 1, fp);
    for (i = 0; i < cnt; i++) {
        fwrite(&hua_lun[i].i0, sizeof(int), 1, fp);
        fwrite(&hua_lun[i].d8, sizeof(double), 1, fp);
        fwrite(&hua_lun[i].d16, sizeof(double), 1, fp);
        fwrite(&hua_lun[i].i24, sizeof(int), 1, fp);
        write_qstring_to_file(fp, hua_lun[i].s28);
        write_qstring_to_file(fp, hua_lun[i].s32);
    }
    fwrite(&hua_lun_no, sizeof(int), 1, fp);

    fwrite(&sub_struct_count, sizeof(int), 1, fp);
    for (i = 0; i < sub_struct_count; i++) {
        fwrite(&sub_struct[i]->i0, sizeof(int), 1, fp);
        fwrite(&sub_struct[i]->i4, sizeof(int), 1, fp);
        fwrite(&sub_struct[i]->i8, sizeof(int), 1, fp);
        fwrite(&sub_struct[i]->i12, sizeof(int), 1, fp);
        fwrite(&sub_struct[i]->i16, sizeof(int), 1, fp);
        fwrite(&sub_struct[i]->i20, sizeof(int), 1, fp);
        fwrite(&sub_struct[i]->i24, sizeof(int), 1, fp);
        fwrite(&sub_struct[i]->i28, sizeof(int), 1, fp);
        fwrite(&sub_struct[i]->i32, sizeof(int), 1, fp);
        fwrite(&sub_struct[i]->i36, sizeof(int), 1, fp);
        fwrite(&sub_struct[i]->i40, sizeof(int), 1, fp);
        fwrite(&sub_struct[i]->i44, sizeof(int), 1, fp);
        fwrite(&sub_struct[i]->i48, sizeof(int), 1, fp);
        fwrite(&sub_struct[i]->i52, sizeof(int), 1, fp);
        fwrite(&sub_struct[i]->d56, sizeof(double), 1, fp);
        fwrite(&sub_struct[i]->d64, sizeof(double), 1, fp);
        fwrite(&sub_struct[i]->d72, sizeof(double), 1, fp);
        fwrite(&sub_struct[i]->i80, sizeof(int), 1, fp);
        fwrite(&sub_struct[i]->i84, sizeof(int), 1, fp);
        fwrite(&sub_struct[i]->i88, sizeof(int), 1, fp);
        fwrite(&sub_struct[i]->i92, sizeof(int), 1, fp);
        write_qstring_to_file(fp, sub_struct[i]->s96);
        fwrite(&sub_struct[i]->i100, sizeof(int), 1, fp);
        fwrite(&sub_struct[i]->i104, sizeof(int), 1, fp);
        write_qstring_to_file(fp, sub_struct[i]->s108);
        fwrite(&sub_struct[i]->i112, sizeof(int), 1, fp);
        write_qstring_to_file(fp, sub_struct[i]->s116);
        write_qstring_to_file(fp, sub_struct[i]->s120);
        write_qstring_to_file(fp, sub_struct[i]->s124);
        write_qstring_to_file(fp, sub_struct[i]->s128);
        write_qstring_to_file(fp, sub_struct[i]->s132);
        write_qstring_to_file(fp, sub_struct[i]->s136);
    }
    fclose(fp);
    sync();
    int r = m_storage->setDataURL(tmp);
    if (r != 0) {
        NK2MessageBox::message("", tr(VL_ERROR_MSG[r]), QString::null, 0, 0);
        return false;
    }

    fp = fopen(NOAH_PATH_C( tmp ), "wb");
    if (!fp) {
        NK2MessageBox::message("", tr("\xb2\xd9\xd7\xf7\xce\xc4\xbc\xfe\xca\xa7\xb0\xdc"), QString::null, 0, 0);   /* 操作文件失败 */
        return false;
    }
    char img[256] = "/tmp/vlm/tmpimg.png";
    for (n = 0; n < 50; n++) {
        if (s_obj[n].i0 == 0)
            break;
        if (s_obj[n].i0 == 1 && s_obj[n].i384 == 1) {
            bitmap[n].save(img, "PNG");
            FILE* in = fopen(NOAH_PATH_C( img ), "rb");
            fseek(in, 0, SEEK_END);
            size = ftell(in);
            fseek(in, 0, SEEK_SET);
            fwrite(&size, sizeof(int), 1, fp);
            void* buf = malloc(size);
            if (!buf) {
                printf("error: malloc failed\n");
                NK2MessageBox::message("", tr("\xb7\xd6\xc5\xe4\xc4\xda\xb4\xe6\xb3\xf6\xb4\xed"), QString::null, 0, 0);   /* 分配内存出错 */
                fclose(in);
                fclose(fp);
                return false;
            }
            fread(buf, size, 1, in);
            fwrite(buf, size, 1, fp);
            free(buf);
            fclose(in);
        }
    }
    fwrite(&bmp_have, sizeof(char), 1, fp);
    if (bmp_have) {
        QPixmap pm = m_canvas->backgroundPixmap();
        if (!pm.isNull()) {
            pm.save(img, "PNG");
            FILE* in = fopen(NOAH_PATH_C( img ), "rb");
            fseek(in, 0, SEEK_END);
            size = ftell(in);
            fseek(in, 0, SEEK_SET);
            fwrite(&size, sizeof(int), 1, fp);
            void* buf = malloc(size);
            if (!buf) {
                printf("error: malloc failed\n");
                NK2MessageBox::message("", tr("\xb7\xd6\xc5\xe4\xc4\xda\xb4\xe6\xb3\xf6\xb4\xed"), QString::null, 0, 0);   /* 分配内存出错 */
                fclose(in);
                fclose(fp);
                return false;
            }
            fread(buf, size, 1, in);
            fwrite(buf, size, 1, fp);
            free(buf);
            fclose(in);
        }
    }
    fclose(fp);
    sync();
    r = m_storage->setResURL(tmp);
    if (r != 0) {
        NK2MessageBox::message("", tr(VL_ERROR_MSG[r]), QString::null, 0, 0);
        return false;
    }
    r = m_storage->save(path);
    if (r != 0) {
        NK2MessageBox::message("", tr(VL_ERROR_MSG[r]), QString::null, 0, 0);
        return false;
    }
    return true;
}

/* The exported list form of read_qstring_from_array. */
void read_qstringlist_from_array(char* data, int* pos, QStringList& list)
{
    list.clear();
    int n;
    QString s;
    memcpy(&n, data + *pos, 4);
    *pos += 4;
    for (int i = 0; i < n; i++) {
        read_qstring_from_array(data, pos, s);
        list.append(s);
    }
}

/* Reads one field of the file buffer (unaligned) and advances pos. */
#define VLM_RD(v) do { memcpy(&(v), data + pos, sizeof(v)); pos += sizeof(v); } while (0)
/* Version 5 files hold the doubles as floats. */
#define VLM_RDF(v) do { memcpy(&f, data + pos, 4); pos += 4; (v) = f; } while (0)
/* A table of n rows of `cols` doubles. */
#define VLM_RDTAB(tab, cols) \
    do { \
        VLM_RD(n); \
        if (ver == 5.0f) { \
            for (int r = 0; r < n; r++) \
                for (int c = 0; c < (cols); c++) \
                    VLM_RDF(tab[r][c]); \
        } else { \
            memcpy(tab, data + pos, n * (cols) * 8); \
            pos += n * (cols) * 8; \
        } \
    } while (0)
#define VLM_RDNAMES(names) \
    do { \
        VLM_RD(cnt); \
        for (n = 0; n < cnt; n++) \
            read_qstring_from_array(data, &pos, names[n]); \
    } while (0)

/* Opens an experiment (.vlm, a VLStorage container): the model, field
 * by field in save()'s order, from its data part; then the objects'
 * pictures and the background from its resource part. The header is
 * the format version as text: 5 stores the doubles as floats, 6 adds
 * nothing but doubles, 7 the full rope and pulley tables. */
void VLMMainWindow::load(const char* path)
{
    if (!path) {
        NK2MessageBox::message(QString(""),
                tr("\xba\xaf\xca\xfd\xb2\xce\xca\xfd\xb4\xed\xce\xf3"),   /* 函数参数错误 */
                QString::null, 0, 0);
        return;
    }
    if (!m_storage)
        m_storage = new VLStorage;
    int r = m_storage->open(path);
    if (r != 0) {
        NK2MessageBox::message(QString(""), tr(VL_ERROR_MSG[r]), QString::null, 0, 0);
        if (m_storage) {
            delete m_storage;
            m_storage = 0;
        }
        return;
    }
    if (m_storage->m_version != 0) {
        NK2MessageBox::message(QString(""),
                tr("\xce\xc4\xbc\xfe\xb8\xf1\xca\xbd\xb2\xbb\xd5\xfd\xc8\xb7"),   /* 文件格式不正确 */
                QString::null, 0, 0);
        if (m_storage) {
            delete m_storage;
            m_storage = 0;
        }
        return;
    }
    char tmp[256] = "/tmp/vlm/tmpfile.bin";
    r = m_storage->outputData(tmp);
    sync();
    if (r != 0) {
        NK2MessageBox::message(QString(""), tr(VL_ERROR_MSG[r]), QString::null, 0, 0);
        return;
    }
    FILE* fp = fopen(NOAH_PATH_C( tmp ), "rb");
    if (!fp) {
        NK2MessageBox::message(QString(""),
                tr("\xb2\xd9\xd7\xf7\xce\xc4\xbc\xfe\xca\xa7\xb0\xdc"),   /* 操作文件失败 */
                QString::null, 0, 0);
        return;
    }
    deal_new_all();
    int size, n, cnt, pos;
    float f;
    int i, k;
    fseek(fp, 0, SEEK_END);
    size = ftell(fp);
    fseek(fp, 0, SEEK_SET);
    char* data = new char[size + 1];
    fread(data, 1, size, fp);
    data[size] = 0;
    pos = 0;

    char head[11];
    memcpy(head, data + pos, 10);
    pos += 10;
    head[10] = 0;
    float ver = QString(head).stripWhiteSpace().toFloat();
    if (ver > 7.0f) {
        NK2MessageBox::message(QString(""),
                tr("\xce\xc4\xbc\xfe\xb0\xe6\xb1\xbe\xb9\xfd\xb8\xdf\xa3\xac\xc7\xeb\xc9\xfd\xbc\xb6\xb3\xcc\xd0\xf2"),
                                                     /* 文件版本过高，请升级程序 */
                QString::null, 0, 0);
        fclose(fp);
        return;
    }

    VLM_RD(pass_p);
    VLM_RD(CENTRX);
    if (ver == 5.0f) {
        VLM_RDF(ENLARGE);
        VLM_RDF(PHY_S);
    } else {
        VLM_RD(ENLARGE);
        VLM_RD(PHY_S);
    }
    VLM_RD(CENTRY);
    VLM_RD(text_out_bit);
    if (text_out_bit < 1)
        text_out_bit = 3;
    VLM_RD(draw_line);
    VLM_RD(draw_sub_line);
    VLM_RD(draw_xi_sub_line);
    VLM_RD(draw_line_color);
    VLM_RD(draw_width);
    VLM_RD(gndcolor);
    if (ver == 5.0f) {
        VLM_RDF(vector_v_bili);
        VLM_RDF(vector_a_bili);
    } else {
        VLM_RD(vector_v_bili);
        VLM_RD(vector_a_bili);
    }
    VLM_RD(vector_v_color);
    VLM_RD(vector_a_color);
    if (ver == 5.0f)
        VLM_RDF(vector_f_bili);
    else
        VLM_RD(vector_f_bili);
    VLM_RD(vectot_f0_color);
    VLM_RD(vectot_fh_color);
    VLM_RD(vectot_g_color);
    VLM_RD(vectot_kulun_color);
    VLM_RD(vectot_wanyouyinli_color);
    VLM_RD(vectot_luolunzi_color);
    VLM_RD(vectot_zunili_color);
    VLM_RD(vectot_tanli_color);
    VLM_RD(vectot_zhichili_color);
    VLM_RD(vectot_mocali_color);
    VLM_RD(vectot_layali_color);
    if (ver == 5.0f) {
        VLM_RDF(STOP_T);
        VLM_RDF(PHY_GG);
        VLM_RDF(G_N);
        VLM_RDF(E_K);
        VLM_RDF(PHY_C);
    } else {
        VLM_RD(STOP_T);
        VLM_RD(PHY_GG);
        VLM_RD(G_N);
        VLM_RD(E_K);
        VLM_RD(PHY_C);
    }
    VLM_RD(EARTH_G);
    VLM_RD(EACH_NEWTON);
    VLM_RD(EACH_E);
    VLM_RD(RELATIVITY);
    VLM_RD(BUMP);
    VLM_RD(DATA_OUT);

    VLM_RDTAB(ZZ, 7);
    VLM_RD(zz_no);
    VLM_RDTAB(MMM, 3);
    VLM_RD(MMM_no);
    VLM_RDTAB(EE, 3);
    VLM_RD(ee_no);
    VLM_RDTAB(EA, 6);
    VLM_RD(ea_no);
    VLM_RDTAB(BA, 6);
    VLM_RD(ba_no);
    VLM_RDTAB(TH, 6);
    VLM_RD(th_no);
    VLM_RDTAB(E_TH, 5);
    VLM_RD(e_th_no);
    VLM_RDTAB(TB, 11);
    VLM_RD(tb_no);
    VLM_RDTAB(CT, 7);
    VLM_RD(ct_no);
    VLM_RDTAB(SH, 6);
    VLM_RD(sh_no);
    /* the hanging ropes' pulley tables, one per rope row */
    for (i = 0; i < n; i++) {
        if (ver <= 6.0f)
            VLM_RD(sh_ding[i].i0[0]);
        else
            VLM_RD(sh_ding[i].i0);
        VLM_RD(sh_ding[i].i400);
        if (ver == 5.0f) {
            VLM_RDF(sh_ding[i].d408);
            VLM_RDF(sh_ding[i].d416[0]);
            VLM_RDF(sh_ding[i].d576[0]);
            VLM_RDF(sh_ding[i].d736);
            VLM_RDF(sh_ding[i].d744[0]);
            VLM_RDF(sh_ding[i].d904[0]);
            VLM_RDF(sh_ding[i].d1064[0]);
        } else if (ver == 6.0f) {
            VLM_RD(sh_ding[i].d408);
            VLM_RD(sh_ding[i].d416[0]);
            VLM_RD(sh_ding[i].d576[0]);
            VLM_RD(sh_ding[i].d736);
            VLM_RD(sh_ding[i].d744[0]);
            VLM_RD(sh_ding[i].d904[0]);
            VLM_RD(sh_ding[i].d1064[0]);
        } else {
            VLM_RD(sh_ding[i].d408);
            VLM_RD(sh_ding[i].d416);
            VLM_RD(sh_ding[i].d576);
            VLM_RD(sh_ding[i].d736);
            VLM_RD(sh_ding[i].d744);
            VLM_RD(sh_ding[i].d904);
            VLM_RD(sh_ding[i].d1064);
        }
    }
    VLM_RDTAB(E_SH, 5);
    VLM_RD(e_sh_no);
    for (i = 0; i < n; i++) {
        if (ver <= 6.0f)
            VLM_RD(e_sh_hua_lun[i].i0[0]);
        else
            VLM_RD(e_sh_hua_lun[i].i0);
        VLM_RD(e_sh_hua_lun[i].i80);
        VLM_RD(e_sh_hua_lun[i].i84);
        VLM_RD(e_sh_hua_lun[i].i88);
        VLM_RD(e_sh_hua_lun[i].i92);
        if (ver == 5.0f) {
            VLM_RDF(e_sh_hua_lun[i].d96);
            VLM_RDF(e_sh_hua_lun[i].d104);
            VLM_RDF(e_sh_hua_lun[i].d112);
        } else {
            VLM_RD(e_sh_hua_lun[i].d96);
            VLM_RD(e_sh_hua_lun[i].d104);
            VLM_RD(e_sh_hua_lun[i].d112);
        }
    }
    VLM_RDTAB(GAN, 6);
    VLM_RD(gan_no);
    VLM_RDTAB(E_GAN, 5);
    VLM_RD(e_gan_no);

    VLM_RD(n);
    for (i = 0; i < n; i++) {
        VLM_RD(du_liang[i].i0);
        VLM_RD(du_liang[i].i4);
        VLM_RD(du_liang[i].i8);
        VLM_RD(du_liang[i].i12);
        VLM_RD(du_liang[i].i16);
        VLM_RD(du_liang[i].i20);
        VLM_RD(du_liang[i].i24);
        if (ver == 5.0f)
            VLM_RDF(du_liang[i].d32);
        else
            VLM_RD(du_liang[i].d32);
        VLM_RD(du_liang[i].i40);
        VLM_RD(du_liang[i].i44);
        VLM_RD(du_liang[i].i48);
        VLM_RD(du_liang[i].i52);
        VLM_RD(du_liang[i].i56);
        VLM_RD(du_liang[i].i60);
        read_qstring_from_array(data, &pos, du_liang[i].s64);
        read_qstring_from_array(data, &pos, du_liang[i].s68);
        read_qstring_from_array(data, &pos, du_liang[i].s72);
        read_qstring_from_array(data, &pos, du_liang[i].s76);
        read_qstring_from_array(data, &pos, du_liang[i].s80);
        read_qstring_from_array(data, &pos, du_liang[i].s84);
    }
    VLM_RD(n);
    for (i = 0; i < n; i++) {
        VLM_RD(zhu_shi_s[i].i0);
        VLM_RD(zhu_shi_s[i].i4);
        VLM_RD(zhu_shi_s[i].i8);
        VLM_RD(zhu_shi_s[i].i12);
        VLM_RD(zhu_shi_s[i].i16);
        read_qstring_from_array(data, &pos, zhu_shi_s[i].s20);
        VLM_RD(zhu_shi_s[i].i24);
        VLM_RD(zhu_shi_s[i].i28);
        read_qstring_from_array(data, &pos, zhu_shi_s[i].s32);
        VLM_RD(zhu_shi_s[i].i36);
        read_qstring_from_array(data, &pos, zhu_shi_s[i].s40);
        read_qstring_from_array(data, &pos, zhu_shi_s[i].s44);
        read_qstringlist_from_array(data, &pos, zhu_shi_s[i].l48);
        read_qstring_from_array(data, &pos, zhu_shi_s[i].s52);
    }
    VLM_RD(zhu_shi_s_no);

    VLM_RD(n);
    for (i = 0; i < n; i++) {
        VLM_RD(s_obj[i].i0);
        if (ver == 5.0f) {
            VLM_RDF(s_obj[i].d8);
            VLM_RDF(s_obj[i].d16);
            VLM_RDF(s_obj[i].d24);
            VLM_RDF(s_obj[i].d32);
            VLM_RDF(s_obj[i].d40);
            VLM_RDF(s_obj[i].d48);
            VLM_RDF(s_obj[i].d56);
            VLM_RDF(s_obj[i].d64);
        } else {
            VLM_RD(s_obj[i].d8);
            VLM_RD(s_obj[i].d16);
            VLM_RD(s_obj[i].d24);
            VLM_RD(s_obj[i].d32);
            VLM_RD(s_obj[i].d40);
            VLM_RD(s_obj[i].d48);
            VLM_RD(s_obj[i].d56);
            VLM_RD(s_obj[i].d64);
        }
        VLM_RD(s_obj[i].i72);
        VLM_RD(s_obj[i].i76);
        VLM_RD(s_obj[i].i80);
        VLM_RD(s_obj[i].i84);
        VLM_RD(s_obj[i].i88);
        VLM_RD(s_obj[i].i92);
        if (ver == 5.0f) {
            VLM_RDF(s_obj[i].d96);
            VLM_RDF(s_obj[i].d104);
        } else {
            VLM_RD(s_obj[i].d96);
            VLM_RD(s_obj[i].d104);
        }
        VLM_RD(s_obj[i].i112);
        VLM_RD(s_obj[i].i116);
        VLM_RD(s_obj[i].i120);
        if (ver == 5.0f) {
            VLM_RDF(s_obj[i].d128);
            VLM_RDF(s_obj[i].d136);
            VLM_RDF(s_obj[i].d144);
            VLM_RDF(s_obj[i].d152);
            VLM_RDF(s_obj[i].d160);
            VLM_RDF(s_obj[i].d168);
            VLM_RDF(s_obj[i].d176);
            VLM_RDF(s_obj[i].d184);
            VLM_RDF(s_obj[i].d192);
            VLM_RDF(s_obj[i].d200);
            VLM_RDF(s_obj[i].d208);
            VLM_RDF(s_obj[i].d216);
            VLM_RDF(s_obj[i].d224);
            VLM_RDF(s_obj[i].d232);
            VLM_RDF(s_obj[i].d240);
            VLM_RDF(s_obj[i].d248);
            VLM_RDF(s_obj[i].d256);
            VLM_RDF(s_obj[i].d264);
            VLM_RDF(s_obj[i].d272);
            VLM_RDF(s_obj[i].d280);
            VLM_RDF(s_obj[i].d288);
            VLM_RDF(s_obj[i].d296);
            VLM_RDF(s_obj[i].d304);
            VLM_RDF(s_obj[i].d312);
            VLM_RDF(s_obj[i].d320);
            VLM_RDF(s_obj[i].d328);
            VLM_RDF(s_obj[i].d336);
        } else {
            VLM_RD(s_obj[i].d128);
            VLM_RD(s_obj[i].d136);
            VLM_RD(s_obj[i].d144);
            VLM_RD(s_obj[i].d152);
            VLM_RD(s_obj[i].d160);
            VLM_RD(s_obj[i].d168);
            VLM_RD(s_obj[i].d176);
            VLM_RD(s_obj[i].d184);
            VLM_RD(s_obj[i].d192);
            VLM_RD(s_obj[i].d200);
            VLM_RD(s_obj[i].d208);
            VLM_RD(s_obj[i].d216);
            VLM_RD(s_obj[i].d224);
            VLM_RD(s_obj[i].d232);
            VLM_RD(s_obj[i].d240);
            VLM_RD(s_obj[i].d248);
            VLM_RD(s_obj[i].d256);
            VLM_RD(s_obj[i].d264);
            VLM_RD(s_obj[i].d272);
            VLM_RD(s_obj[i].d280);
            VLM_RD(s_obj[i].d288);
            VLM_RD(s_obj[i].d296);
            VLM_RD(s_obj[i].d304);
            VLM_RD(s_obj[i].d312);
            VLM_RD(s_obj[i].d320);
            VLM_RD(s_obj[i].d328);
            VLM_RD(s_obj[i].d336);
        }
        VLM_RD(s_obj[i].c344);
        VLM_RD(s_obj[i].i348);
        VLM_RD(s_obj[i].i352);
        VLM_RD(s_obj[i].i356);
        VLM_RD(s_obj[i].i360);
        VLM_RD(s_obj[i].i364);
        VLM_RD(s_obj[i].i376);
        VLM_RD(s_obj[i].i380);
        VLM_RD(s_obj[i].i384);
        VLM_RD(s_obj[i].i388);
        VLM_RD(s_obj[i].i392);
        VLM_RD(s_obj[i].i396);
        VLM_RD(s_obj[i].i400);
        VLM_RD(s_obj[i].i404);
        VLM_RD(s_obj[i].i408);
        VLM_RD(s_obj[i].c412);
        if (ver == 5.0f) {
            VLM_RDF(s_obj[i].d416);
            VLM_RDF(s_obj[i].d424);
        } else {
            VLM_RD(s_obj[i].d416);
            VLM_RD(s_obj[i].d424);
        }
        VLM_RD(s_obj[i].c432);
        VLM_RD(s_obj[i].c433);
        VLM_RD(s_obj[i].c434);
        VLM_RD(s_obj[i].c435);
        VLM_RD(s_obj[i].c436);
        VLM_RD(s_obj[i].c437);
        VLM_RD(s_obj[i].c438);
        VLM_RD(s_obj[i].c439);
        VLM_RD(s_obj[i].c440);
        VLM_RD(s_obj[i].c441);
        VLM_RD(s_obj[i].c442);
        VLM_RD(s_obj[i].c443);
        VLM_RD(s_obj[i].c444);
        VLM_RD(s_obj[i].c445);
        VLM_RD(s_obj[i].c446);
        VLM_RD(s_obj[i].c447);
        VLM_RD(s_obj[i].c448);
        VLM_RD(s_obj[i].c449);
        VLM_RD(s_obj[i].c450);
        VLM_RD(s_obj[i].c451);
        VLM_RD(s_obj[i].c452);
        VLM_RD(s_obj[i].c453);
        VLM_RD(s_obj[i].c454);
        VLM_RD(s_obj[i].c455);
        VLM_RD(s_obj[i].c456);
        VLM_RD(s_obj[i].c457);
        VLM_RD(s_obj[i].c458);
        VLM_RD(s_obj[i].c459);
        VLM_RD(s_obj[i].c460);
        VLM_RD(s_obj[i].c461);
        VLM_RD(s_obj[i].c462);
        VLM_RD(s_obj[i].c463);
        VLM_RD(s_obj[i].c464);
        VLM_RD(s_obj[i].c465);
        VLM_RD(s_obj[i].c466);
        VLM_RD(s_obj[i].c467);
        VLM_RD(s_obj[i].c468);
        VLM_RD(s_obj[i].c469);
        VLM_RD(s_obj[i].c470);
        VLM_RD(s_obj[i].c471);
        VLM_RD(s_obj[i].c472);
        VLM_RD(s_obj[i].c473);
        VLM_RD(s_obj[i].c474);
        VLM_RD(s_obj[i].c475);
        VLM_RD(s_obj[i].c476);
        read_qstring_from_array(data, &pos, s_obj[i].s480);
        read_qstring_from_array(data, &pos, s_obj[i].s484);
    }
    VLM_RD(s_obj_no);

    VLM_RD(n);
    for (i = 0; i < n; i++) {
        VLM_RD(gu_ding_dian[i].i0);
        if (ver == 5.0f) {
            VLM_RDF(gu_ding_dian[i].d8);
            VLM_RDF(gu_ding_dian[i].d16);
        } else {
            VLM_RD(gu_ding_dian[i].d8);
            VLM_RD(gu_ding_dian[i].d16);
        }
        VLM_RD(gu_ding_dian[i].i24);
        VLM_RD(gu_ding_dian[i].i28);
        if (ver == 5.0f)
            VLM_RDF(gu_ding_dian[i].d32);
        else
            VLM_RD(gu_ding_dian[i].d32);
        VLM_RD(gu_ding_dian[i].i40);
        VLM_RD(gu_ding_dian[i].i44);
        VLM_RD(gu_ding_dian[i].i48);
        VLM_RD(gu_ding_dian[i].i52);
        VLM_RD(gu_ding_dian[i].i56);
        read_qstring_from_array(data, &pos, gu_ding_dian[i].s60);
        VLM_RD(gu_ding_dian[i].i64);
        VLM_RD(gu_ding_dian[i].i68);
        read_qstring_from_array(data, &pos, gu_ding_dian[i].s72);
        VLM_RD(gu_ding_dian[i].i76);
        read_qstring_from_array(data, &pos, gu_ding_dian[i].s80);
        VLM_RD(gu_ding_dian[i].c84);
        VLM_RD(gu_ding_dian[i].c85);
        read_qstring_from_array(data, &pos, gu_ding_dian[i].s88);
        read_qstring_from_array(data, &pos, gu_ding_dian[i].s92);
        read_qstring_from_array(data, &pos, gu_ding_dian[i].s96);
        read_qstring_from_array(data, &pos, gu_ding_dian[i].s100);
        read_qstring_from_array(data, &pos, gu_ding_dian[i].s104);
    }
    VLM_RD(gu_ding_dian_no);

    VLM_RD(n);
    for (i = 0; i < n; i++) {
        VLM_RD(zhu_shi[i].i0);
        VLM_RD(zhu_shi[i].i4);
        VLM_RD(zhu_shi[i].i8);
        VLM_RD(zhu_shi[i].i12);
        read_qstring_from_array(data, &pos, zhu_shi[i].s16);
        VLM_RD(zhu_shi[i].i20);
        VLM_RD(zhu_shi[i].i24);
        read_qstring_from_array(data, &pos, zhu_shi[i].s28);
        VLM_RD(zhu_shi[i].i32);
        read_qstring_from_array(data, &pos, zhu_shi[i].s36);
        VLM_RD(zhu_shi[i].i40);
        read_qstring_from_array(data, &pos, zhu_shi[i].s44);
        read_qstring_from_array(data, &pos, zhu_shi[i].s48);
        read_qstring_from_array(data, &pos, zhu_shi[i].s52);
    }
    VLM_RD(zhu_shi_no);
    VLM_RD(graph_obj);

    VLM_RD(myallbl.num);
    for (i = 0; i < myallbl.num; i++) {
        VLM_RD(myallbl.b[i].i0);
        VLM_RD(myallbl.b[i].i4);
        VLM_RD(myallbl.b[i].i8);
        VLM_RD(myallbl.b[i].i12);
        VLM_RD(myallbl.b[i].i16);
        VLM_RD(myallbl.b[i].i20);
        VLM_RD(myallbl.b[i].i24);
        VLM_RD(myallbl.b[i].i28);
        VLM_RD(myallbl.b[i].i32);
        VLM_RD(myallbl.b[i].i36);
        read_qstring_from_array(data, &pos, myallbl.b[i].s40);
        read_qstring_from_array(data, &pos, myallbl.b[i].s44);
        read_qstring_from_array(data, &pos, myallbl.b[i].s48);
        read_qstring_from_array(data, &pos, myallbl.b[i].name);
        read_qstring_from_array(data, &pos, myallbl.b[i].text);
        read_qstring_from_array(data, &pos, myallbl.b[i].value);
        read_qstring_from_array(data, &pos, myallbl.b[i].s64);
    }
    VLM_RD(myallcx.num);
    for (i = 0; i < myallcx.num; i++) {
        VLM_RD(myallcx.c[i].n);
        VLM_RD(myallcx.c[i].i4);
        VLM_RD(myallcx.c[i].i8);
        VLM_RD(myallcx.c[i].i12);
        for (k = 0; k < 500; k++)
            read_qstring_from_array(data, &pos, myallcx.c[i].line[k]);
    }
    /* the main program's lines, for the interpreter */
#ifdef NOAH_HOST_PORT
    for (i = 0; i < myallcx.c[0].n && i < 500; i++)
        qstrncpy(maincx[i], QTextCodec::codecForName("GBK")->fromUnicode(myallcx.c[0].line[i]).data(), VL_LINE_BYTES);
#else
    for (i = 0; i < myallcx.c[0].n; i++)
        strcpy(maincx[i], QTextCodec::codecForName("GBK")->fromUnicode(myallcx.c[0].line[i]).data());
#endif

    read_qstring_from_array(data, &pos, graph_set.s0);
    if (ver == 5.0f) {
        VLM_RDF(graph_set.d8);
        VLM_RDF(graph_set.d16);
        VLM_RD(graph_set.c24);
        VLM_RDF(graph_set.d32);
        VLM_RDF(graph_set.d40);
        VLM_RD(graph_set.c48);
        VLM_RDF(graph_set.d56);
        VLM_RDF(graph_set.d64);
    } else {
        VLM_RD(graph_set.d8);
        VLM_RD(graph_set.d16);
        VLM_RD(graph_set.c24);
        VLM_RD(graph_set.d32);
        VLM_RD(graph_set.d40);
        VLM_RD(graph_set.c48);
        VLM_RD(graph_set.d56);
        VLM_RD(graph_set.d64);
    }
    VLM_RD(n);
    for (i = 0; i < n; i++) {
        VLM_RD(fun_graph[i].i0);
        VLM_RD(fun_graph[i].i4);
        VLM_RD(fun_graph[i].i8);
        if (ver == 5.0f) {
            VLM_RDF(fun_graph[i].d16);
            VLM_RDF(fun_graph[i].d24);
            VLM_RDF(fun_graph[i].d32);
            VLM_RDF(fun_graph[i].d40);
        } else {
            VLM_RD(fun_graph[i].d16);
            VLM_RD(fun_graph[i].d24);
            VLM_RD(fun_graph[i].d32);
            VLM_RD(fun_graph[i].d40);
        }
        VLM_RD(fun_graph[i].i48);
        VLM_RD(fun_graph[i].i52);
        VLM_RD(fun_graph[i].i56);
        VLM_RD(fun_graph[i].i60);
        VLM_RD(fun_graph[i].i80);
        if (ver == 5.0f) {
            for (k = 0; k < 5; k++)
                VLM_RDF(fun_graph[i].d104[k]);
            for (k = 0; k < 5; k++)
                VLM_RDF(fun_graph[i].d144[k]);
        } else {
            VLM_RD(fun_graph[i].d104);
            VLM_RD(fun_graph[i].d144);
        }
        VLM_RD(fun_graph[i].i184);
        if (ver == 5.0f) {
            for (k = 0; k < 5; k++)
                VLM_RDF(fun_graph[i].d208[k]);
            for (k = 0; k < 5; k++)
                VLM_RDF(fun_graph[i].d248[k]);
        } else {
            VLM_RD(fun_graph[i].d208);
            VLM_RD(fun_graph[i].d248);
        }
        for (k = 0; k < 5; k++)
            read_qstring_from_array(data, &pos, fun_graph[i].s288[k]);
        for (k = 0; k < 5; k++)
            read_qstring_from_array(data, &pos, fun_graph[i].s308[k]);
    }
    VLM_RDNAMES(ZZ_name);
    VLM_RDNAMES(MMM_name);
    VLM_RDNAMES(EE_name);
    VLM_RDNAMES(EA_name);
    VLM_RDNAMES(BA_name);
    VLM_RDNAMES(TH_name);
    VLM_RDNAMES(E_TH_name);
    VLM_RDNAMES(TB_name);
    VLM_RDNAMES(CT_name);
    VLM_RDNAMES(SH_name);
    VLM_RDNAMES(E_SH_name);
    VLM_RDNAMES(GAN_name);
    VLM_RDNAMES(E_GAN_name);

    VLM_RD(n);
    for (i = 0; i < n; i++) {
        VLM_RD(ding_zi[i].i0);
        if (ver == 5.0f) {
            VLM_RDF(ding_zi[i].d8);
            VLM_RDF(ding_zi[i].d16);
        } else {
            VLM_RD(ding_zi[i].d8);
            VLM_RD(ding_zi[i].d16);
        }
        read_qstring_from_array(data, &pos, ding_zi[i].s24);
    }
    VLM_RD(ding_zi_no);
    VLM_RD(n);
    for (i = 0; i < n; i++) {
        VLM_RD(hua_lun[i].i0);
        if (ver == 5.0f) {
            VLM_RDF(hua_lun[i].d8);
            VLM_RDF(hua_lun[i].d16);
        } else {
            VLM_RD(hua_lun[i].d8);
            VLM_RD(hua_lun[i].d16);
        }
        VLM_RD(hua_lun[i].i24);
        read_qstring_from_array(data, &pos, hua_lun[i].s28);
        read_qstring_from_array(data, &pos, hua_lun[i].s32);
    }
    VLM_RD(hua_lun_no);

    VLM_RD(sub_struct_count);
    for (i = 0; i < sub_struct_count; i++) {
        sub_struct[i] = new SUB_STRUCT;
        VLM_RD(sub_struct[i]->i0);
        VLM_RD(sub_struct[i]->i4);
        VLM_RD(sub_struct[i]->i8);
        VLM_RD(sub_struct[i]->i12);
        VLM_RD(sub_struct[i]->i16);
        VLM_RD(sub_struct[i]->i20);
        VLM_RD(sub_struct[i]->i24);
        VLM_RD(sub_struct[i]->i28);
        VLM_RD(sub_struct[i]->i32);
        VLM_RD(sub_struct[i]->i36);
        VLM_RD(sub_struct[i]->i40);
        VLM_RD(sub_struct[i]->i44);
        VLM_RD(sub_struct[i]->i48);
        VLM_RD(sub_struct[i]->i52);
        if (ver == 5.0f) {
            VLM_RDF(sub_struct[i]->d56);
            VLM_RDF(sub_struct[i]->d64);
            VLM_RDF(sub_struct[i]->d72);
        } else {
            VLM_RD(sub_struct[i]->d56);
            VLM_RD(sub_struct[i]->d64);
            VLM_RD(sub_struct[i]->d72);
        }
        VLM_RD(sub_struct[i]->i80);
        VLM_RD(sub_struct[i]->i84);
        VLM_RD(sub_struct[i]->i88);
        VLM_RD(sub_struct[i]->i92);
        read_qstring_from_array(data, &pos, sub_struct[i]->s96);
        VLM_RD(sub_struct[i]->i100);
        VLM_RD(sub_struct[i]->i104);
        read_qstring_from_array(data, &pos, sub_struct[i]->s108);
        VLM_RD(sub_struct[i]->i112);
        read_qstring_from_array(data, &pos, sub_struct[i]->s116);
        read_qstring_from_array(data, &pos, sub_struct[i]->s120);
        read_qstring_from_array(data, &pos, sub_struct[i]->s124);
        read_qstring_from_array(data, &pos, sub_struct[i]->s128);
        read_qstring_from_array(data, &pos, sub_struct[i]->s132);
        read_qstring_from_array(data, &pos, sub_struct[i]->s136);
    }
    fclose(fp);
    delete data;      /* vendor: scalar delete of the new[] buffer */

    /* the resource part: each object's picture, then the background */
    r = m_storage->outputRes(tmp);
    sync();
    if (r != 0) {
        NK2MessageBox::message(QString(""), tr(VL_ERROR_MSG[r]), QString::null, 0, 0);
        return;
    }
    FILE* res = fopen(NOAH_PATH_C( tmp ), "rb");
    if (!res) {
        NK2MessageBox::message(QString(""),
                tr("\xb2\xd9\xd7\xf7\xce\xc4\xbc\xfe\xca\xa7\xb0\xdc"),   /* 操作文件失败 */
                QString::null, 0, 0);
        return;
    }
    char img[20] = "/tmp/vlm/tmpimg.png";
    for (n = 0; n < 50; n++) {
        if (s_obj[n].i0 == 0)
            break;
        if (s_obj[n].i0 == 1) {
            if (s_obj[n].i384 == 1) {
                /* a picture object: its PNG is stored in the resources */
                FILE* out = fopen(NOAH_PATH_C( img ), "wb");
                fread(&size, 4, 1, res);
                void* buf = malloc(size);
                if (!buf) {
                    puts("error: malloc failed");
                    NK2MessageBox::message(QString(""),
                            tr("\xb7\xd6\xc5\xe4\xc4\xda\xb4\xe6\xb3\xf6\xb4\xed"),   /* 分配内存出错 */
                            QString::null, 0, 0);
                    fclose(out);
                    fclose(res);
                    return;
                }
                fread(buf, size, 1, res);
                fwrite(buf, size, 1, out);
                free(buf);
                fclose(out);
                bitmap[n].load(QString(img), 0);
                bitmap_flash[n].load(QString(img), 0);
            } else {
                bitmap[n] = DrawBall(s_obj[n].i356, s_obj[n].i364[0], s_obj[n].i364[1], s_obj[n].i364[2]);
                bitmap_flash[n] = DrawBall(s_obj[n].i356, s_obj[n].i364[0], s_obj[n].i364[1],
                                           s_obj[n].i364[2]);
            }
        } else if (s_obj[n].i0 == 2) {
            double a;
            if (s_obj[s_obj[n].i72].i0 == 4)
                a = s_obj[n].i76 == 0 ? s_obj[n].d56 : s_obj[n].d64;
            else
                a = 0;
            bitmap[n] = DrawBlock(s_obj[n].d8 / ENLARGE, s_obj[n].d16 / ENLARGE, a, s_obj[n].i76);
            bitmap_flash[n] = DrawBlock(s_obj[n].d8 / ENLARGE, s_obj[n].d16 / ENLARGE, a,
                                        s_obj[n].i76);
        } else if (s_obj[n].i0 == 3) {
            int h = (int)(s_obj[n].d16 / ENLARGE);
            int w = (int)(s_obj[n].d8 / ENLARGE);
            bitmap[n] = DrawBoard(w, h);
            bitmap_flash[n] = DrawBoard(w, h);
        } else if (s_obj[n].i0 == 4) {
            int w = (int)(s_obj[n].d8 / ENLARGE);
            int h = (int)(s_obj[n].d16 / ENLARGE);
            bitmap[n] = DrawBevel(w, h, s_obj[n].i76);
            bitmap_flash[n] = DrawBevel(w, h, s_obj[n].i76);
        }
        makeTransparentImg(&bitmap_flash[n], 0.55);
    }
    fread(&bmp_have, 1, 1, res);
    if (bmp_have) {
        FILE* out = fopen(NOAH_PATH_C( img ), "wb");
        fread(&size, 4, 1, res);
        void* buf = malloc(size);
        if (!buf) {
            puts("error: malloc failed");
            NK2MessageBox::message(QString(""),
                    tr("\xb7\xd6\xc5\xe4\xc4\xda\xb4\xe6\xb3\xf6\xb4\xed"),   /* 分配内存出错 */
                    QString::null, 0, 0);
            fclose(out);
            fclose(res);
            return;
        }
        fread(buf, size, 1, res);
        fwrite(buf, size, 1, out);
        free(buf);
        fclose(out);
        m_bgPixmap = QPixmap(QString(img));
    } else
        m_bgPixmap = QPixmap();
    fclose(res);
    creat_key = 0;
}
#undef VLM_RD
#undef VLM_RDF
#undef VLM_RDTAB
#undef VLM_RDNAMES

void VLMMainWindow::procDirectLoadFile()
{
    NK2WaitDialog* wait = new NK2WaitDialog(
            tr("\xd5\xfd\xd4\xda\xbc\xd3\xd4\xd8\xca\xfd\xbe\xdd..."), this, 0);   /* 正在加载数据... */
    wait->start();
    qApp->processEvents();
    load(QTextCodec::codecForName("GBK")->fromUnicode(m_path).data());
    wait->stop();
    delete wait;
    QTimer::singleShot(50, this, SLOT(toRedrawAll()));
}

/* The instructions are the file's ".xml" twin: m_path with its last
 * three characters replaced. */
bool VLMMainWindow::hasInstructor()
{
    if (m_path != "") {
        QString xml = m_path.left(m_path.length() - 3) + "xml";
        QFileInfo fi(xml);
        return fi.exists();
    }
    return false;
}

void VLMMainWindow::procInstructor()
{
    if (hasInstructor()) {
        QString base = m_path.left(m_path.length() - 4);
        VLInstructor dlg(base, false, 0, this, "vlinstructor");
        dlg.exec();
    }
}

/* After a load: setCoordScale recomputes PHY_S, which the file set, so
 * it is saved around the call. */
void VLMMainWindow::toRedrawAll()
{
    double s = PHY_S;
    m_canvas->setCoordScale(ENLARGE * 40.0);
    PHY_S = s;
    m_canvas->setBackgroundColor(QColor(gndcolor, 0xffffffff));
    if (bmp_have)
        m_canvas->setBackgroundPixmap(m_bgPixmap, (BACKGROUND_PIXMAP_STYLE)bmp_have);
    m_canvas->redrawAll();
    m_canvas->m_modified = 0;
    m_toolBox->hide();
    m_btn[5]->setEnabled(hasInstructor());
}

/* While running (b) only 运行/暂停 and 停止 work. */
void VLMMainWindow::setWidgetUI(bool b)
{
    for (int i = 0; i < 11; i++) {
        if (i == 8 || i == 9)
            continue;
        m_btn[i]->setEnabled(!b);
    }
    m_btn[9]->setEnabled(b);
    procAdjustObject(0);
    m_btn[5]->setEnabled(!b && hasInstructor());
}

void VLMMainWindow::play()
{
    if (start_key) {
        if (m_paused) {
            m_paused = false;
            setRunAndPauseButtonIcon(false);
            m_canvas->keepOn();
        }
        return;
    }
    m_paused = false;
    m_toolBoxShown = !m_toolBox->isHidden();
    m_toolBox->hide();
    setRunAndPauseButtonIcon(false);
    setWidgetUI(true);
    VLMVarbCurve::preparInit();
    m_canvas->play();
}

void VLMMainWindow::stop()
{
    if (!start_key)
        return;
    m_canvas->stop();
    if (m_toolBoxShown)
        m_toolBox->show();
    setRunAndPauseButtonIcon(true);
    setWidgetUI(false);
    if (m_paused)
        m_paused = false;
}

void VLMMainWindow::procStop()
{
    qDebug("procStop(), start_key: %d", start_key);
    stop();
}

void VLMMainWindow::closeEvent(QCloseEvent* e)
{
    if (start_key == 1)
        procStop();
    if (saveCurrentFile())
        NK2Dialog::closeEvent(e);
}

/* 运行/暂停: play() and pause() in one. */
void VLMMainWindow::procPlayAndPause()
{
    qDebug("procPlayAndPause()");
    if (start_key) {
        if (m_paused) {
            m_paused = false;
            setRunAndPauseButtonIcon(false);
            m_canvas->keepOn();
        } else {
            m_paused = true;
            setRunAndPauseButtonIcon(true);
            m_canvas->pause();
        }
        return;
    }
    m_paused = false;
    m_toolBoxShown = !m_toolBox->isHidden();
    m_toolBox->hide();
    setRunAndPauseButtonIcon(false);
    setWidgetUI(true);
    VLMVarbCurve::preparInit();
    m_canvas->play();
}

/* Buttons 0..3 pop up the 文件/编辑/力学/程序 menus; the menu result plus
 * 100 * menu selects the action. Buttons 5..10 act directly. Unlike
 * VLE, nothing stops the canvas around the actions. */
void VLMMainWindow::procTitleButtonClicked()
{
    char buf[20] = "";
    QPixmap pix;
    int i;
    for (i = 0; i < 11; i++)
        if (sender() == (QObject*)m_btn[i])
            break;
    if (i < 4) {
        if (!m_menu[i]) {
            m_menu[i] = new QPopupMenu(this);
            m_menu[i]->setFont(font());
            for (int j = 0; strcmp(MENU_TEXTS[i][j], "") != 0; j++) {
                if (i == 1 && j == 2) {
                    m_menu[1]->insertItem(tr(MENU_TEXTS[i][j]), 2);
                    m_menu[1]->setItemChecked(2, !m_toolBox->isHidden());
                } else {
                    sprintf(buf, "menu_%ld_%ld", (long)(i + 1), (long)(j + 1));
                    pix = vlmLoadPixmap(QString(buf));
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
        case 0:   procNew();                        break;
        case 1:   procOpen();                       break;
        case 2:   procSave();                       break;
        case 100: procExperimentSetup();            break;
        case 101: procObjectAttribute();            break;
        case 102: procPartsBox();                   break;
        case 103: procBackgroundColor();            break;
        case 104: procAddBackgroundPicture();       break;
        case 105: procClearBackgroundPicture();     break;
        case 106: procEqualForceFace();             break;
        case 107: procElectricPowerLine();          break;
        case 200: procParametersOfObject();         break;
        case 201: procParametersOfAssistantPoint(); break;
        case 202: procDistance();                   break;
        case 203: procAngle();                      break;
        case 204: procFlashExperimentDatum();       break;
        case 300: procVariableEditor();             break;
        case 301: procProgramEditor();              break;
        }
    } else {
        switch (i) {
        case 5:  procInstructor();   break;
        case 6:  procDatumCurve();   break;
        case 7:  procDatumOutput();  break;
        case 8:  procPlayAndPause(); break;
        case 9:  procStop();         break;
        case 10: procDelete();       break;
        }
    }
}
