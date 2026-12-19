/*
 * provisional.h: declarations of engspirit classes whose own files are not
 * reconstructed yet. Each has the vendor's size (from the operator new calls)
 * and the vendor's virtual-function order (from its vtable); data members are
 * padding until the class is decoded. A class moves to its own header when its
 * TU is reconstructed.
 */
#ifndef PROVISIONAL_H
#define PROVISIONAL_H

#include <qwidget.h>
#include <qdialog.h>
#include <qpushbutton.h>
#include <qpixmap.h>
#include <qfont.h>
#include <qcolor.h>
#include <qstringlist.h>
#include <list>

class NfbinFile;

/* size 204 */
class GraphPushButton : public QPushButton
{
public:
    GraphPushButton(QWidget *parent, const char *name);
    void setStatusPixmap(int n, const char *a, const char *b, const char *c);
    void setStatusPixmap(int n, const QPixmap *p0, int x0, int y0, int w0, int h0,
                         const QPixmap *p1, int x1, int y1, int w1, int h1,
                         const QPixmap *p2, int x2, int y2, int w2, int h2);
    void setStatusPixmap(NfbinFile &f, int a, int b, int c, int d);
    void setStatusPixmap(const QPixmap *p0, int x0, int y0, int w0, int h0,
                         const QPixmap *p1, int x1, int y1, int w1, int h1,
                         const QPixmap *p2, int x2, int y2, int w2, int h2);
private:
    char pad_[204 - sizeof(QPushButton)];
};

/* size 536 */
class GraphScrollBar : public QWidget
{
public:
    GraphScrollBar(QWidget *parent, const char *name);
    GraphScrollBar(int orientation, QWidget *parent, const char *name);
    virtual void setOrientation(int o);
    virtual void valueChange();
    void setArrowPixmap(const char *a, const char *b);
    void setArrowPixmap(const QPixmap *p0, int x0, int y0, int w0, int h0,
                        const QPixmap *p1, int x1, int y1, int w1, int h1);
    void setTrackPixmap(const char *f, QPixmap *p, int x, int y, int w, int h);
    void setSliderPixmap(const char *f);
    void setSliderPixmap(const QPixmap &p, int x, int y, int w, int h);
    void setMinValue(int v);
    void setMaxValue(int v);
    void setLineStep(int v);
    void setPageStep(int v);
    int minValue() const;
    int maxValue() const;
public:
    void setValue(int v);
private:
    char pad_[536 - sizeof(QWidget)];
};

/* size 184 */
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
private:
    char pad_[184 - sizeof(QWidget)];
};

/* size 176 */
class myMessageBox : public QWidget
{
public:
    myMessageBox(int x, int y, int w, int h, const char *back, int tx, int ty,
                 QFont font, QColor color, QStringList &text,
                 int x0, int y0, int w0, int h0, const char *n0, const char *p0,
                 int x1, int y1, int w1, int h1, const char *n1, const char *p1,
                 int x2, int y2, int w2, int h2, const char *n2, const char *p2,
                 bool modal);
private:
    char pad_[176 - sizeof(QWidget)];
};

#ifndef SYSSET_H /* sysset.h has the real declarations */
/* size 156 */
class MainHelpWnd : public QWidget
{
public:
    MainHelpWnd(QWidget *parent, const char *name, WFlags f);
};

/* size 196 */
class system_set : public QWidget
{
public:
    system_set(QWidget *parent, const char *name, WFlags f);
private:
    char pad_[196 - sizeof(QWidget)];
};

/* size 432 */
class CaptureHintWnd : public QDialog
{
public:
    CaptureHintWnd(QPixmap *pix, int no, QWidget *parent, const char *name, bool modal,
                   WFlags f);
private:
    char pad_[432 - sizeof(QDialog)];
};

#endif

/* size 172 */
class game_property_list : public QWidget
{
public:
    game_property_list();
private:
    char pad_[172 - sizeof(QWidget)];
};

/* size 244 */
class new_create_tip : public QWidget
{
public:
    new_create_tip();
private:
    char pad_[244 - sizeof(QWidget)];
};

class QTextFormat
{
public:
    static void StringToStringList(const QString &text, QStringList &list, int width,
                                   const char *family, int size);
};

class QPetSoundPlayer
{
public:
    static void RepeatPlaySound(const char *file, int repeat, bool b);
    static void StopPlay();
};

extern std::list<unsigned int> question_list;
bool question_list_create();
int pet_load();

#endif
