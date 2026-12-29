#include "GuideUI.h"

#include <VIcon2Button.h>
#include <hwpanel.h>
#include <qapplication.h>
#include <qbitmap.h>
#include <qdatetime.h>
#include <qlabel.h>
#include <qimage.h>
#include <qmovie.h>
#include <qpainter.h>
#include <qpe/config.h>
#include <qpixmap.h>
#include <qtextcodec.h>
#include <spellword.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>

#include "MainEntryControl.h"
#include "PLCommon.h"
#include <qpe/noahrootfs.h>

GuideUI::GuideUI(MainEntryControl *control)
    : NMFullscreenDialog(), m_tablet(0), m_bg(0), m_panel(0), m_word(0), m_control(control)
{
    SetTitleVisible(false);
    setBackgroundColor(QColor(Qt::white));
    m_home = getenv("OPIEDIR");
    m_bg = new QPixmap(m_home + "/pics/np1000/pocketlistening/" + "pl_winbg.png");
    m_screen = new QLabel(this);
    m_screen->setGeometry(0, 0, 320, 240);
    m_screen->setBackgroundColor(QColor(255, 237, 179));
    m_screen->setPixmap(*m_bg);
    m_screen->installEventFilter(this);
    setBackgroundPixmap(*m_bg);
    QPixmap man(m_home + "/pics/np1000/pocketlistening/" + "pl_guideman.gif");
    m_man = new QLabel(this);
    m_man->setGeometry(12, 80, man.width(), man.height());
    m_man->setBackgroundColor(QColor(255, 237, 179));
    m_man->setPixmap(man);
    QMovie movie(m_home + "/pics/np1000/pocketlistening/" + "pl_guideman.gif");
    m_man->setMovie(movie);
    m_btnDemo = new VIcon2Button(m_home + "/pics/np1000/pocketlistening/" + "pl_button_showdemo.png",
                                 m_home + "/pics/np1000/pocketlistening/" + "pl_button_showdemo_on.png", this);
    m_btnDemo->move(175, 145);
    connect(m_btnDemo, SIGNAL(clicked()), this, SLOT(procClickedOnBtnDemo()));
    m_btnSkipDemo = new VIcon2Button(m_home + "/pics/np1000/pocketlistening/" + "pl_button_skipdemo.png",
                                     m_home + "/pics/np1000/pocketlistening/" + "pl_button_skipdemo_on.png", this);
    m_btnSkipDemo->move(176, 186);
    connect(m_btnSkipDemo, SIGNAL(clicked()), this, SLOT(procClickedOnBtnSkipDemo()));
    m_btnGo = new VIcon2Button(m_home + "/pics/np1000/pocketlistening/" + "pl_guide_button_cont.png",
                               m_home + "/pics/np1000/pocketlistening/" + "pl_guide_button_cont_on.png", this);
    m_btnGo->move(242, 0);
    connect(m_btnGo, SIGNAL(clicked()), this, SLOT(procClickedOnBtnGo()));
    m_stop = 0;
    m_step = 0;
    connect(&m_handTimer, SIGNAL(timeout()), this, SLOT(HandFrameWink()));
    connect(&m_goTimer, SIGNAL(timeout()), this, SLOT(BtnGoWink()));
    connect(&m_speakerTimer, SIGNAL(timeout()), this, SLOT(SpeakerWink()));
    m_panel = new HWPanel(this);
    m_panel->setGeometry(20, 152, 188, 68);
    m_word = new spellword(this);
    m_word->setGeometry(20, 55, 150, 38);
    m_word->setBackgroundColor(QColor(Qt::white));
    m_word->wordIntroduction("I'm the best");
    connect(m_panel, SIGNAL(signalSendChar(WORD)), m_word, SLOT(receiveChar(WORD)));
    m_panel->hide();
    m_word->hide();
    InitWindow();
    printf("==GuideUI==readConfigInfo=========\n");
    readConfigInfo();
}

GuideUI::~GuideUI()
{
    if (m_man) {
        delete m_man;
        m_man = 0;
    }
    if (m_btnDemo) {
        delete m_btnDemo;
        m_btnDemo = 0;
    }
    if (m_btnSkipDemo) {
        delete m_btnSkipDemo;
        m_btnSkipDemo = 0;
    }
    if (m_btnGo) {
        delete m_btnGo;
        m_btnGo = 0;
    }
    if (m_bg) {
        delete m_bg;
        m_bg = 0;
    }
    if (m_tablet) {
        delete m_tablet;
        m_tablet = 0;
    }
    if (m_screen) {
        delete m_screen;
        m_screen = 0;
    }
    if (m_panel) {
        delete m_panel;
        m_panel = 0;
    }
    if (m_word) {
        delete m_word;
        m_word = 0;
    }
    m_handTimer.stop();
    m_goTimer.stop();
    m_speakerTimer.stop();
}

