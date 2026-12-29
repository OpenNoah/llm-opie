#include "nk2pub.h"
#include "rtxmainwnd.h"

#include <qpe/global.h>

#include <qapplication.h>
#include <qfileinfo.h>
#include <qregexp.h>
#include <string.h>
#include <sys/time.h>

#include <nmfilebrowser.h>
#ifdef NOAH_HOST_PORT
#include <qmessagebox.h>
#endif
#ifdef NOAH_HOST_RESIZE
#include <qpe/noahresize.h>

// The picture in the size of the widget
static void stretchBackground(QWidget *w, const char *name)
{
    QImage img = rtxLoadImage(name);
    if (img.isNull() || w->width() <= 0 || w->height() <= 0)
        return;
    QPixmap pm;
    pm.convertFromImage(img.size() == w->size() ? img : img.smoothScale(w->width(), w->height()));
    w->setBackgroundPixmap(pm);
}
#endif

#include "ctextedit.h"
#include "filetransferdlg.h"
#include "nk2messagebox.h"
#include "nk2skinbutton.h"
#include "nk2waitdialog.h"
#include "rtxaboutwnd.h"
#include "rtxfacepanel.h"
#include "rtxfaceselector.h"
#include "rtxflickerlabel.h"
#include "rtxfontselector.h"
#include "rtxfriendinfownd.h"
#include "rtxfriendpanel.h"
#include "rtxgroupinfownd.h"
#include "rtxgrouppanel.h"
#include "rtxgroupwnd.h"
#include "rtxinformationwnd.h"
#include "rtxinputpanel.h"
#include "rtxloginset.h"
#include "rtxmanager.h"
#include "rtxpaneltop.h"
#include "rtxsoundwnd.h"
#include "rtxsystemhint.h"
#include "rtxtoolpanel.h"
#include "rtxwelcome.h"

const char *RTXMainWnd::MENU_TEXTS[4][7] = {
    { "在线", "离开", "忙碌", "隐身", "" },
    { "建立会话组", "编辑会话组", "退出会话组", "" },
    { "查看资料", "发送文件", "查看文件进度", "刷新网络", "" },
    { "用户信息", "登录设置", "声音设置", "版本信息", "" }
};

static const char *const s_titlePics[] = { "menu_state", "menu_group", "menu_operate", "menu_option", "" };
static const char *const s_titleTexts[] = { "", "", "", "", "" };

static QPoint s_menuPos[] = { QPoint(85, 26), QPoint(127, 26), QPoint(169, 26), QPoint(211, 26) };
static QRect s_viewRect;                // where faces and fonts are selected
static int s_groupNo = 0;               // number of the last group that this device made

RTXMainWnd::RTXMainWnd(QWidget *parent, const char *name)
    : NK2Widget(parent, "RTXMainWnd", 9)
{
    initUI();
}

RTXMainWnd::~RTXMainWnd()
{
    for (int i = 0; i < 4; i++) {
        if (m_menus[i]) {
            delete m_menus[i];
            m_menus[i] = 0;
        }
    }
    for (int i = 0; i < 5; i++) {
        if (m_titleButtons[i]) {
            delete m_titleButtons[i];
            m_titleButtons[i] = 0;
        }
    }
}

