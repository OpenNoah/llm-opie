#ifndef VLPMAINWINDOW_H
#define VLPMAINWINDOW_H

/* VLPMainWindow: the 初中物理实验室 editor window (vendor code 0x556E80..0x55D880). A 320x240
 * NK2Dialog. Its title bar carries eleven skin buttons: the 文件, 实验 and 工具 menus, a spacer,
 * and 实验指导, 属性, 复制, 剪切, 粘贴, 删除, 运行 (运行/停止). The body is a VLPCanvasView with a
 * floating VLPToolBox (器件箱) on it.
 *
 * Vendor object layout (564 B; NK2Dialog ends at +236): see the member comments. */

#include "nk2dialog.h"

class NK2SkinButton;
class QPopupMenu;
class VLPToolBox;
class VLPCanvasView;
class NMSaveFileDialog;

class VLPMainWindow : public NK2Dialog
{
    Q_OBJECT
public:
    VLPMainWindow(const char* path, QWidget* parent, const char* name);
    VLPMainWindow(QWidget* parent = 0, const char* name = 0);
    ~VLPMainWindow();

    virtual int GetButtonIntervalWidth(WindowDecorationInterface::Button);
    virtual int GetButtonWidth(WindowDecorationInterface::Button);

    /* .data 0x5FDD70: the menu texts, each row ended by "". */
    static const char* MENU_TEXTS[3][11];

public slots:
    void procPlayed();
    void procStopped();
    void procMousePressed();
    void procCopied();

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
    void procPartsBox();
    void procPlayOrStop();
    void initTitleWidgets();
    void initUI();
    void setRunAndStopButtonIcon(bool run);
    void procCalculator();
    bool procSave();
    bool saveCurrentFile();
    void procNew();
    long hasInstructor();
    void procInstructor();
    void procOpen();

    NK2SkinButton*    m_btn[11];    /* +236 the title buttons */
    QPopupMenu*       m_menu[3];    /* +280 built on first use */
    VLPToolBox*       m_toolBox;    /* +292 */
    VLPCanvasView*    m_canvas;     /* +296 */
    char              m_pad300;     /* +300 never used */
    char              m_path[256];  /* +301 the open file, GBK */
    NMSaveFileDialog* m_pSaveDlg;   /* +560 procSave's dialog, made on first use */
};

#endif /* VLPMAINWINDOW_H */
