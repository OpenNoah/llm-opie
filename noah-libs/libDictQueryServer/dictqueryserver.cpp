/*
 * dictqueryserver.cpp: libDictQueryServer (see dictqueryserver.h).
 */
#include "dictqueryserver.h"
#include <qcopchannel_qws.h>
#include <qdatastream.h>

DictQueryServer *DictQueryServer::m_pQueryServer = 0;

/* The id of the last server created (written, never read). */
static E_NM_DICTNAME s_dict = DICT_NONE;

/* Each case: the channel name, then the channel. */
#define CHANNEL(name) \
    channel += name; \
    m_channel = new QCopChannel(channel, this); \
    break

DictQueryServer::DictQueryServer(E_NM_DICTNAME dict)
    : QObject(0, 0), m_channel(0)
{
    QCString channel("NP1000/Dict_");

    switch (dict) {
    case DICT_CONCISECE: CHANNEL("concisece");
    case DICT_LONGMAN: CHANNEL("longman");
    case DICT_LMDD: CHANNEL("lmdd_dict");
    case DICT_NEC: CHANNEL("newecdic");
    case DICT_NEWSTANDARD: CHANNEL("newstandard");
    case DICT_ECDIC: CHANNEL("ecdic");
    case DICT_EEDIC: CHANNEL("eedic");
    case DICT_MODERNCHI: CHANNEL("modernchi");
    case DICT_IDIOM: CHANNEL("idiomdic");
    case DICT_CHIDIC: CHANNEL("chidic");
    case DICT_ANCIENTCHI: CHANNEL("ancientchi");
    case DICT_HYDCD: CHANNEL("cedict");
    case DICT_GRADE: CHANNEL("gradedic");
    case DICT_ABBREV: CHANNEL("abbrevdic");
    case DICT_CB_HEADWORD: CHANNEL("standingdic");
    case DICT_CLASSDIC: CHANNEL("classdic");
    case DICT_USERDIC: CHANNEL("userdic");
    case DICT_NEWWORD: CHANNEL("newword");
    case DICT_NEWTECH:
    case DICT_NEWTECH2: CHANNEL("newtech");
    case DICT_PRODIC: CHANNEL("prodic");
    case DICT_CARTON: CHANNEL("cartondic");
    case DICT_GRAPHIC: CHANNEL("graphicdic");
    case DICT_LONGMAN2: CHANNEL("longman");     /* written twice (layout) */
    case DICT_MULTINATIONAL: CHANNEL("multinational");
    case DICT_SOUCI: CHANNEL("searchall");
    case DICT_HISTORY: CHANNEL("lsjl");
    case DICT_TRANSLATE: CHANNEL("translate");
    case DICT_SOUJU: CHANNEL("WDJK");
    default:
        break;
    }
    s_dict = dict;
    /* Vendor quirk: also connects when no channel was created (unknown id). */
    connect(m_channel, SIGNAL(received(const QCString &, const QByteArray &)),
            this, SLOT(DealQueryMessage(const QCString &, const QByteArray &)));
}

DictQueryServer::~DictQueryServer()
{
    if (m_channel)
        delete m_channel;
    m_channel = 0;
    /* Vendor quirk: deletes the singleton (normally this object) before clearing
       the pointer, so deleting the instance would recurse. */
    if (m_pQueryServer)
        delete m_pQueryServer;
    m_pQueryServer = 0;
}

DictQueryServer *DictQueryServer::Instance(E_NM_DICTNAME dict)
{
    if (!m_pQueryServer)
        m_pQueryServer = new DictQueryServer(dict);
    return m_pQueryServer;
}

void DictQueryServer::DealQueryMessage(const QCString &msg, const QByteArray &data)
{
    QDataStream stream(data, IO_ReadOnly);

    if ("QueryWordMessage" == msg) {
        stream >> m_word;
        emit ReceiveMessage(m_word);
    } else if ("QueryWordIndexMessage" == msg) {
        stream >> m_dictId;
        stream >> m_index;
        m_dict = (E_NM_DICTNAME)m_dictId;
        emit ReceiveMessage(m_dict, m_index);
    } else if ("AddtoNewWordMessage" == msg) {
        stream >> m_flag;
        stream >> m_index;
        stream >> m_dictId;
        m_dict = (E_NM_DICTNAME)m_dictId;
        emit ReceiveMessage(m_flag, m_index, m_dict);
    } else if ("QueryOtherDictMessage" == msg) {
        stream >> m_dictId;
        stream >> m_index;
        stream >> m_text;
        m_dict = (E_NM_DICTNAME)m_dictId;
        emit ReceiveMessage(m_dict, m_index, m_text);
    }
}
