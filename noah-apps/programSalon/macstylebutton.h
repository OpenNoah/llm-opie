#ifndef MACSTYLEBUTTON_H
#define MACSTYLEBUTTON_H

#include <qbutton.h>
#include <qstring.h>
#include <qimage.h>

// A button with one picture, stretched to its size, and a text
class MacStyleButton : public QButton
{
    Q_OBJECT
public:
    MacStyleButton(QString &text, QWidget *parent = 0, const char *name = 0);
    // Nobody calls it.
    MacStyleButton(QWidget *parent = 0, const char *name = 0);
    ~MacStyleButton();

    void setStyleImage(const QImage &img);
    QString text();
    void setText(QString &text);

protected:
    void keyPressEvent(QKeyEvent *e);
    void keyReleaseEvent(QKeyEvent *e);
    void paintEvent(QPaintEvent *e);
    void drawButton(QPainter *p);
    void drawButtonLabel(QPainter *p);

private:
    void init();

    QString m_text;
    QImage *m_image;
};

#endif