void RTXMainWnd::initUI()
{
    setCaption(tr("诺亚即时通"));
    g_fileTransferList.setAutoDelete(TRUE);
    g_fileTransferList.clear();
    g_progressList.setAutoDelete(TRUE);
    g_progressList.clear();
    m_full = FALSE;
    m_faceSelector = 0;
    m_fontSelector = 0;
    m_welcome = 0;
    QFont f = font();
    f.setPointSize(12);
    setFont(f);
    m_friend = 0;
    m_group = 0;
    m_manager = RTXManager::Instance(this);
    initTitleWidgets();
#ifdef NOAH_HOST_RESIZE
    noahOwnLayout(this);
    m_left = 0;
    m_files = 0;
    resize(320, 214);
    setMinimumSize(320, 214);
#else
    setFixedSize(320, 240);
#endif

    m_left = new QWidget(this);
    m_left->setGeometry(0, 0, 87, 214);
    m_left->setBackgroundMode(FixedPixmap);
    m_left->setBackgroundPixmap(rtxLoadPixmap("left_bg"));
    m_facePanel = new RTXFacePanel(m_left);
    PARENT_BACKGROUND(m_facePanel, m_left)
    m_facePanel->setGeometry(1, 0, 85, 35);
    m_facePanel->setUserInfo(g_selfInfo);
    QString title = tr("联系人");
    m_friendTop = new RTXPanelTop(title, m_left);
    m_friendTop->setGeometry(1, 35, 85, 23);
    m_friendPanel = new RTXFriendPanel(m_left);
    PARENT_BACKGROUND(m_friendPanel, m_left)
    m_friendPanel->setFixedSize(85, 128);
    title = tr("会话组");
    m_groupTop = new RTXPanelTop(title, m_left);
    m_groupTop->setFixedSize(85, 23);
    m_groupPanel = new RTXGroupPanel(m_left);
    m_groupPanel->setFixedSize(85, 128);
    PARENT_BACKGROUND(m_groupPanel, m_left)

    m_input = new RTXInputPanel(this);
    m_input->setFontColor(g_iFontColor);
    m_input->setFontName(g_strFontName);
    m_input->setFontSize(g_iFontSize);
    setFocusProxy(m_input);
    m_tools = new RTXToolPanel(this);
    m_view = new CTextEdit(this);
    m_view->setHScrollBarMode(QScrollView::AlwaysOff);
    m_view->setTextFormat(Qt::RichText);
    m_view->setText("");
    m_view->setFocusPolicy(NoFocus);
    m_hint = new QLabel(this);
    m_hint->setBackgroundPixmap(rtxLoadPixmap("systemhint_bg"));
    QImage img = rtxLoadImage("message");
    m_flicker = new RTXFlickerLabel(img, m_tools);
    layoutPanel(1);
    layoutAll();
    showWelcome();
    m_searchTimer = new QTimer(this);
    m_updateTimer = new QTimer(this);
    m_files = new FileTransferDlg(this);
    m_files->setGeometry(0, 0, 320, 214);
    m_files->hide();

    connect(m_manager, SIGNAL(SIG_RecvLinkMan(const UI_UserInfo &)), m_friendPanel,
            SLOT(procAddItem(UI_UserInfo &)));
    connect(m_manager, SIGNAL(SIG_RecvLinkMan(const UI_UserInfo &)), this,
            SLOT(procRecvLinkMan(const UI_UserInfo &)));
    connect(m_manager, SIGNAL(SIG_Receivefile(unsigned long , UI_IdTag , UI_IdTag , UI_FileAttr)), this,
            SLOT(procRecvFile(unsigned long, UI_IdTag, UI_IdTag, UI_FileAttr)));
    connect(m_manager, SIGNAL(SIG_FileTransfer(UI_FileCmd , UI_IdTag , int)), this,
            SLOT(procRecvProgress(UI_FileCmd, UI_IdTag, int)));
    connect(m_friendPanel, SIGNAL(currentChanged ( RTXFriendItem * )), this,
            SLOT(procChangeTalkWithFriend(RTXFriendItem *)));
    connect(m_friendPanel, SIGNAL(SIG_StartFlicker()), m_friendTop, SLOT(startFlicker()));
    connect(m_friendPanel, SIGNAL(SIG_StopFlicker()), m_friendTop, SLOT(stopFlicker()));
    connect(m_friendTop, SIGNAL(clicked()), this, SLOT(procFriendClicked()));
    connect(m_groupTop, SIGNAL(clicked()), this, SLOT(procGroupClicked()));
    connect(m_groupPanel, SIGNAL(currentChanged ( RTXGroupItem * )), this,
            SLOT(procChangeTalkWithGroup(RTXGroupItem *)));
    connect(m_groupPanel, SIGNAL(SIG_StartFlicker()), m_groupTop, SLOT(startFlicker()));
    connect(m_groupPanel, SIGNAL(SIG_StopFlicker()), m_groupTop, SLOT(stopFlicker()));
    connect(m_input, SIGNAL(sendMSG(QString)), this, SLOT(procSendMSG(QString)));
    connect(m_tools, SIGNAL(clicked(int)), this, SLOT(procToolButtonClicked(int)));
    connect(m_manager, SIGNAL(SIG_RecvMSG(unsigned long, UI_IdTag, QString)), this,
            SLOT(procRecvMSG(unsigned long, UI_IdTag, QString)));
    connect(m_manager, SIGNAL(SIG_RecvHeartMSG(unsigned long)), m_friendPanel,
            SLOT(procRecvHeartMSG(unsigned long)));
    connect(m_manager, SIGNAL(SIG_RecvGroup(QString)), this, SLOT(procRecvGroup(QString)));
    connect(m_manager, SIGNAL(SIG_ExitGroup(unsigned long, UI_IdTag)), this,
            SLOT(procRecvExitGroup(unsigned long, UI_IdTag)));
    connect(m_friendPanel, SIGNAL(SIG_StartFlicker()), this, SLOT(procStartFlicker()));
    connect(m_friendPanel, SIGNAL(SIG_StopFlicker()), this, SLOT(procStopFlicker()));
    connect(m_groupPanel, SIGNAL(SIG_StartFlicker()), this, SLOT(procStartFlicker()));
    connect(m_groupPanel, SIGNAL(SIG_StopFlicker()), this, SLOT(procStopFlicker()));
    connect(m_searchTimer, SIGNAL(timeout()), this, SLOT(procAutoSearch()));
    connect(m_updateTimer, SIGNAL(timeout()), this, SLOT(procUpdate()));
}

void RTXMainWnd::initTitleWidgets()
{
    for (int i = 0; i < 4; i++)
        m_menus[i] = 0;
    QString normal, clk, gry;
    for (int i = 0; i < 5; i++) {
        normal = clk = gry = s_titlePics[i];
        if (normal.length() != 0) {
            clk += "_clk";
            gry += "_gry";
        }
        m_titleButtons[i] = new NK2SkinButton((QWidget *)customBar(), rtxLoadPixmap(normal),
                                              rtxLoadPixmap(clk), rtxLoadPixmap(gry),
                                              tr(s_titleTexts[i]));
        connect(m_titleButtons[i], SIGNAL(clicked()), this, SLOT(procTitleButtonClicked()));
#ifdef NOAH_HOST_PORT
        m_titleButtons[i]->setFocusPolicy(NoFocus);
#endif
    }
}

int RTXMainWnd::GetButtonWidth(WindowDecorationInterface::Button b)
{
    if (b == WindowDecorationInterface::ExtraA)
        return 1;
    return NK2Widget::GetButtonWidth(b);
}

void RTXMainWnd::layoutAll()
{
    if (m_full) {
        hideWelcome();
        m_left->hide();
        m_input->setGeometry(0, 0, 320, 48);
        m_tools->setGeometry(0, m_input->y() + m_input->height(), 320, 29);
        m_hint->setGeometry(0, m_tools->y() + m_tools->height(), 320, 17);
        m_view->setGeometry(0, m_hint->y() + m_hint->height(), 320, 120);
        m_input->setBackgroundPixmap(rtxLoadPixmap("inputedit_full_bg"));
        m_tools->setBackgroundPixmap(rtxLoadPixmap("toolbox_full_bg"));
        m_flicker->move(314 - m_flicker->width(), 4);
        if (m_flicker->isFlicking())
            m_flicker->show();
    } else {
        m_left->show();
        m_input->setGeometry(87, 0, 233, 48);
        m_tools->setGeometry(87, m_input->y() + m_input->height(), 233, 29);
        m_hint->setGeometry(87, m_tools->y() + m_tools->height(), 233, 17);
        m_view->setGeometry(87, m_hint->y() + m_hint->height(), 233, 120);
        m_input->setBackgroundPixmap(rtxLoadPixmap("inputedit_bg"));
        m_tools->setBackgroundPixmap(rtxLoadPixmap("toolbox_bg"));
        m_flicker->move(227 - m_flicker->width(), 4);
        m_flicker->hide();
    }
    if (!m_input->isVisible())
        m_input->show();
    if (!m_tools->isVisible())
        m_tools->show();
    if (!m_hint->isVisible())
        m_hint->show();
    if (!m_view->isVisible())
        m_view->show();
    m_input->setFocus();
    int h = m_hint->height() + m_view->height();
    s_viewRect = QRect(m_tools->x(), m_hint->y() + 26, m_tools->width(), h);
#ifdef NOAH_HOST_RESIZE
    if (m_files)
        hostLayout();
#endif
}

