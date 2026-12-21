/*
 * dictquery.h: the parts of libDictQueryClient and libDictQueryServer that
 * the dictionary apps use (the cross-dictionary query messages) and the
 * dictionary ids. DictQueryServer is libDictQueryServer's; the header lives
 * here because libDictQueryClient defines more of it. The libraries ship
 * without a header: the declarations follow their symbols, the parameter
 * and enumerator names are ours.
 */
#ifndef DICTQUERY_H
#define DICTQUERY_H

#include <qobject.h>
#include <qstring.h>

typedef unsigned int UINT32;

/* Dictionary ids (values as the vendor passes them). */
enum E_NM_DICTNAME {
    DICT_NEC = 3, DICT_HYDCD = 11, DICT_SOUCI = 56, DICT_HISTORY = 57,
    DICT_TRANSLATE = 59, DICT_SOUJU = 60                        /* names ours: 56 search all (souci),
                                                                   57 history, 59 translate,
                                                                   60 search sentences (souju) */
};

class DictQueryClient
{
public:
    static int Query(QString word, E_NM_DICTNAME dict);          /* nonzero: failure */
    static int AddWordToNewWord(unsigned short a, unsigned int index, E_NM_DICTNAME dict);
};

class DictQueryServer : public QObject
{
    Q_OBJECT
public:
    static DictQueryServer *Instance(E_NM_DICTNAME dict);
signals:
    void ReceiveMessage(E_NM_DICTNAME &, UINT32 &);
};

#endif
