#ifndef VLCMAINWINDOW_H
#define VLCMAINWINDOW_H

/* VLCMainWindow: the 化学实验室 editor window, a 320x240 NK2Dialog. Its title bar carries nine
 * skin buttons: the 文件, 编辑, 程序 and 工具 menus, a spacer, 实验指导, 运行 (运行/暂停), 停止 and
 * 删除. The body is a VLCCanvasView with a floating VLCToolBox (器件箱) on it.
 *
 * The declarations and the object layout (556 B) are the vendor's. */

#include "nk2dialog.h"
#include "vlcpub.h"

class NK2SkinButton;
class QPopupMenu;
class VLCToolBox;
class VLCCanvasView;

class VLCMainWindow : public NK2Dialog
{
    Q_OBJECT
public:
    VLCMainWindow(const char* path, QWidget* parent, const char* name);
    VLCMainWindow(QWidget* parent = 0, const char* name = 0);
    ~VLCMainWindow();

    virtual int GetButtonIntervalWidth(WindowDecorationInterface::Button);
    virtual int GetButtonWidth(WindowDecorationInterface::Button);

    /* the menu texts, each row ended by "" */
    static const char* MENU_TEXTS[4][5];

public slots:
    void procToolBoxShowOrHide();
    void stop();
    void pause();
    void play();
    void setUIClickEnable();

private slots:
    void procTitleButtonClicked();
    void procStop();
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
    void setWidgetUI(bool);
    void setRunAndPauseButtonIcon(bool);
    void procPartsBox();
    void procDelete();
    int  procProgramEditor();
    int  procVariableEditor();
    void procEquationEditor();
    void procLeechdomEditor();
    void procBackgroundColor();
    void procObjectAttribute();
    void procExperimentSetup();
    void procRunAndPause();
    void procCalculator();
    int  procSave();
    int  saveCurrentFile();
    bool hasInstructor();
    void procInstructor();
    void procOpen();
    void procNew();

    NK2SkinButton* m_btn[9];      /* +236 the title buttons */
    QPopupMenu*    m_menu[4];     /* +272 the menus, built on first use */
    VLCToolBox*    m_toolBox;     /* +288 */
    VLCCanvasView* m_canvas;      /* +292 */
    bool           m_paused;      /* +296 running, paused */
    char           m_path[256];   /* +297 the open file, GBK-encoded */
};

#endif /* VLCMAINWINDOW_H */