#ifdef NOAH_HOST_RESIZE
// Any size: the messages and the lists get the room. At the device's size it is the vendor's layout.
void RTXMainWnd::hostLayout()
{
    const int w = width(), h = height(), x = m_full ? 0 : 87;
    const char *const full = m_full ? "full_" : "";
    m_left->setGeometry(0, 0, 87, h);
    stretchBackground(m_left, "left_bg");
    QWidget *const inLeft[] = { m_facePanel, m_friendPanel, m_groupPanel };
    for (int i = 0; i < 3; i++) {
        PARENT_BACKGROUND(inLeft[i], m_left)
    }
    const int list = h - 214 + 128;
    m_friendPanel->setFixedSize(85, list);
    m_groupPanel->setFixedSize(85, list);
    layoutPanel(m_friendPanel->isVisibleTo(m_left) ? 1 : m_groupPanel->isVisibleTo(m_left) ? 2 : 0);
    m_input->setGeometry(x, 0, w - x, 48);
    m_tools->setGeometry(x, 48, w - x, 29);
    m_hint->setGeometry(x, 77, w - x, 17);
    m_view->setGeometry(x, 94, w - x, h - 94);
    stretchBackground(m_input, QString("inputedit_%1bg").arg(full));
    stretchBackground(m_tools, QString("toolbox_%1bg").arg(full));
    stretchBackground(m_hint, "systemhint_bg");
    m_flicker->move(w - x - 6 - m_flicker->width(), 4);
    s_viewRect = QRect(x, 103, w - x, h - 77);
    if (m_welcome) {
        m_welcome->setGeometry(x, 77, w - x, h - 77);
        m_welcome->setBackgroundPixmap(rtxLoadPixmap("output_popup_bg"));
    }
    QWidget *const popups[] = { m_faceSelector, m_fontSelector };
    for (int i = 0; i < 2; i++) {
        if (popups[i]) {
            QRect r = s_viewRect;       // on the screen
            if (popups[i]->isTopLevel()) {
                const QPoint shift = noahWindowShift(this);
                r.moveBy(shift.x(), shift.y());
            }
            r.setSize(r.size().expandedTo(QSize(233, 137)));
            popups[i]->setGeometry(r);
            stretchBackground(popups[i], QString("output_popup_%1bg").arg(full));
        }
    }
    m_files->setGeometry(0, 0, w, h);
}

void RTXMainWnd::resizeEvent(QResizeEvent *e)
{
    NK2Widget::resizeEvent(e);
    if (m_left && m_files)
        hostLayout();
}
#endif

void RTXMainWnd::layoutPanel(int which)
{
    if (which == 0) {
        m_friendPanel->hide();
        m_groupTop->move(1, m_friendTop->y() + m_friendTop->height() + 2);
        m_groupPanel->hide();
    } else if (which == 1) {
        m_friendPanel->move(1, m_friendTop->y() + m_friendTop->height() + 2);
        m_friendPanel->show();
        m_groupTop->move(1, m_friendPanel->y() + m_friendPanel->height() + 2);
        m_groupPanel->hide();
    } else if (which == 2) {
        m_friendPanel->hide();
        m_groupTop->move(1, m_friendTop->y() + m_friendTop->height() + 2);
        m_groupPanel->show();
        m_groupPanel->move(1, m_groupTop->y() + m_groupTop->height() + 2);
    }
}

void RTXMainWnd::showWelcome()
{
    if (!m_welcome) {
        m_welcome = new RTXWelcome(this);
        m_welcome->setBackgroundPixmap(rtxLoadPixmap("output_popup_bg"));
    }
    QRect r = s_viewRect;
    r.setTop(r.top() - 26);
    m_welcome->setGeometry(r);
    m_welcome->show();
}

void RTXMainWnd::hideWelcome()
{
    if (m_welcome && m_welcome->isVisible()) {
        m_welcome->hide();
        if (m_welcome) {
            delete m_welcome;
            m_welcome = 0;
        }
    }
}

void RTXMainWnd::showEvent(QShowEvent *e)
{
    QWidget::showEvent(e);
    QTimer::singleShot(0, this, SLOT(login()));
}

void RTXMainWnd::keyPressEvent(QKeyEvent *e)
{
    if (e)
        NK2Widget::keyPressEvent(e);
}

// Closes the list of the files first; the program stays while a file is transferred
void RTXMainWnd::closeEvent(QCloseEvent *e)
{
    if (m_files->isVisible()) {
        for (int i = 0; i < 5; i++)
            m_titleButtons[i]->show();
        layoutAll();
        m_files->hide();
        return;
    }
    if (!m_files->allFinished()) {
        procFileProgress();
        NK2MessageBox::warning(this, "", tr("文件传输中，无法退出程序"));
        return;
    }
    g_selfInfo.state = UI_OffLine;
    UI_UserInfoChange(&g_selfInfo);
    NK2Widget::closeEvent(e);
}

