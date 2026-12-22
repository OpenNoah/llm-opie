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
 *
 * Pending: save() and load() (the model's field-by-field file format,
 * 22 KB and 31 KB of vendor code) come with the typed model records. */

#include "vlmmainwindow.h"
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

/* The model's drawing switches (the 实验设置 dialog sets them). */

extern QString VLM_DEFAULT_DIR;      /* vlfree.cpp */
extern QString FILE_EXTENDED_NAME;   /* vlfree.cpp (".vlm") */

/* 0x6de7f0: the shared save dialog, created by procSave on first use. */
NMSaveFileDialog* m_pSaveFileDlg;

/* The unit's static initialiser @0x56d5e0 builds these. s_nk2PicDir is
 * the copy every NK2 unit gets and is unused here. s_titleSpace is the
 * width of the spacer button (m_btn[4]) between the menu buttons and the
 * rest: four menu buttons, six user buttons, eleven gaps. */
static QString s_nk2PicDir = QString(getenv("OPIEDIR")) + "/pics/np1000/nk2pub/"; /* 0x6de7f4 */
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

int VLMMainWindow::GetButtonWidth(WindowDecorationInterface::Button b)
{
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

/* @0x56d99c (not exported): the list form of read_qstring_from_file. */
static void read_qstringlist_from_file(FILE* f, QStringList& list)
{
    list.clear();
    int n = 0;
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
        switch (m_menu[i]->exec(s_menuPos[i]) + i * 100) {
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
