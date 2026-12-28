// A box: text with other boxes in it (libAskEdit.so).
#include "bbox.h"
#include "bracket.h"
#include "inputhandle.h"
#include "inputfont.h"
#include "inputcolor.h"
#include "askeditconst.h"
#include "selector.h"
#include "symbolselect.h"
#include "textparser.h"
#include "replaces.h"
#include "mathmltemplets.h"

#include <qpainter.h>
#include <qpen.h>
#include <qfontmetrics.h>
#include <qregexp.h>
#include <qnamespace.h>
#include "symbols.h"

BBox::BBox(InputHandle *handle)
    : BoxInfo(handle)
{
    count = 0;
}

BBox::~BBox()
{
}

bool BBox::isBracket()
{
    return FALSE;
}

bool BBox::isElectronBox()
{
    return FALSE;
}

BBox *BBox::createStandardBox(InputHandle *handle)
{
    if (handle && handle->getCurrentBox() && handle->getCurrentBox()->getMiniHeight() == SMALL_BOX_MIN_HEIGHT)
        return createSmallBox(handle);
    BBox *box = new BBox(handle);
    box->setSize(BOX_MIN_WIDTH, BOX_MIN_HEIGHT);
    box->setminiSize(BOX_MIN_WIDTH, BOX_MIN_HEIGHT);
    box->setFont(InputFont::getStandardFont(handle));
    return box;
}

BBox *BBox::createSmallBox(InputHandle *handle)
{
    BBox *box = new BBox(handle);
    box->setSize(SMALL_BOX_MIN_WIDTH, SMALL_BOX_MIN_HEIGHT);
    box->setminiSize(SMALL_BOX_MIN_WIDTH, SMALL_BOX_MIN_HEIGHT);
    box->setFont(InputFont::getSmallFont(handle));
    return box;
}

// The text in pieces: "#n#" stands alone, the rest between them.
QStringList BBox::textBreak()
{
    QStringList list;
    int len = 0;
    QRegExp r("#\\d+#");
    int start = 0;
    int i = r.match(text, 0, &len);
    while (i >= 0) {
        if (i > start)
            list.append(text.mid(start, i - start));
        list.append(text.mid(i, len));
        start = i + len;
        i = r.match(text, start, &len);
    }
    if (start < text.length())
        list.append(text.mid(start, text.length() - start));
    return list;
}

void BBox::paint(QPainter &p)
{
    QRect r(x, y, width, height);
    if (isEmpty() && handle->getEditPane()) {
        if (parent && parent->selection)
            p.setPen(QPen(InputColor_selectionLight, 0, Qt::DotLine));
        else
            p.setPen(QPen(InputColor_standard, 0, Qt::DotLine));
        p.drawRect(r);
        p.setPen(QPen(Qt::SolidLine));
    } else if ((focus || selectionAll) && handle->getEditPane()) {
        p.setPen(InputColor_boxDark);
        if (selection) {
            p.setBrush(InputColor_selectionDark);
            p.drawRect(r);
            p.setBrush(Qt::NoBrush);
        } else
            p.drawRect(r);
    }
    setForwardX(x);
    QStringList list = textBreak();
    for (QStringList::Iterator it = list.begin(); it != list.end(); ++it) {
        QString s = *it;
        if (selection)
            p.setPen(InputColor_selectionLight);
        else
            p.setPen(InputColor_standard);
        if (s.find(QRegExp("#\\d+#")) >= 0) {
            BBox *box = childrenFind(s);
            if (box) {
                if (selection)
                    box->setSelection(TRUE);
                if (box->isBracket())
                    box->resize();
                box->setX(forwardX);
                box->setY((height - box->height) / 2 + y);
                box->paint(p);
                forwardX += box->getWidth();
            }
        } else {
            p.setFont(font);
            float ascent = QFontMetrics(font).ascent();
            int h = getStringBounds(s).height();
            forwardY = (height - h) / 2 + y;
            p.drawText(forwardX, (int)(ascent + forwardY), s);
            p.setPen(InputColor_standard);
            QRect rw = getStringBounds(s);
            int w = rw.width();
            forwardX += w;
        }
    }
    if (selection)
        p.setPen(InputColor_selectionLight);
    else
        p.setPen(InputColor_standard);
    if (width < miniWidth)
        width = miniWidth;
}

