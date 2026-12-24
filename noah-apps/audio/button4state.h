#ifndef BUTTON4STATE_H
#define BUTTON4STATE_H

#include <qimage.h>
#include <qlabel.h>

/* A button that changes between two states, each with a picture for normal and pressed */
class button4State : public QLabel
{
    Q_OBJECT
public:
    button4State(QWidget *parent = 0, const char *name = 0, WFlags f = 0);
    ~button4State();

    void setImage(const QString &first, const QString &second, const QString &firstClicked, const QString &secondClicked);
    void reset(bool first);
    bool isFirst() const { return first; }

signals:
    void pressed();
    void released();

protected:
    void mousePressEvent(QMouseEvent *);
    void mouseReleaseEvent(QMouseEvent *);
    void paintEvent(QPaintEvent *);

private:
    bool first;
    QImage firstImage;
    QImage firstClickedImage;
    QImage secondImage;
    QImage secondClickedImage;
};

#endif
