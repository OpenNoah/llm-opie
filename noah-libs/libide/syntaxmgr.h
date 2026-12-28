#ifndef SYNTAXMGR_H
#define SYNTAXMGR_H

#include <qstring.h>
#include <qstringlist.h>

// Reads lang.kdf, but nothing of it is kept: no text is coloured
class SyntaxMgr
{
public:
    SyntaxMgr();
    ~SyntaxMgr();
    int load();
    int save();
    QStringList *keywords( QString ext );
    QString slc( QString ext );
    QString smlc( QString ext );
    QString emlc( QString ext );
};

#endif
