#ifndef MSFONTBUTTON_H
#define MSFONTBUTTON_H

#include <qbutton.h>
#include <qpixmap.h>
#include <qstring.h>
#include <iostream>

class QMouseEvent;
class QPainter;
class QResizeEvent;
class QWidget;

class MSFontButton : public QButton
{
    Q_OBJECT
public:
    MSFontButton(QString, QString, QWidget *parent = 0, const char *name = 0);
    ~MSFontButton();
    virtual void mousePressEvent(QMouseEvent *);
    void setButtonSatus(int);
    virtual void setEnabled(bool);
    virtual void mouseReleaseEvent(QMouseEvent *);
    virtual void drawButton(QPainter *);
    void adjustText();
    void setText(QString);
    virtual void resizeEvent(QResizeEvent *);
    QPixmap * getLocalImg(QString);

signals:
    void clicked();

public:
    QPixmap *m_pImage;
    int m_iStatus;
    QString m_strText;
    QString m_strShow;
};

#endif
