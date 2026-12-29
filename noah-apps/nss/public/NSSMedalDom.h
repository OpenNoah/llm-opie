#ifndef NSSMEDALDOM_H
#define NSSMEDALDOM_H

#include <qdom.h>
#include <qstring.h>

struct NSSMedal
{
    int readCount;
    int awardCount;
};

// The medals and what was read, a XML file: savedocument/medal/file/path
class NSSMedalDom
{
public:
    enum { READ, AWARD };

    NSSMedalDom();
    ~NSSMedalDom();

    bool addMedalItem( int file, QString path, int kind, int count );
    NSSMedal getMedalItem( int file, QString path );
    bool delMedalItem( int file, QString path );
    bool delAll();

private:
    void loadMedal();
    bool saveMedal();
    QDomNode loadRootNode();
    QDomNode loadMedalNode( QDomNode root );
    QDomNode loadFileNode( QDomNode medal, int file );
    QDomNode loadPathNode( QDomNode file, QString path );
    QDomElement createRootNode();
    QDomElement createMedalNode( QDomNode root );
    QDomElement createFileNode( QDomNode medal, int file );
    QDomElement createPathNode( QDomNode file, QString path, int kind, int count );

    QDomDocument m_doc;
    QString      m_fileName;
};

#endif
