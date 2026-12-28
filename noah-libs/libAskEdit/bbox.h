// A box: text with other boxes in it. In the text "#1#", "#2#" ... stand for them (libAskEdit.so).
#ifndef BBOX_H
#define BBOX_H

#include "boxinfo.h"
#include "mathmlparsetemplet.h"

#include <qrect.h>
#include <qdom.h>
#include <qstringlist.h>

class QPainter;
class QColor;

class BBox : public BoxInfo
{
public:
    BBox(InputHandle *handle);
    ~BBox();

    virtual void paint(QPainter &p);
    virtual void insertKeyChar(char c);
    virtual void insertBox(BBox *box);
    virtual bool isEmpty();
    virtual BBox *findBox(const QPoint &p);
    virtual void resize();
    virtual void setCaretPosition(long pos);
    virtual bool isBracket();
    virtual bool isElectronBox();
    virtual QString getMathML();
    virtual void allotMathML_to_children(QDomNode node);
    virtual void allotMathML_to_children(const QDomNodeList &list);
    virtual MathMLParseTempletList getMathMLParseTemplet();
    virtual void setMathMLParseTemplet(MathMLParseTemplet templet);
    virtual QString toString();
    virtual QRect getStringBounds(const QString &s);

    void paint(QPainter &p, const QColor &color);
    void resetSelection();
    void setCaretX(long x);
    void setCaretX(const QString &key);
    bool inBox(const QPoint &p);
    BBox *checkSymbol(const QString &s);
    BBox *checkSymbol(char c);
    void childrenRemove(const QString &id);
    BBox *childrenFind(const QString &id);
    void childrenAppend(const QString &id, BBox *box);
    void simpleDelete(const QString &id, int key);
    void clear();
    void filteText();
    QStringList textBreak();

    static BBox *createSmallBox(InputHandle *handle);
    static BBox *createStandardBox(InputHandle *handle);

protected:
    friend class SymbolBox;
    int count;                          // 116: for the names of the boxes
    MathMLParseTemplet templet;         // 120
};

#endif