void GuideUI::showView()
{
    exec(false);
}

void GuideUI::readConfigInfo()
{
    Config cfg("hwsetting");
    cfg.setGroup("interval");
    m_interval = cfg.readNumEntry("value", 500);
    cfg.setGroup("lineWidth");
    int width = cfg.readNumEntry("value", 2);
    cfg.setGroup("LineColor");
    int red = cfg.readNumEntry("red", 255);
    int green = cfg.readNumEntry("green", 0);
    int blue = cfg.readNumEntry("blue", 0);
    m_lineWidth = width;
    m_lineColor = QColor(red, green, blue);
}

void GuideUI::InitWindow()
{
    m_btnDemo->hide();
    m_btnSkipDemo->hide();
    m_man->show();
    m_btnGo->show();
    m_step = 0;
    if (m_bg) {
        delete m_bg;
        m_bg = 0;
    }
    m_bg = new QPixmap(m_home + "/pics/np1000/pocketlistening/" + "pl_winbg.png");
    QPixmap text(m_home + "/pics/np1000/pocketlistening/" + "pl_guide_text1.png");
    ShowTextMsg(110, 50, text);
    m_skip = 1;
    m_go = 1;
    m_pron = 0;
    m_tips = 0;
    m_answer = 0;
    m_make = 0;
    m_study = 0;
    m_redo = 0;
    DrawControl();
    m_sound = m_home + "/data/pocketlistening/" + "pl_sound_guideword1.mp3";
    QTimer::singleShot(200, this, SLOT(PlayMP3()));
    m_goTimer.start(500);
    m_go = 1;
}

void GuideUI::paintEvent(QPaintEvent *)
{
}

void GuideUI::closeEvent(QCloseEvent *e)
{
    m_stop = 1;
    StopMp3();
    QDialog::closeEvent(e);
}

bool GuideUI::event(QEvent *e)
{
    if (e->type() == QEvent::Accel) {
        if (((QKeyEvent *)e)->key() == Qt::Key_Escape) {
            m_stop = 1;
            m_control->guideUIClosed();
        }
    } else if (e->type() == QEvent::WindowActivate) {
        update();
        qApp->processEvents();
    }
    return NMQDialog::event(e);
}

void GuideUI::DrawBackground()
{
    bitBlt(m_screen, 0, 0, m_bg);
}

bool GuideUI::isInArea(unsigned int x, unsigned int y, unsigned int left, unsigned int top, unsigned int w, unsigned int h)
{
    if (x > left && x < left + w && y > top && y < top + h)
        return true;
    return false;
}

void GuideUI::ChangeCurButtonState(unsigned int x, unsigned int y, unsigned int left, unsigned int top, QString name)
{
    QPixmap *pix = new QPixmap(name);
    unsigned int w = pix->width();
    unsigned int h = pix->height();
    QPainter p(m_screen);
    if (isInArea(x, y, left, top, w, h))
        p.drawPixmap(left, top, *pix);
    if (pix)
        delete pix;
}

