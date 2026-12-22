/*
 * extmsg.h: XHSYExtMsg, the receiver of the dictionary query service: a
 * query for 现代汉语 (modernchi started with -EXT) opens the entry window on
 * the entry index.
 *
 * Reconstructed from the vendor binary. Member offsets are the vendor's;
 * names are ours.
 */
#ifndef EXTMSG_H
#define EXTMSG_H

#include <qobject.h>
#include "dictquery.h"
#include "xhsyglobal.h"

class XHSYDisplay;

class XHSYExtMsg : public QObject
{
    Q_OBJECT
public:
    XHSYExtMsg(QObject *parent = 0, const char *name = 0);
    ~XHSYExtMsg();

public slots:
    void procReceiveMessage(E_NM_DICTNAME &dict, UINT32 &index);

private:
    XHSYDisplay *m_pDisplay;        /* +0x24 made once */
};

#endif
