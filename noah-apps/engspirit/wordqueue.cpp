/*
 * wordqueue.cpp: WordQueue (vendor TU 0x6510b0..0x6552a0). Function order
 * follows the vendor's addresses. The TU includes <iostream> (its static
 * ios_base::Init object, 0x73b010, is initialised by the code at 0x6515a4).
 *
 * Vendor quirks kept:
 * - markAnswerStatus() never deletes the WordCardWnd it shows.
 * - record() never deletes its record window.
 * - getExp()/getGold() do not check the index or the active record.
 * - allocWordsMem()/allocSkipWordsMem() free the old array without
 *   freeing the words it holds (clearWordList() does that).
 */
#include <iostream>
#include <stdio.h>
#include <stdlib.h>
#include <qapplication.h>
#include <qtextcodec.h>
#include <qtimer.h>

#include "wordqueue.h"
#include "lsrfile.h"
#include "nsrfile.h"
#include "sysdict.h"
#include "petrole.h"
#include "wqwindows.h"
#include <qlist.h>      /* the vendor TU emitted QGList::count() (its .pdr, notes 17) */

void WordQueue::setScene(int scene)
{
    if (scene < 0 || scene >= 6)
        return;
    this->scene = scene;
}

int WordQueue::getDifficulty()
{
    return difficulty;
}

int WordQueue::getWordNum()
{
    return word_num;
}

ReviewReport *WordQueue::getReviewInfo()
{
    return review_report;
}

void WordQueue::got_mark_result(int r)
{
    mark_result = r;
}

WordItem *WordQueue::getWordsList()
{
    if (word_num > 0)
        return words;
    return NULL;
}

int WordQueue::getSkipWordsNum()
{
    return skip_num;
}

WordItem *WordQueue::getSkipWordsList()
{
    if (skip_num > 0)
        return skip_words;
    return NULL;
}

void WordQueue::setDifficulty(int d)
{
    difficulty = d;
}

void WordQueue::setSubMode(int m)
{
    sub_mode = m;
}

int WordQueue::getScene()
{
    return scene;
}

int WordQueue::getWordId(int i)
{
    if (i < 0 || i >= word_num)
        return 0;
    return words[i].id;
}

void WordQueue::setReviewModeFlag(int f)
{
    review_mode = f;
}

bool WordQueue::getReviewModeFlag()
{
    return review_mode != 0;
}

int WordQueue::getLessonIndex()
{
    return lesson_index;
}

void WordQueue::pushWidgetToStack(QWidget *w)
{
    if (stack_num < 8) {
        stack[stack_num] = w;
        stack_num++;
    }
}

void WordQueue::popWidgetFromStack()
{
    if (stack_num > 0) {
        stack_num--;
        stack[stack_num] = NULL;
    }
}

int WordQueue::allocWordsMem(int n)
{
    if (words != NULL) {
        free(words);
        words = NULL;
        word_max = 0;
        word_num = 0;
    }
    if (n <= 0)
        return 0;
    words = (WordItem *)malloc(n * sizeof(WordItem));
    if (words == NULL)
        return 0;
    word_max = n;
    return 1;
}

void WordQueue::appendId(int id)
{
    if (id > 0 && word_num < word_max) {
        char *w = GetMainWordById(id);
        if (w == NULL || *w == 0)
            return;
        words[word_num].id = id;
        words[word_num].status = -2;
        words[word_num].word = w;
        word_num++;
    }
}

WordQueue::WordQueue()
    : QObject(0, 0)
{
    codec = qApp->defaultCodec();
    word_num = 0;
    word_max = 0;
    words = NULL;
    skip_num = 0;
    skip_max = 0;
    skip_words = NULL;
    scene = -1;
    review_mode = 0;
    difficulty = 0;
    lesson_index = -1;
    sub_mode = 0;
    reserved = 0;
    review_report = NULL;
    stack_num = 0;
}

WordQueue::~WordQueue()
{
    clearWordList();
    if (review_report != NULL)
        delete review_report;
}

QString WordQueue::getPhon(int i)
{
    if (i < 0 || i >= word_num)
        return tr("[]");
    SysDict *dict = get_sysDictHandle();
    if (words[i].word != NULL)
        return dict->getPhon(words[i].word);
    return tr("[]");
}

