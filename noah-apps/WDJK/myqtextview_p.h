// The data of MyQTextView (in qtextview.cpp in Qt); the vendor's myTextView uses it too.

#ifndef MYQTEXTVIEW_P_H
#define MYQTEXTVIEW_P_H

#include "qtimer.h"
#include "myqrichtext_p.h"

class MyQTextViewData
{
public:
    QStyleSheet* sheet_;
    MyQRichText* doc_;
    QMimeSourceFactory* factory_;
    QString original_txt;
    QString txt;
    QString contxt;
    QColorGroup mypapcolgrp;
    QColorGroup papcolgrp;
    QColor mylinkcol;
    QColor paplinkcol;
    bool linkunderline;
    QTimer* resizeTimer;
#ifndef QT_NO_DRAGANDDROP
    QTimer* dragTimer;
#endif
    QTimer* scrollTimer;
    Qt::TextFormat textformat;
    MyQRichTextFormatter* fcresize;
    QPoint cursor;
    MyQtTriple selorigin;
    MyQtTriple selstart;
    MyQtTriple selend;
    uint selection :1;
    bool wordSelected;          // vendor: a word was tapped
    uint dirty :1;
    uint dragselection :1;
    uint ownpalette : 1;
    QPoint wordPos;             // vendor: where the word was tapped, on the screen
    QRect wordRect;             // vendor: the area of its lines, on the screen
};

#endif // MYQTEXTVIEW_P_H
