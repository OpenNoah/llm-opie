#ifndef NK2PUSHBUTTON_H
#define NK2PUSHBUTTON_H

#include <qlabel.h>
#include <qpixmap.h>
#include <qstring.h>

class QMouseEvent;
class QPainter;
class QTimerEvent;
class QWidget;

class NK2PushButton : public QLabel
{
    Q_OBJECT
public:
    NK2PushButton(QPixmap &, QPixmap &, QPixmap &, QWidget *parent = 0, const char *name = 0);
    ~NK2PushButton();
    virtual void timerEvent(QTimerEvent *);
    void setDown(bool);
    virtual void mouseReleaseEvent(QMouseEvent *);
    virtual void mousePressEvent(QMouseEvent *);
    QString getButtonText() const { return m_strText; }
    void setButtonText(QString text) { m_strText = text; }
    static int getStrSize(QString &, int);
    virtual void drawContents(QPainter *);

signals:
    void clicked();

public:
    QPixmap m_pixmapNormal;
    QPixmap m_pixmapClick;
    QPixmap m_pixmapGray;
    bool m_bDown;
    QString m_strText;
    int m_iTimerId;
    int m_iRepeat;
};

#endif
