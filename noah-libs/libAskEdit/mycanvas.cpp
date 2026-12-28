// MyCanvas: the window the formula is drawn in, with its keys (libAskEdit.so).
#include "mycanvas.h"
#include "bbox.h"
#include "caret.h"
#include "electronbox.h"
#include "inputcolor.h"
#include "inputhandle.h"
#include "selector.h"
#include "symtable.h"

#include <qapplication.h>
#include <qpainter.h>
#include <qpixmap.h>
#include <qregexp.h>

#include <stdio.h>

MyCanvas::MyCanvas(QWidget *parent, const char *name)
    : QFrame(parent, name)
{
    initUI();
}

MyCanvas::~MyCanvas()
{
}

void MyCanvas::initUI()
{
    caret = 0;
    handle = 0;
    startTimer(1000);
    pressed = false;
    setBackgroundColor(InputColor_background);
    setFocusPolicy(StrongFocus);
}

InputHandle *MyCanvas::getHandle()
{
    return handle;
}

void MyCanvas::setHandle(InputHandle *handle)
{
    this->handle = handle;
}

void MyCanvas::timerEvent(QTimerEvent *e)
{
    if (!e)
        return;
    QFrame::timerEvent(e);
    if (caret == 0) {
        caret = new Caret(handle);
        handle->setCaret(caret);
    }
    QPainter p(this);
    caret->paint(p);
}

void MyCanvas::paintEvent(QPaintEvent *e)
{
    if (!e)
        return;
    QFrame::paintEvent(e);
    QRect r = e->rect();
    QPixmap pix(r.size());
    pix.fill(this, r.topLeft());
    QPainter p(&pix);
    p.translate(-r.x(), -r.y());
    p.setPen(InputColor_standard);
    handle->getRoot()->paint(p);
    p.end();
    bitBlt(this, r.topLeft(), &pix);
}

// The characters of the Chinese input method that stand for others.
void MyCanvas::convKeyChar(int &code, char &c)
{
    switch (code) {
    case 0x224c:
        code = 0x2245;
        break;
    case 0x2225:
        code = 0x2016;
        break;
    case 0x223d:
        code = 0x223c;
        break;
    case 0x2299:
        code = 0x2609;
        break;
    case 0x25b3:
        code = 0x394;
        break;
    case 0xff0b:
        c = '+';
        break;
    case 0xff0d:
        c = '-';
        break;
    case 0xff0f:
        c = '/';
        break;
    case 0xff1c:
        c = '<';
        break;
    case 0xff1d:
        c = '=';
        break;
    case 0xff1e:
        c = '>';
        break;
    }
}

// RE: vendor: Return is taken like Escape; only the Enter key of a number pad closes with a result.
void MyCanvas::keyPressEvent(QKeyEvent *e)
{
    if (!e)
        return;
    printf("MyCanvas::keyPressEvent\n");
    BBox *box = handle->getCurrentBox();
    char c = e->ascii();
    int code = e->key();
    switch (code) {
    case Key_BackSpace:
    case Key_Delete:
        execDelete(box, code);
        handle->ensureCaretVisible();
        break;
    case Key_Left:
    case Key_Right:
    case Key_Up:
    case Key_Down:
        execMoveCaret(box, code);
        handle->ensureCaretVisible();
        break;
    case Key_Escape:
#ifdef __mips__
    case Key_Return:
#endif
        emit keyEscPressed();
        break;
#ifndef __mips__
    case Key_Return:
#endif
    case Key_Enter:
        emit keyEnterPressed();
        break;
    default:
        printf("before, keyChar: %d, keyCode:%d\n", c, code);
        convKeyChar(code, c);
        printf("after, keyChar: %d, keyCode:%d\n", c, code);
        if (c >= 32 && c <= 126)
            procKeyChar(c);
        else
            procSymbolInput(code);
        break;
    }
}