void GuideUI::SetButtonState(unsigned int x, unsigned int y, unsigned char pressed)
{
    if (m_make) {
        m_pron = 0;
        m_tips = 0;
        m_answer = 0;
    } else if (m_study || m_redo) {
        m_pron = 0;
        m_tips = 0;
        m_answer = 0;
    }
    if (pressed) {
        if (m_skip)
            ChangeCurButtonState(x, y, 1, 0, m_home + "/pics/np1000/pocketlistening/" + "pl_guide_button_skip.png");
        if (m_pron)
            ChangeCurButtonState(x, y, 223, 140, m_home + "/pics/np1000/pocketlistening/" + "pl_guide_button_pron.png");
        if (m_tips)
            ChangeCurButtonState(x, y, 223, 176, m_home + "/pics/np1000/pocketlistening/" + "pl_guide_button_tips.png");
        if (m_answer)
            ChangeCurButtonState(x, y, 223, 200, m_home + "/pics/np1000/pocketlistening/" + "pl_guide_button_answer.png");
        if (m_make)
            ChangeCurButtonState(x, y, 57, 92, m_home + "/pics/np1000/pocketlistening/" + "pl_guide_button_do.png");
        if (m_study)
            ChangeCurButtonState(x, y, 57, 92, m_home + "/pics/np1000/pocketlistening/" + "pl_guide_button_enter_on.png");
        if (m_redo)
            ChangeCurButtonState(x, y, 57, 176, m_home + "/pics/np1000/pocketlistening/" + "pl_guide_button_replay_on.png");
    } else {
        if (m_skip)
            ChangeCurButtonState(x, y, 1, 0, m_home + "/pics/np1000/pocketlistening/" + "pl_guide_button_skip_on.png");
        if (m_pron)
            ChangeCurButtonState(x, y, 223, 140, m_home + "/pics/np1000/pocketlistening/" + "pl_guide_button_pron_on.png");
        if (m_tips)
            ChangeCurButtonState(x, y, 223, 176, m_home + "/pics/np1000/pocketlistening/" + "pl_guide_button_tips_on.png");
        if (m_answer)
            ChangeCurButtonState(x, y, 223, 200, m_home + "/pics/np1000/pocketlistening/" + "pl_guide_button_answer_on.png");
        if (m_make)
            ChangeCurButtonState(x, y, 57, 92, m_home + "/pics/np1000/pocketlistening/" + "pl_guide_button_do_on.png");
        if (m_study)
            ChangeCurButtonState(x, y, 57, 92, m_home + "/pics/np1000/pocketlistening/" + "pl_guide_button_enter.png");
        if (m_redo)
            ChangeCurButtonState(x, y, 57, 176, m_home + "/pics/np1000/pocketlistening/" + "pl_guide_button_replay.png");
    }
    qApp->processEvents();
}

bool GuideUI::eventFilter(QObject *, QEvent *e)
{
    QMouseEvent *m = (QMouseEvent *)e;
    if (e->type() == QEvent::MouseButtonPress) {
        SetButtonState(m->x(), m->y(), 1);
        return FALSE;
    } else if (e->type() == QEvent::MouseButtonRelease) {
        if (m_make) {
            m_pron = 0;
            m_tips = 0;
            m_answer = 0;
        } else if (m_study) {
            m_pron = 0;
            m_tips = 0;
            m_answer = 0;
        } else if (m_redo) {
            m_pron = 0;
            m_tips = 0;
            m_answer = 0;
        }
        unsigned int x = m->x();
        unsigned int y = m->y();
        SetButtonState(x, y, 0);
        if (isInArea(x, y, 1, 0, 77, 40)) {
            if (m_skip) {
                procClickedOnBtnSkip();
                return FALSE;
            }
        } else if (isInArea(x, y, 242, 0, 77, 40)) {
            if (m_go) {
                qApp->processEvents();
                return FALSE;
            }
        } else if (isInArea(x, y, 223, 140, 75, 33)) {
            if (m_pron) {
                procClickedOnBtnPron();
                return FALSE;
            }
        } else if (isInArea(x, y, 223, 176, 76, 22)) {
            if (m_tips) {
                procClickedOnBtnClew();
                return FALSE;
            }
        } else if (isInArea(x, y, 223, 200, 76, 22)) {
            if (m_answer) {
                procClickedOnBtnAnswer();
                return FALSE;
            }
        }
        if (m_make) {
            if (isInArea(x, y, 57, 92, 207, 74)) {
                procClickedOnBtnMake();
                return FALSE;
            }
        }
        if (m_study) {
            if (isInArea(x, y, 57, 92, 207, 74)) {
                procClickedOnBtnStudy();
                return FALSE;
            }
        }
        if (m_redo) {
            if (isInArea(x, y, 57, 176, 212, 37)) {
                procClickedOnBtnReDo();
                return FALSE;
            }
        }
        return TRUE;
    }
    return FALSE;
}

void GuideUI::DrawControl()
{
    if (m_make) {
        m_pron = 0;
        m_tips = 0;
        m_answer = 0;
    } else if (m_study) {
        m_pron = 0;
        m_tips = 0;
        m_answer = 0;
    } else if (m_redo) {
        m_pron = 0;
        m_tips = 0;
        m_answer = 0;
    }
    QPainter p(m_bg);
    QPixmap *pix;
    if (m_skip)
        pix = new QPixmap(m_home + "/pics/np1000/pocketlistening/" + "pl_guide_button_skip_on.png");
    else
        pix = new QPixmap(m_home + "/pics/np1000/pocketlistening/" + "pl_guide_button_skip.png");
    p.drawPixmap(1, 0, *pix);
    if (pix)
        delete pix;
    if (m_make) {
        pix = new QPixmap(m_home + "/pics/np1000/pocketlistening/" + "pl_guide_button_do_on.png");
        p.drawPixmap(57, 92, *pix);
        if (pix)
            delete pix;
    }
    if (m_study) {
        pix = new QPixmap(m_home + "/pics/np1000/pocketlistening/" + "pl_guide_button_enter.png");
        p.drawPixmap(57, 92, *pix);
        if (pix)
            delete pix;
    }
    if (m_redo) {
        pix = new QPixmap(m_home + "/pics/np1000/pocketlistening/" + "pl_guide_button_replay.png");
        p.drawPixmap(57, 176, *pix);
        m_screen->setPixmap(*m_bg);
        if (pix)
            delete pix;
    } else {
        m_screen->setPixmap(*m_bg);
    }
}

