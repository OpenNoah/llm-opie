/*
 * wordgamewnd.cpp: ShotGameWnd and SwimGameWnd (vendor TU
 * 0x637e40..0x642e94). Function order follows the vendor's addresses.
 *
 * Vendor quirks kept:
 * - SwimGameWnd::doWord() looks the word up in its example sentence
 *   case-insensitively and then replaces the word by the sentence's
 *   spelling (so a capitalised word must be typed capitalised).
 * - SwimGameWnd's pixmap 0xab (m_pixAB) is loaded and deleted but never
 *   drawn; m_unused (0xfc) is never set.
 * - SwimGameWnd::showhelp() does not keep the help window, unlike
 *   ShotGameWnd::showHelp().
 */
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <iostream>
#include <qpainter.h>
#include <qpen.h>
#include <qcolor.h>
#include <qtimer.h>
#include <qpe/qcopenvelope_qws.h>

#include "wordgamewnd.h"
#include "graph.h"
#include "wordqueue.h"
#include "petrole.h"
#include "startwin.h"
#include "qtextformat.h"

ShotGameWnd::ShotGameWnd(WordQueue &queue, QWidget *parent, const char *name, WFlags f)
    : QWidget(parent, name, f),
      m_font24("noah", 24), m_font16("noah", 16), m_font12("noah", 12),
      m_fm24(m_font24), m_fm16(m_font16)
{
    GraphPushButton *btn;
    NfbinFile res("/mnt/Data/pe/icons/nsr/nsr_res.dat");

    m_bg = res.getIdContentPointer(0xa0);
    m_targetFront = res.getIdContentPointer(0xb1);
    m_targetBack = res.getIdContentPointer(0xb2);
    m_wrongPix = res.getIdContentPointer(0x78);
    m_rightPix = res.getIdContentPointer(0x36);
    m_hitPix = res.getIdContentPointer(0x37);
    m_paused = false;
    m_buffer = new QPixmap(320, 240);
    setBackgroundMode(NoBackground);
    m_queue = &queue;

    btn = new GraphPushButton(this);
    btn->setGeometry(295, 4, 23, 23);
    btn->setStatusPixmap(2, m_bg, 295, 4, 23, 23, 0, 0, 0, -1, -1, 0, 0, 0, -1, -1);
    connect(btn, SIGNAL(clicked()), this, SLOT(quitgame()));
    btn->setFocusPolicy(NoFocus);

    btn = new GraphPushButton(this);
    btn->setGeometry(271, 4, 23, 23);
    btn->setStatusPixmap(2, m_bg, 271, 4, 23, 23, 0, 0, 0, -1, -1, 0, 0, 0, -1, -1);
    connect(btn, SIGNAL(clicked()), this, SLOT(showHelp()));
    btn->setFocusPolicy(NoFocus);

    btn = new GraphPushButton(this);
    btn->setGeometry(247, 4, 23, 23);
    btn->setStatusPixmap(m_bg, 247, 4, 23, 23, 0, 0, 0, -1, -1, 0, 0, 0, -1, -1);
    connect(btn, SIGNAL(clicked()), this, SLOT(playsound()));
    m_soundBtn = btn;
    btn->setFocusPolicy(NoFocus);

    btn = new GraphPushButton(this);
    btn->setGeometry(222, 7, 17, 17);
    btn->setStatusPixmap(m_bg, 222, 7, 17, 17, 0, 0, 0, -1, -1, 0, 0, 0, -1, -1);
    connect(btn, SIGNAL(clicked()), this, SLOT(nextline()));
    m_nextBtn = btn;
    btn->setFocusPolicy(NoFocus);

    switch (m_queue->getDifficulty()) {
    case 0:
        m_speed = 5;
        break;
    case 1:
        m_speed = 10;
        break;
    default:
        m_speed = 5;
        break;
    }
    m_ticks0 = 7;
    m_ticks1 = m_speed * 5;
    m_ticks2 = 10;
    m_hint = tr("注意啦!注意啦!\n当靶牌翻过来的\n时候点击正确单词。");
    m_cur = 0;
    srandom(time(0));
    QWidget::setGeometry(0, 0, 324, 244);
    m_timer = new QTimer(this);
    connect(m_timer, SIGNAL(timeout()), SLOT(timertimeout()));
    m_font24.setBold(true);
    m_font16.setBold(true);
    m_font12.setBold(true);
    doWord();
    QWidget::setFocusPolicy(StrongFocus);
    setFocus();
}

