/*
 * qpianokey.h: QPianoKey, the 8-key piano keyboard of the piano word game
 * (MusicianMainWnd). Vendor TU 0x5a7210..0x5a87c0 (it starts with the
 * static initialiser of arrPosKey), moc TU 0x6a2960..0x6a33d0.
 */
#ifndef QPIANOKEY_H
#define QPIANOKEY_H

#include <qwidget.h>
#include <qpoint.h>

class QPixmap;

/* size 204 */
class QPianoKey : public QWidget
{
    Q_OBJECT
public:
    QPianoKey(QWidget *parent, const char *name);
    ~QPianoKey();
    static void PlayPianoKey(int n);
    void PianoKeyDown(int n);
    void ClearAll();
    void InitUI();
    void SetText(int n, char c);
    void paintKey();
protected:
    void paintEvent(QPaintEvent *e);
    void mouseReleaseEvent(QMouseEvent *e);
    void mousePressEvent(QMouseEvent *e);
signals:
    void OnPianoKey(int n, QChar c);
public:
    static QPoint arrPosKey[8];     /* top-left corner of each key */
private:
    char key_down[8];               /* +0x99 */
    char key_text[8];               /* +0xa1 letter shown on each key, 0 = none */
    QPixmap *key_pix[8];            /* +0xac pressed-key images */
};

#endif
