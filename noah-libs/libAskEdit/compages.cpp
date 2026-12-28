// Ready made groups of symbols: lim, sin, arc sin ... (libAskEdit.so).
#include "compages.h"
#include "symbols.h"
#include "bracket.h"
#include "fuhao.h"
#include "inputhandle.h"
#include "mathmltemplets.h"

// RE: vendor: does nothing.
BBox *Compages::createCompages(int, InputHandle)
{
    return 0;
}

BBox *Compages::create0401(InputHandle *handle)
{
    One4 *box = new One4(handle);
    box->setMathTag(MT_UNDER);
    BBox *box1 = box->childrenFind("#1#");
    BBox *box2 = box->childrenFind("#2#");
    box1->setText("lim");
    box1->resize();
    box2->insertBox(BBox::createSmallBox(handle));
    box2->insertBox(FuHao::createFuHao(handle, "0701"));
    box2->insertBox(BBox::createSmallBox(handle));
    return box;
}

BBox *Compages::createNegative1CircularFunction(int type, InputHandle *handle)
{
    QString s = "";
    switch (type) {
    case 307:
        s = "sin";
        break;
    case 308:
        s = "cos";
        break;
    case 309:
        s = "tan";
        break;
    }
    bool all = FALSE;
    BBox *root = handle->getRoot();
    if (root->isSelectionAll()) {
        all = TRUE;
        root->setSelectionAll(FALSE);
    }
    BBox *row = BBox::createStandardBox(handle);
    row->setMathTag(MT_ROW);
    One2 *box = new One2(handle);
    box->setMathTag(MT_SUP_BARE);
    row->insertBox(box);
    BBox *box1 = box->childrenFind("#1#");
    BBox *box2 = box->childrenFind("#2#");
    box2->insertBox(Negative1::createNegative1(handle));
    box1->setText(s);
    box1->resize();
    box1->setDot(s.length());
    row->insertBox(Bracket::createBrackets(1, handle));
    if (all)
        root->setSelectionAll(TRUE);
    return row;
}

BBox *Compages::createCircularFunction(int type, InputHandle *handle)
{
    QString s = "";
    switch (type) {
    case 301:
        s = "sin";
        break;
    case 302:
        s = "cos";
        break;
    case 303:
        s = "tan";
        break;
    case 304:
        s = "sec";
        break;
    case 305:
        s = "csc";
        break;
    case 306:
        s = "cot";
        break;
    default:
        return createNegative1CircularFunction(type, handle);
    }
    if (s == "")
        return 0;
    BBox *row = BBox::createStandardBox(handle);
    row->setMathTag(MT_ROW);
    row->setText(s);
    row->setDot(s.length());
    bool all = FALSE;
    BBox *root = handle->getRoot();
    if (root->isSelectionAll()) {
        all = TRUE;
        root->setSelectionAll(FALSE);
    }
    row->insertBox(Bracket::createBrackets(1, handle));
    if (all)
        root->setSelectionAll(TRUE);
    return row;
}
