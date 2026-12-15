/*
 * NMTagButton -- two-state picture button of the SciCal screens (libscical.so).
 *
 * Reconstructed from the vendor binary. A QPushButton subclass (no Q_OBJECT) with a tag
 * (0 = normal, 1 = pressed, set by the mouse handlers) and two QPixmap members: the normal
 * picture (+0xb4) and the clicked picture (+0xc4). The tag is at +0xb0.
 */
#ifndef SCICAL_NM_TAG_BUTTON_H
#define SCICAL_NM_TAG_BUTTON_H

#include <qpushbutton.h>
#include <qpixmap.h>
#include <qiconset.h>
#include <qstring.h>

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

#endif
