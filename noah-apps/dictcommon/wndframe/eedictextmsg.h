/*
 * eedictextmsg.h: EEDictExtMsg, the receiver of the other dictionaries'
 * query messages (the app started with -EXT by the
 * dictionary query server).
 *
 * Reconstructed from the vendor binary (40 bytes); member names are ours.
 */
#ifndef EEDICTEXTMSG_H
#define EEDICTEXTMSG_H

#include <qobject.h>
#include "dictquery.h"

class EEDictExtMsg : public QObject
{
    Q_OBJECT
public:
    EEDictExtMsg(QObject *parent = 0, const char *name = 0);
    ~EEDictExtMsg();

public slots:
    void procReceiveMessage(const QString &word);
    void procReceiveMessage(E_NM_DICTNAME &dict, UINT32 &index);

private:
    void engineInit();

    bool m_bInit;               /* +0x24 the dictionary is open */
};

#endif
