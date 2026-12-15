/*
 * NMPushButton -- push button of the NoMobile desktop (libnm.so.1).
 *
 * Reconstructed from the vendor binary. A QPushButton (QObject: moc with three signals and
 * one slot) with its own state block: a 20-byte struct at +0xb0 (focus/off pixmaps, text
 * alignment, pressed and mask flags, shape) and the construction type at +0xb4. The state
 * block is allocated in init() and never freed (vendor behaviour: no dtor body).
 */
#ifndef NM_PUSH_BUTTON_H
#define NM_PUSH_BUTTON_H

#include <qpushbutton.h>
#include <qstring.h>

struct NMPushButtonData;

class NMPushButton : public QPushButton
{
    Q_OBJECT
public:
    NMPushButton( QWidget *parent, const char *name, int type );
    NMPushButton( const QString &text, QWidget *parent, const char *name, int type );
    ~NMPushButton();

    void setAlignment( int );
    int shape() const;
    void setMask( const QRegion & );
    void setMask( const QBitmap & );
    void clearMask();
    void setFocusPixmap( const QPixmap &, const QPixmap & );
    void setFocusImage( QPixmap &, QPixmap & );
    void setShape( int );
    void setBackgroundPixmap( const QPixmap & );
    void setSelected( bool );

signals:
    void focusIn();
    void focusOut();
    void longPressed();

public slots:
    virtual void setEnabled( bool );

protected:
    void keyPressEvent( QKeyEvent * );
    void drawButtonLabel( QPainter * );
    void focusInEvent( QFocusEvent * );
    void focusOutEvent( QFocusEvent * );
    void mousePressEvent( QMouseEvent * );
    void mouseReleaseEvent( QMouseEvent * );
    void drawButton( QPainter * );

private:
    void init();

    NMPushButtonData *m_data;   // +0xb0
    int m_type;                 // +0xb4: 1 = settings-style images, else OK-style images
};

#endif // NM_PUSH_BUTTON_H