// Without a name the user has to enter the card first
void RTXMainWnd::login()
{
    QString name = GBK_QSTRING(g_selfInfo.name);
#ifdef NOAH_HOST_PORT           // also shown again after it was hidden
    static bool once = FALSE;
    if (once)
        return;
    once = TRUE;
#endif
    if (name == QString::null || name == "") {
        if (!procOptionUserClicked())
            qApp->quit();
        else
            QTimer::singleShot(50, this, SLOT(connectNetwork()));
    } else {
        connectNetwork();
    }
}

void RTXMainWnd::connectNetwork()
{
    puts(__PRETTY_FUNCTION__);
#ifdef NOAH_HOST_PORT
    // Nothing goes out before the user agrees, once for each network. Without it the
    // program stays open, 刷新网络 asks again.
    char network[32];
    if (UI_GetNetwork(network) != 0) {
        QMessageBox::warning(this, tr("诺亚即时通"), tr("没有找到局域网。\n连接网络后请点击【刷新网络】。"), tr("确定"));
        return;
    }
    if (g_strNetwork != network) {
        if (QMessageBox::information(this, tr("诺亚即时通"),
                                     tr("要连接局域网 %1 吗？\n\n您的用户信息（姓名、性别、生日、\n学校、爱好和备注）会发给该网络中\n的"
                                        "所有人。信息和文件都不加密。").arg(network),
                                     tr("连接"), tr("取消"), QString::null, 1, 1) != 0)
            return;
        g_strNetwork = network;
        saveConfig();
    }
#endif
    NK2WaitDialog *wait = new NK2WaitDialog(tr("正在连接网络，请稍候..."), this);
    wait->start();
    qApp->processEvents();
    if (UI_InitDevice(&g_selfInfo) != 0) {
        wait->stop();
        if (wait)
            delete wait;
#ifdef NOAH_HOST_PORT           // the program stays open
        QMessageBox::warning(this, tr("诺亚即时通"),
                             tr("网络连接失败。\n端口 2423 可能已被使用。"), tr("确定"));
        return;
#endif
        NK2MessageBox::setCloseTime(5000);
        NK2MessageBox::warning(this, "", tr("网络连接失败，请检查网络设置"));
        NK2MessageBox::setCloseTime(2000);
        qApp->quit();
    } else {
        UI_ULONG id;
        UI_GetHostId(&id);
        g_selfInfo.id = id;
        procChangeTalkWithFriend(0);
        m_searchTimer->start(5000);
        m_updateTimer->start(400);
        wait->stop();
        if (wait)
            delete wait;
    }
}

// Until the first card has arrived
void RTXMainWnd::procAutoSearch()
{
    UI_FreshUser(&g_selfInfo);
}

// Vendor bug: events are handled while the lock is held. A click on a file's button among them reaches
// FileTransferDlg::slotProComm(), which waits for the same lock for ever (read, not tried).
void RTXMainWnd::procUpdate()
{
#ifdef NOAH_HOST_PORT           // nothing here needs it, and a click handled in it would hang
    return;
#endif
    if (pthread_mutex_trylock(&g_UI_Mutex) == 0) {
        qApp->processEvents();
        pthread_mutex_unlock(&g_UI_Mutex);
    }
}

void RTXMainWnd::procTestButtonClicked()
{
}

void RTXMainWnd::procOptionClicked()
{
}

void RTXMainWnd::procTitleButtonClicked()
{
    char name[20] = "";
    QPixmap pm;
    int i;
    for (i = 0; i < 5; i++) {
        if (sender() == m_titleButtons[i])
            break;
    }
    if (i < 4) {
        if (!m_menus[i]) {
            m_menus[i] = new QPopupMenu(this);
            m_menus[i]->setFont(font());
            for (long j = 0; strcmp(MENU_TEXTS[i][j], "") != 0; j++) {
                if (strcmp(MENU_TEXTS[i][j], "-") == 0) {
                    m_menus[i]->insertSeparator();
                    continue;
                }
                sprintf(name, "menu_%ld_%ld", (long)i + 1, j + 1);
                pm = rtxLoadPixmap(name);
                if (pm.isNull())
                    m_menus[i]->insertItem(tr(MENU_TEXTS[i][j]), j);
                else
                    m_menus[i]->insertItem(QIconSet(pm), tr(MENU_TEXTS[i][j]), j);
                if (i == 0 && g_selfInfo.state == j)
                    m_menus[0]->setItemChecked(j, TRUE);
                if (i == 2 && j == 0 && !m_friend && !m_group)
                    m_menus[2]->setItemEnabled(0, FALSE);
                if (i == 2 && j == 1 && !m_friend && !m_group)
                    m_menus[2]->setItemEnabled(1, FALSE);
                if (i == 2 && j == 2 && m_files->nodeCount() == 0)
                    m_menus[2]->setItemEnabled(2, FALSE);
                if (i == 1 && (j == 1 || j == 2) && !m_group)
                    m_menus[1]->setItemEnabled(j, FALSE);
            }
        }
#ifdef NOAH_HOST_RESIZE         // below its button
        const QPoint at = mapToGlobal(QPoint(width() - 320 + s_menuPos[i].x(), 0));
        int cmd = m_menus[i]->exec(at) + i * 100;
#else
        int cmd = m_menus[i]->exec(s_menuPos[i]) + i * 100;
#endif
        switch (cmd) {
        case 0:
        case 1:
        case 2:
        case 3:
            procChangeUserState(cmd % 100);
            break;
        case 100:
            procGroupCreate();
            break;
        case 101:
            procGroupEdit();
            break;
        case 102:
            procGroupExit();
            break;
        case 200:
            procOperateInfo();
            break;
        case 201:
            procSendFileClicked();
            break;
        case 202:
            procFileProgress();
            break;
        case 203:
            procOperateUpdate();
            break;
        case 300:
            if (procOptionUserClicked())
                UI_UserInfoChange(&g_selfInfo);
            break;
        case 301:
            procOptionLoginClicked();
            break;
        case 302:
            procOptionSoundClicked();
            break;
        case 303:
            procOptionAboutClicked();
            break;
        }
        if (m_menus[i]) {
            delete m_menus[i];
            m_menus[i] = 0;
        }
    }
}

