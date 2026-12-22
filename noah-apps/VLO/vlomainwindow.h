#ifndef VLOMAINWINDOW_H
#define VLOMAINWINDOW_H

/* VLOMainWindow: the 光学实验室 editor window (vendor TU 0x52ED68..
 * 0x5363B0, moc code at 0x561340). A 320x240 NK2Dialog. Its title bar
 * carries eleven skin buttons: the 文件 and 编辑 menus, a spacer, and
 * 实验指导, 属性, 复制, 剪切, 粘贴, 删除, 运行 (运行/暂停), 停止. The
 * body is a VLOCanvasView with a floating VLOToolBox (器件箱) on it.
 *
 * Object layout (564 B; NK2Dialog ends at +236):
 *   +236 NK2SkinButton*    m_btn[11]   the title buttons
 *   +280 QPopupMenu*       m_menu[2]   built on first use
 *   +288 VLOToolBox*       m_toolBox
 *   +292 VLOCanvasView*    m_canvas
 *   +296 (unused byte)
 *   +297 char              m_path[256] the open file, GBK-encoded
 *   +556 NMSaveFileDialog* m_pSaveDlg  procSave's dialog, made on first use
 *   +560 bool              m_bAutoRun  编辑/动态运行
 *
 * Verification: checked against the disassembly only. */

#include "nk2dialog.h"

class NK2SkinButton;
class QPopupMenu;
class VLOToolBox;
class VLOCanvasView;
class NMSaveFileDialog;

class VLOMainWindow : public NK2Dialog
{
    Q_OBJECT
public:
    VLOMainWindow(const char* path, QWidget* parent, const char* name);
    VLOMainWindow(QWidget* parent = 0, const char* name = 0);
    ~VLOMainWindow();

    virtual int GetButtonIntervalWidth(WindowDecorationInterface::Button);
    virtual int GetButtonWidth(WindowDecorationInterface::Button);

    /* .data 0x5d40c0: the menu texts, each row ended by "". */
    static const char* MENU_TEXTS[2][11];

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
#endif

private:
    void procPartsBox();
    void procPlayOrPause();
    void initTitleWidgets();
    void initUI();
    void updatePlayButtons(bool);
    void procCalculator();      /* uncalled */
    bool procSave();
    bool saveCurrentFile();
    void procNew();
    long hasInstructor();
    void procInstructor();
    void procOpen();

    NK2SkinButton*    m_btn[11];    /* +236 */
    QPopupMenu*       m_menu[2];    /* +280 */
    VLOToolBox*       m_toolBox;    /* +288 */
    VLOCanvasView*    m_canvas;     /* +292 */
    char              m_pad296;     /* +296 */
    char              m_path[256];  /* +297 */
    NMSaveFileDialog* m_pSaveDlg;   /* +556 */
    bool              m_bAutoRun;   /* +560 */
};

#endif /* VLOMAINWINDOW_H */
