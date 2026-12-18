/*
 * NMImageSets -- background picker of the NoMobile appearance settings (libnm.so.1).
 *
 * Reconstructed from the vendor binary. A QWidget with three radio buttons (in a
 * QButtonGroup), a preview label, and the chosen background path. The background is
 * stored in the "qpe" config (group Appearance, key DesktopBg); choosing one writes it and
 * sends a QCop desktopBgChanged message to QPE/System.
 */
#ifndef NM_IMAGE_SETS_H
#define NM_IMAGE_SETS_H

#include <qwidget.h>
#include <qstring.h>
#include <qlist.h>

class NMRadioButton;
class QButtonGroup;
class QGridLayout;
class QLabel;

class NMImageSets : public QWidget
{
    Q_OBJECT
public:
    NMImageSets( QList<QString> names, QWidget *parent, const char *name );
    ~NMImageSets();

    void setAllOff();
    void SaveConfig();

public slots:   // vendor moc table: public (access 2)
    void SlotProcButtonGroup( int );

protected:
    void paintEvent( QPaintEvent * );

private:
    void initRadios( QList<QString> names );
    void paintContent( QPainter & );
    void LoadConfig();

    QList<NMRadioButton> m_radios;  // +0x9c
    QGridLayout *m_grid;            // +0xbc
    QButtonGroup *m_group;          // +0xc0
    QLabel *m_preview;              // +0xc4
    QString m_bgPath;               // +0xc8
};

#endif // NM_IMAGE_SETS_H
