/*
 * extmsg.h: OXExtMsg, oxforddict's receiver of the dictionary query
 * service (DictQueryServer): a query by entry index opens the dictionary
 * and the entry window, a query by word looks the word up.
 *
 * Reconstructed from the vendor binary. Member offsets are the vendor's
 * (sizeof 48); names are ours.
 */
#ifndef EXTMSG_H
#define EXTMSG_H

#include <qobject.h>
#include "dictquery.h"
#include "oxglobal.h"

class QTimer;
class OXDisplay;

class OXExtMsg : public QObject
{
    Q_OBJECT
public:
    OXExtMsg(QObject *parent = 0, const char *name = 0);
    ~OXExtMsg();
    void restartTimer();

public slots:
    void procReceiveMessage(const QString &word);
    /* The signal has no file argument: connect() fails at run time
       (vendor). */
    void procReceiveMessage(E_NM_DICTNAME &dict, UINT32 &index, const QString file);
    void procTimeout();

private:
    bool m_bUnused;                 /* +0x24 FALSE, never read (vendor) */
    QTimer *m_pTimer;               /* +0x28 never started (vendor) */
    OXDisplay *m_pDisplay;          /* +0x2c a new one per query, never deleted (vendor) */
};

#endif
