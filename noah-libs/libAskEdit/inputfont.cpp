// The fonts of the formula editor (libAskEdit.so).
#include "inputfont.h"
#include "inputhandle.h"

static const QString FONTS[13] = {
    "Times Roman", "Times Roman", "Times Roman", "Times Roman", "Times Roman", "Times Roman", "Times Roman",
    "Times Roman", "Times Roman", "Times Roman", "Times Roman", "Times Roman", "Times Roman",
};

QFont &InputFont::getViewer(InputHandle *handle)
{
    static QFont font;
    if (handle->getFontFace().length())
        font = QFont(handle->getFontFace(), 16, QFont::Normal);
    else
        font = QFont(FONTS[12], 16, QFont::Normal);
    return font;
}

QFont &InputFont::getStandardFont(InputHandle *handle)
{
    static QFont font;
    if (handle->getFontFace().length())
        font = QFont(handle->getFontFace(), 16, QFont::Normal);
    else
        font = QFont(FONTS[12], 16, QFont::Normal);
    return font;
}

QFont &InputFont::getSmallFont(InputHandle *handle)
{
    static QFont font;
    if (handle->getFontFace().length())
        font = QFont(handle->getFontFace(), 12, QFont::Normal);
    else
        font = QFont(FONTS[12], 12, QFont::Normal);
    return font;
}

QFont &InputFont::getSymbol(InputHandle *)
{
    static QFont font;
    font = QFont(FONTS[7], 16, QFont::Normal);
    return font;
}

QFont &InputFont::getSymbol2(InputHandle *)
{
    static QFont font;
    font = QFont(FONTS[8], 16, QFont::Normal);
    return font;
}
