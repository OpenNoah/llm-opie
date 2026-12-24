// A text field with a blue frame.
#ifndef TEXTEDIT_H
#define TEXTEDIT_H

#include <qmultilineedit.h>

class TextEdit : public QMultiLineEdit
{
public:
    TextEdit( QWidget *parent = 0, const char *name = 0 );
    ~TextEdit();

protected:
    void drawFrame( QPainter *p );
};

#endif
