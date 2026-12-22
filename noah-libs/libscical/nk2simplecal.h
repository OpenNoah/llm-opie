/*
 * NK2SimpleCal -- the simple-calculator page of SciCal (libscical.so).
 *
 * Reconstructed from the vendor binary. An NMQWidget (QWidget + NMTitleButtonsInterface)
 * subclass with a meta-object. Layout (vendor offsets): +0xc8 int (speaker flag),
 * +0xcc / +0xd0 QLabel* (mode labels), +0xd4 NK2LineEdit* (display), +0xd8..+0x140
 * NMTagButton* btn[27] in the order of the table in nk2simplecal.cpp.
 * Signals: singalCreatePushButton(), calcSpeakerChange(int), CalToScicalSignal(),
 * signalLineEditkeyPressEvent(QKeyEvent*). Slots: createAllPushButton(), speakerBtnProcess().
 * RE: slot access (public here) is not recovered; the vendor moc table gives only names.
 */
#ifndef SCICAL_NK2_SIMPLE_CAL_H
#define SCICAL_NK2_SIMPLE_CAL_H

#include "nmqwidget.h"
#include <qlabel.h>
#include <qkeycode.h>
#include <qpushbutton.h>
#include <qpixmap.h>
#include <qiconset.h>
#include <qstring.h>
#include "nk2multilineedit.h"

/*
 * MyPushButton -- fixed-size push button of the SciCal keypad (libscical.so).
 *
 * Reconstructed from the vendor binary. A plain QPushButton subclass with no data members
 * and no meta-object (no Q_OBJECT). The constructor sets a fixed 30x23 size.
 * RE: the 30x23 size is read from the constructor (setFixedSize(0x1e, 0x17)).
 */
class MyPushButton : public QPushButton
{
public:
    MyPushButton( const QString &text, QWidget *parent, const char *name );
};

/*
 * NMTagButton -- two-state picture button of the SciCal screens (libscical.so).
 *
 * Reconstructed from the vendor binary. A QPushButton subclass (no Q_OBJECT) with a tag
 * (0 = normal, 1 = pressed, set by the mouse handlers) and two QPixmap members: the normal
 * picture (+0xb4) and the clicked picture (+0xc4). The tag is at +0xb0.
 */
class NMTagButton : public QPushButton
{
public:
    NMTagButton( const QIconSet &icon, const QPixmap &pixmap, const QPixmap &clkPixmap,
                 const QString &text, QWidget *parent, const char *name );
    NMTagButton( const QIconSet &icon, const QString &text, QWidget *parent, const char *name );
    NMTagButton( const QString &text, QWidget *parent, const char *name );
    NMTagButton( QWidget *parent, const char *name );
    ~NMTagButton();

    int getTag() const;   /* out-of-line in the vendor (GLOBAL FUNC _ZNK11NMTagButton6getTagEv) */
    void setTag( int );

    void setPixmapData( const QPixmap & );
    void setPixmapPath( const QString & );
    void setClkPixmapData( const QPixmap & );
    void setClkPixmapPath( const QString & );

protected:
    void drawButtonPixmap();
    void mousePressEvent( QMouseEvent * );
    void mouseReleaseEvent( QMouseEvent * );
    void paintEvent( QPaintEvent * );

private:
    int tag;
    QPixmap pixmap;
    QPixmap clkPixmap;
};

class NK2Calculator;

class NK2SimpleCal : public NMQWidget
{
    Q_OBJECT
    friend class NK2Calculator;   // reads the speaker flag (the vendor reads +0xc8 directly)
public:
    NK2SimpleCal( QWidget *parent, const char *name, WFlags f, bool hasTaskBar );
    ~NK2SimpleCal();

    // RE 2026-12-15 (fix pass round 2d): vendor meta-object order (0x57f58, 664 B):
    // slots speakerBtnProcess/createAllPushButton, signals CalToScicalSignal/
    // calcSpeakerChange/signalLineEditkeyPressEvent/singalCreatePushButton.
public slots:
    void speakerBtnProcess();
    void createAllPushButton();

signals:
    void CalToScicalSignal();
    void calcSpeakerChange( int );
    void signalLineEditkeyPressEvent( QKeyEvent * );
    void singalCreatePushButton();

protected:
    int iSpeakerOn;             // +0xc8
    QLabel *lblMode1;           // +0xcc, text "M"
    QLabel *lblMode2;           // +0xd0, text " "
    NK2LineEdit *display;       // +0xd4
    NMTagButton *btn[27];       // +0xd8 .. +0x140, table order (see nk2simplecal.cpp)
#ifdef NOAH_HOST_RESIZE
    void resizeEvent( QResizeEvent * );
    class NoahStretch *noahStretch;     // host builds: noahresize.h
#endif
};

#endif
