/*
 * dmextmsg.h: DMExtMsg, cartondic's receiver of the dictionary query service
 * (DictQueryServer, DICT_CARTON): opens the entry window for a word or an
 * entry index.
 *
 * Reconstructed from the vendor binary. Member offsets are the vendor's
 * (sizeof 48); names are ours.
 */
#ifndef DMEXTMSG_H
#define DMEXTMSG_H

#include <qobject.h>
#include "dictquery.h"

class DMExplainWnd;

class DMExtMsg : public QObject
{
    Q_OBJECT
public:
    DMExtMsg(QObject *parent = 0, const char *name = 0);
    ~DMExtMsg();

public slots:
    void procReceiveMessage(const QString &word);
    void procReceiveMessage(E_NM_DICTNAME &dict, UINT32 &index);

private:
    E_NM_DICTNAME m_dict;           /* +0x24 DICT_CARTON */
    bool m_bUnused;                 /* +0x28 never read (vendor) */
    DMExplainWnd *m_pExplain;       /* +0x2c */
};

#endif
