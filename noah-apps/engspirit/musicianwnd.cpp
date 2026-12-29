/*
 * musicianwnd.cpp: MusicianMainWnd, the piano game (vendor TU
 * 0x59fd80..0x5a7210). Function order follows the vendor's addresses.
 *
 * The word is shown in two lines; each letter is played on the piano key of
 * the matching note of a random song (.ti file). When all letters are played
 * right the song (.mp3) plays, otherwise the keys pressed are replayed.
 *
 * Vendor quirks kept:
 * - InitWord() prints "Drum Word num:%d" (copied from the drum game).
 * - ExitBtnClick() calls QPetSoundPlayer::StopPlay() after "delete this".
 * - RefreshWord() divides by music.Size() unchecked (no songs: integer
 *   division trap); SetPianoKey() indexes the song's notes by letter number
 *   without checking that the song has that many notes.
 * - The method at 0x59fe98 (IsAllRight here; the vendor name is unknown since
 *   nothing calls it) is dead code.
 */
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <qtimer.h>
#include <qpixmap.h>
#include <qpainter.h>
#include <qfont.h>
#include <qfontmetrics.h>
#include <qcolor.h>
#include <qrect.h>
#include <qtextcodec.h>

#include "musicianwnd.h"
#include "mybutton.h"
#include "qtextformat.h"
#include "qpetsoundplayer.h"
#include "qpetcontentratiobtn.h"
#include "qpianokey.h"
#include "wordqueue.h"
#include <qlist.h>      /* the vendor TU emitted QGList::count() (its .pdr, notes 17) */

void MusicianMainWnd::ExitBtnClick()
{
    queue->record();
    delete this;
    QPetSoundPlayer::StopPlay();    /* Vendor quirk: after delete this */
}

MusicianMainWnd::MusicianMainWnd(WordQueue &q, QWidget *parent, const char *name)
    : QWidget(parent, name), music("/mnt/Data/pe/icons/Musician/"), music_idx(0)
{
    queue = &q;
    InitUI();
    InitWord(&q);
}

MusicianMainWnd::~MusicianMainWnd()
{
}

void MusicianMainWnd::StopManualPlay()
{
    play_timer->stop();
    int r = queue->markAnswerStatus(cur, 0, true);
    if (r == 0) {
        RefreshWord();
        piano->hide();
    } else if (r == 2) {
        DoNext();
    }
    repaint();
}

void MusicianMainWnd::NextBtnClick()
{
    if (IsPlaying()) {
        if (mp3_timer->isActive())
            mp3_timer->stop();
        if (play_timer->isActive())
            play_timer->stop();
        if (!QPetSoundPlayer::IsIdle())
            QPetSoundPlayer::StopPlay();
    }
    DoNext();
}

void MusicianMainWnd::DoNext()
{
    if (cur + 1 >= count) {
        queue->record();
        delete this;
    } else {
        cur++;
        RefreshWord();
        piano->hide();
        repaint();
    }
}

/* All letters entered: the song if all right, else replay the keys. */
void MusicianMainWnd::PlayBtnClick()
{
    if (keys.size() != chain.GetCharCount())
        return;
    if (chain.GetRedCharCount() == chain.GetCharCount()) {
        queue->markAnswerStatus(cur, 1, false);
        QPetSoundPlayer::PlaySound(music.list[music_idx].mp3.c_str(), false);
        mp3_timer->start(200);
    } else {
        queue->markAnswerStatus(cur, 0, false);
        StartManualPlay();
    }
}

void MusicianMainWnd::InputEnd()
{
    usleep(1000);
    PlayBtnClick();
}

void MusicianMainWnd::OnPianoKey(int key, QChar c)
{
    QPainter p(this);
    QChar want = chain.GetAChar(cur_pos);
    keys.push_back(key);
    if (c == want) {
        chain.SetColor(cur_pos, 2, QChar(0));
        chain.Paint(p, cur_pos);
        input.SetColor(cur_pos, 2, c);
        input.ReCalculLayout();
        input.Paint(p, cur_pos);
    } else {
        chain.SetColor(cur_pos, 3, QChar(0));
        chain.Paint(p, cur_pos);
        input.SetColor(cur_pos, 3, c);
        input.ReCalculLayout();
        input.Paint(p, cur_pos);
    }
    cur_pos = chain.GetNextCharPos(cur_pos);
    SetPianoKey();
    if (cur_pos == chain.End())
        InputEnd();
}

