/* nhipmsg.c: the interface for the application (UI_...), the threads for messages and the sockets.
 *
 * RE: the name and the password of the devices' own network are not in this source; vendorkeys.h takes them
 * from the firmware. */
#include <langinfo.h>
#include <locale.h>
#include <unistd.h>
#include "nhipmsg.h"
#include "vendorkeys.h"
#include "../libnoah_net_manager/noah_net_manager.h"

int g_msgSock = -1;
int g_tcpSock = -1;
int g_InitNet = 1;
char g_essgroup[20] = IPMSG_ESSGROUP;
char g_esspassword[15] = IPMSG_ESSPASSWORD;

pthread_t g_sendFile;
pthread_t g_receiveMsg;
pthread_t g_sendMsg;
pthread_t g_procMsg;
pthread_t g_listenTcp;
pthread_t g_timerP;
pthread_t g_recvFile;
NH_U32 g_hostaddr;
struct sockaddr_in g_broadcastpeer;
UserInfo g_userInfo;
ReadCount g_sfReadnCount, g_rfReadnCount;
sem_t g_rcvMsgSem, g_sndMsgSem;
pthread_cond_t g_recvFcond, g_sendFcond;
pthread_mutex_t g_recFMutex, g_recFCmutex, g_packNoIdmutex, g_sfReadnCountmutex, g_sndProcMsgMutex, g_userInfoMutex,
    g_sndFCmutex, g_sndFMutex, g_rfReadnCountmutex, g_usrMutex, g_recMMutex, g_sndMMutex, g_recProcMsgMutex;

int UI_InitFileTransfFuc(FileTransferFunc func)
{
    if (func == NULL)
        return -1;
    if (g_pFileTransfer_Fuc != NULL)
        printf("redeine g_pFileTransfer_Fuc \n");
    else
        g_pFileTransfer_Fuc = func;
    return 0;
}

int UI_InitReceiveFileFuc(ReceiveFileFunc func)
{
    if (func == NULL)
        return -1;
    if (g_pReceiveFile_Fuc != NULL)
        printf("redeine g_pRecivefile_fuc \n");
    else
        g_pReceiveFile_Fuc = func;
    return 0;
}

int UI_InitReciveMsgFuc(ReceiveMsgFunc func)
{
    if (func == NULL)
        return -1;
    if (g_pReceiveMsg_Fuc != NULL)
        printf("redefine g_pReceiveMsg_Fuc \n");
    else
        g_pReceiveMsg_Fuc = func;
    return 0;
}

int UI_InitUserInfoFuc(UserInfoFunc func)
{
    if (func == NULL)
        return -1;
    if (g_pUserInfo_Fuc != NULL) {
        g_pUserInfo_Fuc = func;     /* RE: only this one is replaced */
        printf("redefine g_pUserInfo_Fuc\n");
    } else
        g_pUserInfo_Fuc = func;
    return 0;
}

/* Forgets all users and asks who is there. */
int UI_FreshUser(void)
{
    pthread_mutex_lock(&g_usrMutex);
    u_destroyList(&g_pUserList);
    pthread_mutex_unlock(&g_usrMutex);
    nh_changeState(&g_broadcastpeer, NH_USERINFO);
    return 0;
}

/* vendor: the packet "left" has 50 ms before the threads are cancelled, also if they hold a mutex;
 *         g_pSndMsgList and the lists of files keep pointers to freed memory (g_pRecMsgList is cleared twice);
 *         the sockets stay open and g_InitNet stays 0. */