QString WordQueue::getExplanation(int i)
{
    QString s;

    if (i < 0 || i >= word_num)
        return s;
    WordContent *c = GetWordContentById(words[i].id);
    if (c != NULL) {
        s = codec->toUnicode(c->explanation);
        FreeWordContent(c);
    }
    return s.stripWhiteSpace();
}

/* The word's picture, or the pet's default background. */
QPixmap WordQueue::getWordPixmap(int i)
{
    QPixmap pix;

    if (i < 0 || i >= word_num)
        return pix;
    int count = GetPicCount(words[i].id);
    if (count > 0) {
        int len = 0;
        unsigned char *data = GetPicContent(words[i].id, 0, &len);
        if (data != NULL) {
            pix.loadFromData(data, len);
            free(data);
        }
    } else {
        switch (pet->id) {
        case 1:
            pix.load("/mnt/Data/pe/icons/line/back_pix01.png");
            break;
        case 2:
            pix.load("/mnt/Data/pe/icons/line/back_pix02.png");
            break;
        case 3:
            pix.load("/mnt/Data/pe/icons/line/back_pix03.png");
            break;
        }
    }
    return pix;
}

bool WordQueue::canSound(int i)
{
    if (i < 0 || i >= word_num)
        return false;
    SysDict *dict = get_sysDictHandle();
    bool ok = false;
    if (words[i].word != NULL)
        ok = dict->canSound(words[i].word);
    return ok;
}

void WordQueue::playSound(int i)
{
    if (i < 0 || i >= word_num)
        return;
    SysDict *dict = get_sysDictHandle();
    if (words[i].word != NULL)
        dict->playSound(words[i].word);
}

void WordQueue::stopSound()
{
    SysDict *dict = get_sysDictHandle();
    dict->stopPlay();
}

QString WordQueue::getExample(int i)
{
    QString s;

    if (i < 0 || i >= word_num)
        return s;
    char *ex = GetLiJu(words[i].id);
    if (ex != NULL) {
        s = codec->toUnicode(ex);
        free(ex);
        return s.stripWhiteSpace();
    }
    return getWord(i);
}

QString WordQueue::getWord(int i)
{
    QString s;

    if (i < 0 || i >= word_num)
        return s;
    if (words[i].word != NULL)
        s = codec->toUnicode(words[i].word);
    return s.stripWhiteSpace();
}

QStringList WordQueue::getTongYinWord(int i)
{
    int k;
    char *w;
    CWJLWordFlags *flags;
    unsigned char has;
    WordRelate **rel;
    QStringList list;
    int n;

    if (i < 0 || i >= word_num)
        return list;
    flags = GetWordFlagsById(words[i].id);
    if (flags != NULL) {
        has = flags->flags[5];
        free(flags);
        n = 0;
        if (!has || !GetTongYinCi(words[i].id, &n, &rel) || n == 0)
            return list;
        QString s;
        w = 0;
        for (k = 0; k < n; k++) {
            if (rel[k]->id > 0)
                w = GetMainWordById(rel[k]->id);
            else
                w = rel[k]->word;
            if (w != NULL) {
                s = codec->toUnicode(w);
                list.append(s);
            }
            if (w != NULL && rel[k]->word != w)
                free(w);
            w = 0;
        }
        FreeWordRelate(n, rel);
    }
    return list;
}

QStringList WordQueue::getJinYiWord(int i)
{
    int k;
    char *w;
    CWJLWordFlags *flags;
    unsigned char has;
    WordRelate **rel;
    QStringList list;
    int n;

    if (i < 0 || i >= word_num)
        return list;
    flags = GetWordFlagsById(words[i].id);
    if (flags != NULL) {
        has = flags->flags[2];
        free(flags);
        n = 0;
        if (!has || !GetJinYiCi(words[i].id, &n, &rel) || n == 0)
            return list;
        QString s;
        w = 0;
        for (k = 0; k < n; k++) {
            if (rel[k]->id > 0)
                w = GetMainWordById(rel[k]->id);
            else
                w = rel[k]->word;
            if (w != NULL) {
                s = codec->toUnicode(w);
                list.append(s);
            }
            if (w != NULL && rel[k]->word != w)
                free(w);
            w = 0;
        }
        FreeWordRelate(n, rel);
    }
    return list;
}