void GuideUI::ShowTextMsg(unsigned int x, unsigned int y, QPixmap &pix)
{
    disconnect(m_btnGo, 0, 0, 0);
    QPainter p(m_bg, m_screen);
    p.fillRect(9, 45, 298, 185, QBrush(QColor(255, 237, 179)));
    p.drawPixmap(x, y, pix);
    qApp->processEvents();
    disconnect(m_btnGo, 0, 0, 0);
    connect(m_btnGo, SIGNAL(clicked()), this, SLOT(procClickedOnBtnGo()));
}

// The picture comes in from the bottom (0), the top (1), the right (2) or the left (3)
void GuideUI::ShowTipMsg(unsigned int x, unsigned int y, unsigned int direction, QPixmap &pix)
{
    unsigned int w = pix.width();
    unsigned int h = pix.height();
    unsigned int i;
    disconnect(m_btnGo, 0, 0, 0);
    pix.setMask(pix.createHeuristicMask());
    m_stop = 0;
    if (direction == 1) {
        for (i = 0; i < h; i++) {
            bitBlt(m_screen, x, y, &pix, 0, 0, w, i, Qt::CopyROP, TRUE);
            if (i % 5 == 0)
                qApp->processEvents();
            if (m_stop)
                break;
        }
    } else if (direction == 0) {
        for (i = 0; i < h; i++) {
            bitBlt(m_screen, x, y + h - i, &pix, 0, h - i, w, i, Qt::CopyROP, TRUE);
            if (i % 5 == 0)
                qApp->processEvents();
            if (m_stop)
                break;
        }
    } else if (direction == 2) {
        for (i = 0; i < w; i++) {
            bitBlt(m_screen, x + w - i, y, &pix, w - i, 0, i, h, Qt::CopyROP, TRUE);
            if (i % 5 == 0)
                qApp->processEvents();
            if (m_stop)
                break;
        }
    } else if (direction == 3) {
        for (i = 0; i < w; i++) {
            bitBlt(m_screen, x, y, &pix, 0, 0, i, h, Qt::CopyROP, TRUE);
            if (i % 5 == 0)
                qApp->processEvents();
            if (m_stop)
                break;
        }
    }
    disconnect(m_btnGo, 0, 0, 0);
    connect(m_btnGo, SIGNAL(clicked()), this, SLOT(procClickedOnBtnGo()));
}

void GuideUI::PlayMP3()
{
    QString path = m_sound;
    struct stat st;
    stat(path.ascii(), &st);
    int size = st.st_size;
    StopMp3();
    PlayMP3_File(path.ascii(), 0, size, 0, 9999, 0);
}

void GuideUI::procSoundPopup()
{
    switch (m_step) {
    case 0:
        m_sound = m_home + "/data/pocketlistening/" + "pl_sound_popup.mp3";
        break;
    case 1:
        m_sound = m_home + "/data/pocketlistening/" + "pl_sound_popup.mp3";
        break;
    case 2:
        m_sound = m_home + "/data/pocketlistening/" + "pl_sound_popup.mp3";
        break;
    case 3:
        m_sound = m_home + "/data/pocketlistening/" + "pl_sound_popup.mp3";
        break;
    }
    QTimer::singleShot(2, this, SLOT(PlayMP3()));
}