ShotGameWnd::~ShotGameWnd()
{
    if (m_timer)
        delete m_timer;
    delete m_targetFront;
    delete m_bg;
    delete m_targetBack;
    delete m_wrongPix;
    delete m_rightPix;
    delete m_buffer;
    delete m_hitPix;
}

/* len random lower-case letters. */
QString ShotGameWnd::generateRandomWord(int len)
{
    QString s;
    for (int i = 0; i < len; i++) {
        char c = random() % 26 + 'a';
        s += c;
    }
    return s;
}

bool ShotGameWnd::event(QEvent *e)
{
    if (e->type() == QEvent::MouseButtonRelease) {
        if (m_state == 1) {
            QMouseEvent *me = (QMouseEvent *)e;
            int x = me->x();
            int y = me->y();
            if (x > 149 && x < 310 && y > 39 && y < 160) {
                m_state = 2;
                m_tick = 0;
                m_startX = m_x;
                m_dist = 292 - m_x;
                int line = (y - 40) / 40;
                m_chosen = line;
            }
        }
    } else if (e->type() == QEvent::KeyPress) {
        QKeyEvent *ke = (QKeyEvent *)e;
        puts("key press.");
        if (ke->key() == Key_Escape)
            return true;
    } else if (e->type() == QEvent::KeyRelease) {
        QKeyEvent *ke = (QKeyEvent *)e;
        puts("key release.");
        if (ke->key() == Key_Escape) {
            QTimer::singleShot(0, this, SLOT(quitgame()));
            return true;
        }
    } else if (e->type() == QEvent::WindowActivate) {
        QCopEnvelope("QPE/TaskBar", "hideTaskBar()");
    }
    return QWidget::event(e);
}

void ShotGameWnd::paintEvent(QPaintEvent *)
{
    int w;
    int h;
    int dx;
    int dy;
    int sx;
    int sy;
    int sw;
    int sh;
    QPainter p(this);
    QPainter bp(m_buffer);

    bp.drawPixmap(0, 0, *m_bg);
    bp.drawText(8, 6, 213, 19, SingleLine | AlignTop | AlignLeft, m_lines[m_line]);
    if (m_wordPixmap.isNull() == false) {
        w = m_wordPixmap.width();
        h = m_wordPixmap.height();
        if (w > 120) {
            sw = 120;
            sx = (w - 120) / 2;
            dx = 0;
        } else {
            sw = w;
            sx = 0;
            dx = (120 - sw) / 2;
        }
        if (h > 120) {
            sh = 120;
            sy = (h - 120) / 2;
            dy = 0;
        } else {
            sh = h;
            sy = 0;
            dy = (120 - sh) / 2;
        }
        dx += 7;
        dy += 40;
        bp.drawPixmap(dx, dy, m_wordPixmap, sx, sy, sw, sh);
    }
    bp.drawPixmap(m_x, m_y, *m_target);
    if (m_chosen == m_answer)
        bp.drawPixmap(m_x + 10, m_y + 11, *m_hitPix);
    if (m_state == 0) {
        QPen pen(QColor(255, 255, 255));
        bp.setPen(pen);
        bp.drawText(150, 40, 160, 120, WordBreak | AlignCenter, m_hint);
    } else if (m_state == 1) {
        QPen pen;
        pen.setColor(QColor(255, 255, 255));
        bp.setPen(pen);
        bp.setFont(m_font);
        bp.drawText(150, 40, 160, 40, AlignCenter, m_options[0]);
        bp.drawText(150, 80, 160, 40, AlignCenter, m_options[1]);
        bp.drawText(150, 120, 160, 40, AlignCenter, m_options[2]);
    } else {
        QPen white;
        QPen red;
        QPen green;
        white.setColor(QColor(255, 255, 255));
        red.setColor(QColor(255, 0, 0));
        green.setColor(QColor(0, 255, 0));
        bp.setFont(m_font);
        if (m_answer == 0)
            bp.setPen(green);
        else if (m_chosen == 0)
            bp.setPen(red);
        else
            bp.setPen(white);
        bp.drawText(150, 40, 160, 40, AlignCenter, m_options[0]);
        if (m_answer == 1)
            bp.setPen(green);
        else if (m_chosen == 1)
            bp.setPen(red);
        else
            bp.setPen(white);
        bp.drawText(150, 80, 160, 40, AlignCenter, m_options[1]);
        if (m_answer == 2)
            bp.setPen(green);
        else if (m_chosen == 2)
            bp.setPen(red);
        else
            bp.setPen(white);
        bp.drawText(150, 120, 160, 40, AlignCenter, m_options[2]);
    }
    if (m_state == 2) {
        if (m_chosen == m_answer)
            bp.drawPixmap(289, m_chosen * 40 + 52, *m_rightPix);
        else if (m_chosen >= 0)
            bp.drawPixmap(289, m_chosen * 40 + 54, *m_wrongPix);
    }
    bp.end();
    p.drawPixmap(0, 0, *m_buffer);
}

