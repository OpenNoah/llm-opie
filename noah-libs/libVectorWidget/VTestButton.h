#ifndef VTESTBUTTON_H
#define VTESTBUTTON_H

#include <qwidget.h>
#include <qstring.h>
#include <qcolor.h>

// A coloured field with a text
class VTestButton : public QWidget
{
    Q_OBJECT
public:
    VTestButton(QRect *r, QColor color, QWidget *parent = 0, const char *name = 0, WFlags f = 0);
    ~VTestButton();
    void setText(QString text);
    void setAlignmentFlags(int flags);

protected:
    void paintEvent(QPaintEvent *e);

private:
    QColor m_color;
    QString m_text;
    int m_flags;
};

#endif
