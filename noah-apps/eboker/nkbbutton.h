#ifndef NKBBUTTON_H
#define NKBBUTTON_H

#include <qpixmap.h>
#include <qpushbutton.h>

/* A button made of pictures with a text on it */
class NKBButton : public QPushButton
{
    Q_OBJECT
public:
    NKBButton(const QPixmap &normal, const QPixmap &down, const QPixmap &disable, const QString &text,
              QWidget *parent = 0, const char *name = 0);
    NKBButton(const QString &normal, const QString &down, const QString &disable, const QString &text,
              QWidget *parent = 0, const char *name = 0);
    ~NKBButton();

    void setTextColor(const QColor &);
    int getFlag();
    void setFlag(int);
    void setNormalPixmapData(const QPixmap &);
    void setDisablePixmapData(const QPixmap &);
    void setDownPixmapData(const QPixmap &);
    void setPixmapData(const QPixmap &normal, const QPixmap &down, const QPixmap &disable);
    void setNormalPixmapPath(const QString &);
    void setDisablePixmapPath(const QString &);
    void setDownPixmapPath(const QString &);
    void setPixmapPath(const QString &normal, const QString &down, const QString &disable);

protected:
    void paintEvent(QPaintEvent *);
    void resizeEvent(QResizeEvent *);

private:
    void drawButtonBackground();

    int flag;                   // not read
    QString text;
    QPixmap downPixmap;
    QPixmap disablePixmap;
    QPixmap normalPixmap;
    QWidget *back;              // its background shows through
    QColor textColor;
};

#endif