void ShotGameWnd::pause()
{
    m_paused = true;
}

void ShotGameWnd::resume()
{
    m_paused = false;
}

bool SwimGameWnd::is_char_in_arrary(const QChar &c)
{
    for (int i = 0; i < m_charCount; i++)
        if (c == m_chars[i])
            return true;
    return false;
}

void SwimGameWnd::pause()
{
    m_paused = true;
}

void SwimGameWnd::resume()
{
    m_paused = false;
}

void ShotGameWnd::quitgame()
{
    m_queue->stopSound();
    m_timer->stop();
    m_queue->record();
    delete this;
}

void ShotGameWnd::playsound()
{
    m_queue->playSound(m_cur);
}

void ShotGameWnd::showHelp()
{
    pause();
    m_queue->stopSound();
    m_help = help_show2("[趣味射击]");
    connect(m_help, SIGNAL(destroyed()), this, SLOT(resume()));
}

/* A random word index other than a (-1: fewer than 2 words). */
int ShotGameWnd::getWordInGroup(int a)
{
    int n = m_queue->getWordNum();
    if (n < 2)
        return -1;
    int r;
    while (1) {
        r = random() % n;
        if (r != a)
            break;
    }
    return r;
}

void SwimGameWnd::timertimeout()
{
    if (m_paused == false) {
        m_tick++;
        if (m_state == 1) {
            m_bgX = m_tick * m_bgMax / m_runTicks;
            if (m_bgX > m_bgMax) {
                m_bgX = m_bgMax;
                m_tick = 0;
                m_state = 2;
                m_example.replace(m_wordPos, m_wordLen, m_word);
            }
        } else if (m_state == 2) {
            if (m_tick >= m_swimTicks) {
                m_timer->stop();
                m_cur++;
                doWord();
            } else {
                int pet_speed;
                int swim_speed;
                if (m_correct) {
                    pet_speed = 1;
                    swim_speed = 2;
                } else {
                    pet_speed = 2;
                    swim_speed = 1;
                }
                m_petX = m_tick * pet_speed * 160 / m_swimTicks + 68;
                m_swimX = m_tick * swim_speed * 160 / m_swimTicks + 20;
            }
        }
        update();
    }
}

QWidget *exe_swimgame(WordQueue &queue)
{
    SwimGameWnd *w = new SwimGameWnd(queue, 0, 0, Qt::WType_TopLevel | Qt::WStyle_Customize);
    w->show();
    return w;
}