int UI_DestroyDevice(void)
{
    MsgNode *msg, *nextmsg;
    GsNode *file, *nextfile;
    SubPacket *sub, *nextsub;

    printf("access UI_DestroyDevice\n");
    if (g_InitNet != 0) {
        printf("destroy success init net fail destroy\n");
        return 0;
    }
    pthread_mutex_lock(&g_userInfoMutex);
    g_userInfo.state = 4;
    pthread_mutex_unlock(&g_userInfoMutex);
    nh_changeState(&g_broadcastpeer, NH_USERINFO);
    usleep(50000);

    pthread_cancel(g_timerP);
    pthread_cancel(g_receiveMsg);
    pthread_cancel(g_listenTcp);
    pthread_cancel(g_procMsg);
    pthread_cancel(g_sendMsg);
    pthread_cancel(g_sendFile);
    pthread_cancel(g_recvFile);
    pthread_join(g_receiveMsg, NULL);
    pthread_join(g_listenTcp, NULL);
    pthread_join(g_procMsg, NULL);
    pthread_join(g_sendMsg, NULL);
    pthread_join(g_sendFile, NULL);
    pthread_join(g_recvFile, NULL);
    pthread_join(g_timerP, NULL);

    pthread_mutex_destroy(&g_sfReadnCountmutex);
    pthread_mutex_destroy(&g_rfReadnCountmutex);
    pthread_mutex_destroy(&g_sndFCmutex);
    pthread_mutex_destroy(&g_recFCmutex);
    pthread_mutex_destroy(&g_sndFMutex);
    pthread_mutex_destroy(&g_recFMutex);
    pthread_mutex_destroy(&g_sndMMutex);
    pthread_mutex_destroy(&g_recMMutex);
    pthread_mutex_destroy(&g_usrMutex);
    pthread_mutex_destroy(&g_userInfoMutex);
    pthread_mutex_destroy(&g_sndProcMsgMutex);
    pthread_mutex_destroy(&g_recProcMsgMutex);
    sem_destroy(&g_sndMsgSem);
    sem_destroy(&g_rcvMsgSem);
    pthread_cond_destroy(&g_sendFcond);
    pthread_cond_destroy(&g_recvFcond);

    u_destroyList(&g_pUserList);
    for (msg = g_pRecMsgList; msg != NULL; msg = nextmsg) {
        nextmsg = msg->next;
        if (msg->data != NULL)
            free(msg->data);
        free(msg);
    }
    g_pRecMsgList = NULL;
    for (msg = g_pSndMsgList; msg != NULL; msg = nextmsg) {
        nextmsg = msg->next;
        if (msg->data != NULL)
            free(msg->data);
        free(msg);
    }
    g_pRecMsgList = NULL;
    for (msg = g_pSndProMsgList; msg != NULL; msg = nextmsg) {
        nextmsg = msg->next;
        if (msg->data != NULL)
            free(msg->data);
        free(msg);
    }
    g_pSndProMsgList = NULL;
    for (msg = g_pRecProcMsgList; msg != NULL; msg = nextmsg) {
        nextmsg = msg->next;
        if (msg->data != NULL)
            free(msg->data);
        free(msg);
    }
    g_pRecProcMsgList = NULL;
    for (file = g_pSndFileList; file != NULL; file = nextfile) {
        nextfile = file->next;
        if (file->path != NULL) {
            free(file->path);
            file->path = NULL;
        }
        free(file);
    }
    for (file = g_pRecFileList; file != NULL; file = nextfile) {
        nextfile = file->next;
        if (file->path != NULL) {
            free(file->path);
            file->path = NULL;
        }
        free(file);
    }
    for (sub = g_pSubPacketList; sub != NULL; sub = nextsub) {
        nextsub = sub->next;
        free(sub);
    }
    g_pSubPacketList = NULL;
    printf("destroy success\n");
    return 0;
}

int UI_GetHostId(NH_U32 *id)
{
    return gethostsockaddr(id);
}

int UI_FileTransfCtrl(FileCommand command, PackId file, char *path)
{
    return nh_fileTransfCtrl(command, file, path);
}

int UI_SendFile(NH_U32 user, PackId qid, PackId file, char *path)
{
    User found;
    int ret;

    pthread_mutex_lock(&g_usrMutex);
    ret = u_findUser(user, g_pUserList, &found);
    pthread_mutex_unlock(&g_usrMutex);
    if (ret != 0) {
        printf("do not find iduser\n");
        return 1;
    }
    return nh_sendFile(&found.peer, qid, file, path);
}

