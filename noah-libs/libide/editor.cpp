#include <qfileinfo.h>
#include "editor.h"

// Colours the line for the rich text widgets; the text it works on is never set and shown afterwards. Unused.
void IdeEditor::colorize( int line )
{
    QStringList keywords;
    QString word( "" );
    QString comment( "//" );
    QString text;
    if ( m_highlight ) {
        keywords += "int";
        keywords += "inline";
        keywords += "return";
        keywords += "#include";
        keywords += "#include";
        keywords += "if";
        keywords += "else";
        keywords += "#define";
        keywords += "for";

        int start = 0;
        int i;
        for ( i = 0; i < line; i++ )
            start = text.find( '\n', i ) + 1;
        int end = text.find( '\n', i );
        int at;
        for ( uint k = 0; k < keywords.count(); k++ ) {
            word = keywords[k];
            int size = word.length();
            at = text.find( word, start );
            while ( at != -1 && at < end ) {
                text.insert( at, "<font color=\"#bb0000\">" );
                at += size + 22;
                text.insert( at, "</font>" );
                at = text.find( word, at + 7 );
            }
        }
        at = text.find( comment, start );
        while ( at != -1 && at < end ) {
            text.insert( at, "<font color=\"#00aa00\"><i>" );
            at = text.find( '\n', at + comment.length() + 25 );
            text.insert( at, "</i></font>" );
            at = text.find( comment, at + 11 );
        }
        setText( text );
    }
}

void IdeEditor::render( IdeDoc &doc )
{
    setText( doc.getContent() );
    setReadOnly( doc.isReadOnly() );
}

QString *IdeEditor::colorize( QString *text )
{
    QString word( "" );
    int at;
    for ( uint i = 0; i < m_keywords->count(); i++ ) {
        word = ( *m_keywords )[i];
        int size = word.length();
        at = text->find( word );
        while ( at != -1 ) {
            text->insert( at, "<font color=\"#bb0000\">" );
            at += size + 22;
            text->insert( at, "</font>" );
            at = text->find( word, at + 7 );
        }
    }
    at = text->find( m_slc );
    while ( at != -1 ) {
        text->insert( at, "<font color=\"#00aa00\"><i>" );
        at = text->find( '\n', at + m_slc.length() + 25 );
        text->insert( at, "</i></font>" );
        at = text->find( m_slc, at + 11 );
    }
    return text;
}

void IdeEditor::setFontSize( int size )
{
    setFont( QFont( "Courier", size ) );
}

IdeEditor::IdeEditor( QWidget *parent, const char *name )
    : QMultiLineEdit( parent, name )
{
    m_highlight = false;
    m_keywords = 0;
    m_slc = m_smlc = m_emlc = "";
    m_syntax = 0;
    m_syntax = new SyntaxMgr;
    m_syntax->load();
    QMultiLineEdit::setReadOnly( true );
}

// SyntaxMgr::keywords() never has any: this always returns 0
int IdeEditor::initHighlightState( QString file )
{
    QFileInfo info( file );
    QString ext = info.extension( false );
    m_keywords = m_syntax->keywords( ext );
    if ( m_keywords ) {
        m_slc = m_syntax->slc( ext );
        m_smlc = m_syntax->smlc( ext );
        m_emlc = m_syntax->emlc( ext );
        m_highlight = true;
        return 1;
    }
    m_highlight = false;
    return 0;
}

void IdeEditor::scroll2Bottom()
{
    int line = numLines();
    setCursorPosition( line, 0 );
    end();
}

void IdeEditor::moveToLine( QString text )
{
}

void IdeEditor::moveToLine( uint line )
{
    setCursorPosition( line - 1, 0 );
}

IdeEditor::~IdeEditor()
{
    if ( m_syntax )
        delete m_syntax;
}