void MusicianMainWnd::OnMp3CheckTimer()
{
    if (QPetSoundPlayer::IsIdle()) {
        mp3_timer->stop();
        int r = queue->markAnswerStatus(cur, 1, true);
        if (r == 0)
            RefreshWord();
        else if (r == 2)
            DoNext();
    }
}

void MusicianMainWnd::PlaySound()
{
    queue->playSound(cur);
}

void MusicianMainWnd::PaintUI()
{
    QPainter p(this);
    QString s(word);
    s.append(phon);
    p.drawText(QPoint(36, 27), s);
    p.setPen(QColor(110, 1, 1));
    for (int i = 0; ratio->GetCurPos() + i < (int)explanation.count() && i < ratio->GetPageLen(); i++)
        p.drawText(QPoint(16, i * 18 + 54), explanation[ratio->GetCurPos() + i]);
    if (piano->isVisible()) {
        chain.Paint(p);
        input.Paint(p);
        if (relation.length() != 0) {
            QPixmap frame(QString("/mnt/Data/pe/icons/Musician/frame.png"));
            p.drawPixmap(148, 103, frame);
            QFont f(QString("noah"), 16);
            QFontMetrics fm(f);
            p.setFont(f);
            p.setPen(QColor(110, 1, 1));
            p.drawText(QPoint((frame.width() - fm.width(relation)) / 2 + 148, 122), relation);
        }
    } else {
        QPixmap ready(QString("/mnt/Data/pe/icons/public/readygo.png"));
        if (ready.isNull())
            return;
        p.drawPixmap((320 - ready.width()) / 2, 150, ready);
    }
}

void MusicianMainWnd::RefreshWord()
{
    keys.clear();
#ifndef __mips__
    if (music.Size() == 0)
        return;
#endif
    music_idx = rand() % music.Size();
    TimeInfoChain ti(music.list[music_idx].ti.c_str());
    times = ti.list;
    word = queue->getWord(cur);
    phon = queue->getPhon(cur);
    QTextFormat::StringToStringList(queue->getExplanation(cur), explanation, 212, "noah", 16);
    sound_btn->set_enable(queue->canSound(cur));
    ratio->SetCurPos(0);
    ratio->SetPageLen(2);
    ratio->SetLength(explanation.count());
    chain.setGeometry(QRect(26, 122, 270, 65));
    input.setGeometry(QRect(26, 145, 270, 65));
    chain.SetString(word, 1);
    input.SetString(word, 0);
    relation = "";
    QString rel;
    QStringList list = queue->getTongYinWord(cur);
    if (list.count() != 0) {
        relation = QTextCodec::codecForName("GBK")->toUnicode("同音词");
        rel = list[0];
    }
    if (relation.length() == 0) {
        list = queue->getJinYiWord(cur);
        if (list.count() != 0) {
            relation = QTextCodec::codecForName("GBK")->toUnicode("近义词");
            rel = list[0];
        }
    }
    if (relation.length() == 0) {
        list = queue->getXingJinWord(cur);
        if (list.count() != 0) {
            relation = QTextCodec::codecForName("GBK")->toUnicode("形近词");
            rel = list[0];
        }
    }
    if (relation.length() == 0) {
        list = queue->getFanYiWord(cur);
        if (list.count() != 0) {
            relation = QTextCodec::codecForName("GBK")->toUnicode("反义词");
            rel = list[0];
        }
    }
    if (relation.length() != 0) {
        chain.AppendStringAt(206, rel, 1);
        input.AppendStringAt(206, rel, 0);
    }
    PlaySound();
}

