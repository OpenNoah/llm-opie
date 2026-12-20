/*
 * hospital.h: the hospital (vendor TU 0x4a20e8..0x4a7430, moc TU
 * 0x68c950..0x68df00; the three dialog_scroll_end() slots sit at the end of
 * equipobj.cpp's TU).
 *
 *   T_hospital         the hospital room (nurse picture); tapping the nurse
 *                      opens T_hospital_dialog. Plays the shop music.
 *   T_hospital_dialog  the nurse's diagnosis (by health percentage) and the
 *                      pay / cancel menu for the medicine.
 *   T_hospital_ok      "you are cured" message.
 *   T_hospital_fail    "not enough money" message.
 */
#ifndef HOSPITAL_H
#define HOSPITAL_H

#include <iostream>     /* the vendor header includes it: its moc TU has the
                           ios_base::Init static-init pair */
#include <qwidget.h>
#include <qrect.h>

class myTextView;
class next_page_tip;

/* size 156 */
class T_hospital : public QWidget
{
    Q_OBJECT
public:
    T_hospital();
    ~T_hospital();
protected:
    void mouseReleaseEvent(QMouseEvent *e);
};

/* size 208 */
class T_hospital_dialog : public QWidget
{
    Q_OBJECT
public:
    T_hospital_dialog();
    ~T_hospital_dialog();
protected:
    void mouseReleaseEvent(QMouseEvent *e);
    void paintEvent(QPaintEvent *e);
public slots:
    void dialog_scroll_end();
    void dialog_text_end();
    void btn_next_click();
private:
    int unused;                     /* +0x9c never touched */
    int medicine;                   /* +0xa0 medicine_data index 0..4 (0: healthy) */
    myTextView *text_view;          /* +0xa4 */
    next_page_tip *next_tip;        /* +0xa8 */
    bool show_medicine;             /* +0xac paintEvent draws the medicine */
    bool menu_shown;                /* +0xad pay / cancel menu is up */
    QRect pay_rect;                 /* +0xb0 */
    QRect cancel_rect;              /* +0xc0 */
};

/* size 164 */
class T_hospital_ok : public QWidget
{
    Q_OBJECT
public:
    T_hospital_ok();
    ~T_hospital_ok();
public slots:
    void dialog_scroll_end();
private:
    myTextView *text_view;          /* +0x9c */
    next_page_tip *next_tip;        /* +0xa0 */
};

/* size 164 */
class T_hospital_fail : public QWidget
{
    Q_OBJECT
public:
    T_hospital_fail();
    ~T_hospital_fail();
public slots:
    void dialog_scroll_end();
private:
    myTextView *text_view;          /* +0x9c */
    next_page_tip *next_tip;        /* +0xa0 */
};

/* One row per diagnosis: name, nurse's text, price, picture (under
 * /mnt/Data/pe/icons/drug/). Row 0 is "healthy". */
extern const char *medicine_data[5][4];

#endif