void GuideUI::procClickedOnBtnGo()
{
    m_stop = 1;
    static unsigned char ready = 1;
    static QTime time;
    if (time.elapsed() > 200) {
        ready = 1;
        time.start();
        qApp->processEvents();
    } else {
        ready = 0;
        qApp->processEvents();
        return;
    }
    switch (m_step) {
    case 0: {
        if (m_bg) {
            delete m_bg;
            m_bg = 0;
        }
        m_bg = new QPixmap(m_home + "/pics/np1000/pocketlistening/" + "pl_winbg.png");
        QPixmap text(m_home + "/pics/np1000/pocketlistening/" + "pl_guide_text2.png");
        ShowTextMsg(110, 50, text);
        m_skip = 1;
        m_go = 1;
        m_pron = 0;
        m_tips = 0;
        m_answer = 0;
        m_make = 0;
        m_study = 0;
        m_redo = 0;
        DrawControl();
        m_sound = m_home + "/data/pocketlistening/" + "pl_sound_guideword2.mp3";
        QTimer::singleShot(10, this, SLOT(PlayMP3()));
        m_step = 1;
        break;
    }
    case 1: {
        m_btnDemo->show();
        m_btnSkipDemo->show();
        if (m_bg) {
            delete m_bg;
            m_bg = 0;
        }
        m_bg = new QPixmap(m_home + "/pics/np1000/pocketlistening/" + "pl_winbg.png");
        QPixmap text(m_home + "/pics/np1000/pocketlistening/" + "pl_guide_text3.png");
        ShowTextMsg(110, 50, text);
        m_skip = 1;
        m_go = 1;
        m_pron = 0;
        m_tips = 0;
        m_answer = 0;
        m_make = 0;
        m_study = 0;
        m_redo = 0;
        DrawControl();
        m_sound = m_home + "/data/pocketlistening/" + "pl_sound_guideword3.mp3";
        QTimer::singleShot(10, this, SLOT(PlayMP3()));
        m_step = 2;
        break;
    }
    case 2: {
        if (m_bg) {
            delete m_bg;
            m_bg = 0;
        }
        m_bg = new QPixmap(m_home + "/pics/np1000/pocketlistening/" + "pl_guide_grywnd_input.png");
        m_skip = 1;
        m_go = 0;
        m_pron = 0;
        m_tips = 0;
        m_answer = 0;
        m_make = 0;
        m_study = 0;
        m_redo = 0;
        DrawControl();
        m_btnDemo->hide();
        m_btnSkipDemo->hide();
        m_man->hide();
        m_word->wordIntroduction("I'm the best");
        m_panel->hide();
        m_word->hide();
        m_sound = m_home + "/data/pocketlistening/" + "pl_sound_popup.mp3";
        QTimer::singleShot(800, this, SLOT(PlayMP3()));
        QPixmap tip(m_home + "/pics/np1000/pocketlistening/" + "pl_guide_tips1.png");
        ShowTipMsg(32, 59, 0, tip);
        m_handTimer.start(500);
        m_goTimer.start(500);
        m_go = 1;
        m_step = 3;
        break;
    }
    case 3: {
        if (m_bg) {
            delete m_bg;
            m_bg = 0;
        }
        m_bg = new QPixmap(m_home + "/pics/np1000/pocketlistening/" + "pl_guide_grywnd_sound.png");
        m_goTimer.stop();
        m_handTimer.stop();
        m_skip = 1;
        m_go = 0;
        m_pron = 0;
        m_tips = 0;
        m_answer = 0;
        m_make = 0;
        m_study = 0;
        m_redo = 0;
        DrawControl();
        QTimer::singleShot(0, this, SLOT(procSoundPopup()));
        QPixmap tip(m_home + "/pics/np1000/pocketlistening/" + "pl_guide_tips2.png");
        ShowTipMsg(39, 50, 0, tip);
        m_goTimer.start(500);
        m_go = 1;
        m_step = 4;
        break;
    }
    case 4: {
        if (m_bg) {
            delete m_bg;
            m_bg = 0;
        }
        m_bg = new QPixmap(m_home + "/pics/np1000/pocketlistening/" + "pl_guide_grywnd_usetip.png");
        m_skip = 1;
        m_go = 0;
        m_pron = 0;
        m_tips = 0;
        m_answer = 0;
        m_make = 0;
        m_study = 0;
        m_redo = 0;
        DrawControl();
        m_goTimer.stop();
        QTimer::singleShot(800, this, SLOT(procSoundPopup()));
        QPixmap tip(m_home + "/pics/np1000/pocketlistening/" + "pl_guide_tips3.png");
        ShowTipMsg(30, 55, 0, tip);
        m_handTimer.stop();
        m_goTimer.start(500);
        m_go = 1;
        m_step = 5;
        break;
    }
    case 5: {
        if (m_bg) {
            delete m_bg;
            m_bg = 0;
        }
        m_bg = new QPixmap(m_home + "/pics/np1000/pocketlistening/" + "pl_guide_grywnd_answer.png");
        m_skip = 1;
        m_go = 0;
        m_pron = 0;
        m_tips = 0;
        m_answer = 0;
        m_make = 0;
        m_study = 0;
        m_redo = 0;
        DrawControl();
        m_goTimer.stop();
        QTimer::singleShot(800, this, SLOT(procSoundPopup()));
        QPixmap tip(m_home + "/pics/np1000/pocketlistening/" + "pl_guide_tips4.png");
        ShowTipMsg(30, 56, 0, tip);
        m_handTimer.stop();
        m_goTimer.start(500);
        m_go = 1;
        m_step = 6;
        break;
    }
    case 6: {
        if (m_bg) {
            delete m_bg;
            m_bg = 0;
        }
        m_bg = new QPixmap(m_home + "/pics/np1000/pocketlistening/" + "pl_guide_grywnd_left.png");
        if (m_panel)
            m_panel->hide();
        if (m_word)
            m_word->hide();
        m_skip = 1;
        m_go = 1;
        m_pron = 1;
        m_tips = 1;
        m_answer = 1;
        m_make = 0;
        m_study = 0;
        m_redo = 0;
        DrawControl();
        QTimer::singleShot(0, this, SLOT(procSoundPopup()));
        QPixmap tip(m_home + "/pics/np1000/pocketlistening/" + "pl_guide_tips5.png");
        ShowTipMsg(170, 44, 3, tip);
        m_speakerTimer.start(500);
        QTimer::singleShot(2, this, SLOT(StartSpeaker()));
        m_step = 7;
        break;
    }
    case 7: {
        disconnect(m_btnGo, 0, 0, 0);
        m_stop = 1;
        break;
    }
    case 8: {
        if (m_bg) {
            delete m_bg;
            m_bg = 0;
        }
        m_bg = new QPixmap(m_home + "/pics/np1000/pocketlistening/" + "pl_guide_grywnd.png");
        m_speakerTimer.stop();
        m_goTimer.stop();
        if (m_panel)
            m_panel->hide();
        if (m_word)
            m_word->hide();
        m_skip = 1;
        m_study = 1;
        m_redo = 1;
        m_go = 0;
        m_pron = 0;
        m_tips = 0;
        m_answer = 0;
        m_make = 0;
        DrawControl();
        m_btnGo->hide();
        m_step = 9;
        break;
    }
    }
}