void SwimGameWnd::backspace()
{
    if (m_inputPos > 0 && m_state == 1) {
        m_inputPos--;
        m_input[m_inputPos] = QChar(0x25a0);
        m_example.replace(m_wordPos, m_wordLen, m_input);
        generate_btn_char();
        update();
    }
}

void SwimGameWnd::inputchar()
{
    int i;
    const QObject *s = sender();
    for (i = 0; i < 8; i++)
        if (m_charBtn[i] == s)
            break;
    if (i != 8) {
        i -= m_btnOffset;
        m_input[m_inputPos] = m_chars[i];
        m_example.replace(m_wordPos, m_wordLen, m_input);
        m_inputPos++;
        generate_btn_char();
        update();
        if (m_inputPos == m_wordLen) {
            m_state = 2;
            m_bgX = m_bgMax;
            m_tick = 0;
            if (m_input == m_word) {
                m_correct = true;
                m_queue->markAnswerStatus(m_cur, 1, false);
            } else {
                m_correct = false;
                m_queue->markAnswerStatus(m_cur, 0, false);
            }
        }
    }
}

/* Fills the empty ones of opt1 and opt2 with words other than word:
 * look-alike, translation-like and sound-alike words of word index, then
 * random words of the queue, then random letters. */
void ShotGameWnd::getOptionWord(int index, QString &opt1, QString &opt2, QString &word)
{
    int i;
    QStringList list;

    list = m_queue->getXingJinWord(index);
    int n = list.count();
    for (i = 0; i < n; i++) {
        if (list[i] == word)
            continue;
        if (opt1.isEmpty())
            opt1 = list[i];
        else {
            if (opt1 == list[i])
                continue;
            if (opt2.isEmpty())
                opt2 = list[i];
            return;
        }
    }
    list = m_queue->getFanYiWord(index);
    n = list.count();
    for (i = 0; i < n; i++) {
        if (list[i] == word)
            continue;
        if (opt1.isEmpty())
            opt1 = list[i];
        else {
            if (opt1 == list[i])
                continue;
            if (opt2.isEmpty())
                opt2 = list[i];
            return;
        }
    }
    list = m_queue->getTongYinWord(index);
    n = list.count();
    for (i = 0; i < n; i++) {
        if (list[i] == word)
            continue;
        if (opt1.isEmpty())
            opt1 = list[i];
        else {
            if (opt1 == list[i])
                continue;
            if (opt2.isEmpty())
                opt2 = list[i];
            return;
        }
    }
    int id = getWordInGroup(index);
    if (id >= 0) {
        if (opt1.isEmpty())
            opt1 = m_queue->getWord(id);
        else {
            if (opt2.isEmpty())
                opt2 = m_queue->getWord(id);
            return;
        }
    }
    id = getWordInGroup(index, id);
    if (id >= 0) {
        if (opt1.isEmpty())
            opt1 = m_queue->getWord(id);
        else {
            if (opt2.isEmpty())
                opt2 = m_queue->getWord(id);
            return;
        }
    }
    QString s;
    while (opt1.isEmpty()) {
        s = generateRandomWord(word.length());
        if (s == word)
            continue;
        opt1 = s;
    }
    while (opt2.isEmpty()) {
        s = generateRandomWord(word.length());
        if (s == word)
            continue;
        opt2 = s;
    }
}

