/*
 * drumroll.cpp: RollString, QDrumRoll (vendor TU 0x58e1a8..0x5929c8).
 * Function order follows the vendor's addresses.
 *
 * QDrumRoll scrolls the letters of the word (one per beat of a .ti timing
 * file) from right to left over a drum picture while the song plays; the
 * player hits the drum when a letter reaches the left edge.
 *
 * Vendor quirks kept:
 * - ClickDrum() keeps the position of the nearest letter in a variable it
 *   never uses.
 * - SetRollString() stops at the first non-ASCII character of the word, and
 *   IsEnd() reads rolls[size() - 1] even when the strip is empty.
 */
#include <stdio.h>
#include <ctype.h>
#include <qtimer.h>
#include <qpixmap.h>
#include <qpainter.h>
#include <qfont.h>
#include <qcolor.h>

#include "drumroll.h"
#include "timeinfochain.h"
#include "qpetsoundplayer.h"

QDrumRoll::QDrumRoll(QWidget *parent, const char *name)
    : QWidget(parent, name)
{
    timer = new QTimer(this);
    connect(timer, SIGNAL(timeout()), SLOT(OnTimer()));
    cur_time = 0;
    for (unsigned int i = 0; i < 3; i++) {
        QString file;
        file.sprintf("%s%d.png", "/mnt/Data/pe/icons/Drum/", i + 1);
        drums[i] = new QPixmap(QString(file.ascii()));
        if (drums[i]->isNull())
            printf("Error Load Pixmap %s\n", file.ascii());
    }
    puts("QDrumRoll()");
    QPetSoundPlayer::StopPlay();
}

QDrumRoll::~QDrumRoll()
{
    puts("~QDrumRoll()");
    QPetSoundPlayer::StopPlay();
    for (unsigned int i = 0; i < 3; i++)
        delete drums[i];
}

/* One letter per beat of the timing file ti; the song is mp3file. */
void QDrumRoll::SetRollString(const QString &word, const std::string &ti,
                              const std::string &mp3file)
{
    rolls.clear();
    int i = 0;
    int n = 0;
    mp3 = mp3file;
    TimeInfoChain chain(ti.c_str());
    while (i < (int)word.length() && n < (int)chain.list.size()) {
        QChar c = word[i];
        if ((c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z')) {
            RollString rs;
            rs.ch = c;
            rs.time = chain.list[n].time;
            rs.type = chain.list[n].value;
            n++;
            rolls.push_back(rs);
        } else if (!isascii((char)c)) {
            /* Vendor quirk: the rest of the word is dropped. */
            break;
        }
        i++;
    }
}

RollString::RollString()
{
    time = 0;
    ch = QChar(0);
    type = 0;
}

/* Puts the letter nearest to its beat into c; returns 1 (cool, < 200 ms),
 * 2 (good, < 300 ms), 3 (bad, < 400 ms) or 4 (miss). */
int QDrumRoll::ClickDrum(QChar &c)
{
    int i;
    int best = 0xfffffff;
    int pos = 0;
    for (i = rolls.size() - 1; i >= 0; i--) {
        RollString rs = rolls[i];
        int d = (rs.time - cur_time) / 10;
        if (d < 0)
            d = -d;
        if (d >= best)
            break;
        best = d;
        pos = i;                    /* Vendor quirk: never used. */
        c = rs.ch;
    }
    if (best < 20)
        return 1;
    else if (best < 30)
        return 2;
    else if (best < 40)
        return 3;
    else
        return 4;
}

/* true 670 ms after the last letter's beat. */
bool QDrumRoll::IsEnd()
{
    /* Vendor quirk: no check for an empty strip. */
#ifndef __mips__
    if (rolls.size() == 0)
        return true;
#endif
    if (rolls[rolls.size() - 1].time - cur_time < -669)
        return true;
    return false;
}

void QDrumRoll::paintEvent(QPaintEvent *e)
{
    paintRoll();
}

void QDrumRoll::OnTimer()
{
    cur_time += 30;
    paintRoll();
    if (IsEnd()) {
        StopRoll();
        emit FinishedPlay();
    }
}

void QDrumRoll::StartRoll()
{
    cur_time = 0;
    timer->start(30);
    QPetSoundPlayer::PlaySound(mp3.c_str(), false);
}

void QDrumRoll::paintRoll()
{
    QPixmap pix(*backgroundPixmap());
    QPainter p(&pix);
    QRect r = geometry();
    for (unsigned int i = 0; i < rolls.size(); i++) {
        RollString rs = rolls[i];
        int x = (rs.time - cur_time) / 10 + 22;
        if (x > r.width() || x < -40)
            continue;
        p.drawPixmap(x, 0, *drums[rs.type - 1]);
        p.setFont(QFont(QString("noah"), 24));
        p.setPen(QColor(Qt::black));
        p.drawText(x + 12, 36, QString(rs.ch));
    }
    bitBlt(this, 0, 0, &pix, 0, 0, pix.width(), pix.height());
}

void QDrumRoll::StopRoll()
{
    timer->stop();
    cur_time = 0;
    QPetSoundPlayer::StopPlay();
}

void QDrumRoll::Clear()
{
    rolls.clear();
    repaint();
}
