#include "nk2pub.h"
#include "rtxmanager.h"

#include <string.h>

pthread_mutex_t g_UI_Mutex;
pthread_mutex_t g_Doing_Mutex;
QList<UI_UserInfo> g_RecvUserInfoList;
QList<T_Message> g_MessageList;
QList<T_FileInfo> g_FileInfoList;

static RTXManager *s_instance = 0;

#define TRACE_FUNC printf(">>>>^@^<<<<%s\n", __PRETTY_FUNCTION__)

// At the end of the program
class RTXManagerFree
{
public:
    ~RTXManagerFree()
    {
        if (s_instance) {
            delete s_instance;
            s_instance = 0;
        }
        g_RecvUserInfoList.clear();
        for (int i = 0; i < g_MessageList.count(); i++) {
            T_Message *msg = g_MessageList.at(i);
            if (msg && msg->text)
                delete[] msg->text;
        }
        g_MessageList.clear();
        for (int i = 0; i < g_FileInfoList.count(); i++) {
            T_FileInfo *file = g_FileInfoList.at(i);
            if (file && file->attr.name)
                delete[] file->attr.name;
        }
        g_FileInfoList.clear();
    }
};

static RTXManagerFree s_free;

RTXManager::RTXManager(QObject *parent, const char *name)
    : QObject(parent, name)
{
    init();
}

RTXManager::~RTXManager()
{
    UI_DestroyDevice();
}

RTXManager *RTXManager::Instance(QWidget *parent)
{
    if (!s_instance) {
        s_instance = new RTXManager;
        s_instance->setParentWidget(parent);
    }
    return s_instance;
}

void RTXManager::init()
{
    g_RecvUserInfoList.setAutoDelete(TRUE);
    g_MessageList.setAutoDelete(TRUE);
    g_FileInfoList.setAutoDelete(TRUE);
    m_parent = 0;
    int ret = UI_InitUserInfoFuc(procRecvLinkMan);
    if (ret != 0)
        printf("ERROR: UI_InitUserInfoFuc: %d\n", ret);
    ret = UI_InitReciveMsgFuc(procRecvMSG);
    if (ret != 0)
        printf("ERROR: UI_InitReciveMsgFuc: %d\n", ret);
    ret = UI_InitReceiveFileFuc(procReceivefile);
    if (ret != 0)
        printf("ERROR: UI_InitReceiveFileFuc: %d\n", ret);
    ret = UI_InitFileTransfFuc(procFileTransfer);
    if (ret != 0)
        printf("ERROR: UI_InitFileTransfFuc: %d\n", ret);
    m_timer = new QTimer(this);
    connect(m_timer, SIGNAL(timeout()), this, SLOT(procDoing()));
    m_timer->start(200);
}

void RTXManager::setParentWidget(QWidget *parent)
{
    m_parent = parent;
}

#ifdef NOAH_HOST_PORT
#include <qregexp.h>
// Names from the network are shown in rich text. GBK: none of these is a second byte.
static void cleanTags(char *s)
{
    for (; *s; s++) {
        if (*s == '<' || *s == '>' || *s == '&')
            *s = ' ';
    }
}

// A message is <font color="#..." size="." face="...">text</font>. The vendor shows everything
// that comes, also pictures of any file.
static QString cleanMessage(QString text)
{
    QString font;
    if (text.left(6) == "<font ") {
        const int end = text.find('>');
        if (end != -1) {
            const QString tag = text.left(end);
            text = text.mid(end + 1);
            const char *const forms[] = { "color=\"#[0-9A-Fa-f]*\"", "size=\"[0-9]*\"", "face=\"[-0-9A-Za-z_ ]*\"" };
            for (int i = 0; i < 3; i++) {
                int len;
                const int pos = QRegExp(forms[i]).match(tag, 0, &len);
                if (pos != -1 && len < 60)
                    font += " " + tag.mid(pos, len);
            }
        }
    }
    if (text.right(7) == "</font>")
        text.truncate(text.length() - 7);
    text.replace(QRegExp("<"), "&lt;");
    text.replace(QRegExp(">"), "&gt;");
    return "<font" + font + ">" + text + "</font>";
}
#endif

int RTXManager::procRecvLinkMan(const UI_UserInfo *info)
{
    TRACE_FUNC;
    pthread_mutex_lock(&g_Doing_Mutex);
    if (s_instance) {
        UI_UserInfo *user = new UI_UserInfo;
        *user = *info;
#ifdef NOAH_HOST_PORT
        cleanTags(user->name);
        cleanTags(user->university);
        cleanTags(user->interest);
        cleanTags(user->remark);
#endif
        g_RecvUserInfoList.append(user);
    }
    pthread_mutex_unlock(&g_Doing_Mutex);
    return 0;
}

int RTXManager::procRecvMSG(UI_ULONG user, UI_IdTag qid, char *text, int len)
{
    TRACE_FUNC;
    pthread_mutex_lock(&g_Doing_Mutex);
    if (s_instance) {
        T_Message *msg = new T_Message;
        msg->user = user;
        msg->qid = qid;
        msg->len = len;
        // Vendor bug: strcpy() needs a byte more than len, or many more when the packet has
        // no 0 at the end.
#ifdef __mips__
        msg->text = new char[len];
        strcpy(msg->text, text);
#else
        msg->text = new char[len + 1];
        memcpy(msg->text, text, len);
        msg->text[len] = 0;
#endif
        g_MessageList.append(msg);
    }
    pthread_mutex_unlock(&g_Doing_Mutex);
    return 0;
}

