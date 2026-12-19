/*
 * prov_u05to09.h: declarations from other units needed by resbase.cpp ..
 * hospital.cpp (vendor sizes and signatures; data members padding except the
 * fields used here).
 *
 * QPetSoundPlayer is also in provisional.h (without StopPlay); these files do
 * not include provisional.h.
 */
#ifndef PROV_U05TO09_H
#define PROV_U05TO09_H

#include <qwidget.h>
#include <qpixmap.h>
#include <qfont.h>
#include <qcolor.h>
#include <qstring.h>

/* size 232 (moc: myTextView : QWidget; signals text_end(), scroll_end()) */
class myTextView : public QWidget
{
public:
    myTextView(QWidget *parent, QPixmap back, bool b, QString text, int x, int y, int w,
               int h, bool b2, QFont font, QColor color);
private:
    char pad_[232 - sizeof(QWidget)];
};

/* size 192 */
class next_page_tip : public QWidget
{
public:
    next_page_tip(QWidget *parent, int x, int y, const char *normal, const char *press);
private:
    char pad_[192 - sizeof(QWidget)];
};

/* size 616 (moc: T_smart_role : QObject) */
class T_smart_role : public QObject
{
public:
    void money_add(int n);
    void health_add(int n);
private:
    char pad0_[0x110 - sizeof(QObject)];
public:
    int money;                      /* +0x110 */
private:
    char pad1_[0x138 - 0x114];
public:
    int health;                     /* +0x138 */
private:
    char pad2_[0x154 - 0x13c];
public:
    int health_max;                 /* +0x154 */
private:
    char pad3_[616 - 0x158];
};

class QPetSoundPlayer
{
public:
    static void StopPlay();
    static void RepeatPlaySound(const char *file, int repeat, bool b);
};

extern T_smart_role *pet;

#endif
