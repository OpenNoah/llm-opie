/*
 * wqwindows.h: the word-queue windows (vendor TU 0x6552a0..0x67a8e0):
 * library / lesson / word selection for the study, contest and review
 * scenes, the records, the result and word-card dialogs, and the honour
 * room. Member names are ours.
 */
#ifndef WQWINDOWS_H
#define WQWINDOWS_H

#include <qwidget.h>
#include <qdialog.h>
#include <qstring.h>
#include <qpixmap.h>
#include <qvaluelist.h>

class QPainter;
class QTimer;
class GraphListView;
class GraphListViewItem;
class GraphPushButton;
class WordQueue;
class NsrFile;
class LsrFile;
class LibReviewInfo;
class ReviewReport;
struct IdGroupInfo;

/* One dictionary pack found in the library directory (256 bytes). */
struct libpathnode
{
    char path[256];
};

/* Lets the user pick the default word library (size 180). */
class NsrSelectLibWnd : public QDialog
{
    Q_OBJECT
public:
    NsrSelectLibWnd(char *path, QWidget *parent, const char *name, WFlags f);
    ~NsrSelectLibWnd();

public slots:
    void set_default_lib(GraphListViewItem *item, int row, int column);
    void abandonSelect();
    void destroyMe();

private:
    QValueList<libpathnode> libs;   /* 0xa8 */
    GraphListView *list;            /* 0xac */
    char *path;                     /* 0xb0 the chosen pack is copied here */
};

/* The contest scene's lesson list, difficulty and word set (size 200). */
class ContestSelectLessonWnd : public QWidget
{
    Q_OBJECT
public:
    ContestSelectLessonWnd(WordQueue *q, QWidget *parent, const char *name, WFlags f);
    ~ContestSelectLessonWnd();
    void setDifficulty(int d);
    void setSubmode(int m);
    void generateWordQueue(int i);

protected:
    bool event(QEvent *e);
    void paintEvent(QPaintEvent *e);
    void keyReleaseEvent(QKeyEvent *e);

public slots:
    void filllist();
    void selectedLesson(GraphListViewItem *item, int row, int column);
    void cancelSelect();
    void destroyMe();
    void reselect();

private:
    NsrFile *nsr;                   /* 0x9c */
    WordQueue *queue;               /* 0xa0 */
    GraphListView *list;            /* 0xa4 */
    QValueList<int> lessons;        /* 0xa8 lesson index of each row */
    QPixmap mark;                   /* 0xac */
    int difficulty;                 /* 0xbc 0..2 */
    int submode;                    /* 0xc0 0 = practised words only, 1 = all */
    bool busy;                      /* 0xc4 */
};

/* The contest result (size 224). Typing Up Up Down Down Left Left Right
 * Right turns on a cheat mode that edits the rewards. */
class WordQueueContestRecordWnd : public QDialog
{
    Q_OBJECT
public:
    WordQueueContestRecordWnd(WordQueue *q, QWidget *parent, const char *name, WFlags f);
    ~WordQueueContestRecordWnd();

protected:
    bool event(QEvent *e);
    void paintEvent(QPaintEvent *e);

private slots:
    void close_btn_cb();
    void destroyMe();

private:
    WordQueue *queue;               /* 0xa8 */
    int gold;                       /* 0xac */
    int potential;                  /* 0xb0 */
    int exp;                        /* 0xb4 */
    bool cheat;                     /* 0xb8 */
    int cheat_pos;                  /* 0xbc */
    int cheat_keys[8];              /* 0xc0 */
};

/* The study scene's grade (directory) list (size 208). */
class StudySelectGradeWnd : public QWidget
{
    Q_OBJECT
public:
    StudySelectGradeWnd(WordQueue *q, QWidget *parent, const char *name, WFlags f);
    ~StudySelectGradeWnd();

protected:
    bool event(QEvent *e);
    void keyReleaseEvent(QKeyEvent *e);

public slots:
    void backFromLessonWnd();

private slots:
    void destroyMe();
    void cancelSelect();
    void displayHelp();
    void changeDefaultLib();
    void forward();
    void selectedGrade(GraphListViewItem *item, int row, int column);
    void fill_list();

private:
    WordQueue *queue;               /* 0x9c */
    NsrFile *nsr;                   /* 0xa0 */
    QPixmap done_pix;               /* 0xa4 all words learnt */
    QPixmap master_pix;             /* 0xb4 all words practised 5 times */
    GraphListView *list;            /* 0xc4 */
    QValueList<IdGroupInfo *> grades; /* 0xc8 */
    bool busy;                      /* 0xcc */
};