void RTXMainWnd::procToolButtonClicked(int no)
{
    switch (no) {
    case 0:
        procFontClicked();
        break;
    case 1:
        procFaceClicked();
        break;
    case 2:
        procSendFileClicked();
        break;
    case 3:
        procFullClicked();
        break;
    }
}

bool RTXMainWnd::procOptionUserClicked()
{
    RTXInformationWnd wnd(this);
    if (wnd.exec(TRUE) == QDialog::Accepted) {
        m_facePanel->setUserInfo(g_selfInfo);
        return TRUE;
    }
    return FALSE;
}

bool RTXMainWnd::procOptionSoundClicked()
{
    RTXSoundWnd wnd(this);
    if (wnd.exec(TRUE) == QDialog::Accepted)
        return TRUE;
    return FALSE;
}

void RTXMainWnd::procOptionAboutClicked()
{
    RTXAboutWnd wnd(this);
    wnd.exec(TRUE);
}

void RTXMainWnd::procOptionLoginClicked()
{
    RTXLoginSet wnd(this);
    wnd.exec(TRUE);
}

void RTXMainWnd::procGroupCreate()
{
    RTXGroup group;
    group.id.host = g_selfInfo.id;
    group.id.no = ++s_groupNo;
    group.name = "";
    group.users.setAutoDelete(TRUE);
    RTXGroupWnd wnd(&group, m_friendPanel->items(), 0, this);
    if (wnd.exec(TRUE) == QDialog::Accepted) {
        m_manager->sendGroupInfo(group);
        m_groupPanel->procAddItem(group);
    } else {
        s_groupNo--;
    }
}

void RTXMainWnd::procGroupEdit()
{
    if (m_group) {
        if (m_group->groupInfo()->id.host == g_selfInfo.id) {
            RTXGroup group = *m_group->groupInfo();
            RTXGroupWnd wnd(&group, m_friendPanel->items(), 1, this);
            if (wnd.exec(TRUE) == QDialog::Accepted) {
                m_manager->sendGroupInfo(group);
                m_groupPanel->procAddItem(group);
                if (m_group && m_groupPanel->itemByID(group.id) == m_group)
                    setTalkObjectText(group.name);
            }
        } else {
            NK2MessageBox::warning(this, "", tr("您非本会话组创建者，没有权限编辑"));
        }
    } else {
        NK2MessageBox::warning(this, "", tr("请选择会话组"));
    }
}

void RTXMainWnd::procGroupExit()
{
    if (m_group) {
        RTXGroup group = *m_group->groupInfo();
        m_manager->exitGroup(g_selfInfo.id, group);
        m_groupPanel->removeItem(m_group);
    } else {
        NK2MessageBox::warning(this, "", tr("请选择会话组"));
    }
}

void RTXMainWnd::procRecvGroup(RTXGroup group)
{
    m_groupPanel->procAddItem(group);
}

void RTXMainWnd::procRecvGroup(QString text)
{
    RTXGroup group;
    if (StringToGroup(text, &group)) {
#ifdef NOAH_HOST_PORT           // another computer can send any number
        if (group.users.count() > 256 || (!m_groupPanel->itemByID(group.id) && m_groupPanel->item(99)))
            return;
#endif
        m_groupPanel->procAddItem(group);
        if (m_group && m_groupPanel->itemByID(group.id) == m_group)
            setTalkObjectText(group.name);
    }
}

void RTXMainWnd::procSendFileClicked()
{
    qDebug("%s", __PRETTY_FUNCTION__);
    unsigned long user;
    UI_IdTag qid;
    if (m_friend) {
        user = m_friend->friendInfo()->id;
        qid.host = 0;
        qid.no = 0;
    } else if (m_group) {
        user = 0;
        // Vendor bug: this is another variable, and what sendFile() gets below is not set
#ifdef __mips__
        UI_IdTag qid = m_group->groupInfo()->id;
#else
        qid = m_group->groupInfo()->id;
#endif
    } else {
        NK2MessageBox::warning(this, "", tr("请选择接收对象"));
        return;
    }
    NMFileBrowser browser(this, 0, TRUE);
    browser.setMultiSelection(FALSE);
    browser.changeCaption(tr("请选择文件"));
    browser.setDir("/mnt/UsrDisk");
    if (browser.exec(TRUE) == QDialog::Accepted) {
        QString path = browser.selectedItem()->getFilePath();
        if (user) {
            if (sendFile(user, qid, path) != 0)
                printf("Error: send file to %lu failed\n", user);
        } else {
            for (int i = 0; i < m_group->groupInfo()->users.count(); i++) {
                user = *m_group->groupInfo()->users.at(i);
                if (user != g_selfInfo.id) {
                    if (sendFile(user, qid, path) != 0)
                        printf("Error: send file to %lu failed\n", user);
                }
            }
        }
    }
}

