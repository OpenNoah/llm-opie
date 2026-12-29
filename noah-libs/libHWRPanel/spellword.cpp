#include "spellword.h"

#include <qpainter.h>
#include <qpixmap.h>
#include <string.h>
#include <math.h>

void spellword::setMargin(int margin)
{
    m_left = m_top = m_right = m_bottom = margin;
}

void spellword::setPrereveal(bool on)
{
    m_prereveal = on;
}

int spellword::getFontSize()
{
    return m_fontSize;
}

int spellword::getWordSpace()
{
    return m_wordSpace;
}

int spellword::getLineSpace()
{
    return m_lineSpace;
}

int spellword::getWordHeight()
{
    return m_wordHeight;
}

int spellword::getWordWidth()
{
    return m_wordWidth;
}

/* The letters stand in the middle. */
QRect spellword::getContentRect()
{
    int left = m_left;
    int top = m_top;
    unsigned int perLine = (width() - m_left - m_right) / (m_wordSpace + m_wordWidth);
    int lines = 1;
    if (m_length < perLine)
        left += (perLine - m_length) * (m_wordSpace + m_wordWidth) / 2;
    if (m_length > perLine)
        lines = m_length / perLine + 1;
    if (lines * m_wordHeight < (height() - m_top - m_bottom))
        top += ((height() - m_top - m_bottom) - lines * m_wordHeight) / 2;
    return QRect(left, top, width() - left * 2, height() - top * 2);
}

void spellword::resizeEvent(QResizeEvent *)
{
}

void spellword::calctime()
{
    m_ticks++;
}

int spellword::getTimeUsed()
{
    return m_ticks * 100;
}

int spellword::getTipsUsed()
{
    return m_tips;
}

void spellword::stopTimer()
{
    m_timer->stop();
}

void spellword::startTimer()
{
    m_timer->start(100, FALSE);
}

void spellword::sendEndOfWordSignal()
{
    emit signalEndOfWord();
}

void spellword::paintEvent(QPaintEvent *e)
{
    QRect r = e->rect();
    QPixmap pm(r.size());
    pm.fill(Qt::white);
    QPainter p(&pm);
    p.translate(-r.x(), -r.y());
    QRect content = getContentRect();
    int left = content.left();
    int top = content.top();
    int perLine = content.width() / (m_wordSpace + m_wordWidth);
    if (r == rect()) {
        for (int i = 0; i < m_length; i++) {
            int col = i % perLine;
            int line = i / perLine;
            if (m_prereveal) {
                char ch = m_word.at(i).latin1();
                QFont f(p.font());
                f.setPointSize(m_fontSize);
                p.setFont(f);
                p.fillRect(left + 1 + col * (m_wordWidth + m_wordSpace), top + line * (m_wordHeight + m_lineSpace),
                    m_wordWidth - 2, m_wordHeight, QBrush(Qt::lightGray));
                p.drawText(left + col * (m_wordWidth + m_wordSpace), top + line * (m_wordHeight + m_lineSpace),
                    m_wordWidth, m_wordHeight, AlignCenter, QString("%1").arg(ch));
            } else {
                p.fillRect(left + 1 + col * (m_wordWidth + m_wordSpace), top + line * (m_wordHeight + m_lineSpace),
                    m_wordWidth - 2, m_wordHeight, QBrush(Qt::black));
            }
        }
        for (int i = 0; i < m_pos; i++) {
            char ch = m_word.at(i).latin1();
            int col = i % perLine;
            int line = i / perLine;
            p.fillRect(left + 1 + col * (m_wordSpace + m_wordWidth), top + line * (m_lineSpace + m_wordHeight),
                m_wordWidth - 2, m_wordHeight, QBrush(Qt::white));
            QFont f(p.font());
            f.setPointSize(m_fontSize);
            p.setFont(f);
            p.drawText(left + 1 + col * (m_wordSpace + m_wordWidth), top + line * (m_lineSpace + m_wordHeight),
                m_wordWidth - 2, m_wordHeight, AlignCenter, QString("%1").arg(ch));
        }
    } else if (!m_letterOnly) {
        /* Vendor: the letters already found do not show again here */
        for (int i = 0; i < m_length; i++) {
            int col = i % perLine;
            int line = i / perLine;
            if (m_prereveal) {
                char ch = m_word.at(i).latin1();
                QFont f(p.font());
                f.setPointSize(m_fontSize);
                p.setFont(f);
                p.fillRect(left + 1 + col * (m_wordWidth + m_wordSpace), top + line * (m_wordHeight + m_lineSpace),
                    m_wordWidth - 2, m_wordHeight, QBrush(Qt::lightGray));
                p.drawText(left + col * (m_wordWidth + m_wordSpace), top + line * (m_wordHeight + m_lineSpace),
                    m_wordWidth, m_wordHeight, AlignCenter, QString("%1").arg(ch));
            } else {
                p.fillRect(left + 1 + col * (m_wordWidth + m_wordSpace), top + line * (m_wordHeight + m_lineSpace),
                    m_wordWidth - 2, m_wordHeight, QBrush(Qt::black));
            }
        }
    } else {
        int i = m_pos;
        char ch = m_word.at(i).latin1();
        int col = i % perLine;
        int line = i / perLine;
        p.fillRect(left + 1 + col * (m_wordWidth + m_wordSpace), top + line * (m_wordHeight + m_lineSpace),
            m_wordWidth - 2, m_wordHeight, QBrush(Qt::white));
        QFont f(p.font());
        f.setPointSize(m_fontSize);
        p.setFont(f);
        p.drawText(left + 1 + col * (m_wordWidth + m_wordSpace), top + line * (m_wordHeight + m_lineSpace),
            m_wordWidth - 2, m_wordHeight, AlignCenter, QString("%1").arg(ch));
    }
    p.end();
    bitBlt(this, r.topLeft(), &pm);
}

