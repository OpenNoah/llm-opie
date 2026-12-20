/*
 * wordqueue.h: WordQueue, the list of words of one practice session (the
 * words picked in the lesson-selection windows, their answers and the
 * dictionary lookups the games need), and the stack of the selection
 * windows (vendor TU 0x6510b0..0x6552a0, moc TU 0x6b7b20..0x6b8630).
 */
#ifndef WORDQUEUE_H
#define WORDQUEUE_H

#include <qobject.h>
#include <qstring.h>
#include <qstringlist.h>
#include <qpixmap.h>

class QWidget;
class QTextCodec;
class ReviewReport;
class WordQueue;

/* One word of the queue (12 bytes). */
struct WordItem
{
    int id;
    int status;             /* answer status, -2 = not asked yet */
    char *word;             /* malloc'ed by GetMainWordById */
};

/* The game started for a scene (see getFunc()). */
typedef QWidget *(*WordQueueFunc)(WordQueue &);

/* size 132 */
class WordQueue : public QObject
{
    Q_OBJECT
public:
    void setScene(int scene);
    int getDifficulty();
    int getWordNum();
    ReviewReport *getReviewInfo();
    WordItem *getWordsList();
    int getSkipWordsNum();
    WordItem *getSkipWordsList();
    void setDifficulty(int d);
    void setSubMode(int m);
    int getScene();
    int getWordId(int i);
    void setReviewModeFlag(int f);
    bool getReviewModeFlag();
    int getLessonIndex();
    void clearWordList();
    int allocSkipWordsMem(int n);
    int allocWordsMem(int n);
    void setLessonIndex(int index);
    int getExp(int i);
    int getGold(int i);
    void record();
    WordQueueFunc getFunc();
    void fill();
    int markAnswerStatus(int i, int status, bool show);
    void appendSkipId(int id);
    void appendId(int id);
    QStringList getXingJinWord(int i);
    QStringList getFanYiWord(int i);
    QStringList getJinYiWord(int i);
    QStringList getTongYinWord(int i);
    QString getWord(int i);
    QString getExample(int i);
    void stopSound();
    void playSound(int i);
    bool canSound(int i);
    QPixmap getWordPixmap(int i);
    QString getExplanation(int i);
    QString getPhon(int i);
    ~WordQueue();
    WordQueue();

public slots:
    void reShow();
    void pushWidgetToStack(QWidget *w);
    void popWidgetFromStack();
    void backFromSelectWordUI();

private slots:
    void enter_study_word_fill();
    void enter_contest_word_fill();
    void enter_review_word_fill();
    void prepare_enter_study_word_fill();
    void recycle_review_info();
    void got_mark_result(int r);

signals:
    void back();

private:
    QTextCodec *codec;              /* +0x24 */
    int mark_result;                /* +0x28 from ExciseResultWnd */
    int word_num;                   /* +0x2c */
    int word_max;                   /* +0x30 */
    WordItem *words;                /* +0x34 */
    int skip_max;                   /* +0x38 */
    int skip_num;                   /* +0x3c */
    WordItem *skip_words;           /* +0x40 */
    int scene;                      /* +0x44 0..5, -1 = none */
    int review_mode;                /* +0x48 */
    int difficulty;                 /* +0x4c */
    int lesson_index;               /* +0x50 */
    int sub_mode;                   /* +0x54 */
    int reserved;                   /* +0x58 */
    ReviewReport *review_report;    /* +0x5c */
    int stack_num;                  /* +0x60 */
    QWidget *stack[8];              /* +0x64 */
};

/* The word games, each defined in its own file; WordQueue (and the
 * wqwindows menus) start them through a pointer of this type. They are
 * declared here rather than in the game headers: those include libnmui's
 * <nmqwidget.h>, which the vendor's wordqueue TU did not (it would emit
 * QGList instances there). */
QWidget *exeBalance(WordQueue &queue);          /* balancewnd.cpp */
QWidget *exe_shotgame(WordQueue &queue);        /* wordgamewnd.cpp */
QWidget *exe_swimgame(WordQueue &queue);        /* wordgamewnd.cpp */
QWidget *exe_erasergame(WordQueue &queue);      /* mainerasewnd.cpp */
QWidget *exe_linegame(WordQueue &queue);        /* mainlinewnd.cpp */
QWidget *exe_drumgame(WordQueue &queue);        /* drumwnd.cpp */
QWidget *exe_pianogame(WordQueue &queue);       /* musicianwnd.cpp */
QWidget *exe_basegame(WordQueue &queue);        /* basegamewindow.cpp */
QWidget *exe_basketgame(WordQueue &queue);      /* basketgame.cpp */

#endif
