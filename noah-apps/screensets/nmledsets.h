// The page for contrast and backlight.
#ifndef NMLEDSETS_H
#define NMLEDSETS_H

#include <qwidget.h>

class NMSlider;
class QPainter;

class NMLedSets : public QWidget
{
    Q_OBJECT
public:
    NMLedSets( QWidget *parent = 0, const char *name = 0, WFlags f = 0 );
    ~NMLedSets();
    void applyAllChanged( bool save );

protected:
    void paintEvent( QPaintEvent *e );

private slots:
    void procContrastChanged( int index );
    void procBrightnessChanged( int index );

private:
    void initConfig();
    void paintContent( QPainter &p );
    void effectContrast( int index, bool save );
    void effectBrightness( int index, bool save );

    NMSlider *m_contrast;       // 1..10
    NMSlider *m_brightness;     // 1..4
};

#endif
