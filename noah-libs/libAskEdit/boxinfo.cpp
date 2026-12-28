// The accessors of a box (libAskEdit.so).
#include "boxinfo.h"
#include "bbox.h"
#include "inputfont.h"
#include "inputhandle.h"
#include "askeditconst.h"

BoxInfo::BoxInfo(InputHandle *handle)
{
    this->handle = handle;
    text = "";
    id = "";
    mathTag = "";
    focus = FALSE;
    editable = TRUE;
    dot = 0;
    mark = 0;
    x = 0;
    y = 0;
    miniWidth = width = BOX_MIN_WIDTH;
    miniHeight = height = BOX_MIN_HEIGHT;
    forwardX = 0;
    forwardY = 0;
    caretX = 0;
    caretY = 0;
    hspace = 0;
    vspace = 0;
    font = InputFont::getStandardFont(this->handle);
    children = new QDict<BBox>;
    children->clear();
    children->setAutoDelete(TRUE);
    parent = 0;
    mainChild = 0;
    east = 0;
    west = 0;
    north = 0;
    south = 0;
    selectionAll = FALSE;
    selection = FALSE;
    view_type = 0;
}

BoxInfo::~BoxInfo()
{
    if (children)
        delete children;
    children = 0;
}

unsigned char BoxInfo::getView_type()
{
    return view_type;
}

void BoxInfo::setView_type(unsigned char type)
{
    view_type = type;
}

bool BoxInfo::isEditable()
{
    return editable;
}

void BoxInfo::setEditable(bool b)
{
    editable = b;
}

InputHandle *BoxInfo::getHandle()
{
    return handle;
}

void BoxInfo::setHandle(InputHandle *handle)
{
    this->handle = handle;
}

long BoxInfo::getHeight()
{
    return height;
}

void BoxInfo::setHeight(long height)
{
    this->height = height;
}

void BoxInfo::setBounds(long x, long y, long width, long height)
{
    this->x = x;
    this->y = y;
    this->width = width;
    this->height = height;
}

long BoxInfo::getWidth()
{
    return width;
}

void BoxInfo::setWidth(long width)
{
    this->width = width;
}

long BoxInfo::getX()
{
    return x;
}

void BoxInfo::setX(long x)
{
    this->x = x;
}

long BoxInfo::getY()
{
    return y;
}

void BoxInfo::setY(long y)
{
    this->y = y;
}

long BoxInfo::getForwardX()
{
    return forwardX;
}

void BoxInfo::setForwardX(long x)
{
    forwardX = x;
}

long BoxInfo::getForwardY()
{
    return forwardY;
}

void BoxInfo::setForwardY(long y)
{
    forwardY = y;
}

long BoxInfo::getCaretX()
{
    return caretX;
}

void BoxInfo::setCaretX(long x)
{
    caretX = x;
}

long BoxInfo::getCaretY()
{
    return caretY;
}

void BoxInfo::setCaretY(long y)
{
    caretY = y;
}

long BoxInfo::getMiniHeight()
{
    return miniHeight;
}

void BoxInfo::setMiniHeight(long height)
{
    miniHeight = height;
}

long BoxInfo::getMiniWidth()
{
    return miniWidth;
}

void BoxInfo::setMiniWidth(long width)
{
    miniWidth = width;
}

long BoxInfo::getDot()
{
    return dot;
}

void BoxInfo::setDot(long dot)
{
    this->dot = dot;
}

long BoxInfo::getMark()
{
    return mark;
}

void BoxInfo::setMark(long mark)
{
    this->mark = mark;
}

void BoxInfo::setSize(long width, long height)
{
    this->width = width;
    this->height = height;
}

QSize BoxInfo::getSize()
{
    return QSize(width, height);
}

QDict<BBox> *BoxInfo::getChildren()
{
    return children;
}

void BoxInfo::setChildren(QDict<BBox> *children)
{
    this->children = children;
}

BBox *BoxInfo::getParent()
{
    return parent;
}

void BoxInfo::setParent(BBox *parent)
{
    this->parent = parent;
}

void BoxInfo::setLocation(long x, long y)
{
    this->x = x;
    this->y = y;
}

void BoxInfo::setminiSize(long width, long height)
{
    miniWidth = width;
    miniHeight = height;
}

bool BoxInfo::isFocus()
{
    return focus;
}

void BoxInfo::setFocus(bool b)
{
    focus = b;
}

bool BoxInfo::isSelection()
{
    return selection;
}

void BoxInfo::setSelection(bool b)
{
    selection = b;
}

long BoxInfo::getHspace()
{
    return hspace;
}

void BoxInfo::setHspace(long space)
{
    hspace = space;
}

long BoxInfo::getVspace()
{
    return vspace;
}

void BoxInfo::setVspace(long space)
{
    vspace = space;
}

bool BoxInfo::isSelectionAll()
{
    return selectionAll;
}

void BoxInfo::setSelectionAll(bool b)
{
    selectionAll = b;
}

BBox *BoxInfo::getMainChild()
{
    return mainChild;
}

void BoxInfo::setMainChild(BBox *box)
{
    mainChild = box;
}

BBox *BoxInfo::getEast()
{
    return east;
}

void BoxInfo::setEast(BBox *box)
{
    east = box;
}

BBox *BoxInfo::getNorth()
{
    return north;
}

void BoxInfo::setNorth(BBox *box)
{
    north = box;
}

BBox *BoxInfo::getSouth()
{
    return south;
}

void BoxInfo::setSouth(BBox *box)
{
    south = box;
}

BBox *BoxInfo::getWest()
{
    return west;
}

void BoxInfo::setWest(BBox *box)
{
    west = box;
}

// RE: vendor: only the name of the box, not its values.
QString BoxInfo::toString()
{
    return id;
}

QString BoxInfo::getText()
{
    return text;
}

QString BoxInfo::getMathTag()
{
    return mathTag;
}

QString BoxInfo::getID()
{
    return id;
}

void BoxInfo::setText(const QString &text)
{
    this->text = text;
}

void BoxInfo::setMathTag(const QString &tag)
{
    mathTag = tag;
}

void BoxInfo::setID(const QString &id)
{
    this->id = id;
}

void BoxInfo::setFont(const QFont &font)
{
    this->font = font;
}

QFont BoxInfo::getFont() const
{
    return font;
}
