/*
 * drumwnd.cpp: DrumMainWnd, the drum game (vendor TU 0x5929c8..0x595e30).
 * Function order follows the vendor's addresses.
 *
 * The example sentence of the word is shown with 4 letters blanked out;
 * the letters scroll by on the drum strip with a song and the player hits the
 * drum when the right one arrives.
 *
 * Vendor quirks kept:
 * - ExitBtnClick() calls QPetSoundPlayer::StopPlay() after "delete this".
 * - RandomRollString() divides by music.Size() unchecked (no songs: integer
 *   division trap).
 * - The QString member at +0xac is never used.
 */
#include <stdlib.h>
#include <qpixmap.h>
#include <qpainter.h>
#include <qcolor.h>
#include <qrect.h>

#include "drumwnd.h"
#include "drumroll.h"
#include "mybutton.h"
#include "qtextformat.h"
#include "qpetsoundplayer.h"
#include "qpetcontentratiobtn.h"
#include "wordqueue.h"
#include <qlist.h>      /* the vendor TU emitted QGList::count() (its .pdr, notes 17) */

void DrumMainWnd::paintEvent(QPaintEvent *e)
{
    RepaintUI(0);
}

DrumMainWnd::DrumMainWnd(WordQueue &q, QWidget *parent, const char *name)
    : QWidget(parent, name), music("/mnt/Data/pe/icons/Drum/")
{
    queue = &q;
    InitUI();
    InitWord(&q);
}

DrumMainWnd::~DrumMainWnd()
{
    for (int i = 0; i < 4; i++)
        delete results[i];
}

void DrumMainWnd::ExitBtnClick()
{
    queue->record();
    delete this;
    QPetSoundPlayer::StopPlay();    /* Vendor quirk: after delete this */
}

void DrumMainWnd::mouseReleaseEvent(QMouseEvent *e)
{
    RepaintUI(0);
    if (!roll->isVisible())
        return;
    if (chain.IsFinished())
        FinishedPlay();
}

void DrumMainWnd::FinishedPlay()
{
    roll->StopRoll();
    if (queue == NULL)
        return;
    int r;
    if (chain.GetResult()) {
        QPetSoundPlayer::PlaySound(8, true);
        r = queue->markAnswerStatus(cur, 1, true);
    } else {
        QPetSoundPlayer::PlaySound(9, true);
        r = queue->markAnswerStatus(cur, 0, true);
    }
    if (r == 0) {
        RefreshWord();
        roll->hide();
    } else if (r == 2) {
        NextBtnClick();
    }
    repaint();
}

void DrumMainWnd::NextBtnClick()
{
    roll->StopRoll();
    if (cur + 1 >= count) {
        queue->record();
        delete this;
    } else {
        cur++;
        RefreshWord();
        roll->hide();
        repaint();
    }
}

void DrumMainWnd::mousePressEvent(QMouseEvent *e)
{
    if (!roll->isVisible()) {
        QPixmap ready(QString("/mnt/Data/pe/icons/public/readygo.png"));
        QRect r((320 - ready.width()) / 2, 150, ready.width(), ready.height());
        if (r.contains(e->pos()))
            Start();
        return;
    }
    if (e->y() < 183 || e->y() > 240)
        return;
    if (e->x() >= 107 && e->x() <= 212)
        ClickDrum();
}

void DrumMainWnd::ClickDrum()
{
    if (roll->IsEnd())
        return;
    QChar c;
    int result = roll->ClickDrum(c);
    if (result < 4) {
        if (!chain.Hit(c))
            result = 4;
    } else {
        chain.Miss();
    }
    RepaintUI(result);
}

