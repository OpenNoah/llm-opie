/*
 * RingConfirmBox -- incoming-call/alarm confirmation box of the NoMobile UI (libnm.so.1).
 *
 * Rewritten 2026-12-18 from the vendor disassembly; see ringconfirmbox.cpp. A top-level
 * QWidget (220x124 at (10,84)) over a "back form" label that carries the msgdlg_bg* skin.
 * Its widgets are created lazily by the setters: the text, image and icon labels and up to
 * three RCBButtons. adjustForm lays them out. Unlike NMMessageDialog it is not modal: the
 * OK/cancel paths close it and emit accepted()/rejected(). It grabs the keyboard and mouse
 * while active. The ring itself (setRing, procStopRing, setAutoStopRing) is not
 * implemented in the vendor library: those functions only store or ignore their arguments.
 * sizeof = 184; the private block at +180 is RingConfirmBoxPrivate (108 bytes).
 */
#ifndef NM_RING_CONFIRM_BOX_H
#define NM_RING_CONFIRM_BOX_H

#include <qwidget.h>
#include <qstring.h>
#include <qcstring.h>
#include <qpixmap.h>
#include <qfont.h>
#include <qarray.h>
#include <qvaluelist.h>

class QLabel;
class QObject;
struct RingConfirmBoxPrivate;

class RingConfirmBox : public QWidget
{
    Q_OBJECT
public:
    // Icon values as setIcon interprets them (1 info, 2 question, 3 "wrong" skin).
    enum Icon { IconNone = 0, IconInformation, IconQuestion, IconWarning };
    enum Button { ButtonNone = -1, Button0 = 0, Button1, Button2 };

    RingConfirmBox( QWidget *parent, const char *name, uint f );
    ~RingConfirmBox();

    void setAutoClose( bool );
    void setAutoDelete( bool );
    void setAutoStopRing( bool );
    void setButton( Button, const QString &, const QObject *, const char * );
    void setButtons( const QString &, const QString & );
    virtual void setCustomBgPixmap( QPixmap );      // the only new virtual (vtable +400)
    void setIconImage( const QPixmap & );
    void setIconImage( const QString & );
    void setIcon( Icon );
    void setImage( const QString & );
    void setRing( const QString &, bool );
    void setRingTimer( int );
    void setText( const QString & );
    void setTimer( int );
    bool isGrabable();

public slots:
    // Vendor moc table (staticMetaObject): 16 slots in this order; the first eight public,
    // the rest protected.
    void close();
    void show();
    void procOk();
    void procCancel();
    void preShow( bool );
    void preClose( const QCString & );
    void procSystemMsg( const QCString &, const QByteArray & );
    void procStopRing();

protected slots:
    void procTimeout();
    void procAutoDelete();
    void procAppDeactive();
    void procAppActive();
    void procButton0Clicked();
    void procButton1Clicked();
    void procButton2Clicked();
    void procButtonEvent( RingConfirmBox::Button );

signals:
    void rejected();
    void accepted();

protected:
    bool event( QEvent * );
    void keyPressEvent( QKeyEvent * );
    void mousePressEvent( QMouseEvent * );
    void mouseReleaseEvent( QMouseEvent * );

private:
    void adjustForm();
    QString adjustString( const QString &, QFont, int, int );

    QLabel *m_back;                 // +156 "mmm back form": parent of the text/image labels and buttons
    QString m_ringFile;             // +160 setRing (stored only)
    int m_unused164;                // +164 set to 0 by the constructor, never read
    bool m_ringLoop;                // +168 setRing (stored only)
    bool m_preShown;                // +169 preShow() ran (cleared by setText)
    bool m_shown;                   // +170 show() ran (cleared by setText)
    bool m_pressed;                 // +171 a press inside the box (or on a button)
    QValueList<int> m_unusedKeys1;  // +172 created empty, never used (cf. NMMessageDialog's key lists)
    QValueList<int> m_unusedKeys2;  // +176 likewise
    RingConfirmBoxPrivate *d;       // +180
};

#endif // NM_RING_CONFIRM_BOX_H