void MyCanvas::procKeyChar(char c)
{
    if (c < 32 || c > 126)
        return;
    BBox *box = handle->getCurrentBox();
    switch (c) {
    case ' ':
        if (box == handle->getRoot())
            box->insertKeyChar(' ');
        break;
    case '(':
        box->insertBox(Selector::select("1801", handle));
        break;
    case ')':
        box->insertBox(Selector::select("1802", handle));
        break;
    case '[':
        box->insertBox(Selector::select("1803", handle));
        break;
    case ']':
        box->insertBox(Selector::select("1804", handle));
        break;
    case '{':
        box->insertBox(Selector::select("1805", handle));
        break;
    case '}':
        box->insertBox(Selector::select("1806", handle));
        break;
    case '|':
        box->insertBox(Selector::select("1807", handle));
        break;
    case '<':
        box->insertBox(Selector::select("1001", handle));
        break;
    case '>':
        box->insertBox(Selector::select("1002", handle));
        break;
    case '.':
        box->insertBox(Selector::select("0905", handle));
        break;
    default:
        box->insertKeyChar(c);
        break;
    }
    handle->ensureCaretVisible();
}

void MyCanvas::procSymbolInput(int code)
{
    BBox *box = handle->getCurrentBox();
    QString cmd = SymTable::getCmd(code);
    if (box && cmd.length() != 0)
        box->insertBox(Selector::select(cmd, handle));
}

void MyCanvas::execDelete(BBox *box, int key)
{
    BBox *root = handle->getRoot();
    if (root->isSelectionAll()) {
        root->clear();
        root->resize();
        handle->setCurrentBox(root);
        handle->repaint();
        return;
    }
    if (box->isSelection()) {
        box->clear();
        handle->repaint();
        return;
    }
    QString id = getID(box->getText(), box->getDot(), key);
    box->simpleDelete(id, key);
}

void MyCanvas::execMoveCaret(BBox *box, int key)
{
    BBox *root = handle->getRoot();
    if (root->isSelectionAll()) {
        root->setSelectionAll(false);
        root->resetSelection();
    } else if (box->isSelection())
        box->resetSelection();
    int dot = box->getDot();
    QString text = box->getText();
    if ((key == Key_Left && dot == 0) || (key == Key_Right && dot == (int)text.length()) || key == Key_Up || key == Key_Down) {
        if (!movieToSide(box, key) && key != Key_Up && key != Key_Down)
            moveToParent(box, key);
    } else {
        QString id = getID(text, dot, key);
        if (id == "")
            simpleMove(box, key);
        else
            moveToChild(id, box, key);
    }
    handle->repaint();
}

void MyCanvas::simpleMove(BBox *box, int key)
{
    if (key == Key_Left)
        box->setCaretX("LEFT");
    else
        box->setCaretX("RIGHT");
}

bool MyCanvas::movieToSide(BBox *box, int key)
{
    BBox *side = 0;
    switch (key) {
    case Key_Left:
        side = box->getWest();
        if (side) {
            side->setCaretX(side->getWidth());
            side->setDot(side->getText().length());
        }
        break;
    case Key_Right:
        side = box->getEast();
        if (side) {
            side->setCaretX(0L);
            side->setDot(0);
        }
        break;
    case Key_Up:
        side = box->getNorth();
        break;
    case Key_Down:
        side = box->getSouth();
        break;
    }
    if (side) {
        handle->setCurrentBox(side);
        return true;
    }
    return false;
}

void MyCanvas::moveToParent(BBox *box, int key)
{
    QString id = box->getID();
    BBox *parent = 0;
    while (box->getParent()) {
        BBox *n = box->getParent();
        if (n->isEditable()) {
            parent = n;
            break;
        }
        id = n->getID();
        box = n;
    }
    if (id != "" && parent) {
        QString text = parent->getText();
        int dot = text.find(id);
        int x = box->getX() - parent->getX();
        if (key == Key_Right) {
            dot += id.length();
            x += box->getWidth();
        }
        parent->setDot(dot);
        parent->setCaretX(x);
        handle->setCurrentBox(parent);
    }
}

void MyCanvas::moveToChild(const QString &id, BBox *box, int key)
{
    if (id == "")
        return;
    BBox *child = box->childrenFind(id);
    if (child->isEditable()) {
        handle->setCurrentBox(child);
        if (child->isEmpty() || key == Key_Right) {
            child->setDot(0);
            child->setCaretX(0L);
        } else {
            child->setDot(child->getText().length());
            child->setCaretX(child->getWidth());
        }
    } else {
        BBox *mainChild = child->getMainChild();
        if (mainChild) {
            handle->setCurrentBox(mainChild);
            if (mainChild->isEmpty() || key == Key_Right) {
                mainChild->setDot(0);
                mainChild->setCaretX(0L);
            } else {
                mainChild->setDot(mainChild->getText().length());
                mainChild->setCaretX(mainChild->getWidth());
            }
        } else if (key == Key_Right) {
            box->setDot(box->getDot() + id.length());
            box->setCaretX(box->getCaretX() + child->getWidth());
        } else {
            box->setDot(box->getDot() - id.length());
            box->setCaretX(box->getCaretX() - child->getWidth());
        }
    }
}