int RTXMainWnd::sendFile(unsigned long user, UI_IdTag qid, QString path)
{
    puts(__PRETTY_FUNCTION__);
    UI_IdTag fid;
    fid.host = 0;
    UI_GetHostId(&fid.host);
    struct timeval tv;
    gettimeofday(&tv, 0);
    fid.no = tv.tv_sec % 86400 * 1000 + tv.tv_usec / 1000;
#ifdef NOAH_HOST_PORT           // for a group: several in the same millisecond
    static UI_ULONG last = 0;
    if (fid.no <= last && last - fid.no < 10000)
        fid.no = last + 1;
    last = fid.no;
#endif
#ifdef __mips__
    printf(">>>>^@^<<<<:fid is (%lu, %lu)\n", fid.host, fid.no);
#else
    printf(">>>>^@^<<<<:fid is (%u, %u)\n", fid.host, fid.no);
#endif
    QFileInfo info(path);
    if (!info.exists())
        return -1;
    FileTransferNode *node = new FileTransferNode;
    memcpy(&node->fid, &fid, sizeof(fid));
    node->file = info.fileName();
    node->size = info.size();
    node->send = TRUE;
    node->state = FileTransferNode::Waiting;
    node->done = 0;
    RTXFriendPanel *panel = RTXFriendPanel::Instance();
    if (panel) {
        RTXFriendItem *item = panel->itemByID(user);
        if (item)
            node->user = GBK_QSTRING(item->friendInfo()->name);
        else
            node->user = QString::number(user);
    } else {
        node->user = QString::number(user);
    }
    pthread_mutex_lock(&g_fileTransferListMutex);
    g_fileTransferList.append(node);
    if (m_files)
        m_files->addNode(node);
    pthread_mutex_unlock(&g_fileTransferListMutex);
    QCString s = GBK_CSTRING(path);
    char buf[256];
    memset(buf, 0, 256);
    // vendor: no check of the length
#ifdef __mips__
    strcpy(buf, s.data());
#else
    strncpy(buf, s.data(), sizeof(buf) - 1);
#endif
    // vendor: the result is not checked
#ifdef NOAH_HOST_PORT
    if (UI_SendFile(user, qid, fid, s.data()) != 0) {
        node->state = FileTransferNode::Error;
        m_files->freshNode(node);
        return -1;
    }
#else
    UI_SendFile(user, qid, fid, buf);
#endif
    return 0;
}

// Somebody wants to send a file
void RTXMainWnd::procRecvFile(unsigned long user, UI_IdTag qid, UI_IdTag fid, UI_FileAttr attr)
{
    puts(__PRETTY_FUNCTION__);
    FileTransferNode *node = new FileTransferNode;
    memcpy(&node->fid, &fid, sizeof(fid));
    node->file = GBK_QSTRING(attr.name);
    node->size = attr.size;
    node->state = FileTransferNode::Waiting;
    node->done = 0;
    node->send = FALSE;
    RTXFriendPanel *panel = RTXFriendPanel::Instance();
    if (panel) {
        RTXFriendItem *item = panel->itemByID(user);
        if (item)
            node->user = GBK_QSTRING(item->friendInfo()->name);
        else
            node->user = QString::number(user);
    } else {
        node->user = QString::number(user);
    }
    if (!m_files)
        m_files = new FileTransferDlg(this);
    if (!m_files->isVisible())
        procFileProgress();
    pthread_mutex_lock(&g_fileTransferListMutex);
    g_fileTransferList.append(node);
    m_files->addNode(node);
    pthread_mutex_unlock(&g_fileTransferListMutex);
}

// The last offset for each state, until FileTransferDlg::fileProgress() takes it
void RTXMainWnd::procRecvProgress(UI_FileCmd cmd, UI_IdTag fid, int offset)
{
    pthread_mutex_lock(&g_progressMutex);
    T_FileProgress *p = 0;
    int i;
    for (i = 0; i < g_progressList.count(); i++) {
        p = g_progressList.at(i);
        if (!p)
            break;
        if (p->fid.host == fid.host && p->fid.no == fid.no && p->cmd == cmd) {
            p->offset = offset;
            break;
        }
    }
    if (!p || g_progressList.count() == i) {
        p = new T_FileProgress;
        p->cmd = cmd;
        p->fid = fid;
        p->offset = offset;
        g_progressList.append(p);
    }
    pthread_mutex_unlock(&g_progressMutex);
}

// Shows the list of the files at the place of everything else
void RTXMainWnd::procFileProgress()
{
    puts(__PRETTY_FUNCTION__);
    Global::hideInputMethod();
    for (int i = 0; i < 5; i++)
        m_titleButtons[i]->hide();
    for (int i = 0; i < 4; i++) {
        if (m_menus[i])
            m_menus[i]->hide();
    }
    if (m_faceSelector)
        m_faceSelector->hide();
    if (m_fontSelector)
        m_fontSelector->hide();
    m_left->hide();
    m_input->hide();
    m_tools->hide();
    m_hint->hide();
    m_view->hide();
#ifdef NOAH_HOST_RESIZE
    m_files->show();
    m_files->raise();
#else
    m_files->showMaximized();
#endif
    m_files->setFocus();
}

void RTXMainWnd::procFriendClicked()
{
    layoutPanel(1);
}

void RTXMainWnd::procGroupClicked()
{
    layoutPanel(2);
}

void RTXMainWnd::procFontClicked()
{
    qDebug("%s", __PRETTY_FUNCTION__);
    Global::hideInputMethod();
    if (!m_fontSelector) {
        m_fontSelector = new RTXFontSelector(this);
        m_fontSelector->setFontSize(g_iFontSize);
        m_fontSelector->setFontName(g_strFontName);
        m_fontSelector->setFontColor(g_iFontColor);
        connect(m_fontSelector, SIGNAL(fontColorChanged(int)), this, SLOT(procFontColorChanged(int)));
        connect(m_fontSelector, SIGNAL(fontSizeChanged(int)), this, SLOT(procFontSizeChanged(int)));
        connect(m_fontSelector, SIGNAL(fontNameChanged(QString)), this,
                SLOT(procFontNameChanged(QString)));
    }
    m_fontSelector->setGeometry(s_viewRect);
    if (m_full)
        m_fontSelector->setBackgroundPixmap(rtxLoadPixmap("output_popup_full_bg"));
    else
        m_fontSelector->setBackgroundPixmap(rtxLoadPixmap("output_popup_bg"));
#ifdef NOAH_HOST_RESIZE
    hostLayout();
#endif
    m_fontSelector->show();
}

