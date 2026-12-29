// NoahRTX: the types of libipmsg as the program uses them, its global variables and functions.
// Function and variable names are the vendor's, those of members and files are mostly ours.
#ifndef NOAHRTX_H
#define NOAHRTX_H

#include <qimage.h>
#include <qlist.h>
#include <qpixmap.h>
#include <qstring.h>
#include <qtextcodec.h>

#include <pthread.h>
#include <stdio.h>

#define GBK_QSTRING(s) QTextCodec::codecForName("GBK")->toUnicode(s)
#define GBK_CSTRING(s) QTextCodec::codecForName("GBK")->fromUnicode(s)

// Length of the buffers for commands and paths. 500 is the vendor's.
#ifdef __mips__
#define CMD_SIZE 500
#else
#define CMD_SIZE 8192
#endif

// These numbers go over the network: 32 bits on every machine
#ifdef __mips__
#define UI_ULONG unsigned long
#else
#define UI_ULONG unsigned int
#endif

// A message, a group or a file: the address of the device that made it and a number
struct UI_IdTag
{
    UI_ULONG host;
    UI_ULONG no;
};

struct UI_FileAttr
{
    char *name;
    int mtime;
    int size;
};

enum UI_UserState { UI_OnLine, UI_Leave, UI_Busy, UI_Hidden, UI_OffLine };

// The user's card, sent as it is (328 bytes); the texts are GBK
struct UI_UserInfo
{
    UI_ULONG id;                // address of the device
    UI_UserState state;
    int sex;                    // 0: male
    int head;                   // number of the picture
    int year;                   // birthday
    int month;
    int day;
    char name[20];
    char university[20];
    char interest[20];
    char remark[240];
};

enum UI_FileCmd                 // state of a file transfer that libipmsg reports
{
    UI_FileCancelSend,          // the sender does not want to send it
    UI_FileAccept,
    UI_FileReject,              // the receiver does not want it
    UI_FileError,
    UI_FileComplete,
    UI_FileProgress
};

enum { UI_CtrlCancelSend, UI_CtrlAccept, UI_CtrlReject };       // for UI_FileTransfCtrl

extern "C" {
int UI_InitUserInfoFuc(int (*func)(const UI_UserInfo *));
int UI_InitReciveMsgFuc(int (*func)(UI_ULONG, UI_IdTag, char *, int));
int UI_InitReceiveFileFuc(int (*func)(UI_ULONG, UI_IdTag, UI_IdTag, UI_FileAttr));
int UI_InitFileTransfFuc(int (*func)(UI_FileCmd, UI_IdTag, int));
int UI_InitDevice(UI_UserInfo *info);
int UI_DestroyDevice();
int UI_FreshUser(UI_UserInfo *info);
int UI_GetHostId(UI_ULONG *id);
int UI_UserInfoChange(UI_UserInfo *info);
int UI_SendMsg(UI_ULONG user, UI_IdTag qid, const char *msg, int len);
int UI_SendFile(UI_ULONG user, UI_IdTag qid, UI_IdTag fid, const char *path);
int UI_FileTransfCtrl(int cmd, UI_IdTag fid, const char *path);
#ifdef NOAH_HOST_PORT           // hostipmsg.cpp
int UI_Deliver();               // calls the functions for all that has arrived
int UI_GetNetwork(char *text);  // the network, as 192.168.1.0/24; 32 bytes
#endif
}

// What libipmsg's threads have received, until RTXManager::procDoing() takes it
struct T_Message
{
    unsigned long user;
    UI_IdTag qid;
    int len;
    char *text;
};

struct T_FileInfo
{
    unsigned long user;
    UI_IdTag qid;
    UI_IdTag fid;
    UI_FileAttr attr;
};

struct T_FileProgress
{
    UI_FileCmd cmd;
    UI_IdTag fid;
    int offset;
};

// A file that is sent or received
struct FileTransferNode
{
    enum State { Waiting = 1, Transferring, Error, Complete, OtherCancelled, SelfCancelled };

    UI_IdTag fid;
    QString file;
    long size;
    long done;
    bool send;
    int state;
    QString user;               // name of the other side
};

// A group of users; its creator is id.host
struct RTXGroup
{
    RTXGroup()
    {
        users.setAutoDelete(TRUE);
        users.clear();
    }
    RTXGroup(const RTXGroup &g)
    {
        users.setAutoDelete(TRUE);
        users.clear();
        id = g.id;
        name = g.name;
        QList<unsigned long> &list = (QList<unsigned long> &)g.users;
        for (int i = 0; i < list.count(); i++) {
            unsigned long *user = new unsigned long;
            *user = *list.at(i);
            users.append(user);
        }
    }
    ~RTXGroup() { users.clear(); }

    UI_IdTag id;
    QString name;
    QList<unsigned long> users;
};

// rtxuserinfo.cpp
void initUserInfo(UI_UserInfo &info);

// rtxmanager.cpp
extern pthread_mutex_t g_UI_Mutex;
extern pthread_mutex_t g_Doing_Mutex;
extern QList<UI_UserInfo> g_RecvUserInfoList;
extern QList<T_Message> g_MessageList;
extern QList<T_FileInfo> g_FileInfoList;

// filetransferdlg.cpp
extern QList<FileTransferNode> g_fileTransferList;
extern QList<T_FileProgress> g_progressList;
extern pthread_mutex_t g_fileTransferListMutex;
extern pthread_mutex_t g_progressMutex;

// rtxglobal.cpp
extern QString PICS_PATH;
extern QString FACE_PICS_PATH;
extern QString CONFIG_PATH;
extern QString CONFIG_NAME;
extern QString DEFAULT_DIR;
extern QString TEMP_DIR;
extern QString DATA_PATH;
extern QString SOUND_PATH;
extern QString BUTTON_STYLE;
extern QList<UI_UserInfo> g_FriendList;
extern UI_UserInfo g_selfInfo;
extern QString g_strFontName;
extern int g_iFontColor;
extern int g_iFontSize;
#ifdef NOAH_HOST_PORT
extern QString g_strNetwork;            // where the user agreed to send the card
#endif

bool CheckDiskFree(unsigned long size);
bool CheckDiskFree(const char *path);
int isExistsSDCard();
unsigned long GetDiskFreeSize(const char *path);
void initGlobalVar();
void createDefautDir();
QString FileSizeToStr(unsigned long size);
QString logicDiskFileName(QString &name);
void loadConfig();
void saveConfig();
void execIE(const char *path);
void execNEPlayer(const char *path);

// rtxloadpixmap.cpp
QPixmap rtxLoadPixmap(const QString &name);
QImage rtxLoadImage(const QString &name);

// rtxfacepanel.cpp
QImage rtxFaceImage(int head, int state = 0);

// rtxgrouppanel.cpp
bool StringToGroup(QString &s, RTXGroup *group);
bool GroupToString(QString &s, RTXGroup *group);

// rtxsoundwnd.cpp
extern int g_iMessageSound;
void playMessageSound();

// rtxfaceselector.cpp
QString FaceCodeToFile(QString &code);

// rtxloginset.cpp
extern int g_iDefaultState;

// rtxfontselector.cpp
int fontSizeToNum(QString name, int size);
QString fontNameENtoCN(QString name);

// A widget on a parent with a picture shows its part of the picture
#define PARENT_BACKGROUND(w, parent)                                    \
    if ((parent)->backgroundPixmap()) {                                 \
        (w)->setBackgroundOrigin(QWidget::ParentOrigin);                \
        (w)->setBackgroundPixmap(*(parent)->backgroundPixmap());        \
    }

#endif
