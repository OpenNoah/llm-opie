/*
 * dictqueryserver.h: libDictQueryServer, the receiving side of the
 * cross-dictionary query messages. A dictionary app creates one server
 * (Instance) for its own id; the server listens on the QCop channel
 * NP1000/Dict_<name> and re-emits each message it understands as a
 * ReceiveMessage signal. Declarations from the library's symbols and moc data;
 * member names ours.
 */
#ifndef DICTQUERYSERVER_H
#define DICTQUERYSERVER_H

#include "../libDictQueryClient/dictquery.h"
#include <qobject.h>
#include <qstring.h>
#include <qcstring.h>

class QCopChannel;

class DictQueryServer : public QObject
{
    Q_OBJECT
public:
    /* The one server of the process (created for dict on the first call). */
    static DictQueryServer *Instance(E_NM_DICTNAME dict);
    DictQueryServer(E_NM_DICTNAME dict);
    ~DictQueryServer();

signals:
    void ReceiveMessage(const QString &word);                       /* QueryWordMessage */
    void ReceiveMessage(E_NM_DICTNAME &dict, UINT32 &index);        /* QueryWordIndexMessage */
    void ReceiveMessage(UINT16 &flag, UINT32 &index, E_NM_DICTNAME &dict); /* AddtoNewWordMessage */
    void ReceiveMessage(E_NM_DICTNAME &dict, UINT32 &index, const QString &text);
                                                                    /* QueryOtherDictMessage */
private slots:
    void DealQueryMessage(const QCString &msg, const QByteArray &data);

private:
    QCopChannel *m_channel;     /* +0x24 */
    QString m_word;             /* +0x28 */
    UINT16 m_flag;              /* +0x2c */
    UINT32 m_index;             /* +0x30 */
    UINT16 m_dictId;            /* +0x34 the id as sent */
    QString m_text;             /* +0x38 */
    E_NM_DICTNAME m_dict;       /* +0x3c */

    static DictQueryServer *m_pQueryServer;
};

#endif
