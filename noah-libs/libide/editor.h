#ifndef EDITOR_H
#define EDITOR_H

#include <qmultilinedit.h>
#include "idedoc.h"
#include "syntaxmgr.h"

class IdeEditor : public QMultiLineEdit
{
    Q_OBJECT
public:
    IdeEditor( QWidget *parent = 0, const char *name = 0 );
    ~IdeEditor();

    void render( IdeDoc &doc );
    void setFontSize( int size );
    void moveToLine( uint line );
    void moveToLine( QString text );
    void scroll2Bottom();
    int initHighlightState( QString file );
    QString *colorize( QString *text );
    void colorize( int line );

    bool m_highlight;
    QStringList *m_keywords;
    QString m_slc;      // begins a comment to the end of the line
    QString m_smlc;     // begins and ends a comment of several lines
    QString m_emlc;
    SyntaxMgr *m_syntax;
};

#endif
