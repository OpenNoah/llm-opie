/*
 * ksextmsg.h: KSExtMsg, the receiver of the other programs' queries
 * (libDictQueryServer, 诺亚词霸): it opens the result window (40 bytes).
 */
#ifndef KSEXTMSG_H
#define KSEXTMSG_H

#include <qobject.h>
#include <qstring.h>

class KSSearchDict;

class KSExtMsg : public QObject
{
    Q_OBJECT
public:
    KSExtMsg(QObject *parent = 0, const char *name = 0);
    ~KSExtMsg();

public slots:
    void procReceiveMessage(const QString &word);

private:
    KSSearchDict *m_searchDict;     /* +0x24 */
};

#endif