int UI_SendMsg(NH_U32 user, PackId qid, char *msg, int len)
{
    User found;
    int ret;

    pthread_mutex_lock(&g_usrMutex);
    ret = u_findUser(user, g_pUserList, &found);
    pthread_mutex_unlock(&g_usrMutex);
    if (ret != 0)
        return 1;
    return nh_sendMsg(&found.peer, qid, msg, len, NH_SENDMSG | NH_OPT_CHECK);
}

int UI_UserInfoChange(UserInfo *info)
{
    pthread_mutex_lock(&g_userInfoMutex);
    memcpy(&g_userInfo, info, sizeof(UserInfo));
    g_userInfo.id = g_hostaddr;
    pthread_mutex_unlock(&g_userInfoMutex);
    nh_changeState(&g_broadcastpeer, NH_USERINFO);
    return 0;
}

/* Thread: another device fetches a file. */
void *nhipmsgListenTcp(void *arg)
{
    int sock;

    while (1) {
        sock = accept(g_tcpSock, NULL, NULL);
        if (sock < 0) {
            printf("Tcp accept error.\n");
            continue;
        }
        printf("Tcp listen  accept >=0 \n");
        if (nh_loadFileSend(sock) == 0) {
            pthread_cleanup_push(releaseLock, &g_sndFCmutex);
            pthread_mutex_lock(&g_sndFCmutex);
            g_sendfilecount++;
            printf("increase file send count is %d\n", g_sendfilecount);
            if (g_sendfilecount > 0)
                pthread_cond_signal(&g_sendFcond);
            pthread_mutex_unlock(&g_sndFCmutex);
            pthread_cleanup_pop(0);
        }
    }
    return NULL;
}

/* Thread: sends the messages of g_pSndMsgList. */
void *nhipmsgSndMsg(void *arg)
{
    MsgNode *node, *p;

    while (1) {
        sem_wait(&g_sndMsgSem);
        printf("have a msg send\n");
        /* vendor: unlock where a lock is meant; g_pSndProMsgList is changed below without the mutex */
#ifdef __mips__
        pthread_mutex_unlock(&g_sndProcMsgMutex);
#else
        pthread_mutex_lock(&g_sndProcMsgMutex);
#endif
        pthread_mutex_lock(&g_sndMMutex);
        node = g_pSndMsgList;
        if (node != NULL) {
            g_pSndMsgList = node->next;
            pthread_mutex_unlock(&g_sndMMutex);
            nh_sendMsgNode(node);
            if (node->command & NH_OPT_CHECK) {
                node->state = 0;
                node->next = NULL;
                if (g_pSndProMsgList == NULL)
                    g_pSndProMsgList = node;
                else {
                    p = g_pSndProMsgList;
                    while (p->next != NULL)
                        p = p->next;
                    p->next = node;
                }
            } else {
                free(node->data);
                free(node);
            }
        } else
            pthread_mutex_unlock(&g_sndMMutex);
        pthread_mutex_unlock(&g_sndProcMsgMutex);
    }
    return NULL;
}

/* Thread: works on the messages of g_pRecMsgList.
 * vendor: g_pRecMsgList is used before the test for NULL, and the node is tested twice; the lengths and commands of
 *         the other side are trusted (the data may be shorter than a UserInfo or FileInfo);
 *         after "left" for an unknown sender id the state of the new user stays 4. */
