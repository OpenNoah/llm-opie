/*
 * NMRadiosView -- a two-column group of radio buttons (libnm.so.1).
 *
 * Reconstructed from the vendor binary. A QButtonGroup (QWidget-based) that lays out one
 * NMRadioButton per list entry in a two-column QGridLayout and keeps the buttons in a
 * QList<NMRadioButton> at +0xf4. The layout pointer is at +0x114.
 */
#ifndef NM_RADIOS_VIEW_H
#define NM_RADIOS_VIEW_H

#include <qbuttongroup.h>
#include <qstring.h>
#include <qlist.h>

class NMRadioButton;
class QGridLayout;

class NMRadiosView : public QButtonGroup
{
    Q_OBJECT
public:
    NMRadiosView( QList<QString> names, QWidget *parent, const char *name );
    ~NMRadiosView();

    void setAllOff();

protected:
    void drawFrame( QPainter * );

private:
    void initRadios( QList<QString> names );

    QList<NMRadioButton> m_radios;  // +0xf4
    QGridLayout *m_grid;            // +0x114
};

#endif // NM_RADIOS_VIEW_H
