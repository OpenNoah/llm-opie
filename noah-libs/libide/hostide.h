// noah-qws: what the host build does in another way than the device's program. Paths are the device's
#ifndef HOSTIDE_H
#define HOSTIDE_H

#include <qstring.h>
#include <qstringlist.h>

class QWidget;

// The text of a file, in UTF-8 or in GBK. false: it cannot be read or is no text
bool ideRead( const QString &file, QString &text );
// Writes the text; a file that was in GBK stays so, all others get UTF-8. false: not (all) written
bool ideWrite( const QString &file, const QString &text );
// Whether there is something in the file that only GBK explains
bool ideIsGbk( const QString &file );
// Not writable, or a copy that is gone when the program ends
bool ideReadOnly( const QString &file );
void ideWarn( QWidget *parent, const QString &text );
void ideCannotSave( QWidget *parent, const QString &file );

// For a shell or a makefile
QString ideQuote( const QString &word );
QString ideMakeQuote( const QString &word );

// Types the command in our terminal, in the directory
bool ideTerminal( const QString &dir, const QString &command );

#endif
