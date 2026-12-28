// What a box of the formula knows: place, size, text, neighbours (libAskEdit.so). np1501/notes/60-system-programs.md
#ifndef BOXINFO_H
#define BOXINFO_H

#include <qstring.h>
#include <qfont.h>
#include <qpoint.h>
#include <qsize.h>
#include <qdict.h>

class BBox;
class InputHandle;

class BoxInfo
{
public:
    BoxInfo(InputHandle *handle);
    ~BoxInfo();

    unsigned char getView_type();
    void setView_type(unsigned char type);
    bool isEditable();
    void setEditable(bool b);
    InputHandle *getHandle();
    void setHandle(InputHandle *handle);
    long getHeight();
    void setHeight(long height);
    void setBounds(long x, long y, long width, long height);
    long getWidth();
    void setWidth(long width);
    long getX();
    void setX(long x);
    long getY();
    void setY(long y);
    long getForwardX();
    void setForwardX(long x);
    long getForwardY();
    void setForwardY(long y);
    long getCaretX();
    void setCaretX(long x);
    long getCaretY();
    void setCaretY(long y);
    long getMiniHeight();
    void setMiniHeight(long height);
    long getMiniWidth();
    void setMiniWidth(long width);
    long getDot();
    void setDot(long dot);
    long getMark();
    void setMark(long mark);
    void setSize(long width, long height);
    QSize getSize();
    QDict<BBox> *getChildren();
    void setChildren(QDict<BBox> *children);
    BBox *getParent();
    void setParent(BBox *parent);
    void setLocation(long x, long y);
    void setminiSize(long width, long height);
    bool isFocus();
    void setFocus(bool b);
    bool isSelection();
    void setSelection(bool b);
    long getHspace();
    void setHspace(long space);
    long getVspace();
    void setVspace(long space);
    bool isSelectionAll();
    void setSelectionAll(bool b);
    BBox *getMainChild();
    void setMainChild(BBox *box);
    BBox *getEast();
    void setEast(BBox *box);
    BBox *getNorth();
    void setNorth(BBox *box);
    BBox *getSouth();
    void setSouth(BBox *box);
    BBox *getWest();
    void setWest(BBox *box);
    QString toString();
    QString getText();
    QString getMathTag();
    QString getID();
    void setText(const QString &text);
    void setMathTag(const QString &tag);
    void setID(const QString &id);
    void setFont(const QFont &font);
    QFont getFont() const;

protected:
    QString id;
    QString mathTag;
    QString text;
    BBox *parent;               // 12
    QDict<BBox> *children;      // 16
    BBox *mainChild;            // 20
    BBox *east;
    BBox *west;
    BBox *north;
    BBox *south;
    InputHandle *handle;        // 40
    bool editable;              // 44
    bool focus;
    bool selection;
    bool selectionAll;
    long dot;                   // 48
    long mark;
    long x;                     // 56
    long y;
    long width;
    long height;
    long miniWidth;             // 72
    long miniHeight;
    long forwardX;              // 80
    long forwardY;
    long caretX;
    long caretY;
    long hspace;                // 96
    long vspace;
    QFont font;                 // 104
    unsigned char view_type;    // 108
};

#endif
