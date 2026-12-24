#ifndef VLMMAINWINDOW_H
#define VLMMAINWINDOW_H

/* VLMMainWindow: the 力学实验室 editor window, a 320x240 NK2Dialog (VLE's
 * VLEMainWindow, notes 16, adapted). Vendor unit @0x56a5c0..0x57faa0
 * (vlmmainwindow.cpp), moc code @0x630940.
 *
 * Its title bar carries eleven skin buttons: four menu buttons
 * (文件/编辑/力学/程序), a spacer, then 实验指导, 变量曲线, 实时数据输出,
 * 运行, 停止, 删除. The body is a VLMCanvasView with a floating VLMToolBox.
 *
 * Object layout (340 B: the operator new size in main and showMainWindow;
 * NK2Dialog ends at +236):
 *   +236 NK2SkinButton* m_btn[11]   the title buttons
 *   +280 QPopupMenu*    m_menu[4]   the menus, built on first use
 *   +296 QWidget*       m_unused296 zeroed in initUI, deleted in the
 *                                   destructor, never set (a leftover)
 *   +300 VLMToolBox*    m_toolBox
 *   +304 VLMCanvasView* m_canvas
 *   +308 bool           m_paused
 *   +309 bool           m_toolBoxShown  the toolbox was visible at play()
 *   +312 VLMCurveWnd*   m_curveWnd  the 变量曲线 window, created on demand
 *   +316 VLStorage*     m_storage   the open file's container
 *   +320 QString        m_path      the open file
 *   +324 QPixmap        m_bgPixmap  the background picture
 *
 * The moc slot order and access are the vendor's (the first six public,
 * the last four private). */

#include "nk2dialog.h"
#include <qpixmap.h>
#include <stdio.h>

class NK2SkinButton;
class QPopupMenu;
class VLMToolBox;
class VLMCanvasView;
class VLMCurveWnd;
class VLStorage;
class QStringList;

class VLMMainWindow : public NK2Dialog
{
    Q_OBJECT
public:
    VLMMainWindow(const char* path, QWidget* parent, const char* name);
    VLMMainWindow(QWidget* parent = 0, const char* name = 0);
    ~VLMMainWindow();

    virtual int GetButtonIntervalWidth(WindowDecorationInterface::Button);
    void unused1();
    void unused2();
    virtual int GetButtonWidth(WindowDecorationInterface::Button);

    /* .data 0x6da420: the menu texts, each row ended by "". */
    static const char* MENU_TEXTS[4][9];

public slots:
    void procToolBoxShowOrHide();
    void procDirectLoadFile();
    void stop();
    void pause();
    void play();
    void procAdjustObject(int);

private slots:
    void procTitleButtonClicked();
    void procStop();
    void procPlayAndPause();
    void toRedrawAll();

protected:
    void keyPressEvent(QKeyEvent*);
    void closeEvent(QCloseEvent*);
#ifdef NOAH_HOST_RESIZE
    void resizeEvent(QResizeEvent*);
public:
    QSize minimumSizeHint() const;
protected:
#endif

private:
    void initUI();
    void initTitleWidgets();
    void procPartsBox();
    void procClearBackgroundPicture();
    void procDelete();
    void procDatumOutput();
    void procAngle();
    void procDistance();
    void procParametersOfAssistantPoint();
    void procParametersOfObject();
    void procDatumCurve();
    void procProgramEditor();
    void procVariableEditor();
    void procFlashExperimentDatum();
    void procElectricPowerLine();
    void procEqualForceFace();
    void procBackgroundColor();
    void procObjectAttribute();
    void procExperimentSetup();
    void procAddBackgroundPicture();
    void setRunAndPauseButtonIcon(bool);
    int  save(const char*);
    void load(const char*);
    int  procSave();
    int  saveCurrentFile();
    void procOpen();
    void procNew();
    bool hasInstructor();
    void procInstructor();
    void setWidgetUI(bool);

    NK2SkinButton* m_btn[11];     /* +236 */
    QPopupMenu*    m_menu[4];     /* +280 */
    QWidget*       m_unused296;   /* +296 */
    VLMToolBox*    m_toolBox;     /* +300 */
    VLMCanvasView* m_canvas;      /* +304 */
    bool           m_paused;      /* +308 running, paused */
    bool           m_toolBoxShown; /* +309 the toolbox was visible when play started */
    VLMCurveWnd*   m_curveWnd;    /* +312 */
    VLStorage*     m_storage;     /* +316 */
    QString        m_path;        /* +320 */
    QPixmap        m_bgPixmap;    /* +324 */
};

/* The qstring file helpers (exported free functions): a 4-byte length,
 * then the GBK bytes. */
void write_qstring_to_file(FILE*, QString&);
void write_qstringlist_to_file(FILE*, QStringList&);
void read_qstring_from_array(char* data, int* pos, QString&);
void read_qstring_from_file(FILE*, QString&);
void read_qstringlist_from_file(FILE*, QStringList&);

#endif /* VLMMAINWINDOW_H */