void *nhipmsgProcMsg(void *arg)
{
    MsgNode *msgnode, *subnode, *p, *pre;
    FileCommand relcommand;
    PackId packid;
    FileAttr attr;
    char *fname;
    struct sockaddr_in srcpeer;
    char answer[20];
    NH_U32 command, opt;
    GsNode *curfile, *file, *prefile;
    UserInfo *userinfo;
    User *user;
    int ret, len;

    while (1) {
        msgnode = NULL;
        sem_wait(&g_rcvMsgSem);
        printf("have a msg process\n");
        pthread_mutex_lock(&g_recMMutex);
        msgnode = g_pRecMsgList;
#ifdef __mips__
        g_pRecMsgList = msgnode->next;
#else
        if (msgnode != NULL)
            g_pRecMsgList = msgnode->next;
#endif
        pthread_mutex_unlock(&g_recMMutex);
        if (msgnode == NULL) {
            printf("error g_pRecMsgList is nULL\n");
            continue;
        }
        printf("msgnode is :\n");
        printf("data is offset, curmsgnode, len : %d, %d, %d\n", msgnode->offset, msgnode->curlen, msgnode->length);
        if (msgnode == NULL)
            continue;
        if (msgnode->curlen != msgnode->length) {
            printf("proc subnode is \n");
            subnode = NULL;
            procSubPacket(&msgnode, &subnode);
            if (subnode == NULL)
                continue;
            msgnode = subnode;
        }

        srcpeer = msgnode->peer;
        command = msgnode->command;
        opt = NH_OPT(command);
        if (opt & NH_OPT_CHECK) {
            memset(answer, 0, sizeof(answer));
            memcpy(answer, &msgnode->id, 8);
            nh_sendMsg(&srcpeer, msgnode->qid, answer, sizeof(answer), NH_RECVMSG);
            /* Sent again because the answer was lost? */
            pthread_mutex_lock(&g_recProcMsgMutex);
            p = g_pRecProcMsgList;
            while (p != NULL) {
                if (p->id.id == msgnode->id.id && p->id.time == msgnode->id.time)
                    break;
                p = p->next;
            }
            if (p != NULL) {
                free(msgnode->data);
                free(msgnode);
                pthread_mutex_unlock(&g_recProcMsgMutex);
                continue;
            }
            pthread_mutex_unlock(&g_recProcMsgMutex);
        }

        switch (NH_MODE(command)) {
        case NH_NOOP:
            break;
        case NH_USERINFO:
            userinfo = (UserInfo *)malloc(sizeof(UserInfo));
            memset(userinfo, 0, sizeof(UserInfo));
            memcpy(userinfo, msgnode->data, sizeof(UserInfo));
            printf("userinfo id srcpeer id is %lu, %u\n", (unsigned long)userinfo->id, srcpeer.sin_addr.s_addr);
            switch (userinfo->state) {
            case 0:
            case 1:
            case 2:
            case 3:
                if (userinfo->id != srcpeer.sin_addr.s_addr) {
                    printf("userinfo->id != srcpeer.sin_addr.s_addr1\n");
                    pthread_mutex_lock(&g_usrMutex);
                    ret = u_findUser(userinfo->id, g_pUserList, NULL);
                    pthread_mutex_unlock(&g_usrMutex);
                    if (ret == 0) {
                        pthread_mutex_lock(&g_usrMutex);
                        u_delUser(userinfo->id, &g_pUserList);
                        pthread_mutex_unlock(&g_usrMutex);
                        userinfo->state = 4;
                        if (g_pUserInfo_Fuc != NULL)
                            g_pUserInfo_Fuc(userinfo);
                    }
                }
                pthread_mutex_lock(&g_usrMutex);
                ret = u_findUser(srcpeer.sin_addr.s_addr, g_pUserList, NULL);
                pthread_mutex_unlock(&g_usrMutex);
                if (ret == 1) {
                    user = (User *)malloc(sizeof(User));
                    memcpy(&user->peer, &srcpeer, sizeof(srcpeer));
                    user->next = NULL;
                    pthread_mutex_lock(&g_usrMutex);
                    ret = u_insertUser(&g_pUserList, user);
                    pthread_mutex_unlock(&g_usrMutex);
                    if (ret == 1) {
                        free(user);
                        printf("insert new user fail\n");
                    }
                }
                userinfo->id = srcpeer.sin_addr.s_addr;
                if (g_pUserInfo_Fuc != NULL)
                    g_pUserInfo_Fuc(userinfo);
                if (!(opt & NH_OPT_ANSWER))
                    nh_changeState(&srcpeer, NH_USERINFO | NH_OPT_CHECK | NH_OPT_ANSWER);
                break;
            case 4:
                if (userinfo->id != srcpeer.sin_addr.s_addr) {
                    printf("userinfo->id != srcpeer.sin_addr.s_addr2\n");
                    pthread_mutex_lock(&g_usrMutex);
                    ret = u_findUser(userinfo->id, g_pUserList, NULL);
                    pthread_mutex_unlock(&g_usrMutex);
                    if (ret == 0) {
                        pthread_mutex_lock(&g_usrMutex);
                        u_delUser(userinfo->id, &g_pUserList);
                        pthread_mutex_unlock(&g_usrMutex);
                        userinfo->state = 4;
                        if (g_pUserInfo_Fuc != NULL)
                            g_pUserInfo_Fuc(userinfo);
                    }
                }
                pthread_mutex_lock(&g_usrMutex);
                ret = u_findUser(srcpeer.sin_addr.s_addr, g_pUserList, NULL);
                pthread_mutex_unlock(&g_usrMutex);
                if (ret == 0) {
                    pthread_mutex_lock(&g_usrMutex);
                    u_delUser(srcpeer.sin_addr.s_addr, &g_pUserList);
                    pthread_mutex_unlock(&g_usrMutex);
                    userinfo->state = 4;
                    if (g_pUserInfo_Fuc != NULL)
                        g_pUserInfo_Fuc(userinfo);
                }
                break;
            default:
                printf("have no this user state %d\n", userinfo->state);
                break;
            }
            free(userinfo);
            break;
        case NH_SENDMSG:
            pthread_mutex_lock(&g_usrMutex);
            ret = u_findUser(srcpeer.sin_addr.s_addr, g_pUserList, NULL);
            pthread_mutex_unlock(&g_usrMutex);
            if (ret == 1) {
                printf("IPMSG_SENDMSG srcpeer id , %u\n", srcpeer.sin_addr.s_addr);
                pthread_mutex_lock(&g_usrMutex);
                u_listUsers(g_pUserList);
                pthread_mutex_unlock(&g_usrMutex);
                user = (User *)malloc(sizeof(User));
                memcpy(&user->peer, &srcpeer, sizeof(srcpeer));
                user->next = NULL;
                pthread_mutex_lock(&g_usrMutex);
                ret = u_insertUser(&g_pUserList, user);
                pthread_mutex_unlock(&g_usrMutex);
                if (ret == 1) {
                    free(user);
                    printf("insert new user fail\n");
                }
                userinfo = (UserInfo *)malloc(sizeof(UserInfo));
                memset(userinfo, 0, sizeof(UserInfo));
                userinfo->id = srcpeer.sin_addr.s_addr;
                userinfo->state = 0;
                sprintf(userinfo->number, "%lu", (unsigned long)srcpeer.sin_addr.s_addr);
                if (g_pUserInfo_Fuc != NULL)
                    g_pUserInfo_Fuc(userinfo);
                free(userinfo);
                nh_changeState(&srcpeer, NH_USERINFO | NH_OPT_CHECK);
            }
            if (opt & NH_OPT_FILE) {
                curfile = (GsNode *)malloc(sizeof(GsNode));
                initGsnode(curfile);
                memcpy(&curfile->peer, &srcpeer, sizeof(srcpeer));
                memcpy(&curfile->id, &msgnode->id, 8);
                memcpy(&curfile->file, msgnode->data, sizeof(FileInfo));
                curfile->state = FILE_READY;
                curfile->transfcom = 0;
                curfile->fp = NULL;
                curfile->offset = 0;
                curfile->next = NULL;
                len = strlen(curfile->file.name);
                fname = (char *)malloc(len + 1);
                attr.name = fname;
                memset(fname, 0, len + 1);
                memcpy(fname, curfile->file.name, len);
                attr.size = curfile->file.size;
                attr.mtime = curfile->file.mtime;
                printf("receive file name size mtime is %s, %ld, %ld\n", fname, (long)attr.size, (long)attr.mtime);
                pthread_mutex_lock(&g_recFMutex);
                if (g_pRecFileList == NULL)
                    g_pRecFileList = curfile;
                else {
                    file = g_pRecFileList;
                    while (file->next != NULL)
                        file = file->next;
                    file->next = curfile;
                }
                pthread_mutex_unlock(&g_recFMutex);
                if (g_pReceiveFile_Fuc != NULL)
                    g_pReceiveFile_Fuc(srcpeer.sin_addr.s_addr, msgnode->qid, curfile->file.id, attr);
                free(fname);
            } else {
                if (g_pReceiveMsg_Fuc != NULL)
                    g_pReceiveMsg_Fuc(srcpeer.sin_addr.s_addr, msgnode->qid, msgnode->data, msgnode->length);
            }
            break;
        case NH_RELEASEFILES:           /* no transfer after all */
            printf("receive IPMSG_RELEASEFILES\n");
            memcpy(&relcommand, msgnode->data, 4);
            memcpy(&packid, msgnode->data + 4, 8);
            switch (relcommand) {
            case CANCELSEND_CMD:
                pthread_mutex_lock(&g_recFMutex);
                prefile = file = g_pRecFileList;
                while (file != NULL) {
                    if (file->file.id.time == packid.time && file->file.id.id == packid.id)
                        break;
                    prefile = file;
                    file = file->next;
                }
                if (file != NULL) {
                    if (file->state == FILE_READY) {
                        if (g_pFileTransfer_Fuc != NULL) {
                            printf("receive IPMSG_RELEASEFILES  g_pFileTransfer_Fuc\n");
                            g_pFileTransfer_Fuc(relcommand, packid, 0);
                        }
                        if (g_pRecFileList == file)
                            g_pRecFileList = file->next;
                        else
                            prefile->next = file->next;
                        free(file->path);
                        free(file);
                    } else
                        printf("CANCELSEND_CMD not del this state %d\n", file->state);
                }
                pthread_mutex_unlock(&g_recFMutex);
                break;
            case REJECTACCEPT_CMD:
                pthread_mutex_lock(&g_sndFMutex);
                prefile = file = g_pSndFileList;
                while (file != NULL) {
                    if (file->file.id.time == packid.time && file->file.id.id == packid.id)
                        break;
                    prefile = file;
                    file = file->next;
                }
                if (file != NULL) {
                    if (file->state == FILE_READY) {
                        if (g_pFileTransfer_Fuc != NULL) {
                            printf("receive IPMSG_RELEASEFILES  g_pFileTransfer_Fuc\n");
                            g_pFileTransfer_Fuc(relcommand, packid, 0);
                        }
                        if (g_pSndFileList == file)
                            g_pSndFileList = file->next;
                        else
                            prefile->next = file->next;
                        free(file->path);
                        free(file);
                    } else
                        printf("REJECTACCEPT_CMD not del this state %d\n", file->state);
                }
                pthread_mutex_unlock(&g_sndFMutex);
                break;
            default:
                printf("IPMSG_RELEASEFILES not proc this cmd %d\n", relcommand);
                break;
            }
            break;
        case NH_RECVMSG:                /* the other side has our packet */
            memcpy(&packid, msgnode->data, 8);
            pthread_mutex_lock(&g_sndProcMsgMutex);
            pre = p = g_pSndProMsgList;
            while (p != NULL) {
                if (p->id.id == packid.id && p->id.time == packid.time)
                    break;
                pre = p;
                p = p->next;
            }
            if (p != NULL) {
                if (p == g_pSndProMsgList)
                    g_pSndProMsgList = p->next;
                else
                    pre->next = p->next;
                printf("IPMSG_RECVMSG g_pSndProMsgList %lu, %lu\n", (unsigned long)p->id.id, (unsigned long)p->id.time);
                free(p->data);
                free(p);
            } else {
                pthread_mutex_lock(&g_sndMMutex);
                pre = p = g_pSndMsgList;
                while (p != NULL) {
                    if (p->id.id == packid.id && p->id.time == packid.time)
                        break;
                    pre = p;
                    p = p->next;
                }
                if (p != NULL) {
                    if (p == g_pSndMsgList)
                        g_pSndMsgList = p->next;
                    else
                        pre->next = p->next;
                    printf("IPMSG_RECVMSG g_pSndMsgList %lu, %lu\n", (unsigned long)p->id.id,
                           (unsigned long)p->id.time);
                    free(p->data);
                    free(p);
                }
                pthread_mutex_unlock(&g_sndMMutex);
            }
            pthread_mutex_unlock(&g_sndProcMsgMutex);
            break;
        default:
            printf("no this command %d\n", NH_MODE(command));
            break;
        }

        if (opt & NH_OPT_CHECK) {
            /* Kept for some seconds to know it if it comes again */
            msgnode->next = NULL;
            msgnode->count = 0;
            pthread_mutex_lock(&g_recProcMsgMutex);
            if (g_pRecProcMsgList == NULL)
                g_pRecProcMsgList = msgnode;
            else {
                p = g_pRecProcMsgList;
                while (p->next != NULL)
                    p = p->next;
                p->next = msgnode;
            }
            pthread_mutex_unlock(&g_recProcMsgMutex);
        } else {
            free(msgnode->data);
            free(msgnode);
        }
    }
    return NULL;
}