/* The study scene's lesson list (size 196). */
class StudySelectLessonWnd : public QWidget
{
    Q_OBJECT
public:
    StudySelectLessonWnd(WordQueue *q, IdGroupInfo *grade, QWidget *parent, const char *name,
                         WFlags f);
    ~StudySelectLessonWnd();

protected:
    bool event(QEvent *e);
    void keyReleaseEvent(QKeyEvent *e);

public slots:
    void reselect();
    void part_words_ok();

private slots:
    void destroyMe();
    void cancelSelect();
    void forward();
    void selectedLesson(GraphListViewItem *item, int row, int column);
    void displayHelp();
    void changeDefaultLib();
    void fill_list();

private:
    WordQueue *queue;               /* 0x9c */
    NsrFile *nsr;                   /* 0xa0 */
    QPixmap edit_pix;               /* 0xa4 */
    IdGroupInfo *grade;             /* 0xb4 */
    GraphListView *list;            /* 0xb8 */
    QValueList<IdGroupInfo *> lessons; /* 0xbc */
    bool busy;                      /* 0xc0 */
};

/* Picks the words of a lesson to study (size 220). The selection is kept
 * in IdTimeInfo::pad of the library record. */
class StudyEditWordWnd : public QWidget
{
    Q_OBJECT
public:
    StudyEditWordWnd(WordQueue *q, IdGroupInfo *lesson, QWidget *parent, const char *name,
                     WFlags f);
    ~StudyEditWordWnd();

protected:
    bool event(QEvent *e);
    void keyReleaseEvent(QKeyEvent *e);

private slots:
    void destroyMe();
    void esc_cb();
    void select_all();
    void unselect_all();
    void fill_list();
    void forward();
    void invertWord(GraphListViewItem *item, int row, int column);

signals:
    void fill_ok();
    void back();

private:
    int done;                       /* 0x9c */
    int skipped;                    /* 0xa0 words not selected */
    WordQueue *queue;               /* 0xa4 */
    IdGroupInfo *lesson;            /* 0xa8 */
    GraphListView *list;            /* 0xac */
    LsrFile *lsr;                   /* 0xb0 */
    int lesson_index;               /* 0xb4 */
    GraphPushButton *forward_btn;   /* 0xb8 */
    QPixmap on_pix;                 /* 0xbc */
    QPixmap off_pix;                /* 0xcc */
};

/* Right / wrong after one answer (size 172). */
class ExciseResultWnd : public QDialog
{
    Q_OBJECT
public:
    ExciseResultWnd(WordQueue *q, int i, int status, QWidget *parent, const char *name,
                    WFlags f);
    ~ExciseResultWnd();

private slots:
    void redo();
    void showCard();
    void toNext();

signals:
    void selectResult(int r);

private:
    WordQueue *queue;               /* 0xa8 */
};

/* The rewards for one word of the study result (8 bytes). */
struct WordReward
{
    int gold;
    int exp;
};

/* The study result (size 212). */
class WordQueueSchoolRecordWnd : public QDialog
{
    Q_OBJECT
public:
    WordQueueSchoolRecordWnd(WordQueue *q, QWidget *parent, const char *name, WFlags f);
    ~WordQueueSchoolRecordWnd();

protected:
    bool event(QEvent *e);

private slots:
    void back();
    void destroyMe();
    void change_show_content();
    void fill_list();
    void displayHelp();

private:
    WordQueue *queue;               /* 0xa8 */
    WordReward *rewards;            /* 0xac per word */
    int mode;                       /* 0xb0 page shown */
    GraphPushButton *page_btn[5];   /* 0xb4 */
    GraphListView *list;            /* 0xc8 */
    int gold;                       /* 0xcc */
    int exp;                        /* 0xd0 */
};

/* A word's explanation and related words (size 228). */
class WordCardWnd : public QDialog
{
    Q_OBJECT
public:
    WordCardWnd(WordQueue *q, int i, QWidget *parent, const char *name, WFlags f);
    ~WordCardWnd();
    void create_btn_list();

protected:
    bool event(QEvent *e);
    void paintEvent(QPaintEvent *e);

public slots:
    void ok_cb();
    void destroyMe();

private slots:
    void showexplanation();
    void showFanyiWord();
    void showJinYiWord();
    void showTongyinWord();
    void showXingJinWord();
    void showExampleWord();
    void showWordPIC();
    void playSound();

private:
    WordQueue *queue;               /* 0xa8 */
    int index;                      /* 0xac */
    int page;                       /* 0xb0 */
    bool has_fanyi;                 /* 0xb4 */
    bool has_jinyi;                 /* 0xb5 */
    bool has_tongyin;               /* 0xb6 */
    bool has_xingjin;               /* 0xb7 */
    bool has_example;               /* 0xb8 */
    bool has_pic;                   /* 0xb9 */
    bool has_sound;                 /* 0xba */
    QString example;                /* 0xbc */
    QString text;                   /* 0xc0 */
    QPixmap pic;                    /* 0xc4 */
    QPixmap bg;                     /* 0xd4 */
};