void RTXMainWnd::procFaceClicked()
{
    qDebug("%s", __PRETTY_FUNCTION__);
    Global::hideInputMethod();
    if (!m_faceSelector) {
        m_faceSelector = new RTXFaceSelector(this);
        connect(m_faceSelector, SIGNAL(selected(QString)), m_input, SLOT(insert(QString)));
    }
    m_faceSelector->setGeometry(s_viewRect);
    if (m_full)
        m_faceSelector->setBackgroundPixmap(rtxLoadPixmap("output_popup_full_bg"));
    else
        m_faceSelector->setBackgroundPixmap(rtxLoadPixmap("output_popup_bg"));
#ifdef NOAH_HOST_RESIZE
    hostLayout();
#endif
    m_faceSelector->show();
}

void RTXMainWnd::procImageClicked()
{
    qDebug("%s", __PRETTY_FUNCTION__);
}

void RTXMainWnd::procDrawClicked()
{
    qDebug("%s", __PRETTY_FUNCTION__);
    Global::hideInputMethod();
}

void RTXMainWnd::procFullClicked()
{
    qDebug("%s", __PRETTY_FUNCTION__);
    m_full = !m_full;
    if (m_full) {
        QString normal, clk, gry;
        normal = clk = gry = "tool_natural";
        clk += "_clk";
        gry += "_gry";
        NK2SkinButton *button = new NK2SkinButton(m_tools, rtxLoadPixmap(normal), rtxLoadPixmap(clk),
                                                  rtxLoadPixmap(gry), tr("常规"));
        button->setFrame(TRUE);
        m_tools->setToolButton(3, button);
    } else {
        QString normal, clk, gry;
        normal = clk = gry = "tool_full";
        clk += "_clk";
        gry += "_gry";
        NK2SkinButton *button = new NK2SkinButton(m_tools, rtxLoadPixmap(normal), rtxLoadPixmap(clk),
                                                  rtxLoadPixmap(gry), tr("满屏"));
        button->setFrame(TRUE);
        m_tools->setToolButton(3, button);
    }
    layoutAll();
}

// A text at the end of what is shown
#define SHOW_TEXT(s)                                            \
    if (m_view->text() == "")                                   \
        m_view->setText(s);                                     \
    else                                                        \
        m_view->append(s);                                      \
    m_view->setContentsPos(0, m_view->contentsHeight());        \
    m_view->viewport()->update()

void RTXMainWnd::procSendMSG(QString text)
{
    if (text == "") {
        NK2MessageBox::warning(this, "", tr("不能发送空信息"));
        return;
    }
    if (m_friend) {
        unsigned long user = m_friend->friendInfo()->id;
        char color[10];
        sprintf(color, "#%06X", g_iFontColor);
        QString msg;
        text.replace(QRegExp("<"), "&lt;");
        text.replace(QRegExp(">"), "&gt;");
        if (g_strFontName != "")
            msg = QString("<font color=\"%1\" size=\"%1\" face=\"%1\">")
                      .arg(color)
                      .arg(fontSizeToNum(g_strFontName, g_iFontSize))
                      .arg(g_strFontName)
                + text + QString("</font>");
        else
            msg = QString("<font color=\"%1\">").arg(color) + text + QString("</font>");
        UI_IdTag qid;
        qid.no = 0;
        qid.host = 0;
        if (m_manager->sendMSG(user, qid, msg) == 0) {
            msg = GBK_QSTRING(g_selfInfo.name) + tr(" 说： ") + msg;
            m_friend->sendMessage(msg);
            SHOW_TEXT(msg);
            m_input->clear();
        } else {
            NK2MessageBox::warning(this, "", tr("发送信息失败"));
        }
    } else if (m_group) {
        // Vendor bug: < and > are not replaced here
        UI_IdTag qid = m_group->groupInfo()->id;
        char color[10];
        sprintf(color, "#%06X", g_iFontColor);
        QString msg;
#ifndef __mips__
        text.replace(QRegExp("<"), "&lt;");
        text.replace(QRegExp(">"), "&gt;");
#endif
        if (g_strFontName != "")
            msg = QString("<font color=\"%1\" size=\"%1\" face=\"%1\">")
                      .arg(color)
                      .arg(fontSizeToNum(g_strFontName, g_iFontSize))
                      .arg(g_strFontName)
                + text + QString("</font>");
        else
            msg = QString("<font color=\"%1\">").arg(color) + text + QString("</font>");
        for (int i = 0; i < m_group->groupInfo()->users.count(); i++) {
            unsigned long user = *m_group->groupInfo()->users.at(i);
            if (user != g_selfInfo.id) {
                if (m_manager->sendMSG(user, qid, msg) != 0)
                    printf("Error: send message to %lu failed\n", user);
            }
        }
        msg = GBK_QSTRING(g_selfInfo.name) + tr(" 说： ") + msg;
        m_group->recvMessage(msg);
        SHOW_TEXT(msg);
        m_input->clear();
    } else {
        NK2MessageBox::warning(this, "", tr("请选择聊天对象"));
    }
}

void RTXMainWnd::procRecvMSG(unsigned long user, UI_IdTag qid, QString text)
{
    if (qid.host == 0) {
        RTXFriendItem *item = m_friendPanel->itemByID(user);
        if (!item)
            return;
        playMessageSound();
        QString msg = GBK_QSTRING(item->friendInfo()->name) + tr(" 说： ") + text;
        item->recvMessage(msg);
        if (item == m_friend) {
            SHOW_TEXT(msg);
        } else {
            item->startFlicker();
        }
    } else {
        RTXGroupItem *item = m_groupPanel->itemByID(qid);
        if (!item)
            return;
        playMessageSound();
        RTXFriendItem *from = m_friendPanel->itemByID(user);
        QString msg;
        if (from)
            msg = GBK_QSTRING(from->friendInfo()->name) + tr(" 说： ") + text;
        else
            msg = QString::number(user) + tr(" 说： ") + text;
        item->recvMessage(msg);
        if (item == m_group) {
            SHOW_TEXT(msg);
        } else {
            item->startFlicker();
        }
    }
}

