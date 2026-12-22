/*
 * nmwndheader.h: window title bar (icon, caption, buttons on the right),
 * 160 bytes. No Q_OBJECT.
 */
#ifndef NMWNDHEADER_H
#define NMWNDHEADER_H

#include <qwidget.h>

class QPainter;
class QHBoxLayout;

class NMWndHeader : public QWidget
{
public:
    NMWndHeader(QWidget *parent = 0, const char *name = 0, WFlags f = 0);
    ~NMWndHeader();
    void setHeaderIcon(const QPixmap &pm);
    void setHeaderCaption(const QString &text);
    void addButton(QWidget *button);

protected:
    void paintEvent(QPaintEvent *);
    void drawBackground(QPainter &p);

private:
    QHBoxLayout *m_layout;              /* +0x9c */
};

#endif
