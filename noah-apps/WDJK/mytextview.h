// The text of one sentence: a tap on a word selects it and reports it.

#ifndef MYTEXTVIEW_H
#define MYTEXTVIEW_H

#include "myqtextview.h"

class myTextView : public MyQTextView
{
    Q_OBJECT
public:
    myTextView(QWidget *parent = 0, const char *name = 0);
    ~myTextView();
signals:
    void clickedTextSelected(const QString &, const QRect &, const QPoint &);
    void PageUp();
    void PageDown();
protected:
    void keyPressEvent(QKeyEvent *e);
    void viewportMousePressEvent(QMouseEvent *e);
    void viewportMouseMoveEvent(QMouseEvent *e);
    void viewportMouseReleaseEvent(QMouseEvent *e);
    void viewportResizeEvent(QResizeEvent *e);
    void drawContentsOffset(QPainter *p, int ox, int oy, int cx, int cy, int cw, int ch);
private slots:
    void vSSrcollbarMoved(int);
private:
    void initUI();
};

#endif // MYTEXTVIEW_H