void ShotGameWnd::doWord()
{
    int i;

    if (m_cur >= m_queue->getWordNum()) {
        QTimer::singleShot(0, this, SLOT(quitgame()));
        return;
    }
    m_state = 0;
    m_word = m_queue->getWord(m_cur);
    for (i = 0; i < 3; i++)
        m_options[i] = "";
    i = random() % 3;
    m_answer = i;
    m_options[i] = m_word;
    m_chosen = -1;
    QString other[2];
    getOptionWord(m_cur, other[0], other[1], m_word);
    int k = 0;
    for (i = 0; i < 3; i++) {
        if (m_options[i].isEmpty()) {
            m_options[i] = other[k];
            k++;
        }
    }
    for (i = 0; i < 3; i++)
        if (m_fm24.width(m_options[i]) > 160)
            break;
    if (i == 3)
        m_font = m_font24;
    else {
        for (i = 0; i < 3; i++)
            if (m_fm16.width(m_options[i]) > 160)
                break;
        if (i == 3)
            m_font = m_font16;
        else
            m_font = m_font12;
    }
    m_wordPixmap = m_queue->getWordPixmap(m_cur);
    QTextFormat::StringToStringList(m_queue->getExplanation(m_cur), m_lines, 213, "noah", 16);
    m_lineCount = m_lines.count();
    if (m_lineCount < 2)
        m_nextBtn->setEnabled(false);
    else
        m_nextBtn->setEnabled(true);
    m_line = 0;
    m_target = m_targetBack;
    m_x = 16;
    m_y = 175;
    m_startX = m_x;
    m_tick = 0;
    m_timer->start(200);
    if (m_queue->canSound(m_cur)) {
        m_soundBtn->setEnabled(true);
        playsound();
    } else
        m_soundBtn->setEnabled(false);
}

SwimGameWnd::SwimGameWnd(WordQueue &queue, QWidget *parent, const char *name, WFlags f)
    : QWidget(parent, name, f)
{
    GraphPushButton *btn;
    int i;
    NfbinFile res("/mnt/Data/pe/icons/nsr/nsr_res.dat");

    m_frame = res.getIdContentPointer(0xa3);
    m_bg = res.getIdContentPointer(0xa8);
    m_buffer = new QPixmap(320, 240);
    m_petPix = res.getIdContentPointer(5);
    m_bgMax = m_bg->width() - 320;
    m_pixAB = res.getIdContentPointer(0xab);
    switch (pet->id) {
    case 1:
        m_swimPix[0] = res.getIdContentPointer(0xb3);
        m_swimPix[1] = res.getIdContentPointer(0xb4);
        break;
    case 2:
        m_swimPix[0] = res.getIdContentPointer(0x25);
        m_swimPix[1] = res.getIdContentPointer(0x26);
        break;
    case 3:
        m_swimPix[0] = res.getIdContentPointer(0);
        m_swimPix[1] = res.getIdContentPointer(1);
        break;
    }
    setBackgroundMode(NoBackground);
    QWidget::setGeometry(0, 0, 324, 244);

    btn = new GraphPushButton(this);
    btn->setGeometry(292, 5, 21, 21);
    btn->setStatusPixmap(res, 2, 0xaa, 0xa9, -1);
    connect(btn, SIGNAL(clicked()), this, SLOT(quitgame()));
    btn->setFocusPolicy(NoFocus);

    btn = new GraphPushButton(this);
    btn->setGeometry(266, 5, 21, 21);
    btn->setStatusPixmap(res, 2, 0xad, 0xac, -1);
    connect(btn, SIGNAL(clicked()), this, SLOT(showhelp()));
    btn->setFocusPolicy(NoFocus);

    btn = new GraphPushButton(this);
    btn->setGeometry(265, 141, 55, 50);
    btn->setStatusPixmap(res, 2, 0xa1, 0xa2, -1);
    connect(btn, SIGNAL(clicked()), this, SLOT(backspace()));
    btn->setFocusPolicy(NoFocus);

    btn = new GraphPushButton(this);
    btn->setGeometry(240, 5, 21, 21);
    btn->setStatusPixmap(res, 0, 0xae, 0xb0, 0xaf);
    connect(btn, SIGNAL(clicked()), this, SLOT(playsound()));
    m_soundBtn = btn;
    btn->setFocusPolicy(NoFocus);

    int ids[8] = { 0xa4, 0xa5, 0xa6, 0xa7, 0xa7, 0xa6, 0xa5, 0xa4 };
    for (i = 0; i < 8; i++) {
        btn = new GraphPushButton(this);
        btn->setGeometry(i * 38 + 12, 194, 28, 40);
        btn->setStatusPixmap(res, 2, ids[i], -1, -1);
        btn->setFont(QFont("noah", 24, 75));
        btn->setFocusPolicy(NoFocus);
        connect(btn, SIGNAL(clicked()), this, SLOT(inputchar()));
        m_charBtn[i] = btn;
    }
    m_queue = &queue;
    m_timer = new QTimer();
    connect(m_timer, SIGNAL(timeout()), this, SLOT(timertimeout()));
    m_paused = false;
    m_swimTicks = 20;
    m_cur = 0;
    doWord();
    QWidget::setFocusPolicy(StrongFocus);
    setFocus();
}

