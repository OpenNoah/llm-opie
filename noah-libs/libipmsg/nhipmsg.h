/* nhipmsg.h: messages and files between devices in the local network (libipmsg.so). The commands are
 * those of the IP Messenger protocol; the packets have a head of their own. np1501/notes/60-system-programs.md
 *
 * Function and variable names are the vendor's, the names of types, members and files are ours. */
#ifndef NHIPMSG_H
#define NHIPMSG_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include <semaphore.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#ifdef __cplusplus
extern "C" {
#endif

#define NH_PORT         2423

/* The command is the low byte, the options are above it. */
#define NH_NOOP         0x00
#define NH_USERINFO     0x05
#define NH_SENDMSG      0x20
#define NH_RECVMSG      0x21
#define NH_GETFILEDATA  0x60
#define NH_RELEASEFILES 0x61
#define NH_FILEERROR    99
#define NH_FILESIZE     100
#define NH_MODE(c)      ((c) & 0xff)
#define NH_OPT(c)       ((c) & 0xffffff00)
#define NH_OPT_ANSWER   0x100000        /* an answer: do not answer it again */
#define NH_OPT_FILE     0x200000
#define NH_OPT_CHECK    0x400000        /* the receiver confirms the packet */

/* States of a file, also sent with each block */
#define FILE_READY      0
#define FILE_TRANSFER   1
#define FILE_CANCELLED  2
#define FILE_ERROR      3
#define FILE_COMPLETE   4

#define NH_TAGLEN       5
#define NH_HEADLEN      41
#define NH_PACKLEN      50
#define NH_BLOCKLEN     1444

/* These go over the network as they are: 32 bits on every machine. */
typedef unsigned int NH_U32;

typedef struct {
    NH_U32 id;          /* address of the sender */
    NH_U32 time;
} PackId;

typedef struct MsgNode {
    struct sockaddr_in peer;
    PackId id;
    PackId qid;         /* the application's number of the message */
    NH_U32 command;
    int state;          /* 1: the timer has seen it */
    int offset;
    int curlen;
    int length;
    char *data;
    int count;          /* ticks of the timer (0.5 s) */
    struct MsgNode *next;
} MsgNode;

typedef struct SubPacket {
    MsgNode *node;      /* the parts of one message, by offset */
    struct SubPacket *next;
} SubPacket;

typedef struct {        /* sent with NH_OPT_FILE */
    PackId id;
    char name[128];
    int size;
    int mtime;
    int unused;
} FileInfo;

typedef struct GsNode {
    int sock;
    PackId id;
    struct sockaddr_in peer;
    char *path;
    FileInfo file;
    int state;
    int transfcom;      /* FILE_CANCELLED: the user wants to stop */
    FILE *fp;
    int offset;
    struct GsNode *next;
} GsNode;

typedef struct {        /* 328 bytes, sent as it is */
    NH_U32 id;
    NH_U32 state;          /* 4: left */
    int image;
    char unknown[16];
    char number[20];
    char name[40];
    char text[240];
} UserInfo;

typedef struct User {
    struct sockaddr_in peer;
    struct User *next;
} User;

typedef struct {        /* watched by the timer: a read() that takes too long is ended */
    int reading;
    int count;
    int sock;
} ReadCount;

typedef struct {
    char *name;
    int mtime;
    int size;
} FileAttr;

typedef enum {          /* also sent with NH_RELEASEFILES */
    CANCELSEND_CMD,     /* do not send the file */
    ACCEPT_CMD,         /* receive it */
    REJECTACCEPT_CMD    /* do not receive it */
} FileCommand;

typedef void (*FileTransferFunc)(int state, PackId file, int offset);
typedef void (*ReceiveFileFunc)(NH_U32 user, PackId qid, PackId file, FileAttr attr);
typedef void (*ReceiveMsgFunc)(NH_U32 user, PackId qid, char *msg, int len);
typedef void (*UserInfoFunc)(UserInfo *info);

/* main.c */
int main(void);

/* nhipmsg.c */
int UI_InitFileTransfFuc(FileTransferFunc func);
int UI_InitReceiveFileFuc(ReceiveFileFunc func);
int UI_InitReciveMsgFuc(ReceiveMsgFunc func);
int UI_InitUserInfoFuc(UserInfoFunc func);
int UI_InitDevice(UserInfo *info);
int UI_DestroyDevice(void);
int UI_FreshUser(void);
int UI_GetHostId(NH_U32 *id);
int UI_UserInfoChange(UserInfo *info);
int UI_SendMsg(NH_U32 user, PackId qid, char *msg, int len);
int UI_SendFile(NH_U32 user, PackId qid, PackId file, char *path);
int UI_FileTransfCtrl(FileCommand command, PackId file, char *path);
int nhipmsgInitNet(void);
void *nhipmsgListenTcp(void *arg);
void *nhipmsgSndMsg(void *arg);
void *nhipmsgProcMsg(void *arg);
void *nhipmsgReceiveMsg(void *arg);

/* nhtransfer.c */
void *nh_sendFileData(void *arg);
int nh_loadFileSend(int sock);
void *nh_getFileData(void *arg);
void *nh_newgetFileData(void *arg);
int nh_sendMsgNode(MsgNode *node);
int nh_sendMsg(struct sockaddr_in *peer, PackId qid, char *msg, int len, NH_U32 command);
int nh_loadFileRecv(GsNode *cur);
int nh_fileTransfCtrl(FileCommand command, PackId file, char *path);
int nh_changeState(struct sockaddr_in *peer, NH_U32 command);
int nh_sendFile(struct sockaddr_in *peer, PackId qid, PackId file, char *path);
void *nhtimer_handler(void *arg);
void sigalarm_handler(int sig);


int u_insertUser(User **list, User *user);
int u_listUsers(User *list);
int u_destroyList(User **list);
int u_delUser(NH_U32 id, User **list);
int u_findUser(NH_U32 id, User *list, User *found);

/* nhcommon.c */
int code_convert(const char *to, const char *from, char *in, size_t inlen, char *out, size_t outlen);
int u2g(char *in, size_t inlen, char *out, size_t outlen);
int g2u(char *in, size_t inlen, char *out, size_t outlen);
int initGsnode(GsNode *node);
int msgCreate(MsgNode *node, char *buf, int offset, int *len);
int procSubPacket(MsgNode **node, MsgNode **whole);
int readn(int fd, void *buf, int n);
int writen(int fd, const void *buf, int n);
int getpacknoid(NH_U32 *id);
int msgParser(MsgNode *node, char *buf, int len);
int gethostsockaddr(NH_U32 *addr);
void printfhexdump(int len, char *data);
int printfmsgdata(MsgNode *node);
int initMsgNode(MsgNode *node, NH_U32 command);
void releaseLock(void *lock);

extern const int NETNUM;
extern const int g_headCount;
extern const char g_msgHead[6];
extern char *net_device[3];

extern int g_msgSock, g_tcpSock, g_InitNet;
extern char g_essgroup[20], g_esspassword[15];
extern char g_transcodeset[20], g_localcodeset[20];
extern pthread_t g_sendFile, g_receiveMsg, g_sendMsg, g_procMsg, g_listenTcp, g_timerP, g_recvFile;
extern NH_U32 g_hostaddr, g_allHosts, g_PackNoID;
extern User *g_pUserList;
extern int g_sendfilecount, g_recvfilecount;
extern MsgNode *g_pRecMsgList, *g_pSndMsgList, *g_pRecProcMsgList, *g_pSndProMsgList;
extern GsNode *g_pRecFileList, *g_pSndFileList;
extern SubPacket *g_pSubPacketList;
extern UserInfoFunc g_pUserInfo_Fuc;
extern ReceiveMsgFunc g_pReceiveMsg_Fuc;
extern ReceiveFileFunc g_pReceiveFile_Fuc;
extern FileTransferFunc g_pFileTransfer_Fuc;
extern struct sockaddr_in g_broadcastpeer;
extern UserInfo g_userInfo;
extern ReadCount g_sfReadnCount, g_rfReadnCount;
extern sem_t g_rcvMsgSem, g_sndMsgSem;
extern pthread_cond_t g_recvFcond, g_sendFcond;
extern pthread_mutex_t g_recFMutex, g_recFCmutex, g_packNoIdmutex, g_sfReadnCountmutex, g_sndProcMsgMutex,
    g_userInfoMutex, g_sndFCmutex, g_sndFMutex, g_rfReadnCountmutex, g_usrMutex, g_recMMutex, g_sndMMutex,
    g_recProcMsgMutex;

#ifdef __cplusplus
}
#endif

#endif