// The "#1#" before or behind the caret, or nothing when a character stands there.
QString MyCanvas::getID(const QString &text, int dot, int key)
{
    QString id = "";
    QString s = "";
    if (key == Key_BackSpace || key == Key_Left) {
        s = text.left(dot);
        if (s.right(1) == "#") {
            int index = s.findRev(QRegExp("#\\d+#"));
            id = s.right(s.length() - index);
            if (id.contains("#") != 2)
                id = "";
        }
    } else if (key == Key_Delete || key == Key_Right) {
        s = text.right(text.length() - dot);
        if (s.left(1) == "#") {
            if (s.find(QRegExp("#\\d+#")) == 0)
                id = s.left(s.find("#", 1) + 1);
        }
    }
    return id;
}

void MyCanvas::mousePressEvent(QMouseEvent *e)
{
    if (!e)
        return;
    pressed = true;
    BBox *current = handle->getCurrentBox();
    BBox *root = handle->getRoot();
    if (root->isSelectionAll()) {
        root->setSelectionAll(false);
        root->resetSelection();
    } else if (current->isSelection())
        current->resetSelection();
    QPoint p = e->pos();
    BBox *box = handle->getRoot()->findBox(p);
    if (box) {
        if (box->isElectronBox())
            ((ElectronBox *)box)->click();
        else {
            if (box->isEditable() || ((box = box->getParent()) && box->isEditable())) {
                handle->setFocus();
                handle->setCurrentBox(box);
                box->setCaretPosition(p.x());
                box->setCaretY(0);
            }
        }
    }
    handle->repaint();
}

void MyCanvas::mouseMoveEvent(QMouseEvent *e)
{
    if (!e)
        return;
    QFrame::mouseMoveEvent(e);
    if (pressed) {
        handle->getCurrentBox()->setSelection(true);
        handle->repaint();
    }
}

void MyCanvas::mouseReleaseEvent(QMouseEvent *e)
{
    if (!e)
        return;
    QFrame::mouseReleaseEvent(e);
    pressed = false;
}

// A letter from the input method comes as a key.
bool MyCanvas::event(QEvent *e)
{
    if (!e)
        return false;
    if (e->type() == QEvent::IMEnd) {
        QString text = ((QIMEvent *)e)->text();
        if (!text.isNull() && text.length() != 0 && text.length() == 1) {
            int code = text[0].unicode();
            int key = code;
            if (key >= 'a' && key <= 'z')
                key -= 32;
            printf("text.length is %d, %d\n", code, key);
            QKeyEvent ke(QEvent::KeyPress, key, code, 0, text);
            keyPressEvent(&ke);
        }
    }
    return QFrame::event(e);
}

CanvasAssitantEdit::CanvasAssitantEdit(QWidget *parent, const char *name)
    : QLineEdit(parent, name)
{
    setFixedSize(20, 20);
    connect(this, SIGNAL(textChanged(const QString & )), this, SLOT(slotStringChange( const QString & )));
}

CanvasAssitantEdit::~CanvasAssitantEdit()
{
}

void CanvasAssitantEdit::setReceiver(QWidget *receiver)
{
    this->receiver = receiver;
}

void CanvasAssitantEdit::keyPressEvent(QKeyEvent *e)
{
    if (!e)
        return;
    printf("keynum is %d\n", e->key());
    qApp->notify(receiver, e);
}

void CanvasAssitantEdit::slotStringChange(const QString &text)
{
    if (!text.isNull() && text.length() != 0) {
        if (text.length() == 1) {
            int code = text[0].unicode();
            int key = code;
            if (key >= 'a' && key <= 'z')
                key -= 32;
            printf("text.length is %d, %d\n", code, key);
            QKeyEvent ke(QEvent::KeyPress, key, code, 0, text);
            qApp->notify(receiver, &ke);
        }
        clear();
    }
}