void ShotGameWnd::timertimeout()
{
    if (m_paused == false) {
        m_tick++;
        if (m_state == 0) {
            if (m_tick < m_ticks0)
                m_x = m_startX + m_tick * 48 / m_ticks0;
            else {
                m_state = 1;
                m_startX = m_x - 13;
                m_x = m_startX;
                m_target = m_targetFront;
                m_tick = 0;
            }
        } else if (m_state == 1) {
            if (m_tick < m_ticks1)
                m_x = m_startX + m_tick * 180 / m_ticks1;
            else {
                m_state = 2;
                m_tick = 0;
                m_target = m_targetBack;
                m_startX = m_x + 13;
                m_x = m_startX;
                m_dist = 292 - m_x;
            }
        } else {
            if (m_tick < m_ticks2)
                m_x = m_startX + m_tick * m_dist / m_ticks2;
            else {
                m_timer->stop();
                if (m_chosen == m_answer)
                    m_queue->markAnswerStatus(m_cur, 1, false);
                else
                    m_queue->markAnswerStatus(m_cur, 0, false);
                m_cur++;
                doWord();
            }
        }
        update();
    }
}

void SwimGameWnd::doWord()
{
    if (m_cur >= m_queue->getWordNum()) {
        QTimer::singleShot(0, this, SLOT(quitgame()));
        return;
    }
    m_example = TrimChinese(m_queue->getExample(m_cur));
    m_explanation = m_queue->getExplanation(m_cur);
    m_word = m_queue->getWord(m_cur);
    m_wordLen = m_word.length();
    /* Vendor quirk: case-insensitive, then the word takes the
     * sentence's spelling */
    m_wordPos = m_example.find(m_word, 0, false);
    if (m_wordPos == -1) {
        m_example = m_word;
        m_wordPos = 0;
    } else
        m_word = m_example.mid(m_wordPos, m_wordLen);
    m_inputPos = 0;
    m_input.fill(QChar(0x25a0), m_wordLen);
    m_example.replace(m_wordPos, m_wordLen, m_input);
    m_charCount = 0;
    generate_btn_char();
    m_tick = 0;
    m_petX = 68;
    m_swimX = 20;
    m_bgX = 0;
    int speed;
    switch (m_queue->getDifficulty()) {
    case 0:
        speed = 5;
        break;
    case 1:
        speed = 3;
        break;
    default:
        speed = 2;
        break;
    }
    m_runTicks = m_wordLen * speed * 10;
    m_timer->start(100);
    m_state = 1;
    m_correct = false;
    update();
    if (m_queue->canSound(m_cur)) {
        m_soundBtn->setEnabled(true);
        playsound();
    } else
        m_soundBtn->setEnabled(false);
}

/* Puts the next (up to 8) letters still to type, shuffled, on the
 * centred letter buttons. */
void SwimGameWnd::generate_btn_char()
{
    int i;
    int j;

    if (m_inputPos >= m_wordLen || is_char_in_arrary(m_word[m_inputPos]))
        return;
    m_charCount = 0;
    for (i = 0; m_charCount < 8 && m_inputPos + i < m_wordLen; i++) {
        if (is_char_in_arrary(m_word[m_inputPos + i]))
            continue;
        m_chars[m_charCount] = m_word[m_inputPos + i];
        m_charCount++;
    }
    QChar tmp;
    for (i = 0; i < m_charCount; i++) {
        j = random() % m_charCount;
        tmp = m_chars[i];
        m_chars[i] = m_chars[j];
        m_chars[j] = tmp;
    }
    for (i = 0; i < 8; i++)
        m_charBtn[i]->hide();
    j = (8 - m_charCount) / 2;
    for (i = 0; i < m_charCount; i++) {
        m_charBtn[i + j]->setText(m_chars[i]);
        m_charBtn[i + j]->show();
    }
    m_btnOffset = j;
    update();
}

