// Bracket: a symbol of the formula (libAskEdit.so).
#include "bracket.h"
#include "inputhandle.h"
#include "askeditconst.h"
#include "mathmltemplets.h"

#include <qpainter.h>

bool Bracket::isBracket()
{
    return 1;
}

BBox *Bracket::createTrigonometricFunction1(InputHandle *handle)
{
    return BBox::createStandardBox(handle);
}

BBox *Bracket::createBrackets(InputHandle *handle, Bracket *left, Bracket *right)
{
    BBox *row = BBox::createStandardBox(handle);
    BBox *box = BBox::createStandardBox(handle);
    row->setMathTag(MT_ROW);
    bool all = FALSE;
    BBox *root = handle->getRoot();
    if (root->isSelectionAll()) {
        all = TRUE;
        root->setSelectionAll(FALSE);
    }
    row->insertBox(left);
    row->insertBox(box);
    row->insertBox(right);
    if (all)
        root->setSelectionAll(TRUE);
    return row;
}

BBox *Bracket::createBrackets(int type, InputHandle *handle)
{
    Bracket *left = 0;
    Bracket *right = 0;
    switch (type) {
    case 1:
        left = new LeftSmallBracket(handle);
        right = new RightSmallBracket(handle);
        break;
    case 2:
        left = new LeftMiddleBracket(handle);
        right = new RightMiddleBracket(handle);
        break;
    case 3:
        left = new LeftBigBracket(handle);
        right = new RightBigBracket(handle);
        break;
    case 4:
        left = new LeftAngleBracket(handle);
        right = new RightAngleBracket(handle);
        break;
    case 5:
        left = new VerticalBracket(handle);
        right = new VerticalBracket(handle);
        break;
    case 6:
        left = new VerbarBracket(handle);
        right = new VerbarBracket(handle);
        break;
    case 7:
        left = new LeftCeilBracket(handle);
        right = new RightCeilBracket(handle);
        break;
    case 8:
        left = new LeftFloorBracket(handle);
        right = new RightFloorBracket(handle);
        break;
    case 9:
        left = new LeftLineSquareBracket(handle);
        right = new RightLineSquareBracket(handle);
        break;
    }
    return createBrackets(handle, left, right);
}

void Bracket::resize()
{
    if (parent)
        setHeight(parent->getHeight());
}

Bracket::Bracket(InputHandle *handle)
    : SymbolBox(handle)
{
    setSize(BOX_MIN_WIDTH, BOX_MIN_HEIGHT);
    setminiSize(BOX_MIN_WIDTH, BOX_MIN_HEIGHT);
    addBox();
    resize();
}
