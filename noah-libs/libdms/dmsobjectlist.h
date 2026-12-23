#ifndef DMSOBJECTLIST_H
#define DMSOBJECTLIST_H

// Member names are m_OFFSET in the 32-bit layout until their meaning is known.

#include <qlist.h>
#include <qstring.h>

class DMSBaseAttribute;
class DMSVariables;
class QDataStream;

class DMSObjectList
{
public:
    DMSObjectList();
    virtual ~DMSObjectList();
    DMSBaseAttribute *find(int);
    int find(const QString &);
    void addToList(DMSBaseAttribute *);
    bool loadAllObjectFormFile(QDataStream &);
    void initialize();
    void deleteItems();
    void undo();
    void removeAllItem();
    void removeColorVariable(DMSVariables *);
    void saveAllObjectToFile(QDataStream &);
    bool insertFrontObject(DMSBaseAttribute *, DMSBaseAttribute *);
    void removeFormAllList(DMSBaseAttribute *);
    int getLastObjId();
    void redo();

public:
    QList<DMSBaseAttribute> m_4;
    QList<DMSBaseAttribute> m_36;
    bool                    m_68;
};

#endif
