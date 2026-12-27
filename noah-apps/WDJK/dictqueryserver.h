// The older header of libDictQueryServer WDJK was built with: it lacks the signal of QueryOtherDictMessage.
// The vendor ran moc on it for the program, so the program has the class's meta object, too.
// Comments on the members: ../../noah-libs/libDictQueryServer/dictqueryserver.h.
#ifndef DICTQUERYSERVER_H
#define DICTQUERYSERVER_H

#include "dictquery.h"
#include <qobject.h>
#include <qstring.h>
#include <qcstring.h>

class QCopChannel;

class DictQueryServer : public QObject
{
    Q_OBJECT
public:

    static DictQueryServer *Instance(E_NM_DICTNAME dict);
    DictQueryServer(E_NM_DICTNAME dict);
    ~DictQueryServer();

signals:
    void ReceiveMessage(const QString &word);
    void ReceiveMessage(E_NM_DICTNAME &dict, UINT32 &index);
    void ReceiveMessage(UINT16 &flag, UINT32 &index, E_NM_DICTNAME &dict);
private slots:
    void DealQueryMessage(const QCString &msg, const QByteArray &data);

private:
    QCopChannel *m_channel;
    QString m_word;
    UINT16 m_flag;
    UINT32 m_index;
    UINT16 m_dictId;
    QString m_text;
    E_NM_DICTNAME m_dict;

    static DictQueryServer *m_pQueryServer;
};

#endif
