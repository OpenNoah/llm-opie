#ifndef BUTTON3STATE_H
#define BUTTON3STATE_H

#include <qimage.h>
#include <qlabel.h>

#define PICTURES "/opt/QtPalmtop/pics/np1000/audioplayer/"

/* A button with pictures for normal, pressed and disabled */
class button3State : public QLabel
{
    Q_OBJECT
public:
    button3State(QWidget *parent = 0, const char *name = 0, WFlags f = 0);
    ~button3State();

    void setImage(const QString &normal, const QString &clicked, const QString &gray);
    void setEnabled(bool on);
    bool isEnabled();

signals:
    void pressed();
    void released();

protected:
    void mousePressEvent(QMouseEvent *);
    void mouseReleaseEvent(QMouseEvent *);
    void paintEvent(QPaintEvent *);

private:
    bool enabled;
    QImage normalImage;
    QImage clickedImage;
    QImage grayImage;
};

#endif