void GuideUI::StartSpeaker()
{
    m_sound = m_home + "/data/pocketlistening/" + "pl_sound_imthebest.mp3";
    QTimer::singleShot(2, this, SLOT(PlayMP3()));
    m_speakerTimer.stop();
    StartCartoon();
    ComeMakeOne();
    disconnect(m_btnGo, 0, 0, 0);
    connect(m_btnGo, SIGNAL(clicked()), this, SLOT(procClickedOnBtnGo()));
}

void GuideUI::ComeMakeOne()
{
    if (m_bg) {
        delete m_bg;
        m_bg = 0;
    }
    m_bg = new QPixmap(m_home + "/pics/np1000/pocketlistening/" + "pl_guide_grywnd.png");
    if (m_panel)
        m_panel->hide();
    if (m_word)
        m_word->hide();
    m_skip = 1;
    m_make = 1;
    m_go = 0;
    m_pron = 0;
    m_tips = 0;
    m_answer = 0;
    m_study = 0;
    m_redo = 0;
    DrawControl();
    m_speakerTimer.stop();
    m_goTimer.start(500);
    m_go = 1;
    qApp->processEvents();
    m_step = 8;
}

void GuideUI::procFinishWord()
{
    if (m_bg) {
        delete m_bg;
        m_bg = 0;
    }
    m_bg = new QPixmap(m_home + "/pics/np1000/pocketlistening/" + "pl_guide_grywnd.png");
    if (m_panel)
        m_panel->hide();
    if (m_word) {
        m_word->hide();
        disconnect(m_word, 0, 0, 0);
    }
    m_skip = 1;
    m_go = 1;
    m_study = 1;
    m_redo = 1;
    m_pron = 0;
    m_tips = 0;
    m_answer = 0;
    m_make = 0;
    DrawControl();
    m_speakerTimer.stop();
    m_goTimer.stop();
    m_btnGo->hide();
}

void GuideUI::procClickedOnBtnMake()
{
    if (m_bg) {
        delete m_bg;
        m_bg = 0;
    }
    m_bg = new QPixmap(m_home + "/pics/np1000/pocketlistening/" + "pl_guide_grywnd_do.png");
    m_skip = 1;
    m_go = 0;
    m_pron = 1;
    m_tips = 1;
    m_answer = 1;
    m_make = 0;
    m_study = 0;
    m_redo = 0;
    DrawControl();
    m_stop = 0;
    QTimer::singleShot(2, this, SLOT(DrawTheBest()));
    m_speakerTimer.stop();
    m_goTimer.start(500);
    m_go = 1;
    if (m_word) {
        m_word->wordIntroduction("I'm the best");
        disconnect(m_word, 0, 0, 0);
        connect(m_word, SIGNAL(signalEndOfWord()), this, SLOT(procFinishWord()));
        m_word->show();
    }
    if (m_panel)
        m_panel->show();
}