void spellword::wordIntroduction(const char *word)
{
    m_pos = 0;
    m_tips = 0;
    m_letterOnly = false;
    m_reveal = false;
    m_length = strlen(word);
    m_word = QString(word);
    m_withSignal = true;
    m_ticks = 0;
    m_begun = false;
    adjustSize();
    update();
}

spellword::~spellword()
{
}

void spellword::revealAll(bool withSignal)
{
    m_reveal = true;
    m_withSignal = withSignal;
    for (unsigned int i = m_pos; i < m_length; i++) {
        receiveChar((char)m_word.at(m_pos).lower());
        m_tips++;
    }
}

void spellword::useTip()
{
    if (m_pos < m_word.length()) {
        receiveChar((char)m_word.at(m_pos).lower());
        m_tips++;
    }
}

/* The right letter shows, with all other signs after it up to the next letter. */
void spellword::receiveChar(WORD c)
{
    if (m_pos >= m_word.length())
        return;
    m_letterOnly = true;
#ifdef NOAH_HOST_PORT      /* two letters from HWPanel */
    if (c > 0xff)
        c = (c >> 8) == (unsigned char)m_word.at(m_pos).lower().latin1() ? c >> 8 : c & 0xff;
#endif
    if (c <= 'Z')               /* Vendor: also digits and signs, no '-' or '\'' can ever match */
        c += 32;
    if (m_pos == 0) {
        startTimer();
        if (!m_begun) {
            emit signalBeginOfWord();
            m_begun = true;
        }
    }
    if (c == (char)m_word.at(m_pos).lower()) {
        QRect r = getContentRect();
        int left = r.left();
        int top = r.top();
        int perLine = r.width() / (m_wordSpace + m_wordWidth);
        for (;;) {
            repaint(left + m_pos % perLine * (m_wordWidth + m_wordSpace),
                top + m_pos / perLine * (m_lineSpace + m_wordHeight), m_wordWidth, m_wordHeight, TRUE);
            if (m_pos < m_length - 1) {
                if (m_reveal) {
                    m_pos++;
                    continue;
                }
                char next = (char)m_word.at(m_pos + 1).lower();
                if (next < 'a' || next > 'z') {
                    m_pos++;
                    continue;
                }
            }
            m_pos++;
            break;
        }
    }
    if (m_pos == m_length && m_withSignal) {
        stopTimer();
        QTimer::singleShot(800, this, SLOT(sendEndOfWordSignal()));
    }
}

/* Big letters if all fit */
void spellword::adjustSize()
{
    int columns = (int)floorf((width() - 4) / 17.0f);
    int rows = (int)floorf((height() - 4) / 19.0f);
    if (m_length <= columns * rows) {
        m_left = 2; m_top = 2; m_right = 2; m_bottom = 2;
        m_wordSpace = 0;
        m_fontSize = 16;
        m_lineSpace = 2;
        m_wordHeight = 17;
        m_wordWidth = 17;
    } else {
        m_left = 0; m_top = 0; m_right = 0; m_bottom = 0;
        m_wordSpace = -1;
        m_fontSize = 12;
        m_lineSpace = 1;
        m_wordHeight = 13;
        m_wordWidth = 12;
    }
}

spellword::spellword(QWidget *parent, const char *name, WFlags f)
    : QWidget(parent, name, f)
{
    m_length = 0;
    m_pos = 0;
    m_tips = 0;
#ifndef __mips__
    m_left = 0;
#endif
    m_top = m_left;             /* Vendor bug: m_left is not set */
    m_right = m_left;
    m_bottom = m_left;
    m_timer = 0;
    m_ticks = 0;
    m_begun = false;
    m_fontSize = 16;
    m_wordSpace = 1;
    m_lineSpace = 2;
    m_wordHeight = 16;
    m_wordWidth = 12;
    m_reveal = false;
    m_prereveal = false;
    m_letterOnly = false;
    m_withSignal = true;
    setBackgroundMode(NoBackground);
    m_timer = new QTimer(this);
    connect(m_timer, SIGNAL(timeout()), this, SLOT(calctime()));
}
