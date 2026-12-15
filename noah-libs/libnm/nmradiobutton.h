/*
 * NMRadioButton -- radio button of the NoMobile settings UI (libnm.so.1).
 *
 * Reconstructed from the vendor binary. The same image/rect state block as NMCheckBox
 * (0x70 bytes at +0xac), a QRadioButton base (QObject: moc with one slot,
 * slotThemeChanged). Unlike NMCheckBox there is no sizeHint or resizeEvent override, and
 * the destructor does not free the state block (vendor behaviour, empty out-of-line dtor).
 */
#ifndef NM_RADIO_BUTTON_H
#define NM_RADIO_BUTTON_H

#include <qradiobutton.h>
#include <qstring.h>
#include <qrect.h>

struct NMRadioButtonData;

class NMRadioButton : public QRadioButton
{
    Q_OBJECT
public:
    NMRadioButton( const QString &text, QWidget *parent, const char *name );
    NMRadioButton( QWidget *parent, const char *name );
    ~NMRadioButton();

    void setAlignment( int );
    void setGap( int );
    void setMargin( int );
    void setReversal( bool );
    void setCheckImage( const QPixmap &, const QPixmap & );
    void setImage( const QPixmap & );
    void setImage( const QPixmap &, const QPixmap & );
    void setImage( const QPixmap &, const QPixmap &, const QPixmap &, const QPixmap & );
    QRect labelRect();
    QRect buttonRect();
    virtual void setChecked( bool );   // RE: virtual in the vendor (vtable slot 112)

public slots:
    void slotThemeChanged();

protected:
    void keyPressEvent( QKeyEvent * );
    void drawButton( QPainter * );
    void drawButtonLabel( QPainter * );

private:
    void init();

    NMRadioButtonData *m_data;  // +0xac
};

#endif // NM_RADIO_BUTTON_H
