/*
 * extmsg.h: NTExtMsg, newtech's receiver of the dictionary query service
 * (DictQueryServer, DICT_NEWTECH): a query by entry index opens the entry
 * window (English->Chinese for DICT_NEWTECH, else Chinese->English), a
 * query by word looks the word up in the direction of its first character.
 *
 * Reconstructed from the vendor binary. Member offsets are the vendor's
 * (sizeof 44); names are ours.
 */
#ifndef EXTMSG_H
#define EXTMSG_H

#include <qobject.h>
#include "dictquery.h"
#include "ntglobal.h"

class NTDisplay;
class NTCEDisplay;

class NTExtMsg : public QObject
{
    Q_OBJECT
public:
    NTExtMsg(QObject *parent = 0, const char *name = 0);
    ~NTExtMsg();

public slots:
    void procReceiveMessage(const QString &word);
    void procReceiveMessage(E_NM_DICTNAME &dict, UINT32 &index);

private:
    NTDisplay *m_pDisplay;          /* +0x24 */
    NTCEDisplay *m_pCEDisplay;      /* +0x28 */
};

#endif