QStringList WordQueue::getFanYiWord(int i)
{
    int k;
    char *w;
    CWJLWordFlags *flags;
    unsigned char has;
    WordRelate **rel;
    QStringList list;
    int n;

    if (i < 0 || i >= word_num)
        return list;
    flags = GetWordFlagsById(words[i].id);
    if (flags != NULL) {
        has = flags->flags[3];
        free(flags);
        n = 0;
        if (!has || !GetFanYiCi(words[i].id, &n, &rel) || n == 0)
            return list;
        QString s;
        w = 0;
        for (k = 0; k < n; k++) {
            if (rel[k]->id > 0)
                w = GetMainWordById(rel[k]->id);
            else
                w = rel[k]->word;
            if (w != NULL) {
                s = codec->toUnicode(w);
                list.append(s);
            }
            if (w != NULL && rel[k]->word != w)
                free(w);
            w = 0;
        }
        FreeWordRelate(n, rel);
    }
    return list;
}

QStringList WordQueue::getXingJinWord(int i)
{
    int k;
    char *w;
    CWJLWordFlags *flags;
    unsigned char has;
    WordRelate **rel;
    QStringList list;
    int n;

    if (i < 0 || i >= word_num)
        return list;
    flags = GetWordFlagsById(words[i].id);
    if (flags != NULL) {
        has = flags->flags[4];
        free(flags);
        n = 0;
        if (!has || !GetXiJinCi(words[i].id, &n, &rel) || n == 0)
            return list;
        QString s;
        w = 0;
        for (k = 0; k < n; k++) {
            if (rel[k]->id > 0)
                w = GetMainWordById(rel[k]->id);
            else
                w = rel[k]->word;
            if (w != NULL) {
                s = codec->toUnicode(w);
                list.append(s);
            }
            if (w != NULL && rel[k]->word != w)
                free(w);
            w = 0;
        }
        FreeWordRelate(n, rel);
    }
    return list;
}

void WordQueue::appendSkipId(int id)
{
    if (id > 0 && skip_num < skip_max) {
        char *w = GetMainWordById(id);
        if (w == NULL || *w == 0)
            return;
        skip_words[skip_num].id = id;
        skip_words[skip_num].status = -2;
        skip_words[skip_num].word = w;
        skip_num++;
    }
}

/* Records the answer; with show, asks the player (ExciseResultWnd) and
 * returns 2 to go on, 0 to repeat the word. */
int WordQueue::markAnswerStatus(int i, int status, bool show)
{
    words[i].status = status;
    if (show) {
        ExciseResultWnd *w = new ExciseResultWnd(this, i, status, 0, 0, 0x11);
        connect(w, SIGNAL(selectResult(int)), this, SLOT(got_mark_result(int)));
        w->exec();
        delete w;
        if (mark_result == 2)
            return 2;
        if (mark_result == 1) {
            WordCardWnd *c = new WordCardWnd(this, i, 0, 0, 0x11);
            c->exec();
            if (status == 1)
                return 2;
        }
        return 0;
    }
    return 2;
}

/* Contest scenes pick a lesson; school scenes review first when words are
 * due, else study. */
void WordQueue::fill()
{
    if (scene < 3) {
        enter_contest_word_fill();
    } else {
        NsrFile *nsr = get_nsrhandle();
        review_report = nsr->generateReviewReport();
        if (review_report->getTotalIdCount() > 0)
            enter_review_word_fill();
        else
            enter_study_word_fill();
    }
}

void WordQueue::backFromSelectWordUI()
{
    popWidgetFromStack();
    emit back();
}

void WordQueue::enter_contest_word_fill()
{
    ContestSelectLessonWnd *w = new ContestSelectLessonWnd(this, 0, 0, 0x11);
    w->setDifficulty(difficulty);
    w->setSubmode(sub_mode);
    pushWidgetToStack(w);
    connect(w, SIGNAL(destroyed()), this, SLOT(backFromSelectWordUI()));
    w->show();
}

void WordQueue::enter_review_word_fill()
{
    ReviewSelectPnumWnd *w = new ReviewSelectPnumWnd(this, 0, 0, 0x11);
    pushWidgetToStack(w);
    connect(w, SIGNAL(back()), this, SLOT(backFromSelectWordUI()));
    connect(w, SIGNAL(review_over()), this, SLOT(prepare_enter_study_word_fill()));
    w->show();
}

