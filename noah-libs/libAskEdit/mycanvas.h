// The window the formula is drawn in, with its keys (libAskEdit.so).
#ifndef MYCANVAS_H
#define MYCANVAS_H

#include <qframe.h>
#include <qlineedit.h>
#include <qstring.h>

class BBox;
class Caret;
class InputHandle;

// A small input line that passes its letters on as keys; not used by the editor.
class CanvasAssitantEdit : public QLineEdit
{
    Q_OBJECT
public:
    CanvasAssitantEdit(QWidget *parent, const char *name = 0);
    ~CanvasAssitantEdit();

    void setReceiver(QWidget *receiver);

protected:
    void keyPressEvent(QKeyEvent *e);

protected slots:
    void slotStringChange(const QString &text);

private:
    QWidget *receiver;          // 204
};

class MyCanvas : public QFrame
{
    Q_OBJECT
public:
    MyCanvas(QWidget *parent, const char *name = 0);
    ~MyCanvas();

    InputHandle *getHandle();
    void setHandle(InputHandle *handle);
    void initUI();
    void execDelete(BBox *box, int key);

signals:
    void keyEnterPressed();
    void keyEscPressed();

protected:
    bool event(QEvent *e);
    void paintEvent(QPaintEvent *e);
    void timerEvent(QTimerEvent *e);
    void keyPressEvent(QKeyEvent *e);
    void mousePressEvent(QMouseEvent *e);
    void mouseMoveEvent(QMouseEvent *e);
    void mouseReleaseEvent(QMouseEvent *e);

private:
    void convKeyChar(int &code, char &c);
    void procKeyChar(char c);
    void procSymbolInput(int code);
    void execMoveCaret(BBox *box, int key);
    void simpleMove(BBox *box, int key);
    bool movieToSide(BBox *box, int key);
    void moveToParent(BBox *box, int key);
    void moveToChild(const QString &id, BBox *box, int key);
    QString getID(const QString &text, int dot, int key);

    InputHandle *handle;        // 188
    Caret *caret;               // 192
    bool pressed;               // 196
};

#endif
