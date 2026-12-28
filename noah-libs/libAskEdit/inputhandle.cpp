// Ties the formula, its caret and the window together (libAskEdit.so).
#include "inputhandle.h"
#include "bbox.h"
#include "caret.h"
#include "editpane.h"
#include "mathmlimagecreator.h"
#include "askeditconst.h"
#include "mathmltemplets.h"

#include <qdom.h>
#include <qregexp.h>

InputHandle::InputHandle()
{
    scale = CANVAS_SCALE;
    root = 0;
    editPane = 0;
    mathmlImageCreator = 0;
    caret = 0;
    currentBox = 0;
    fontFace = "";
}

InputHandle::~InputHandle()
{
}

void InputHandle::setFocus()
{
    if (editPane)
        editPane->setFocus();
}

Caret *InputHandle::getCaret()
{
    return caret;
}

void InputHandle::setCaret(Caret *caret)
{
    this->caret = caret;
}

EditPane *InputHandle::getEditPane()
{
    return editPane;
}

void InputHandle::setEditPane(EditPane *pane)
{
    editPane = pane;
}

BBox *InputHandle::getCurrentBox()
{
    return currentBox;
}

void InputHandle::setCurrentBox(BBox *box)
{
    if (currentBox)
        currentBox->setFocus(FALSE);
    currentBox = box;
    box->setFocus(TRUE);
}

void InputHandle::ensureCaretVisible()
{
    if (editPane && caret) {
        BBox *box = getCurrentBox();
        int cx = box->getCaretX() + box->getX();
        int cy = box->getCaretY() + box->getY();
        editPane->ensureVisible(cx, cy);
    }
}

void InputHandle::setEditPaneSize(long width, long height)
{
    if (editPane) {
        long w = width > CANVAS_MINI_WIDTH ? width : CANVAS_MINI_WIDTH;
        long h = height > CANVAS_MINI_HEIGHT ? height : CANVAS_MINI_HEIGHT;
        editPane->resizeCanvas(w, h);
    }
}

void InputHandle::repaint()
{
    if (editPane)
        editPane->repaintCanvas();
}

void InputHandle::setRoot(BBox *root)
{
    this->root = root;
}

BBox *InputHandle::getRoot()
{
    return root;
}

MathMLImageCreator *InputHandle::getMathmlImageCreator()
{
    return mathmlImageCreator;
}

void InputHandle::setMathmlImageCreator(MathMLImageCreator *creator)
{
    mathmlImageCreator = creator;
}

int InputHandle::getScale()
{
    return scale;
}

void InputHandle::setScale(int scale)
{
    this->scale = scale;
}

QString InputHandle::getFontFace()
{
    return fontFace;
}

void InputHandle::setFontFace(const QString &face)
{
    fontFace = face;
}

// The signs that a URL does not carry are sent as "*code*".
QString InputHandle::getMathML()
{
    QString s = MT_MATH;
    s.replace(QRegExp("#value#"), root->getMathML());
    s = s.replace(QRegExp("＞"), "&gt;");
    s = s.replace(QRegExp("＜"), "&lt;");
    s = s.replace(QRegExp("&"), "*38*");
    s = s.replace(QRegExp("="), "*61*");
    s = s.replace(QRegExp("\\?"), "*63*");
    s = s.replace(QRegExp("\\+"), "*43*");
    s = s.replace(QRegExp("%"), "*37*");
    s = s.replace(QRegExp("#"), "*35*");
    return s;
}

void InputHandle::allotMathML_to_child(QString s)
{
    if (s.isEmpty() || s.isNull())
        return;
    s = s.replace(QRegExp("\\*38\\*"), "&");
    s = s.replace(QRegExp("\\*61\\*"), "=");
    s = s.replace(QRegExp("\\*63\\*"), "?");
    s = s.replace(QRegExp("\\*43\\*"), "+");
    s = s.replace(QRegExp("\\*37\\*"), "%");
    s = s.replace(QRegExp("\\*35\\*"), "#");
    int index = -1;
    while ((index = s.find("&", index + 1)) != -1) {
        char c = 0;
        if (index != (int)s.length() - 1)
            c = s.at(index + 1).latin1();
        if (c != '#' && c != '*')
            s = s.replace(index, 1, "&#38;");
    }
    QDomDocument doc;
    if (doc.setContent(s)) {
        QDomNode node = doc.firstChild();
        if (!root) {
            root = BBox::createStandardBox(this);
            root->setLocation(0, 2);
        }
        root->allotMathML_to_children(node.firstChild());
    }
}

void InputHandle::createFormMathML(const QString &s)
{
    QString t = s;
    if (!t.isNull())
        t = MathMLImageCreator::replace(t);
    if (t.isNull() || t.find(QRegExp("<math><mrow>.*</mrow></math>")) == -1)
        return;
    allotMathML_to_child(t);
}
