/*
 * listener.h: NKBListener, the receiver of the dictionary query service in
 * newstandard (新课标): opens the entry window on the queried entry.
 *
 * Reconstructed from the vendor binary. Member offsets are the vendor's
 * (sizeof 0x28); names are ours.
 */
#ifndef LISTENER_H
#define LISTENER_H

#include <qobject.h>
#include "dictquery.h"

class NKBDisplay;

class NKBListener : public QObject
{
    Q_OBJECT
public:
    NKBListener();
    ~NKBListener();

public slots:
    void procReceiveMessage(E_NM_DICTNAME &dict, UINT32 &index);
    void slot_closeDisplay();

private:
    NKBDisplay *m_pDisplay;         /* +0x24 not set by the constructor (vendor) */
};

#endif
