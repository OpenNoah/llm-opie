/*
 * transextmsg.cpp: TransExtMsg (see transextmsg.h).
 *
 * Reconstructed from the vendor binary.
 */
#include <iostream>
#include "transextmsg.h"
#include "translatemainwindow.h"
#include "dictqueryserver.h"

TransExtMsg::TransExtMsg(QObject *parent, const char *name)
    : QObject(parent, name)
{
    connect(DictQueryServer::Instance(DICT_TRANSLATE), SIGNAL(ReceiveMessage(const QString &)),
            this, SLOT(procReceiveMessage(const QString &)));
}

TransExtMsg::~TransExtMsg()
{
}

/* Vendor: every message opens a new window and nobody deletes it. */
void TransExtMsg::procReceiveMessage(const QString &text)
{
    TranslateMainWindow *w = new TranslateMainWindow(1, 0, "Translate", FALSE, Qt::WType_TopLevel, TRUE);
    w->query(text);
    w->showMaximized();
}
