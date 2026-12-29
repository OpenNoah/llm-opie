// NK2StyleButton: a button with pictures for its states and a text or a picture on it
#ifndef NK2STYLEBUTTON_H
#define NK2STYLEBUTTON_H

#include <qbutton.h>
#include <qcolor.h>
#include <qimage.h>
#include <qstring.h>

class NK2StyleButton : public QButton
{
    Q_OBJECT
public:
    NK2StyleButton(QWidget *parent = 0, const char *name = 0);
    NK2StyleButton(QString text, QWidget *parent = 0, const char *name = 0);
    ~NK2StyleButton();

    QString text();
    void setText(QString &text);
    void setColor(QColor color);
    QColor color();
    void setImage(const QImage &img);           // instead of the text
    void setImageDown(const QImage &img);
    void setNormalImage(const QImage &img);     // the background
    void setClickImage(const QImage &img);
    void setDisabledImage(const QImage &img);
    void setFocusImage(const QImage &img);
    QImage *image();
    QImage *normalImage();
    QImage *clickImage();
    QImage *disabledImage();
    QImage *focusImage();

protected:
    void paintEvent(QPaintEvent *e);
    void keyPressEvent(QKeyEvent *e);
    void keyReleaseEvent(QKeyEvent *e);
    void drawButton(QPainter *p);
    void drawButtonLabel(QPainter *p);

private:
    void init();

    QString m_text;
    QImage *m_image;
    QImage *m_imageDown;
    QImage *m_normal;
    QImage *m_click;
    QImage *m_disabled;
    QImage *m_focus;
    QColor m_color;
    bool m_transparent;         // shows the picture of the parent below
};

#endif
