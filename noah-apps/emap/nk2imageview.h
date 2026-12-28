// NK2ImageView: one map, with a small overview in a corner.
#ifndef NK2IMAGEVIEW_H
#define NK2IMAGEVIEW_H

#include <qimage.h>
#include <qtimer.h>
#include <nmqwidget.h>

class QLabel;
class OImageZoomer;

class NK2ImageView : public NMQWidget
{
    Q_OBJECT
public:
    NK2ImageView(QString &name, QWidget *parent = 0, const char *wname = 0, WFlags f = 0);
    ~NK2ImageView();

    QImage GetButtonImage(WindowDecorationInterface::Button b, int state) const;
    QString GetButtonTip(WindowDecorationInterface::Button b);
    void ButtonClicked(WindowDecorationInterface::Button b);
    int GetButtonIntervalWidth(WindowDecorationInterface::Button b);

public slots:
    void zoomerView(QPoint &pos, QSize &size);
    void hideOrDispalyZoomer();
    void zoomOutIn();
    void zoomOut();
    void zoomIn();
    void scrollBy(int dx, int dy);
    void center(int x, int y);
    void processOneStepA();

signals:
    void contentsMoving(int x, int y);
    void zoomerOutIn(double rate);

protected:
    bool event(QEvent *e);
    void showEvent(QShowEvent *e);
    void paintEvent(QPaintEvent *e);
    void keyPressEvent(QKeyEvent *e);
    void mousePressEvent(QMouseEvent *e);
    void mouseMoveEvent(QMouseEvent *e);
    void mouseReleaseEvent(QMouseEvent *e);
#ifdef NOAH_HOST_RESIZE
    void resizeEvent(QResizeEvent *e);
#endif

private:
    void initUI();
    void changeViewPoint(int dx, int dy);

    QImage image;
    QPoint viewPos;                     // the part of the image shown
    QSize viewSize;
    QSize firstSize;                    // its size at zoom 10
    int mouseX, mouseY;
    int unused;
    int zoom;                           // tenths
    int lastZoom;
    OImageZoomer *zoomer;
    QString fileName;
    bool zoomerShown;
    bool ready;
    bool first;
    QTimer timer;
    QLabel *waiting;
    int painted;
};

#endif
