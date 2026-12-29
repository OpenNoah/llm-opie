// The main window: friends and groups on the left, the messages and the input on the right
#ifndef RTXMAINWND_H
#define RTXMAINWND_H

#include <qlabel.h>
#include <qpopupmenu.h>
#include <qtimer.h>

#include "nk2widget.h"
#include "noahrtx.h"

class CTextEdit;
class FileTransferDlg;
class NK2SkinButton;
class RTXFacePanel;
class RTXFaceSelector;
class RTXFlickerLabel;
class RTXFontSelector;
class RTXFriendItem;
class RTXFriendPanel;
class RTXGroupItem;
class RTXGroupPanel;
class RTXInputPanel;
class RTXManager;
class RTXPanelTop;
class RTXToolPanel;
class RTXWelcome;

class RTXMainWnd : public NK2Widget
{
    Q_OBJECT
public:
    RTXMainWnd(QWidget *parent = 0, const char *name = 0);
    ~RTXMainWnd();

    virtual int GetButtonWidth(WindowDecorationInterface::Button b);

public slots:
    void showMessage(QString text);

protected:
    void showEvent(QShowEvent *e);
    void closeEvent(QCloseEvent *e);
    void keyPressEvent(QKeyEvent *e);
#ifdef NOAH_HOST_RESIZE
    void resizeEvent(QResizeEvent *e);
#endif

private slots:
    void procAutoSearch();
    void procTitleButtonClicked();
    void procToolButtonClicked(int no);
    void procTestButtonClicked();
    void login();
    void connectNetwork();
    void procOptionClicked();
    bool procOptionUserClicked();
    bool procOptionSoundClicked();
    void procOptionAboutClicked();
    void procOptionLoginClicked();
    void procGroupCreate();
    void procGroupEdit();
    void procGroupExit();
    void procRecvGroup(RTXGroup group);
    void procSendFileClicked();
    void procFileProgress();
    int sendFile(unsigned long user, UI_IdTag qid, QString path);
    void procRecvFile(unsigned long user, UI_IdTag qid, UI_IdTag fid, UI_FileAttr attr);
    void procRecvProgress(UI_FileCmd cmd, UI_IdTag fid, int offset);
    void procFriendClicked();
    void procGroupClicked();
    void procFontClicked();
    void procFaceClicked();
    void procImageClicked();
    void procDrawClicked();
    void procFullClicked();
    void procSendMSG(QString text);
    void procRecvMSG(unsigned long user, UI_IdTag qid, QString text);
    void procRecvGroup(QString text);
    void procRecvExitGroup(unsigned long user, UI_IdTag qid);
    void procRecvLinkMan(const UI_UserInfo &info);
    void procChangeUserState(int state);
    void procChangeTalkWithFriend(RTXFriendItem *item);
    void procChangeTalkWithGroup(RTXGroupItem *item);
    void procOperateInfo();
    void procOperateUpdate();
    void procFontColorChanged(int color);
    void procFontSizeChanged(int size);
    void procFontNameChanged(QString name);
    void procStopFlicker();
    void procStartFlicker();
    void procUpdate();

private:
    void initUI();
    void initTitleWidgets();
    void layoutAll();
#ifdef NOAH_HOST_RESIZE
    void hostLayout();
#endif
    void layoutPanel(int which);        // 0: none, 1: the friends, 2: the groups
    void showWelcome();
    void hideWelcome();
    void setTalkObjectText(QString name);

    static const char *MENU_TEXTS[4][7];

    NK2SkinButton *m_titleButtons[5];
    QPopupMenu *m_menus[4];
    RTXFacePanel *m_facePanel;
    RTXFriendPanel *m_friendPanel;
    RTXPanelTop *m_friendTop;
    RTXPanelTop *m_groupTop;
    RTXGroupPanel *m_groupPanel;
    RTXInputPanel *m_input;
    RTXToolPanel *m_tools;
    CTextEdit *m_view;
    QLabel *m_hint;                     // with whom one talks
    QWidget *m_left;
    QWidget *m_unused;
    RTXGroupItem *m_group;              // with whom one talks: one of the two or none
    RTXFriendItem *m_friend;
    RTXWelcome *m_welcome;
    RTXFaceSelector *m_faceSelector;
    RTXFontSelector *m_fontSelector;
    RTXManager *m_manager;
    bool m_full;
    RTXFlickerLabel *m_flicker;
    FileTransferDlg *m_files;
    QTimer *m_searchTimer;
    QTimer *m_updateTimer;
};

#endif
