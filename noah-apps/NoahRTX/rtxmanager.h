// RTXManager: between libipmsg and the windows. libipmsg calls the static functions from its own
// threads; they put what they get into lists, and a timer in the GUI thread emits the signals.
//
// The first four characters of a message are its kind:
//   1001 text   2001 a group and its members   2002 leaves the group   3001 heartbeat (never sent)
#ifndef RTXMANAGER_H
#define RTXMANAGER_H

#include <qobject.h>
#include <qtimer.h>

#include "noahrtx.h"

class RTXManager : public QObject
{
    Q_OBJECT
public:
    RTXManager(QObject *parent = 0, const char *name = 0);
    ~RTXManager();

    static RTXManager *Instance(QWidget *parent = 0);

public slots:
    int sendMSG(unsigned long user, UI_IdTag qid, QString text);
    int sendGroupInfo(RTXGroup &group);
    int exitGroup(int user, RTXGroup &group);
    int sendHeartMSG(unsigned long user);

signals:
    void SIG_RecvLinkMan(const UI_UserInfo &info);
    void SIG_RecvMSG(unsigned long user, UI_IdTag qid, QString text);
    void SIG_ExitGroup(unsigned long user, UI_IdTag qid);
    void SIG_RecvGroup(QString text);
    void SIG_Receivefile(unsigned long user, UI_IdTag qid, UI_IdTag fid, UI_FileAttr attr);
    void SIG_FileTransfer(UI_FileCmd cmd, UI_IdTag fid, int offset);
    void SIG_RecvHeartMSG(unsigned long user);

private slots:
    void procDoing();

private:
    void init();
    void setParentWidget(QWidget *parent);

    static int procRecvLinkMan(const UI_UserInfo *info);
    static int procRecvMSG(UI_ULONG user, UI_IdTag qid, char *text, int len);
    static int procReceivefile(UI_ULONG user, UI_IdTag qid, UI_IdTag fid, UI_FileAttr attr);
    static int procFileTransfer(UI_FileCmd cmd, UI_IdTag fid, int offset);

    QWidget *m_parent;
    QTimer *m_timer;
};

#endif