void WordQueue::enter_study_word_fill()
{
    if (review_report != NULL)
        QTimer::singleShot(0, this, SLOT(recycle_review_info()));
    StudySelectGradeWnd *w = new StudySelectGradeWnd(this, 0, 0, 0x11);
    pushWidgetToStack(w);
    connect(w, SIGNAL(destroyed()), this, SLOT(backFromSelectWordUI()));
    w->show();
}

void WordQueue::prepare_enter_study_word_fill()
{
    popWidgetFromStack();
    QTimer::singleShot(0, this, SLOT(enter_study_word_fill()));
}

/* Scenes 0..2 are the contest games, 3..5 the school ones; scenes 3..5
 * pick one of two games at random. */
WordQueueFunc WordQueue::getFunc()
{
    int r = random() % 2;
    WordQueueFunc f = 0;

    switch (scene) {
    case 2:
        f = exeBalance;
        break;
    case 0:
        f = exe_shotgame;
        break;
    case 1:
        f = exe_swimgame;
        break;
    case 4:
        if (r == 0)
            f = exe_erasergame;
        else
            f = exe_linegame;
        break;
    case 3:
        if (r == 0)
            f = exe_drumgame;
        else
            f = exe_pianogame;
        break;
    case 5:
        if (r == 0)
            f = exe_basegame;
        else
            f = exe_basketgame;
        break;
    }
    return f;
}

void WordQueue::record()
{
    if (scene < 3) {
        WordQueueContestRecordWnd *w = new WordQueueContestRecordWnd(this, 0, 0, 0x11);
        w->exec();
    } else {
        WordQueueSchoolRecordWnd *w = new WordQueueSchoolRecordWnd(this, 0, 0, 0x11);
        w->exec();
    }
}

int WordQueue::getGold(int i)
{
#ifndef __mips__
    if (i < 0 || i >= word_num || get_nsrhandle()->GetActiveLsrInfo() == NULL)
        return 0;
#endif
    NsrFile *nsr = get_nsrhandle();
    LsrFile *lsr = nsr->GetActiveLsrInfo();
    IdTimeInfo *info = lsr->getIdInfo(words[i].id);
    return lsr->calIdGold(lesson_index, info);
}

int WordQueue::getExp(int i)
{
#ifndef __mips__
    if (i < 0 || i >= word_num || get_nsrhandle()->GetActiveLsrInfo() == NULL)
        return 0;
#endif
    NsrFile *nsr = get_nsrhandle();
    LsrFile *lsr = nsr->GetActiveLsrInfo();
    IdTimeInfo *info = lsr->getIdInfo(words[i].id);
    return lsr->calIdExp(lesson_index, info, review_mode != 0);
}

void WordQueue::setLessonIndex(int index)
{
    printf("##################lesson index:%d\n", index);
    lesson_index = index;
}

int WordQueue::allocSkipWordsMem(int n)
{
    if (skip_words != NULL) {
        free(skip_words);
        skip_words = NULL;
        skip_max = 0;
        skip_num = 0;
    }
    if (n <= 0)
        return 0;
    skip_words = (WordItem *)malloc(n * sizeof(WordItem));
    if (skip_words == NULL)
        return 0;
    skip_max = n;
    return 1;
}

void WordQueue::clearWordList()
{
    int i;

    if (words != NULL) {
        for (i = 0; i < word_num; i++) {
            if (words[i].word != NULL)
                free(words[i].word);
        }
        free(words);
        words = NULL;
    }
    word_num = 0;
    if (skip_words != NULL) {
        for (i = 0; i < skip_num; i++) {
            if (skip_words[i].word != NULL)
                free(skip_words[i].word);
        }
        free(skip_words);
        skip_words = NULL;
    }
    skip_num = 0;
}

void WordQueue::reShow()
{
    if (stack_num > 0) {
        stack[stack_num - 1]->show();
        stack[stack_num - 1]->raise();
    }
}

void WordQueue::recycle_review_info()
{
    if (review_report != NULL) {
        delete review_report;
        review_report = NULL;
    }
}