void DrumMainWnd::InitUI()
{
    setCaption(tr("main window"));
    setGeometry(0, 0, 320, 240);
    QPixmap bg(QString("/mnt/Data/pe/icons/Drum/DrumBG.png"));
    setBackgroundPixmap(bg);
    myButton *btn = new myButton(this, 0, 256, 34, 58, 27,
                                 "/mnt/Data/pe/icons/public/Exit.png",
                                 "/mnt/Data/pe/icons/public/Exit_Down.png", 0, 0x40,
                                 "/mnt/Data/pe/icons/public/Exit_Disable.png", true);
    connect(btn, SIGNAL(clicked()), this, SLOT(ExitBtnClick()));
    sound_btn = new myButton(this, 0, 16, 13, 18, 14,
                             "/mnt/Data/pe/icons/public/PlaySound.png",
                             "/mnt/Data/pe/icons/public/PlaySound_Down.png", 0, 0x40,
                             "/mnt/Data/pe/icons/public/PlaySound_Disable.png", true);
    connect(sound_btn, SIGNAL(clicked()), this, SLOT(PlaySound()));
    myButton *next = new myButton(this, 0, 256, 62, 58, 27,
                                  "/mnt/Data/pe/icons/public/Next.png",
                                  "/mnt/Data/pe/icons/public/Next_Down.png", 0, 0x40,
                                  "/mnt/Data/pe/icons/public/Next_Disable.png", true);
    connect(next, SIGNAL(clicked()), this, SLOT(NextBtnClick()));
    chain.setGeometry(QRect(48, 124, 250, 65));
    QPixmap strip;
    strip.resize(300, 40);
    bitBlt(&strip, 0, 0, backgroundPixmap(), 10, 148, strip.width(), strip.height());
    roll = new QDrumRoll(this, 0);
    roll->hide();
    roll->setBackgroundPixmap(strip);
    roll->setGeometry(10, 148, strip.width(), strip.height());
    connect(roll, SIGNAL(FinishedPlay()), this, SLOT(FinishedPlay()));
    results[0] = new QPixmap(QString("/mnt/Data/pe/icons/Drum/cool.png"));
    results[1] = new QPixmap(QString("/mnt/Data/pe/icons/Drum/good.png"));
    results[2] = new QPixmap(QString("/mnt/Data/pe/icons/Drum/bad.png"));
    results[3] = new QPixmap(QString("/mnt/Data/pe/icons/Drum/miss.png"));
    ratio = new QPetContentRatioBtn(this, 0);
    connect(ratio, SIGNAL(Changed(int)), this, SLOT(RatioChange(int)));
    show();
}

void DrumMainWnd::InitWord(WordQueue *q)
{
    cur = 0;
    queue = q;
    if (q != NULL) {
        count = q->getWordNum();
        RefreshWord();
        repaint();
    }
}

void DrumMainWnd::RefreshWord()
{
    word = queue->getWord(cur);
    phon = queue->getPhon(cur);
    QTextFormat::StringToStringList(queue->getExplanation(cur), explanation, 212, "noah", 16);
    example = ColorChar::TrimChinese(queue->getExample(cur));
    sound_btn->set_enable(queue->canSound(cur));
    ratio->SetCurPos(0);
    ratio->SetPageLen(2);
    ratio->SetLength(explanation.count());
    chain.SetString(example, 5);
    PlaySound();
    roll->Clear();
}

void DrumMainWnd::Start()
{
    roll->show();
    chain.RandomBlank(4);
    chain.ReCalculLayout();
    RandomRollString(example);
    roll->StartRoll();
    RepaintUI(0);
}

void DrumMainWnd::RandomRollString(const QString &w)
{
#ifndef __mips__
    if (music.Size() == 0)
        return;
#endif
    int n = rand() % music.Size();
    roll->SetRollString(w, music.list[n].ti, music.list[n].mp3);
}

/* result: 1..4 shows cool/good/bad/miss. */
void DrumMainWnd::RepaintUI(int result)
{
    QPixmap pix(*backgroundPixmap());
    QPainter p(&pix);
    QString s(word);
    s.append(phon);
    p.drawText(QPoint(36, 27), s);
    p.setPen(QColor(110, 1, 1));
    for (int i = 0; ratio->GetCurPos() + i < (int)explanation.count() && i < ratio->GetPageLen(); i++)
        p.drawText(QPoint(16, i * 18 + 54), explanation[ratio->GetCurPos() + i]);
    if (result > 0 && result < 5) {
        if (!results[result - 1]->isNull())
            p.drawPixmap(114, 180, *results[result - 1]);
    }
    chain.Paint(p);
    if (!roll->isVisible()) {
        QPixmap ready(QString("/mnt/Data/pe/icons/public/readygo.png"));
        if (ready.isNull())
            return;
        p.drawPixmap((320 - ready.width()) / 2, 150, ready);
    }
    bitBlt(this, 0, 0, &pix, 0, 0, pix.width(), pix.height());
}

void DrumMainWnd::PlaySound()
{
    if (!QPetSoundPlayer::IsIdle())
        return;
    queue->playSound(cur);
}

void DrumMainWnd::RatioChange(int pos)
{
    update();
}

QWidget *exe_drumgame(WordQueue &q)
{
    return new DrumMainWnd(q, 0, 0);
}