void BBox::paint(QPainter &p, const QColor &color)
{
    InputColor_standard = color;
    paint(p);
}

void BBox::resetSelection()
{
    selection = FALSE;
    QDictIterator<BBox> it(*children);
    it.toFirst();
    while (it.current()) {
        it.current()->resetSelection();
        ++it;
    }
}

QRect BBox::getStringBounds(const QString &s)
{
    return QFontMetrics(font).boundingRect(s);
}

void BBox::setCaretX(long x)
{
    BoxInfo::setCaretX(x);
}

void BBox::setCaretX(const QString &key)
{
    QString s = "";
    if (key == "LEFT") {
        s = text.mid(dot - 1, 1);
        int w = getStringBounds(s).width();
        caretX -= w;
        dot--;
    } else if (key == "HOME") {
        caretX = 0;
        dot = 0;
    } else if (key == "END") {
        int w = getStringBounds(text).width();
        caretX = w;
        dot = text.length();
    } else {
        s = text.mid(dot, 1);
        int w = getStringBounds(s).width();
        caretX += w;
        dot++;
    }
}

// RE: vendor: prints "...." at each click.
void BBox::setCaretPosition(long pos)
{
    if (isEmpty()) {
        caretX = 0;
        caretY = 0;
        return;
    }
    QStringList list = textBreak();
    QStringList::Iterator it = list.begin();
    int right = x;
    dot = 0;
    for (; it != list.end(); ++it) {
        QString s = *it;
        if (s.find(QRegExp("#\\d+#")) >= 0) {
            int w = childrenFind(s)->getWidth();
            if (pos < right + w) {
                if (pos - right > w / 2) {
                    dot += s.length();
                    caretX = right + w - CANVAS_MARGIN_SIZE;
                } else
                    caretX = right;
                goto end;
            }
            right += childrenFind(s)->getWidth();
        } else {
            int w = getStringBounds(s).width();
            if (pos < right + w) {
                for (uint i = 0; i < s.length(); i++) {
                    int w1 = getStringBounds(s.mid(i, 1)).width();
                    if (right + w1 < pos) {
                        right += w1;
                    } else {
                        if (pos < right + w1 / 2) {
                            caretX = right - x;
                            dot += i;
                            goto end;
                        } else {
                            caretX = right + w1 - x;
                            dot += i + 1;
                            goto end;
                        }
                    }
                }
            } else
                right += w;
        }
        dot += s.length();
    }
end:
    qDebug("....\n");
}

bool BBox::isEmpty()
{
    return text == 0 || text == "";
}

void BBox::clear()
{
    setText("");
    children->clear();
    resize();
    dot = 0;
    caretX = 0;
    selection = FALSE;
    count = 0;
}

BBox *BBox::findBox(const QPoint &p)
{
    if (!inBox(p))
        return 0;
    BBox *found = this;
    QDictIterator<BBox> it(*children);
    it.toFirst();
    while (it.current()) {
        if (it.current()->inBox(p)) {
            found = it.current()->findBox(p);
            if (!found)
                found = this;
            break;
        }
        ++it;
    }
    return found;
}

bool BBox::inBox(const QPoint &p)
{
    return QRect(x, y, width, height).contains(p);
}

void BBox::resize()
{
    if (isEmpty()) {
        width = miniWidth;
        height = miniHeight;
    } else {
        setSize(0, 0);
        QStringList list = textBreak();
        for (QStringList::Iterator it = list.begin(); it != list.end(); ++it) {
            QString s = *it;
            if (s.find(QRegExp("#\\d+#")) >= 0) {
                BBox *box = childrenFind(s);
                if (box) {
                    box->setX(x + width);
                    QSize size = box->getSize();
                    width += size.width();
                    if (!box->isBracket() && height < size.height())
                        height = size.height();
                }
            } else {
                QRect r = getStringBounds(s);
                width += r.width();
                if (height < r.height())
                    height = r.height();
            }
        }
    }
    if (width < miniWidth)
        width = miniWidth;
    if (height < miniHeight)
        height = miniHeight;
    if (parent)
        parent->resize();
    else
        handle->setEditPaneSize(width, height);
}