/* Thread: puts the packets into g_pRecMsgList.
 * vendor: addrlen is never set, and an error of recvfrom() is not tested. */
void *nhipmsgReceiveMsg(void *arg)
{
    char buf[1500];
    struct sockaddr_in peer;
    socklen_t addrlen;
    MsgNode *node, *p;
    int len;

    while (1) {
#ifndef __mips__
        addrlen = sizeof(peer);
#endif
        len = recvfrom(g_msgSock, buf, sizeof(buf), 0, (struct sockaddr *)&peer, &addrlen);
#ifndef __mips__
        if (len < 0)
            continue;
#endif
        if (peer.sin_port != htons(NH_PORT) || peer.sin_family != AF_INET || peer.sin_addr.s_addr == g_hostaddr) {
            printf("receive a no effect packet\n");
            continue;
        }
        node = (MsgNode *)malloc(sizeof(MsgNode));
        memset(node, 0, sizeof(MsgNode));
        if (msgParser(node, buf, len) == 1) {
            free(node);
            continue;
        }
        memcpy(&node->peer, &peer, sizeof(peer));
        pthread_cleanup_push(releaseLock, &g_recMMutex);
        pthread_mutex_lock(&g_recMMutex);
        if (g_pRecMsgList == NULL)
            g_pRecMsgList = node;
        else {
            p = g_pRecMsgList;
            while (p->next != NULL)
                p = p->next;
            p->next = node;
        }
        sem_post(&g_rcvMsgSem);
        pthread_mutex_unlock(&g_recMMutex);
        pthread_cleanup_pop(0);
    }
    return NULL;
}