int RTXManager::procReceivefile(UI_ULONG user, UI_IdTag qid, UI_IdTag fid, UI_FileAttr attr)
{
    TRACE_FUNC;
    pthread_mutex_lock(&g_Doing_Mutex);
    if (s_instance) {
        T_FileInfo *file = new T_FileInfo;
        file->user = user;
        file->qid = qid;
        file->fid = fid;
        file->attr.mtime = attr.mtime;
        file->attr.size = attr.size;
        file->attr.name = new char[strlen(attr.name) + 1];
        strcpy(file->attr.name, attr.name);
        file->attr.name[strlen(attr.name)] = 0;
        g_FileInfoList.append(file);
    }
    pthread_mutex_unlock(&g_Doing_Mutex);
    return 0;
}

int RTXManager::procFileTransfer(UI_FileCmd cmd, UI_IdTag fid, int offset)
{
    if (s_instance)
        emit s_instance->SIG_FileTransfer(cmd, fid, offset);
    return 0;
}

void RTXManager::procDoing()
{
    if (pthread_mutex_trylock(&g_UI_Mutex) != 0)
        return;
#ifdef NOAH_HOST_PORT           // the four functions above are called here, not from another thread
    UI_Deliver();
#endif
    if (pthread_mutex_trylock(&g_Doing_Mutex) == 0) {
        for (int i = 0; i < g_RecvUserInfoList.count(); i++) {
            UI_UserInfo *info = g_RecvUserInfoList.at(i);
            if (info && info->id != g_selfInfo.id)
                emit s_instance->SIG_RecvLinkMan(*info);
        }
        g_RecvUserInfoList.clear();
        for (int i = 0; i < g_MessageList.count(); i++) {
            T_Message *msg = g_MessageList.at(i);
            if (!msg)
                continue;
            char *p = msg->text;
            if (p[0] == '1' && p[1] == '0' && p[2] == '0'
                && p[3] == '1') {
                QString text = GBK_QSTRING(p + 4);
#ifdef NOAH_HOST_PORT
                text = cleanMessage(text);
#endif
                emit s_instance->SIG_RecvMSG(msg->user, msg->qid, text);
            } else if (p[0] == '2' && p[1] == '0' && p[2] == '0'
                       && p[3] == '1') {
#ifdef NOAH_HOST_PORT
                cleanTags(p);
#endif
                QString text = GBK_QSTRING(p + 4);
                emit s_instance->SIG_RecvGroup(text);
            } else if (p[0] == '2' && p[1] == '0' && p[2] == '0'
                       && p[3] == '2') {
                emit s_instance->SIG_ExitGroup(msg->user, msg->qid);
            } else if (p[0] == '3' && p[1] == '0' && p[2] == '0'
                       && p[3] == '1') {
                emit s_instance->SIG_RecvHeartMSG(msg->user);
            }
            if (msg->text)
                delete[] msg->text;
        }
        g_MessageList.clear();
        for (int i = 0; i < g_FileInfoList.count(); i++) {
            T_FileInfo *file = g_FileInfoList.at(i);
            if (file) {
                emit s_instance->SIG_Receivefile(file->user, file->qid, file->fid, file->attr);
                if (file->attr.name)
                    delete[] file->attr.name;
            }
        }
        g_FileInfoList.clear();
        pthread_mutex_unlock(&g_Doing_Mutex);
    }
    pthread_mutex_unlock(&g_UI_Mutex);
}

int RTXManager::sendMSG(unsigned long user, UI_IdTag qid, QString text)
{
    QCString msg = GBK_CSTRING("1001" + text);
    const char *p = msg.data();
    int ret = UI_SendMsg(user, qid, p, strlen(p));
    if (ret != 0)
        printf("Error: send message return %d\n", ret);
    return ret;
}

// Nothing calls it: the others check for a heartbeat that nobody sends.
int RTXManager::sendHeartMSG(unsigned long user)
{
    QCString msg = GBK_CSTRING("3001");
    const char *p = msg.data();
    UI_IdTag qid;
    qid.host = 0;
    qid.no = 0;
    int ret = UI_SendMsg(user, qid, p, strlen(p));
    if (ret != 0)
        printf("Error: send message return %d\n", ret);
    return ret;
}

int RTXManager::sendGroupInfo(RTXGroup &group)
{
    QString text;
    GroupToString(text, &group);
    QCString msg = GBK_CSTRING("2001" + text);
    const char *p = msg.data();
    for (int i = 0; i < group.users.count(); i++) {
        unsigned long member = *group.users.at(i);
        if (member != g_selfInfo.id) {
            int ret = UI_SendMsg(member, group.id, p, strlen(p));
            if (ret != 0)
                printf("Error: send group info to %lu failed, return %d\n", *group.users.at(i), ret);
        }
    }
    return 0;
}

int RTXManager::exitGroup(int user, RTXGroup &group)
{
    QString text = QString::number(user);
    QCString msg = GBK_CSTRING("2002" + text);
    const char *p = msg.data();
    for (int i = 0; i < group.users.count(); i++) {
        unsigned long member = *group.users.at(i);
        if (member != g_selfInfo.id) {
            int ret = UI_SendMsg(member, group.id, p, strlen(p));
            if (ret != 0)
                printf("Error: send group info to %lu failed, return %d\n", *group.users.at(i), ret);
        }
    }
    return 0;
}
