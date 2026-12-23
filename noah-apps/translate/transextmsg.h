/*
 * transextmsg.h: TransExtMsg, the receiver of the dictionary query server's
 * messages: another application asks 双向翻译 to translate a text.
 *
 * Reconstructed from the vendor binary (sizeof 36).
 */
#ifndef TRANSEXTMSG_H
#define TRANSEXTMSG_H

#include <qobject.h>
#include <qstring.h>

class TransExtMsg : public QObject
{
    Q_OBJECT
public:
    TransExtMsg(QObject *parent = 0, const char *name = 0);
    ~TransExtMsg();

public slots:
    void procReceiveMessage(const QString &text);
};

#endif
