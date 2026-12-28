// The scrolling view around the formula (libAskEdit.so).
#ifndef EDITPANE_H
#define EDITPANE_H

#include <qscrollview.h>

class InputHandle;
class MyCanvas;

class EditPane : public QScrollView
{
    Q_OBJECT
public:
    EditPane(QWidget *parent, const char *name, WFlags f);
    ~EditPane();

    InputHandle *getHandle();
    void setHandle(InputHandle *handle);
    void initUI();
    void repaintCanvas();
    void resizeCanvas(long width, long height);
public slots:
    void doDelete();

signals:
    void keyEnterPressed();
    void keyEscPressed();

protected:
    void focusInEvent(QFocusEvent *e);

private:
    MyCanvas *canvas;           // 192
    InputHandle *handle;        // 196
};

#endif