void GuideUI::DrawTheBest()
{
    static QPixmap pix;                 // RE: not used
    QString text = "我是最棒的";
    if (m_stop)
        return;
    QPainter p(m_screen);
    p.setFont(QFont("lucida", 16, QFont::Bold, TRUE));
    p.setPen(Qt::black);
    p.drawText(20, 95, 150, 38, Qt::AlignCenter, QTextCodec::codecForName("gbk")->toUnicode(text.latin1()));
    qApp->processEvents();
}

// Writes the letters of guidefont.guide point by point
void GuideUI::StartCartoon()
{
    unsigned int num = 0;
    unsigned int size = 0;
    unsigned int count = 0;
    QString word = "Imthebest";
    QString unused;
    unsigned int points[50];
    if (m_tablet) {
        delete m_tablet;
        m_tablet = 0;
    }
    m_tablet = new QPixmap(m_home + "/pics/np1000/pocketlistening/" + "pl_guide_tablet.png");
    if (m_word)
        m_word->show();
    QString path = m_home + "/data/" + "guidefont.guide";
    FILE *fp = fopen(NOAH_PATH_C(path.ascii()), "rb");
    if (fp == 0)
        return;
    rewind(fp);
    fread(&size, 4, 1, fp);
    fread(&count, 2, 1, fp);
    memset(points, 0, sizeof(points));
    // Vendor bug: more than 50 letters would run over the array
    for (unsigned int i = 0; i < count; i++) {
#ifndef __mips__
        if (i >= sizeof(points) / sizeof(points[0]))
            break;
#endif
        fread(&num, 2, 1, fp);
        points[i] = num;
    }
    m_stop = 0;
    DrawTheBest();
    fseek(fp, 2, SEEK_CUR);
    for (unsigned int i = 0; points[i] != 0 && !m_stop; i++) {
        for (unsigned int j = 0; j < points[i]; j++) {
            unsigned char c;
            unsigned int x;
            unsigned int y;
            if (m_stop)
                goto end;
            if (ftell(fp) >= size)
                break;
            fread(&c, 1, 1, fp);
            x = c;
            if (ftell(fp) >= size)
                break;
            fread(&c, 1, 1, fp);
            y = c;
            if (x > 255 || i > count)
                goto end;
            if (x > 0 && x < 255 && y > 0 && y < 255) {
                DrawOnePoint(x, y);
                qApp->processEvents();
            }
        }
        if (m_tablet) {
            delete m_tablet;
            m_tablet = 0;
        }
        m_tablet = new QPixmap(m_home + "/pics/np1000/pocketlistening/" + "pl_guide_tablet.png");
        if (i < word.length()) {
            if (m_word)
                m_word->receiveChar(word.at(i).latin1());
            qApp->processEvents();
        }
    }
end:
    fclose(fp);
}

// The author's tool: collects the black points of the pictures stroke/1.png to 29.png into the
// file of the pen strokes that StartCartoon() draws, a letter ends after certain pictures
void GuideUI::MakeGuideFont()
{
    unsigned int points = 0;
    unsigned int size = 0;
    unsigned int count = 0;
    unsigned int x = 0;
    unsigned int y = 0;
    QColor color(0, 0, 0);
    QString path;
    QString name;
    QImage image;
    QRgb black = color.rgb();
    count = 10;
    remove(NOAH_PATH_C("guidefont.guide"));
    FILE *fp = fopen(NOAH_PATH_C("guidefont.guide"), "wb");
    if (fp == 0)
        return;
    rewind(fp);
    fwrite(&size, 4, 1, fp);
    fwrite(&count, 2, 1, fp);
#ifdef __mips__
    // Vendor bug: two bytes of it are written
    unsigned char zero = 0;
#else
    unsigned short zero = 0;
#endif
    for (unsigned int i = 0; i < count; i++)
        fwrite(&zero, 2, 1, fp);
    unsigned int letters = 0;
    points = 0;
    m_stop = 0;
    for (unsigned int i = 1; i < 30; i++) {
        if (m_stop)
            goto end;
        name.sprintf("%d", i);
        path = m_home + "/pics/np1000/pocketlistening/" + "stroke/" + name + ".png";
        image = QImage(path);
        unsigned int w = image.width();
        unsigned int h = image.height();
        x = 0;
        y = 0;
        for (; y < h; y++) {
            for (x = 0; x < w; x++) {
                if (m_stop)
                    goto end;
                if (image.valid(x, y) && black == image.pixel(x, y)) {
                    points++;
                    fwrite(&x, 1, 1, fp);
                    fwrite(&y, 1, 1, fp);
                }
            }
        }
        switch (i) {
        case 4:
        case 9:
        case 11:
        case 14:
        case 17:
        case 21:
        case 24:
        case 27:
        case 29:
            fseek(fp, 6 + letters * 2, SEEK_SET);
            fwrite(&points, 2, 1, fp);
            letters++;
            count = letters;
            points = 0;
            fseek(fp, 0, SEEK_END);
            break;
        }
    }
    size = ftell(fp);
    fseek(fp, 0, SEEK_SET);
    fwrite(&size, 4, 1, fp);
    fwrite(&count, 2, 1, fp);
    fclose(fp);
    return;
end:
    fclose(fp);
}

