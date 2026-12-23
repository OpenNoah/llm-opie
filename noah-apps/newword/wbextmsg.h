/*
 * wbextmsg.h: WBExtMsg, the receiver of the dictionaries' "add to the word
 * book" messages when newword is started with -EXT.
 *
 * Reconstructed from the vendor binary (40 bytes).
 */
#ifndef WBEXTMSG_H
#define WBEXTMSG_H

#include <qobject.h>
#include <dictquery.h>

class WBExtMsg : public QObject
{
    Q_OBJECT
public:
    WBExtMsg(QObject *parent = 0, const char *name = 0);
    ~WBExtMsg();

public slots:
    void procReceiveMessage(UINT16 &flag, UINT32 &index, E_NM_DICTNAME &dict);

private:
    int m_unused;                   /* +0x24 not used */
};

#endif
