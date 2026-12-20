/*
 * wordgamewnd.h: the two word games started from a WordQueue (vendor TU
 * 0x637e40..0x642e94):
 * - ShotGameWnd (趣味射击): a target slides in, turns round, and the player
 *   clicks which of three words matches the picture / explanation.
 * - SwimGameWnd (花样游泳): the word is blanked in its example sentence and
 *   typed with eight letter buttons while the pet swims.
 * Member names are ours.
 */
#ifndef WORDGAMEWND_H
#define WORDGAMEWND_H

#include <qwidget.h>
#include <qstring.h>
#include <qstringlist.h>
#include <qpixmap.h>
#include <qfont.h>
#include <qfontmetrics.h>

class QTimer;
class GraphPushButton;
class WordQueue;

/* size 352 */
class ShotGameWnd : public QWidget
{
    Q_OBJECT
public:
    ShotGameWnd(WordQueue &queue, QWidget *parent = 0, const char *name = 0, WFlags f = 0);
    ~ShotGameWnd();

    int getWordInGroup(int a, int b);
    int getWordInGroup(int a);
    QString generateRandomWord(int len);
    void getOptionWord(int index, QString &opt1, QString &opt2, QString &word);

protected:
    void paintEvent(QPaintEvent *e);
    bool event(QEvent *e);

private slots:
    void quitgame();
    void timertimeout();
    void showHelp();
    void playsound();
    void nextline();
    void pause();
    void resume();

private:
    void doWord();

    WordQueue *m_queue;         /* 0x9c */
    int m_speed;                /* 0xa0 5 or 10 */
    int m_state;                /* 0xa4 0 slide in, 1 turned (choose), 2 shot */
    int m_tick;                 /* 0xa8 */
    QTimer *m_timer;            /* 0xac */
    GraphPushButton *m_nextBtn; /* 0xb0 next explanation line */
    GraphPushButton *m_soundBtn; /* 0xb4 */
    int m_cur;                  /* 0xb8 current word */
    int m_ticks0;               /* 0xbc ticks of state 0 */
    int m_ticks1;               /* 0xc0 ticks of state 1 */
    int m_ticks2;               /* 0xc4 ticks of state 2 */
    bool m_paused;              /* 0xc8 */
    int m_chosen;               /* 0xcc option clicked, -1 none */
    int m_answer;               /* 0xd0 option holding the word */
    int m_startX;               /* 0xd4 */
    int m_dist;                 /* 0xd8 */
    int m_x;                    /* 0xdc target position */
    int m_y;                    /* 0xe0 */
    QPixmap *m_target;          /* 0xe4 m_targetBack or m_targetFront */
    QString m_hint;             /* 0xe8 */
    QPixmap *m_wrongPix;        /* 0xec */
    QPixmap *m_rightPix;        /* 0xf0 */
    QPixmap *m_targetBack;      /* 0xf4 */
    QPixmap *m_targetFront;     /* 0xf8 */
    QPixmap *m_bg;              /* 0xfc also the buttons' pixmap */
    QPixmap *m_hitPix;          /* 0x100 */
    QPixmap *m_buffer;          /* 0x104 */
    QWidget *m_help;            /* 0x108 */
    QPixmap m_wordPixmap;       /* 0x10c */
    int m_lineCount;            /* 0x11c */
    int m_line;                 /* 0x120 */
    QStringList m_lines;        /* 0x124 the explanation, wrapped */
    QString m_word;             /* 0x128 */
    QString m_options[3];       /* 0x12c */
    QFont m_font24;             /* 0x138 */
    QFont m_font16;             /* 0x13c */
    QFont m_font12;             /* 0x140 */
    QFont m_font;               /* 0x144 the options' font */
    QFontMetrics m_fm24;        /* 0x148 */
    QFontMetrics m_fm16;        /* 0x154 */
};

/* size 324 */
class SwimGameWnd : public QWidget
{
    Q_OBJECT
public:
    SwimGameWnd(WordQueue &queue, QWidget *parent = 0, const char *name = 0, WFlags f = 0);
    ~SwimGameWnd();

    bool is_char_in_arrary(const QChar &c);
    QString TrimChinese(const QString &s);
    void generate_btn_char();

protected:
    void paintEvent(QPaintEvent *e);
    bool event(QEvent *e);

private slots:
    void quitgame();
    void doWord();
    void timertimeout();
    void showhelp();
    void playsound();
    void backspace();
    void inputchar();
    void resume();
    void pause();

private:
    bool m_correct;             /* 0x99 (in QWidget's tail padding) */
    int m_cur;                  /* 0x9c current word */
    int m_inputPos;             /* 0xa0 */
    int m_wordPos;              /* 0xa4 position of the word in m_example */
    int m_wordLen;              /* 0xa8 */
    QString m_explanation;      /* 0xac */
    QString m_example;          /* 0xb0 */
    QString m_word;             /* 0xb4 */
    QString m_input;            /* 0xb8 */
    int m_charCount;            /* 0xbc */
    int m_btnOffset;            /* 0xc0 first button used */
    QChar m_chars[8];           /* 0xc4 */
    GraphPushButton *m_charBtn[8]; /* 0xd4 */
    GraphPushButton *m_soundBtn; /* 0xf4 */
    WordQueue *m_queue;         /* 0xf8 */
    int m_unused;               /* 0xfc */
    int m_petX;                 /* 0x100 */
    int m_swimX;                /* 0x104 */
    int m_bgX;                  /* 0x108 */
    int m_tick;                 /* 0x10c */
    int m_bgMax;                /* 0x110 */
    int m_runTicks;             /* 0x114 */
    int m_swimTicks;            /* 0x118 */
    QPixmap *m_buffer;          /* 0x11c */
    QPixmap *m_frame;           /* 0x120 */
    QPixmap *m_bg;              /* 0x124 */
    QPixmap *m_petPix;          /* 0x128 */
    QPixmap *m_swimPix[2];      /* 0x12c */
    QPixmap *m_pixAB;           /* 0x134 (unused) */
    int m_state;                /* 0x138 1 typing, 2 done */
    bool m_paused;              /* 0x13c */
    QTimer *m_timer;            /* 0x140 */
};

QWidget *exe_shotgame(WordQueue &queue);
QWidget *exe_swimgame(WordQueue &queue);

#endif
