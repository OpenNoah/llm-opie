// The queries that other programs send to WDJK.

#ifndef JZSXEXTMSG_H
#define JZSXEXTMSG_H

#include <qobject.h>
#include <qstring.h>

class WDJKTip;

class JZSXExtMsg : public QObject
{
    Q_OBJECT
public:
    JZSXExtMsg(QObject *parent = 0, const char *name = 0);
    ~JZSXExtMsg();
public slots:
    void procReceiveMessage(const QString &msg);
private:
    WDJKTip *m_tip;
};

#endif // JZSXEXTMSG_H