void RTXMainWnd::procRecvExitGroup(unsigned long user, UI_IdTag qid)
{
    RTXGroupItem *item = m_groupPanel->itemByID(qid);
    if (!item)
        return;
    for (int i = 0; i < item->groupInfo()->users.count(); i++) {
        if (*item->groupInfo()->users.at(i) == user) {
            playMessageSound();
            item->groupInfo()->users.remove(i);
            RTXFriendItem *from = m_friendPanel->itemByID(user);
            if (from) {
                QString msg = tr("【系统消息】 ") + GBK_QSTRING(from->friendInfo()->name)
                    + tr(" 退出了会话组");
                item->recvMessage(msg);
                if (item == m_group) {
                    SHOW_TEXT(msg);
                } else {
                    item->startFlicker();
                }
            }
            break;
        }
    }
}

void RTXMainWnd::procRecvLinkMan(const UI_UserInfo &info)
{
    if (m_searchTimer->isActive())
        m_searchTimer->stop();
    if (m_friend && m_friendPanel->itemByID(info.id) == m_friend)
        setTalkObjectText(GBK_QSTRING(info.name));
    if (info.state == UI_OffLine) {
        int i = 0;
        RTXGroupItem *item = m_groupPanel->item(i);
        while (item) {
            for (int j = 0; j < item->groupInfo()->users.count(); j++) {
                unsigned long user = *item->groupInfo()->users.at(j);
                if (user == info.id) {
                    procRecvExitGroup(user, item->groupInfo()->id);
                    break;
                }
            }
            i++;
            item = m_groupPanel->item(i);
        }
    }
}

void RTXMainWnd::procChangeUserState(int state)
{
    UI_UserState old = g_selfInfo.state;
    if (old == state)
        return;
    g_selfInfo.state = (UI_UserState)state;
    if (UI_UserInfoChange(&g_selfInfo) == 0) {
        m_facePanel->setUserInfo(g_selfInfo);
    } else {
        g_selfInfo.state = old;
        NK2MessageBox::warning(this, "", tr("改变用户状态失败"));
    }
}

void RTXMainWnd::setTalkObjectText(QString name)
{
    if (name == "")
        m_hint->setText(tr("  请选择聊天对象"));
    else
        m_hint->setText(tr("  与 ") + name + tr(" 对话"));
}

void RTXMainWnd::procChangeTalkWithFriend(RTXFriendItem *item)
{
    if (m_group) {
        m_group->setActive(FALSE);
        m_group = 0;
        m_groupPanel->clearCurrent();
    }
    if (m_friend == item && item)
        return;
    if (m_friend != item && m_friend)
        m_friend->setActive(FALSE);
    m_friend = item;
    if (item) {
        hideWelcome();
        m_friend->setActive(TRUE);
        setTalkObjectText(GBK_QSTRING(m_friend->friendInfo()->name));
        QString text;
        const QValueList<QString> &list = m_friend->messages();
        QValueList<QString>::ConstIterator it;
        for (it = list.begin(); it != list.end(); ++it) {
            if (it != list.begin())
                text += "<br/>";
            text += *it;
        }
        m_view->setText(text);
        m_view->setContentsPos(0, m_view->contentsHeight());
        m_view->viewport()->update();
    } else {
        setTalkObjectText("");
        m_view->setText("");
    }
    m_input->setFocus();
}

void RTXMainWnd::procChangeTalkWithGroup(RTXGroupItem *item)
{
    if (m_friend) {
        m_friend->setActive(FALSE);
        m_friendPanel->clearCurrent();
        m_friend = 0;
    }
    if (m_group == item)
        return;
    if (m_group)
        m_group->setActive(FALSE);
    m_group = item;
    if (item) {
        hideWelcome();
        m_group->setActive(TRUE);
        setTalkObjectText(m_group->groupInfo()->name);
        QString text;
        const QValueList<QString> &list = m_group->messages();
        QValueList<QString>::ConstIterator it;
        for (it = list.begin(); it != list.end(); ++it) {
            if (it != list.begin())
                text += "<br/>";
            text += *it;
        }
        m_view->setText(text);
        m_view->setContentsPos(0, m_view->contentsHeight());
        m_view->viewport()->update();
    } else {
        setTalkObjectText("");
        m_view->setText("");
    }
    m_input->setFocus();
}

void RTXMainWnd::procOperateInfo()
{
    if (m_friend) {
        RTXFriendInfoWnd wnd(m_friend->friendInfo(), this);
        wnd.exec(TRUE);
    } else if (m_group) {
        RTXGroup group = *m_group->groupInfo();
        RTXGroupInfoWnd wnd(&group, m_friendPanel->items(), this);
        wnd.exec(TRUE);
    } else {
        NK2MessageBox::warning(this, "", tr("请选择查看对象"));
    }
}

void RTXMainWnd::procOperateUpdate()
{
#ifdef NOAH_HOST_PORT
    if (UI_FreshUser(&g_selfInfo) != 0) {       // not connected yet
        connectNetwork();
        return;
    }
#endif
    m_friendPanel->hideall();
    UI_FreshUser(&g_selfInfo);
}

void RTXMainWnd::procFontColorChanged(int color)
{
    g_iFontColor = color;
    m_input->setFontColor(color);
}

void RTXMainWnd::procFontSizeChanged(int size)
{
    g_iFontSize = size;
    m_input->setFontSize(size);
}

void RTXMainWnd::procFontNameChanged(QString name)
{
    g_strFontName = name;
    m_input->setFontName(name);
}

void RTXMainWnd::procStartFlicker()
{
    m_flicker->startFlicker();
    if (m_full)
        m_flicker->show();
}

void RTXMainWnd::procStopFlicker()
{
    if (!m_friendTop->isFlicking() && !m_groupTop->isFlicking()) {
        m_flicker->stopFlicker();
        m_flicker->hide();
    }
}

void RTXMainWnd::showMessage(QString text)
{
    RTXSystemHint::message(text, this);
}