int nhipmsgInitNet(void)
{
    int on = 1;
    struct sockaddr_in addr;

    g_msgSock = socket(AF_INET, SOCK_DGRAM, 0);
    if (g_msgSock < 0) {
        printf("InitNet:socket msg fail\n");
        return 1;
    }
    g_tcpSock = socket(AF_INET, SOCK_STREAM, 0);
    if (g_tcpSock < 0) {
        printf("InitNet:socket tcp fail\n");
        close(g_msgSock);
        return 1;
    }
    addr.sin_family = AF_INET;
    addr.sin_port = htons(NH_PORT);
    addr.sin_addr.s_addr = htonl(INADDR_ANY);
    if (setsockopt(g_msgSock, SOL_SOCKET, SO_BROADCAST, &on, sizeof(on)) < 0) {
        printf("InitNet: Socket broadcast options set error.\n");
        close(g_msgSock);
        close(g_tcpSock);
        return 1;
    }
    if (bind(g_msgSock, (struct sockaddr *)&addr, sizeof(addr)) < 0) {
        printf("InitNet: Udp socket bind error.\n");
        close(g_msgSock);
        close(g_tcpSock);
        return 1;
    }
    if (bind(g_tcpSock, (struct sockaddr *)&addr, sizeof(addr)) < 0) {
        printf("InitNet: Tcp socket bind error.\n");
        close(g_msgSock);
        close(g_tcpSock);
        return 1;
    }
    if (listen(g_tcpSock, 10) == -1) {
        printf("tcp lisen error \n");
        close(g_msgSock);
        close(g_tcpSock);
        return 1;
    }
    return 0;
}

