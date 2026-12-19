/*
 * prov_u22.h: declarations of classes from other units used by the music
 * games (unit u22). Same conventions as provisional.h: vendor size via a
 * padding member, exact signatures from the vendor's imports.
 *
 * provisional.h is not included by the u22 files because it declares
 * myButton and QPetSoundPlayer without members needed here
 * (myButton::set_enable, QPetSoundPlayer::IsIdle/StopPlay/PlaySound). The
 * complete versions are below; merge them into provisional.h.
 */
#ifndef PROV_U22_H
#define PROV_U22_H

#include <qwidget.h>
#include <qpixmap.h>
#include <qstring.h>
#include <qstringlist.h>
#include <qpoint.h>
#include <qrect.h>
#include <qpainter.h>

/* size 184 (provisional.h has it without set_enable) */
class myButton : public QWidget
{
public:
    myButton(QWidget *parent, const char *name, const char *a, const char *b, const char *c,
             bool d, void *e);
    myButton(QWidget *parent, const char *name, int x, int y, const char *normal,
             const char *press, const char *c, const char *d, bool e);
    myButton(QWidget *parent, const char *name, int x, int y, int w, int h, const char *a,
             const char *b, const char *c, unsigned char d, const char *e, bool f);
    myButton(QWidget *parent, const char *name, const QPixmap &a, QPixmap &b);
    void set_enable(bool e);
private:
    char pad_[184 - sizeof(QWidget)];
};

class QTextFormat
{
public:
    static void StringToStringList(const QString &text, QStringList &list, int width,
                                   const char *family, int size);
};

/* provisional.h has only RepeatPlaySound */
class QPetSoundPlayer
{
public:
    static void RepeatPlaySound(const char *file, int repeat, bool b);
    static bool IsIdle();
    static void StopPlay();
    static void PlaySound(int sound, bool b);
    static void PlaySound(const char *file, bool b);
};

/* size 176; signal Changed(int) */
class QPetContentRatioBtn : public QWidget
{
public:
    QPetContentRatioBtn(QWidget *parent, const char *name);
    int GetCurPos();
    int GetPageLen();
    void SetCurPos(int pos);
    void SetPageLen(int len);
    void SetLength(int len);
private:
    char pad_[176 - sizeof(QWidget)];
};

/* size 204; signal OnPianoKey(int, QChar). QPianoKey::arrPosKey is defined
 * in musicianwnd.cpp (its initializer closes that vendor TU). */
class QPianoKey : public QWidget
{
public:
    QPianoKey(QWidget *parent, const char *name);
    static void PlayPianoKey(int key);
    void SetText(int key, char c);
    static QPoint arrPosKey[8];
private:
    char pad_[204 - sizeof(QWidget)];
};

/* game_bas_view (unit u21 owns the class and its other methods; its
 * ctor/dtor TU 0x58d574..0x58e1a8 falls in u22, see gamebasview_b.cpp).
 * Stand-in declaration with the layout the ctor/dtor use; replace by u21's
 * header when merging. The Q_OBJECT members are spelled out so that, as with
 * moc, className() is the key function (vtable in the moc TU). */
class game_bas_view : public QWidget
{
public:
    QMetaObject *metaObject() const { return staticMetaObject(); }
    const char *className() const;
    static QMetaObject *staticMetaObject();
    game_bas_view(void *unknown, QWidget *parent, const char *name);
    ~game_bas_view();
    QRect get_ball_rect();
protected:
    void initMetaObject();
    void mousePressEvent(QMouseEvent *e);
    void mouseReleaseEvent(QMouseEvent *e);
    void paintEvent(QPaintEvent *e);
    void keyPressEvent(QKeyEvent *e);
private:
    int unknown_9c;                 /* +0x9c */
    int ball_x;                     /* +0xa0 */
    int ball_y;                     /* +0xa4 */
    int unknown_a8[4];              /* +0xa8 */
    QObject *child;                 /* +0xb8 deleted by the dtor */
    int unknown_bc[2];              /* +0xbc */
    QPixmap pix0, pix1, pix2, pix3; /* +0xc4 */
    QPixmap pix4, pix5, pix6, pix7; /* +0x104 */
    int unknown_144;                /* +0x144 */
    QPainter painter;               /* +0x148 */
};

class WordQueue
{
public:
    int getWordNum();
    QString getWord(int n);
    QString getPhon(int n);
    QString getExplanation(int n);
    QString getExample(int n);
    QStringList getTongYinWord(int n);
    QStringList getJinYiWord(int n);
    QStringList getXingJinWord(int n);
    QStringList getFanYiWord(int n);
    bool canSound(int n);
    void playSound(int n);
    int markAnswerStatus(int n, int answer, bool b);
    void record();
};

#endif