void BBox::insertBox(BBox *box)
{
    if (!box)
        return;
    BBox *root = handle->getRoot();
    if (root->isSelectionAll()) {
        root->clear();
        handle->setCurrentBox(root);
        root->setSelectionAll(FALSE);
        root->insertBox(box);
        return;
    }
    if (selection)
        clear();
    count++;
    box->setID(QString("#") + QString::number(count) + "#");
    box->setParent(this);
    children->insert(box->getID(), box);
    if (dot == -1)
        setDot(0);
    text.insert(dot, box->getID());
    caretX += box->getWidth();
    dot += box->getID().length();
    handle->setFocus();
    resize();
    handle->repaint();
}

void BBox::insertKeyChar(char c)
{
    QString s;
    s = QChar(c);
    if (c < 0)
        return;
    BBox *root = handle->getRoot();
    if (root->selectionAll) {
        root->setSelectionAll(FALSE);
        handle->setCurrentBox(root);
        root->clear();
        root->insertKeyChar(c);
        return;
    }
    if (selection)
        clear();
    if (dot == -1)
        setDot(0);
    text.insert(dot, s);
    QString t;
    t = s;
    QRect r = getStringBounds(t);
    caretX += r.width();
    dot++;
    handle->setFocus();
    resize();
    handle->repaint();
}

void BBox::simpleDelete(const QString &id, int key)
{
    if (key == Qt::Key_Delete) {
        if (id != "") {
            childrenRemove(id);
            text = text.remove(dot, id.length());
        } else if (dot < text.length())
            text = text.remove(dot, 1);
    } else {
        if (id != "") {
            BBox *box = childrenFind(id);
            childrenRemove(id);
            text = text.remove(dot - id.length(), id.length());
            dot -= id.length();
            caretX -= box->getWidth();
        } else if (dot > 0) {
            QString s = text.mid(dot - 1, 1);
            text = text.remove(dot - 1, 1);
            dot--;
            caretX -= getStringBounds(s).width();
        }
    }
    resize();
    handle->repaint();
}

void BBox::childrenAppend(const QString &id, BBox *box)
{
    children->insert(id, box);
}

void BBox::childrenRemove(const QString &id)
{
    children->remove(id);
}

BBox *BBox::childrenFind(const QString &id)
{
    return children->find(id);
}

BBox *BBox::checkSymbol(char c)
{
    BBox *box = 0;
    switch (c) {
    case '*':
        box = Selector::select("0903", handle);
        break;
    case '/':
        box = Selector::select("0913", handle);
        break;
    case '(':
        box = Selector::select("1801", handle);
        break;
    case ')':
        box = Selector::select("1802", handle);
        break;
    case '[':
        box = Selector::select("1803", handle);
        break;
    case ']':
        box = Selector::select("1804", handle);
        break;
    case '{':
        box = Selector::select("1805", handle);
        break;
    case '}':
        box = Selector::select("1806", handle);
        break;
    case '|':
        box = Selector::select("1807", handle);
        break;
    }
    return box;
}

BBox *BBox::checkSymbol(const QString &s)
{
    BBox *box = 0;
    if (s == "&langle;")
        box = new LeftAngleBracket(handle);
    else if (s == "&rangle;")
        box = new RightAngleBracket(handle);
    else if (s == "&lceil;")
        box = new LeftCeilBracket(handle);
    else if (s == "&rceil;")
        box = new RightCeilBracket(handle);
    else if (s == "&lfloor;")
        box = new LeftFloorBracket(handle);
    else if (s == "&rfloor;")
        box = new RightFloorBracket(handle);
    else if (s == "&Verbar;")
        box = new VerbarBracket(handle);
    return box;
}

// The brackets of the text become boxes.
void BBox::filteText()
{
    char s[7] = { '(', ')', '[', ']', '{', '}', '|' };
    for (int i = 0; i < 7; i++) {
        while (true) {
            char c = s[i];
            dot = text.find(c);
            if (dot == -1)
                break;
            text = text.remove(dot, 1);
            BBox *box = checkSymbol(c);
            insertBox(box);
        }
    }
    QStringList list;
    list.append("&langle;");
    list.append("&rangle;");
    list.append("&lceil;");
    list.append("&rceil;");
    list.append("&lfloor;");
    list.append("&rfloor;");
    list.append("&Verbar;");
    for (uint i = 0; i < list.count(); i++) {
        while (true) {
            dot = text.find(list[i]);
            if (dot < 0)
                break;
            text = text.remove(dot, list[i].length());
            BBox *box = checkSymbol(list[i]);
            insertBox(box);
        }
    }
}

