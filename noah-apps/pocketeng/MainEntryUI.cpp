#include "MainEntryUI.h"

#include <VIcon2Button.h>
#include <qapplication.h>
#include <qpixmap.h>
#include <stdlib.h>
#include <sys/stat.h>

#include "MainEntryControl.h"
#include "PLCommon.h"
#include "PLObject.h"
#include "ViewHistoryControl.h"

MainEntryUI::MainEntryUI(MainEntryControl *control)
    : NMFullscreenDialog(), m_control(control)
{
    SetTitleVisible(false);
    setBackgroundColor(QColor(Qt::white));
    setBackgroundPixmap(QPixmap(PL_PIC "pl_winbg.png"));
    m_home = getenv("OPIEDIR");
    QPixmap bg(m_home + "/pics/np1000/pocketlistening/" + "pl_main_bg.png");
    setBackgroundPixmap(bg);
    m_enter = new VIcon2Button(m_home + "/pics/np1000/pocketlistening/" + "pl_button_enter.png",
                               m_home + "/pics/np1000/pocketlistening/" + "pl_button_enter_gry.png", this);
    m_enter->move(107, 158);
    connect(m_enter, SIGNAL(clicked()), this, SLOT(procClickedOnBtnEnter()));
    m_quit = new VIcon2Button(m_home + "/pics/np1000/pocketlistening/" + "pl_button_quit.png",
                              m_home + "/pics/np1000/pocketlistening/" + "pl_button_quit_gry.png", this);
    m_quit->move(114, 203);
    connect(m_quit, SIGNAL(clicked()), this, SLOT(close()));
    connect(&m_timer, SIGNAL(timeout()), this, SLOT(PlayBGMusic()));
    StartPlay();
    qApp->setMainWidget(this);
}

MainEntryUI::~MainEntryUI()
{
    if (m_enter) {
        delete m_enter;
        m_enter = 0;
    }
    if (m_quit) {
        delete m_quit;
        m_quit = 0;
    }
}

void MainEntryUI::procClickedOnBtnEnter()
{
    QTimer::singleShot(2, this, SLOT(StopBGMusic()));
    m_control->enter();
    StartPlay();
}

void MainEntryUI::setFocusWnd()
{
    if (m_enter) {
        setFocusProxy(m_enter);
        m_enter->raise();
        qApp->processEvents();
    }
    // RE: a test of the vendor, never connected
    StampDAO *dao = gDAOFactory->createProductStampDAO();
    QDate from(2007, 11, 2);
    QDate to(2007, 11, 6);
    List<StampHistory> *stamps = dao->getStampHistories(gCurrentAccount, from, to);
    delete dao;
    ViewHistoryControl control(stamps, from, true);
    control.showView();
}

void MainEntryUI::PlayBGMusic()
{
    QString path = m_home + "/data/pocketlistening/" + "pl_sound_mainentry.mp3";
    struct stat st;
    stat(path.ascii(), &st);
    int size = st.st_size;
    if (IsMp3OnIdle())
        PlayMP3_File(path.ascii(), 0, size, 0, 9999, 0);
}

void MainEntryUI::StopBGMusic()
{
    m_timer.stop();
    StopMp3();
}

void MainEntryUI::StartPlay()
{
    m_timer.start(60);
}

void MainEntryUI::closeEvent(QCloseEvent *e)
{
    StopBGMusic();
    QDialog::closeEvent(e);
}

void MainEntryUI::paintEvent(QPaintEvent *)
{
}

bool MainEntryUI::event(QEvent *e)
{
    if (e->type() == QEvent::Accel && ((QKeyEvent *)e)->key() == Qt::Key_Escape)
        qApp->closeAllWindows();
    return NMQDialog::event(e);
}
