#ifndef VLKEYBOARDPANEL_H
#define VLKEYBOARDPANEL_H

#include <qwidget.h>
#include <qpixmap.h>
#include <qevent.h>

class VLKeyboardPanel : public QWidget
{
    Q_OBJECT
public:
    VLKeyboardPanel(QWidget* parent = 0, const char* name = 0);
    ~VLKeyboardPanel();

signals:
    void signalShow();
    void signalHide();

protected:
    void hideEvent(QHideEvent*);
    void showEvent(QShowEvent*);
    void paintEvent(QPaintEvent*);
    void mouseReleaseEvent(QMouseEvent*);
    void mousePressEvent(QMouseEvent*);

private:
    void initUI();
    void postKeyEvent(QEvent::Type type);

    QPixmap m_normal;    /* +156 */
    QPixmap m_pressed;   /* +172 */
    QRect   m_keyRect;   /* +188 */
    int     m_key;       /* +204 */
    int     m_state;     /* +208 */
};

#endif /* VLKEYBOARDPANEL_H */