/* A random word index other than a and b (-1: fewer than 3 words). */
int ShotGameWnd::getWordInGroup(int a, int b)
{
    int n = m_queue->getWordNum();
    if (n < 3)
        return -1;
    while (1) {
        int r = random() % n;
        if (r == a || r == b)
            continue;
        return r;
    }
}

/* The leading part of s before the first Chinese character. */
QString SwimGameWnd::TrimChinese(const QString &s)
{
    QString r;
    int i;
    int n = s.length();
    for (i = 0; i < n; i++) {
        if (s[i].unicode() > 0x4100)
            break;
        r += s[i];
    }
    return r;
}

void SwimGameWnd::showhelp()
{
    m_queue->stopSound();
    pause();
    T_help *help = help_show2("[花样游泳]");
    connect(help, SIGNAL(destroyed()), this, SLOT(resume()));
}

void SwimGameWnd::playsound()
{
    m_queue->playSound(m_cur);
}

SwimGameWnd::~SwimGameWnd()
{
    delete m_frame;
    delete m_buffer;
    delete m_timer;
    delete m_bg;
    delete m_petPix;
    delete m_swimPix[0];
    delete m_swimPix[1];
    delete m_pixAB;
}

void SwimGameWnd::quitgame()
{
    m_queue->stopSound();
    m_timer->stop();
    m_queue->record();
    delete this;
}

void ShotGameWnd::nextline()
{
    m_line++;
    m_line = m_line % m_lineCount;
    update();
}

bool SwimGameWnd::event(QEvent *e)
{
    if (e->type() == QEvent::KeyPress) {
        QKeyEvent *ke = (QKeyEvent *)e;
        if (ke->key() == Key_Escape)
            return true;
    } else if (e->type() == QEvent::KeyRelease) {
        QKeyEvent *ke = (QKeyEvent *)e;
        if (ke->key() == Key_Escape) {
            QTimer::singleShot(0, this, SLOT(quitgame()));
            return true;
        }
    } else if (e->type() == QEvent::WindowActivate) {
        QCopEnvelope("QPE/TaskBar", "hideTaskBar()");
    }
    return QWidget::event(e);
}

void SwimGameWnd::paintEvent(QPaintEvent *)
{
    int i;
    int j;                      /* never used (keeps the vendor's frame) */
    QPainter p(this);
    QPainter bp(m_buffer);

    bp.drawPixmap(0, 0, *m_bg, m_bgX, 0, 320, 140);
    bp.drawPixmap(m_petX, 44, *m_petPix);
    bp.drawPixmap(m_swimX, 59, *m_swimPix[m_tick % 2]);
    bp.drawPixmap(0, 0, *m_frame);
    bp.drawText(7, 141, 255, 49, WordBreak | AlignTop, m_example);
    QPen pen(QColor(255, 255, 255));
    bp.setPen(pen);
    bp.drawText(114, 42, 190, 72, WordBreak | AlignCenter, m_explanation);
    if (m_state == 2) {
        for (i = 0; i < 8; i++)
            m_charBtn[i]->hide();
        if (m_correct)
            pen.setColor(QColor(0, 255, 0));
        else
            pen.setColor(QColor(255, 0, 0));
        QFont font("noah", 24);
        font.setBold(true);
        bp.setFont(font);
        bp.setPen(pen);
        bp.drawText(12, 194, 295, 40, AlignCenter, m_word);
    }
    bp.end();
    p.drawPixmap(0, 0, *m_buffer);
}

QWidget *exe_shotgame(WordQueue &queue)
{
    ShotGameWnd *w = new ShotGameWnd(queue, 0, 0, Qt::WType_TopLevel | Qt::WStyle_Customize);
    w->show();
    return w;
}