void GuideUI::DrawOnePoint(unsigned int x, unsigned int y)
{
    static QPixmap hand;
    static unsigned int count = 0;
    if (m_tablet->isNull())
        return;
    QPainter p(m_tablet);
    QFont font("times", 18, QFont::Bold);
    p.setFont(font);
    QPen pen(p.pen());
    pen.setWidth(m_lineWidth);
    pen.setColor(m_lineColor);
    p.setPen(pen);
    y += 18;
    p.moveTo(x, y);
    p.lineTo(x, y);
    if (count % 5 == 0) {
        hand = QPixmap(m_home + "/pics/np1000/pocketlistening/" + "pl_guide_handwrite.png");
        hand.setMask(hand.createHeuristicMask());
        QPainter q(m_screen);
        q.fillRect(20, 125, 150, 12, QBrush(QColor(255, 255, 255)));
        q.end();
        if (!m_stop) {
            bitBlt(m_screen, 18, 138, m_tablet);
            y += 138;
            bitBlt(m_screen, x + 18, y - hand.height(), &hand);
        }
        static QTime time;
        while (time.elapsed() < 60) {
            if (m_stop)
                return;
            qApp->processEvents();
        }
        time.start();
    }
    if (++count > 1000)
        count = 0;
}

void GuideUI::SpeakerWink()
{
    static unsigned char on = 1;
    QPixmap pix;
    if (on) {
        pix = QPixmap(m_home + "/pics/np1000/pocketlistening/" + "pl_guide_icon_speaker.png");
        on = 0;
    } else {
        pix = QPixmap(m_home + "/pics/np1000/pocketlistening/" + "pl_guide_icon_speaker_b.png");
        on = 1;
    }
    bitBlt(m_screen, 91, 163, &pix);
}

void GuideUI::BtnGoWink()
{
    static unsigned char on = 1;
    QPixmap pix;
    if (on) {
        pix = QPixmap(m_home + "/pics/np1000/pocketlistening/" + "pl_guide_button_cont_on.png");
        on = 0;
    } else {
        pix = QPixmap(m_home + "/pics/np1000/pocketlistening/" + "pl_guide_button_cont.png");
        on = 1;
    }
    bitBlt(m_btnGo, 0, 0, &pix);
}

void GuideUI::HandFrameWink()
{
    static unsigned char on = 1;
    QPixmap pix;
    if (on) {
        pix = QPixmap(m_home + "/pics/np1000/pocketlistening/" + "pl_guide_highlight_box_a.png");
        on = 0;
    } else {
        pix = QPixmap(m_home + "/pics/np1000/pocketlistening/" + "pl_guide_highlight_box_b.png");
        on = 1;
    }
    bitBlt(m_screen, 18, 138, &pix);
}

void GuideUI::procClickedOnBtnDemo()
{
    procClickedOnBtnGo();
}

void GuideUI::procClickedOnBtnSkipDemo()
{
    procClickedOnBtnSkip();
}

void GuideUI::procClickedOnBtnSkip()
{
    m_control->guideUIClosed();
}

void GuideUI::procClickedOnBtnStudy()
{
    m_control->guideUIClosed();
}

void GuideUI::procClickedOnBtnPron()
{
    m_sound = m_home + "/data/pocketlistening/" + "pl_sound_imthebest.mp3";
    QTimer::singleShot(2, this, SLOT(PlayMP3()));
}

void GuideUI::procClickedOnBtnClew()
{
    m_word->useTip();
}

void GuideUI::procClickedOnBtnAnswer()
{
    m_word->revealAll(true);
}

void GuideUI::procClickedOnBtnReDo()
{
    m_btnGo->show();
    m_step = 2;
    procClickedOnBtnGo();
}
