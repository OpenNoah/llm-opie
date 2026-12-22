/*
 * nmwndfooter.h: footer bar holding icon buttons, with a centred caption,
 * 160 bytes. No Q_OBJECT.
 */
#ifndef NMWNDFOOTER_H
#define NMWNDFOOTER_H

#include <qwidget.h>

class QPainter;
class QHBoxLayout;

class NMWndFooter : public QWidget
{
public:
    NMWndFooter(QWidget *parent = 0, const char *name = 0, WFlags f = 0);
    ~NMWndFooter();
    void setAlignment(Qt::AlignmentFlags align);
    void addButton(QWidget *button);
    void setUpdatesEnabled(bool enable);

protected:
#ifdef NOAH_HOST_RESIZE
    void resizeEvent(QResizeEvent *);
#endif
    void paintEvent(QPaintEvent *);
    void drawBackground(QPainter &p);

private:
    QHBoxLayout *m_layout;              /* +0x9c */
};

#endif
