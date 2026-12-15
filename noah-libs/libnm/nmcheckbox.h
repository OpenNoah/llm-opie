/*
 * NMCheckBox -- check box of the NoMobile settings UI (libnm.so.1).
 *
 * Reconstructed from the vendor binary. A QCheckBox (QObject: moc with one slot,
 * slotThemeChanged) with a 0x70-byte state block at +0xac: alignment, gap, margin,
 * reversal flag, the cached label and button rects, and four images (checked and
 * unchecked, plus the focus and disabled variants).
 */
#ifndef NM_CHECK_BOX_H
#define NM_CHECK_BOX_H

#include <qcheckbox.h>
#include <qstring.h>
#include <qrect.h>

struct NMCheckBoxData;

class NMCheckBox : public QCheckBox
{
    Q_OBJECT
public:
    NMCheckBox( const QString &text, QWidget *parent, const char *name );
    NMCheckBox( QWidget *parent, const char *name );
    ~NMCheckBox();

    void setAlignment( int );
    void setGap( int );
    void setMargin( int );
    void setReversal( bool );
    void setCheckImage( const QPixmap &, const QPixmap & );
    void setImage( const QPixmap & );
    void setImage( const QPixmap &, const QPixmap & );
    void setImage( const QPixmap &, const QPixmap &, const QPixmap &, const QPixmap & );
    QSize sizeHint() const;
    QRect labelRect();
    QRect buttonRect();

public slots:
    void slotThemeChanged();

protected:
    void keyPressEvent( QKeyEvent * );
    void resizeEvent( QResizeEvent * );
    void drawButton( QPainter * );
    void drawButtonLabel( QPainter * );

private:
    void init();

    NMCheckBoxData *m_data;     // +0xac
};

#endif // NM_CHECK_BOX_H