QString BBox::getMathML()
{
    QString s = TextParser::parseText(text);
    QDictIterator<BBox> it(*children);
    it.toFirst();
    while (it.current()) {
        BBox *box = it.current();
        s = s.replace(QRegExp(it.currentKey()), box->getMathML());
        ++it;
    }
    QStringList list;
    if (mathTag.length()) {
        QRegExp r("</?[a-zA-Z]+>");
        int len = 0;
        int i = r.match(mathTag, 0, &len);
        while (i >= 0) {
            list.append(mathTag.mid(i, len));
            i = r.match(mathTag, i + len, &len);
        }
        int half = list.count() / 2;
        QString start = "";
        QString end = "";
        for (uint j = 0; j < list.count(); j++) {
            if (j < half)
                start += list[j];
            else
                end += list[j];
        }
        s = start + s + end;
    }
    return s;
}

// RE: vendor: a node without a symbol gives the text of the whole element, not its own; the same text comes again for each such node.
void BBox::allotMathML_to_children(QDomNode node)
{
    if (node.isText())
        text += node.nodeValue();
    else if (node.nodeName() == "template")
        text = "";
    else {
        QDomNodeList list = node.childNodes();
        for (uint i = 0; i < list.length(); i++) {
            QDomNode child = list.item(i);
            QString s = SymbolSelect::select(child);
            if (s.isNull()) {
                if (child.isElement())
                    text += child.toElement().text();
                else if (child.isText())
                    text += child.toText().nodeValue();
            } else {
                BBox *box = Selector::select(s, handle);
                if (box) {
                    insertBox(box);
                    handle->setCurrentBox(box);
                    box->allotMathML_to_children(child);
                } else
                    text += node.toElement().text();
            }
            dot = text.length();
        }
    }
    text = Replaces::unreplaces(text);
    text = text.replace(QRegExp("&InvisibleTimes;"), "");
    text = text.replace(QRegExp("&ThinSpace;"), " ");
    filteText();
    resize();
}

// RE: vendor: the test for the tags to skip has no effect (its `continue` belongs to the inner loop), and it takes
// skip[i], the number of the node, instead of skip[j]: past the end of the list Qt prints a warning.
void BBox::allotMathML_to_children(const QDomNodeList &list)
{
    QString start, end;
    QStringList skip;
    start = templet.getSkip_start();
    end = templet.getSkip_end();
    skip = templet.getSkip_tag();
    int n = list.length();
    for (int i = 0; i < n; i++) {
        QDomNode child = list.item(i);
        if (i == 0 && !start.isNull() && child.nodeName() == start)
            continue;
        if (i + 1 == n && !end.isNull() && child.nodeName() == end)
            break;
        for (uint j = 0; j < skip.count(); j++) {
            if (child.nodeName() == skip[i])
                continue;
        }
        if (child.isText())
            text += child.nodeValue();
        else if (child.nodeName() == "template")
            text = "";
        else {
            QString s = SymbolSelect::select(child);
            if (s.isNull())
                text += child.toElement().text();
            else {
                BBox *box = Selector::select(s, handle);
                if (box) {
                    insertBox(box);
                    handle->setCurrentBox(box);
                    box->allotMathML_to_children(child);
                } else
                    text += child.toElement().text();
            }
        }
        dot = text.length();
    }
    text = Replaces::unreplaces(text);
    text = text.replace(QRegExp("&InvisibleTimes;"), "");
    text = text.replace(QRegExp("&ThinSpace;"), " ");
    filteText();
    resize();
}

MathMLParseTempletList BBox::getMathMLParseTemplet()
{
    MathMLParseTempletList list;
    list.append(MathMLParseTemplet());
    return list;
}

void BBox::setMathMLParseTemplet(MathMLParseTemplet templet)
{
    this->templet = templet;
}

QString BBox::toString()
{
    return QString("<BBox ID=") + id + ">" + "[x=" + QString::number(x) + " | y=" + QString::number(y) + " | width=" + QString::number(width) + " | height=" + QString::number(height) + " ]";
}