/* The lessons of one library due for review (size 184). */
class ReviewSelectLessonWnd : public QWidget
{
    Q_OBJECT
public:
    ReviewSelectLessonWnd(WordQueue *q, LibReviewInfo &info, QWidget *parent, const char *name,
                          WFlags f);
    ~ReviewSelectLessonWnd();

protected:
    bool event(QEvent *e);
    void paintEvent(QPaintEvent *e);
    void keyReleaseEvent(QKeyEvent *e);

public slots:
    void reselect();

private slots:
    void destroyMe();
    void fill_list();
    void cancelSelect();
    void displayHelp();
    void changeDefaultLib();
    void forward();
    void selectedLesson(GraphListViewItem *item, int row, int column);

signals:
    void back();
    void lesson_clear();

private:
    NsrFile *nsr;                   /* 0x9c */
    LsrFile *lsr;                   /* 0xa0 */
    WordQueue *queue;               /* 0xa4 */
    LibReviewInfo *info;            /* 0xa8 */
    GraphListView *list;            /* 0xac */
    bool busy;                      /* 0xb0 */
    QPixmap *mark;                  /* 0xb4 */
};

/* The four review levels, each a blinking button (size 608). */
class ReviewSelectPnumWnd : public QWidget
{
    Q_OBJECT
public:
    ReviewSelectPnumWnd(WordQueue *q, QWidget *parent, const char *name, WFlags f);
    ~ReviewSelectPnumWnd();

protected:
    bool event(QEvent *e);
    void paintEvent(QPaintEvent *e);
    void mousePressEvent(QMouseEvent *e);
    void mouseReleaseEvent(QMouseEvent *e);

public slots:
    void backFromLessonWnd();

private slots:
    void destroyMe();
    void skip();
    void cancelSelect();
    void change_btn_icon();

signals:
    void back();
    void review_over();

private:
    WordQueue *queue;               /* 0x9c */
    NsrFile *nsr;                   /* 0xa0 */
    ReviewReport *report;           /* 0xa4 */
    bool busy;                      /* 0xa8 */
    QPixmap bg;                     /* 0xac */
    QPixmap *buffer;                /* 0xbc */
    QTimer *timer;                  /* 0xc0 */
    int frame;                      /* 0xc4 */
    int frame_pos[34];              /* 0xc8 x, y of each frame */
    QPixmap frames[17];             /* 0x150 */
};

class HornorRoomWnd;

/* Keeps the honour room window (size 40). */
class HornorRoomExe : public QObject
{
    Q_OBJECT
public:
    HornorRoomExe();
    ~HornorRoomExe();
    void reshow();

private slots:
    void out();

private:
    QWidget *wnd;               /* 0x24 */
};

/* The description of one cup or medal (size 156). */
class HornorRoomItemWnd : public QWidget
{
    Q_OBJECT
public:
    HornorRoomItemWnd(QPixmap &pix, QString &text, QWidget *parent = 0, const char *name = 0,
                      WFlags f = 0);
    ~HornorRoomItemWnd();
};

/* The honour room: three shelves (flags, cups, medals) of three items,
 * scrolled together (size 224). */
class HornorRoomWnd : public QWidget
{
    Q_OBJECT
public:
    HornorRoomWnd(QWidget *parent = 0, const char *name = 0, WFlags f = 0);
    ~HornorRoomWnd();
    void setBtnStatus();
    void drawMedal(QPainter &p);
    void drawCup(QPainter &p);
    void drawFlag(QPainter &p);

protected:
    bool event(QEvent *e);
    void paintEvent(QPaintEvent *e);
    void mouseReleaseEvent(QMouseEvent *e);
    void keyReleaseEvent(QKeyEvent *e);

public slots:
    void destroyWnd();
    void back();
    void forward();

private:
    int first;                  /* 0x9c first item shown on each shelf */
    int flag_num;               /* 0xa0 (always 0) */
    int reserved;               /* 0xa4 */
    int cup_num;                /* 0xa8 */
    int cup_first;              /* 0xac */
    int cup_shown;              /* 0xb0 */
    int medal_num;              /* 0xb4 */
    int medal_first;            /* 0xb8 */
    int medal_shown;            /* 0xbc */
    GraphPushButton *back_btn;  /* 0xc0 */
    GraphPushButton *forward_btn; /* 0xc4 */
    HornorRoomItemWnd *item;    /* 0xc8 */
    QValueList<QPixmap> flags;  /* 0xcc (never filled) */
    QValueList<QPixmap> cups;   /* 0xd0 */
    QValueList<QString> cup_texts; /* 0xd4 */
    QValueList<QPixmap> medals; /* 0xd8 */
    QValueList<QString> medal_texts; /* 0xdc */
};

void exe_EnterHornorRoom();

#endif
