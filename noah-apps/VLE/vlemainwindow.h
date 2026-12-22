#ifndef VLEMAINWINDOW_H
#define VLEMAINWINDOW_H

/* VLEMainWindow: the 电学实验室 editor window (vendor TU 0x51C0E0..
 * 0x522238, moc code at 0x5C2380). A 320x240 NK2Dialog. Its title bar
 * carries nine skin buttons: three menu buttons (文件/编辑/程序) and
 * 试验指导, 导线, 变量曲线, 翻转, 删除. The body is a VLECanvasView with
 * a floating VLEToolBox (器件箱) on top of it. An optional VLECurveWnd
 * (变量曲线) is created on demand.
 *
 * Object layout (552 B; NK2Dialog ends at +236):
 *   +236 NK2SkinButton* m_btn[9]   the title buttons
 *   +272 QPopupMenu*    m_menu[3]  the menus, built on first use
 *   +284 VLEToolBox*    m_toolBox
 *   +288 VLECanvasView* m_canvas
 *   +292 VLECurveWnd*   m_curveWnd
 *   +296 char           m_path[256]  the open file, GBK-encoded
 *
 * The moc slot order and access are the vendor's (procToolBoxShowOrHide,
 * procAdjustObject, procBackgroundColor, stop, run public;
 * procTitleButtonClicked, openFromFile private).
 *
 * Verification: checked against the disassembly only. The integrity
 * gate in main() exits before this window is ever built, so none of
 * it has been run. */

#include "nk2dialog.h"

class NK2SkinButton;
class QPopupMenu;
class VLEToolBox;
class VLECanvasView;
class VLECurveWnd;

class VLEMainWindow : public NK2Dialog
{
    Q_OBJECT
public:
    VLEMainWindow(const char* path, QWidget* parent, const char* name);
    VLEMainWindow(QWidget* parent = 0, const char* name = 0);
    ~VLEMainWindow();

    virtual int GetButtonIntervalWidth(WindowDecorationInterface::Button);
    virtual int GetButtonWidth(WindowDecorationInterface::Button);

    /* .data 0x644560: the menu texts, each row ended by "". */
    static const char* MENU_TEXTS[3][7];

public slots:
    void procToolBoxShowOrHide();
    void procAdjustObject(int);
    void procBackgroundColor();
    void stop();
    void run();

private slots:
    void procTitleButtonClicked();
    void openFromFile();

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
    void procInsertPicture();   /* dead: never called */
    void procProgramEditor();
    void procVariableEditor();
    void procRepair();
    void procPictureOrSymbol();
    void procObjectAttribute();
    void procCurrentDirection();
    void procVarbCurve();
    int  procSave();
    bool saveCurrentFile();
    bool hasInstructor();
    void procInstructor();
    void procOpen();
    void procNew();

    NK2SkinButton* m_btn[9];      /* +236 */
    QPopupMenu*    m_menu[3];     /* +272 */
    VLEToolBox*    m_toolBox;     /* +284 */
    VLECanvasView* m_canvas;      /* +288 */
    VLECurveWnd*   m_curveWnd;    /* +292 */
    char           m_path[256];   /* +296 */
};

#endif /* VLEMAINWINDOW_H */