/* 0: ready. A failure to make the network is not an error. */
int UI_InitDevice(UserInfo *info)
{
    char *codeset;

    printf("access noah_net_adhoc_create_group\n");
    if (noah_net_adhoc_create_group(g_essgroup, g_esspassword) == 1)
        printf("noah_net_adhoc_create_group success\n");
    printf("complete noah_net_adhoc_create_group\n");
    g_sfReadnCount.reading = 0;
    g_sfReadnCount.count = 0;
    g_sfReadnCount.sock = -1;
    g_rfReadnCount.reading = 0;
    g_rfReadnCount.count = 0;
    g_rfReadnCount.sock = -1;
    if (setlocale(LC_CTYPE, "") != NULL && (codeset = nl_langinfo(CODESET)) != NULL) {
        printf("locale codeset is %s\n", codeset);
        strcpy(g_localcodeset, codeset);
    } else {
        printf("codeset is %s\n", getenv("LANG"));
        strcpy(g_localcodeset, "gb2312");
    }
    getpacknoid(&g_PackNoID);
    g_InitNet = gethostsockaddr(&g_hostaddr);
    if (g_InitNet == 1)
        return 1;
    g_InitNet = nhipmsgInitNet();
    if (g_InitNet != 0) {
        printf("nhipmsg InitNet fail\n");
        return g_InitNet;
    }
    printf("nhipmsg initnet suc\n");
    g_broadcastpeer.sin_family = AF_INET;
    g_broadcastpeer.sin_port = htons(NH_PORT);
    g_broadcastpeer.sin_addr.s_addr = g_allHosts;

    pthread_mutex_init(&g_sfReadnCountmutex, NULL);
    pthread_mutex_init(&g_rfReadnCountmutex, NULL);
    pthread_mutex_init(&g_sndFCmutex, NULL);
    pthread_mutex_init(&g_recFCmutex, NULL);
    pthread_mutex_init(&g_sndFMutex, NULL);
    pthread_mutex_init(&g_recFMutex, NULL);
    pthread_mutex_init(&g_sndMMutex, NULL);
    pthread_mutex_init(&g_recMMutex, NULL);
    pthread_mutex_init(&g_usrMutex, NULL);
    pthread_mutex_init(&g_userInfoMutex, NULL);
    pthread_mutex_init(&g_sndProcMsgMutex, NULL);
    pthread_mutex_init(&g_recProcMsgMutex, NULL);   /* vendor: g_packNoIdmutex is missing, it stays all 0 */
    sem_init(&g_sndMsgSem, 0, 0);
    sem_init(&g_rcvMsgSem, 0, 0);
    pthread_cond_init(&g_sendFcond, NULL);
    pthread_cond_init(&g_recvFcond, NULL);

    pthread_mutex_lock(&g_userInfoMutex);
    memcpy(&g_userInfo, info, sizeof(UserInfo));
    g_userInfo.id = g_hostaddr;
    pthread_mutex_unlock(&g_userInfoMutex);

    pthread_create(&g_receiveMsg, NULL, nhipmsgReceiveMsg, NULL);
    pthread_create(&g_procMsg, NULL, nhipmsgProcMsg, NULL);
    pthread_create(&g_sendMsg, NULL, nhipmsgSndMsg, NULL);
    pthread_create(&g_listenTcp, NULL, nhipmsgListenTcp, NULL);
    pthread_create(&g_sendFile, NULL, nh_sendFileData, NULL);
    pthread_create(&g_recvFile, NULL, nh_newgetFileData, NULL);
    pthread_create(&g_timerP, NULL, nhtimer_handler, NULL);
    nh_changeState(&g_broadcastpeer, NH_USERINFO);
    return 0;
}