void MusicianMainWnd::InitUI()
{
    setGeometry(0, 0, 320, 240);
    QPixmap bg(QString("/mnt/Data/pe/icons/Musician/bg.png"));
    setBackgroundPixmap(bg);
    myButton *btn = new myButton(this, 0, 256, 34, 58, 27,
                                 "/mnt/Data/pe/icons/public/Exit.png",
                                 "/mnt/Data/pe/icons/public/Exit_Down.png", 0, 0x40,
                                 "/mnt/Data/pe/icons/public/Exit_Disable.png", true);
    connect(btn, SIGNAL(clicked()), this, SLOT(ExitBtnClick()));
    myButton *next = new myButton(this, 0, 256, 62, 58, 27,
                                  "/mnt/Data/pe/icons/public/Next.png",
                                  "/mnt/Data/pe/icons/public/Next_Down.png", 0, 0x40,
                                  "/mnt/Data/pe/icons/public/Next_Disable.png", true);
    connect(next, SIGNAL(clicked()), this, SLOT(NextBtnClick()));
    sound_btn = new myButton(this, 0, 16, 13, 18, 14,
                             "/mnt/Data/pe/icons/public/PlaySound.png",
                             "/mnt/Data/pe/icons/public/PlaySound_Down.png", 0, 0x40,
                             "/mnt/Data/pe/icons/public/PlaySound_Disable.png", true);
    connect(sound_btn, SIGNAL(clicked()), this, SLOT(PlaySound()));
    play_timer = new QTimer(this);
    connect(play_timer, SIGNAL(timeout()), this, SLOT(OnTimer()));
    mp3_timer = new QTimer(this);
    connect(mp3_timer, SIGNAL(timeout()), this, SLOT(OnMp3CheckTimer()));
    piano = new QPianoKey(this, 0);
    piano->hide();
    QPixmap keypix(QString("/mnt/Data/pe/icons/Musician/pianokey.png"));
    piano->setBackgroundPixmap(keypix);
    piano->setGeometry(2, 240 - keypix.height(), keypix.width(), keypix.height());
    connect(piano, SIGNAL(OnPianoKey(int, QChar)), this, SLOT(OnPianoKey(int, QChar)));
    ratio = new QPetContentRatioBtn(this, 0);
    connect(ratio, SIGNAL(Changed(int)), this, SLOT(RatioChange(int)));
    show();
}

QWidget *exe_pianogame(WordQueue &q)
{
    return new MusicianMainWnd(q, 0, 0);
}

/* Marks the key of the note for the letter at cur_pos. */
void MusicianMainWnd::SetPianoKey()
{
    int n = chain.GetCharNum(cur_pos);
#ifdef __mips__
    if (cur_pos != -1) {
#else
    if (cur_pos != -1 && n >= 0 && n < (int)times.size()) {
#endif
        piano->SetText(times[n].value - 1, chain.GetAChar(cur_pos));
        piano->repaint();
    } else {
        piano->SetText(0, 0);
        piano->repaint();
    }
}

void MusicianMainWnd::Start()
{
    piano->show();
    cur_pos = chain.GetFirstCharPos();
    SetPianoKey();
    repaint();
}

/* Replays the keys pressed on the song's timing. */
void MusicianMainWnd::StartManualPlay()
{
    if (times.size() == 0)
        return;
    if (keys.size() == 0)
        return;
    tick = 0;
    play_idx = 0;
    play_timer->start(10);
}

bool MusicianMainWnd::IsAllRight()
{
    if (chain.GetRedCharCount() == chain.GetCharCount())
        return true;
    return false;
}

bool MusicianMainWnd::IsPlaying()
{
    if (play_timer->isActive())
        return true;
    if (!QPetSoundPlayer::IsIdle())
        return true;
    return false;
}

void MusicianMainWnd::OnTimer()
{
    tick++;
    if (tick < times[play_idx].time / 10)
        return;
    int key = keys[play_idx];
    QPianoKey::PlayPianoKey(key);
    play_idx++;
    if (play_idx >= (int)times.size() || play_idx >= (int)keys.size())
        StopManualPlay();
}

void MusicianMainWnd::paintEvent(QPaintEvent *e)
{
    PaintUI();
}

void MusicianMainWnd::RatioChange(int pos)
{
    update();
}

void MusicianMainWnd::mousePressEvent(QMouseEvent *e)
{
    if (!piano->isVisible()) {
        QPixmap ready(QString("/mnt/Data/pe/icons/public/readygo.png"));
        QRect r((320 - ready.width()) / 2, 150, ready.width(), ready.height());
        if (r.contains(e->pos()))
            Start();
    }
}

void MusicianMainWnd::InitWord(WordQueue *q)
{
    cur = 0;
    queue = q;
    if (q != NULL) {
        count = q->getWordNum();
        printf("Drum Word num:%d", q->getWordNum()); /* Vendor quirk: "Drum" */
        RefreshWord();
        repaint();
    }
}
