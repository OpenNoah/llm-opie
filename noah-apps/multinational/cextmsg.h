/*
 * cextmsg.h: CExtMsg, multinational's receiver of the dictionary query
 * service (DictQueryServer, DICT_MULTINATIONAL): opens the entry window for
 * an entry index of a data file.
 *
 * Reconstructed from the vendor binary. Member offsets are the vendor's
 * (sizeof 48); names are ours.
 */
#ifndef CEXTMSG_H
#define CEXTMSG_H

#include <qobject.h>
#include "dictquery.h"

class CExplainWnd;

class CExtMsg : public QObject
{
    Q_OBJECT
public:
    CExtMsg(QObject *parent = 0, const char *name = 0);
    ~CExtMsg();

public slots:
    void procReceiveMessage(const QString &word);
    void procReceiveMessage(E_NM_DICTNAME &dict, UINT32 &index);
    void procReceiveMessage(E_NM_DICTNAME &dict, UINT32 &index, const QString &path);

private:
    E_NM_DICTNAME m_dict;           /* +0x24 */
public:
    bool m_bUnused;                 /* +0x28 set by main, never read (vendor) */
private:
    CExplainWnd *m_pExplain;        /* +0x2c */
};

#endif
