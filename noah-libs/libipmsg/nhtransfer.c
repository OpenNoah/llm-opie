/* nhtransfer.c: the lists of files, sending and receiving them, sending of messages, the timer, the list of users. */
#include <sys/file.h>
#include <sys/stat.h>
#include <sys/time.h>
#include <unistd.h>
#include "nhipmsg.h"

char g_transcodeset[20] = "gb2312";
User *g_pUserList = NULL;

/* Thread: sends one block of each file of g_pSndFileList in turn and waits for the answer.
 * vendor: g_sendFcond is awaited without a loop; if the file is not found in the list, cur stays although the
 *         file is closed. */
void *nh_sendFileData(void *arg)
{
    int state = 0, len = 0, count = 0;
    GsNode *cur = NULL, *p;
    int sock, offset, size, transfcom, answer;
    FILE *fp;

    while (1) {
        char pack[NH_PACKLEN];
        char buf[NH_BLOCKLEN + 4];

        pthread_cleanup_push(releaseLock, &g_sndFCmutex);
        pthread_mutex_lock(&g_sndFCmutex);
        if (g_sendfilecount == 0)
            pthread_cond_wait(&g_sendFcond, &g_sndFCmutex);
        pthread_mutex_unlock(&g_sndFCmutex);
        pthread_cleanup_pop(0);

        pthread_mutex_lock(&g_sndFMutex);
        if (cur != NULL)
            cur = cur->next;
        if (cur == NULL) {
            cur = g_pSndFileList;
            count = 0;
        }
        while (cur != NULL) {
            if (cur->state == FILE_TRANSFER)
                break;
            cur = cur->next;
        }
        if (cur == NULL) {
            pthread_mutex_unlock(&g_sndFMutex);
            pthread_mutex_lock(&g_sndFCmutex);
            if (count != g_sendfilecount) {
                if (count == 0)
                    g_sendfilecount = 0;
                printf("send file count ang g_senfilecount %d, %d\n", count, g_sendfilecount);
            }
            pthread_mutex_unlock(&g_sndFCmutex);
            continue;
        }
        sock = cur->sock;
        size = cur->file.size;
        transfcom = cur->transfcom;
        fp = cur->fp;
        offset = cur->offset;
        pthread_mutex_unlock(&g_sndFMutex);
        count++;

        if (offset != ftell(fp))
            printf("offset is not equal\n");
        if (transfcom != FILE_CANCELLED) {
            len = fread(buf + 4, 1, NH_BLOCKLEN, fp);
            if (len <= 0) {
                printf("nh_sendFileData fread fail ~~~~~~~\n");
                state = FILE_ERROR;
                memcpy(buf, &state, 4);
                if (writen(sock, buf, sizeof(buf)) < 0)
                    state = FILE_ERROR;
            } else {
                if (size == offset + len)
                    state = FILE_COMPLETE;
                else
                    state = FILE_TRANSFER;
                memcpy(buf, &state, 4);
                if (writen(sock, buf, len + 4) < 0)
                    state = FILE_ERROR;
            }
        } else {
            printf("nh_sendFileData() transfcom = CANCELLED\n");
            state = FILE_CANCELLED;
            memcpy(buf, &state, 4);
            if (writen(sock, buf, sizeof(buf)) < 0)
                printf("nh_sendFileData send cancel fail\n");
        }
        if (state == FILE_TRANSFER) {
            pthread_mutex_lock(&g_sndFMutex);
            cur->offset += len;
            pthread_mutex_unlock(&g_sndFMutex);
        }

        pthread_mutex_lock(&g_sfReadnCountmutex);
        g_sfReadnCount.reading = 1;
        g_sfReadnCount.count = 0;
        g_sfReadnCount.sock = sock;
        pthread_mutex_unlock(&g_sfReadnCountmutex);
        memset(pack, 0, sizeof(pack));
        len = readn(sock, pack, sizeof(pack));
        pthread_mutex_lock(&g_sfReadnCountmutex);
        g_sfReadnCount.reading = 0;
        g_sfReadnCount.count = 0;
        g_sfReadnCount.sock = -1;
        pthread_mutex_unlock(&g_sfReadnCountmutex);

        if (len != sizeof(pack)) {
            state = FILE_ERROR;
            if (g_pFileTransfer_Fuc != NULL) {
                pthread_mutex_lock(&g_sndFMutex);
                g_pFileTransfer_Fuc(3, cur->file.id, cur->offset);
                pthread_mutex_unlock(&g_sndFMutex);
            }
        } else if (state != FILE_CANCELLED) {
            answer = *(int *)pack;
            if (answer == FILE_TRANSFER) {
                if (state == FILE_TRANSFER && g_pFileTransfer_Fuc != NULL) {
                    pthread_mutex_lock(&g_sndFMutex);
                    g_pFileTransfer_Fuc(5, cur->file.id, cur->offset);
                    pthread_mutex_unlock(&g_sndFMutex);
                }
            } else if (answer == FILE_ERROR) {
                state = FILE_ERROR;
                if (g_pFileTransfer_Fuc != NULL) {
                    pthread_mutex_lock(&g_sndFMutex);
                    g_pFileTransfer_Fuc(3, cur->file.id, cur->offset);
                    pthread_mutex_unlock(&g_sndFMutex);
                }
            } else if (answer == FILE_COMPLETE) {
                if (state == FILE_COMPLETE && g_pFileTransfer_Fuc != NULL) {
                    pthread_mutex_lock(&g_sndFMutex);
                    g_pFileTransfer_Fuc(4, cur->file.id, cur->offset);
                    pthread_mutex_unlock(&g_sndFMutex);
                }
            } else if (answer == FILE_CANCELLED) {
                state = FILE_CANCELLED;
                if (g_pFileTransfer_Fuc != NULL) {
                    pthread_mutex_lock(&g_sndFMutex);
                    g_pFileTransfer_Fuc(2, cur->file.id, cur->offset);
                    pthread_mutex_unlock(&g_sndFMutex);
                }
            }
        }

        if (state == FILE_CANCELLED || state == FILE_ERROR || state == FILE_COMPLETE) {
            pthread_mutex_lock(&g_sndFMutex);
            fclose(fp);
            close(sock);
            if (cur == g_pSndFileList) {
                g_pSndFileList = cur->next;
                free(cur->path);
                free(cur);
                cur = NULL;
            } else {
                p = g_pSndFileList;
                while (p != NULL) {
                    if (p->next == cur)
                        break;
                    p = p->next;
                }
                if (p != NULL) {
                    p->next = cur->next;
                    free(cur->path);
                    free(cur);
                    cur = NULL;
                } else
                    printf("nh_sendFileData error find curfile\n");
            }
            pthread_mutex_unlock(&g_sndFMutex);
            pthread_mutex_lock(&g_sndFCmutex);
            g_sendfilecount--;
            printf("nh_sendFileData increase file send count is %d\n", g_sendfilecount);
            pthread_mutex_unlock(&g_sndFCmutex);
        }
    }
    return NULL;
}

/* Another device wants a file: finds it, opens it and answers with its size. 1: error.
 * vendor: in the three error cases the answer goes to a socket that is already closed; the socket stays open if
 *         the request cannot be read. */
int nh_loadFileSend(int sock)
{
    int command, ret;
    PackId file;
    char pack[NH_PACKLEN];
    GsNode *pre, *cur;
    FILE *fp;

    if (readn(sock, pack, sizeof(pack)) <= 0) {
        printf("nh_loadFileSend receive idpack fail\n");
        command = NH_FILEERROR;
        memcpy(pack, &command, 4);
        if (writen(sock, pack, sizeof(pack)) < 0)
            printf("nh_loadFileRecv write have some problem\n");
        return 1;
    }
    memcpy(&command, pack, 4);
    memcpy(&file, pack + 4, 8);
    if (command != NH_GETFILEDATA)
        printf("nh_loadFileSend command not IPMSG_GETFILEDATA\n");
    pthread_mutex_lock(&g_sndFMutex);
    pre = cur = g_pSndFileList;
    while (cur != NULL) {
        if (cur->file.id.time == file.time && cur->file.id.id == file.id)
            break;
        pre = cur;
        cur = cur->next;
    }
    if (cur != NULL) {
        printf("nh_loadFileSend fid exist\n");
        if (cur->state == FILE_READY) {
            cur->sock = sock;
            fp = fopen(cur->path, "r");
            if (fp == NULL) {
                close(sock);
                if (cur == g_pSndFileList)
                    g_pSndFileList = cur->next;
                else
                    pre->next = cur->next;
                free(cur->path);
                free(cur);
                goto error;
            } else {
                cur->state = FILE_TRANSFER;
                cur->fp = fp;
                fseek(fp, 0, SEEK_END);
                if (ftell(fp) != cur->file.size) {
                    printf("nh_loadFileSend filesize error\n");
                    cur->file.size = ftell(fp);
                }
                fseek(fp, 0, SEEK_SET);
                printf("nh_loadFileSend filesize is %ld\n", (long)cur->file.size);
                command = NH_FILESIZE;
                memcpy(pack, &command, 4);
                memcpy(pack + 4, &cur->file.size, 4);
                ret = 0;
            }
        } else {
            printf("nh_loadFileSend curfile->state != READYTRA\n");
            close(sock);
            if (cur == g_pSndFileList)
                g_pSndFileList = cur->next;
            else
                pre->next = cur->next;
            free(cur->path);
            free(cur);
            goto error;
        }
    } else {
        close(sock);
error:
        command = NH_FILEERROR;
        memcpy(pack, &command, 4);
        ret = 1;
    }
    if (writen(sock, pack, sizeof(pack)) < 0)
        printf("nh_loadFileSend info send file infomation error\n");
    pthread_mutex_unlock(&g_sndFMutex);
    if (ret == 1) {
        if (g_pFileTransfer_Fuc != NULL)
            g_pFileTransfer_Fuc(3, file, 0);
    } else {
        if (g_pFileTransfer_Fuc != NULL)
            g_pFileTransfer_Fuc(1, file, 0);
    }
    return ret;
}

/* Thread: receives one file. RE: not used any more, nh_newgetFileData() does it.
 * vendor: an error of the last readn() leaves the file and the socket open; no answer to the blocks. */
void *nh_getFileData(void *arg)
{
    GsNode *cur = (GsNode *)arg;
    int command, sock, size, len, n;
    PackId file;
    struct sockaddr_in peer;
    char pack[NH_PACKLEN];
    char buf[NH_BLOCKLEN + 4];
    char *path;
    FILE *fp;

    printf("creat receive file pthread\n");
    sock = socket(AF_INET, SOCK_STREAM, 0);
    pthread_mutex_lock(&g_recFMutex);
    len = strlen(cur->path);
    path = (char *)malloc(len + 1);
    memset(path, 0, len + 1);
    memcpy(path, cur->path, len);
    memcpy(&peer, &cur->peer, sizeof(peer));
    memcpy(&file, &cur->file.id, 8);
    size = cur->file.size;
    cur->sock = sock;
    pthread_mutex_unlock(&g_recFMutex);

    fp = fopen(path, "w+");
    if (fp == NULL) {
        printf("getFile: file create error.\n");
        goto end;
    }
    if (connect(sock, (struct sockaddr *)&peer, sizeof(peer)) < 0) {
        printf("File connect error.\n");
        goto closefile;
    }
    command = NH_GETFILEDATA;
    memset(pack, 0, sizeof(pack));
    memcpy(pack, &command, 4);
    memcpy(pack + 4, &file, 8);
    if (writen(sock, pack, sizeof(pack)) < 0)
        goto closefile;
    if (readn(sock, pack, sizeof(pack)) < 0)
        goto closefile;
    while (size > 0) {
        len = readn(sock, buf, size > (int)sizeof(buf) ? (int)sizeof(buf) : size);
        if (len < 0)
            return NULL;
        n = len > 4 ? len - 4 : len;
        size -= n;
        fwrite(buf + 4, 1, n, fp);
    }
closefile:
    fclose(fp);
end:
    close(sock);
    free(path);
    return NULL;
}

/* Thread: receives the files of g_pRecFileList, a block of each one that is ready, and answers each block. */
void *nh_newgetFileData(void *arg)
{
    int state, maxfd = 0, ret, len, left, blockstate;
    char pack[NH_PACKLEN];
    fd_set rset;
    char buf[NH_BLOCKLEN + 4];
    GsNode *pre, *cur;

    while (1) {
        pthread_cleanup_push(releaseLock, &g_recFCmutex);
        pthread_mutex_lock(&g_recFCmutex);
        if (g_recvfilecount == 0)
            pthread_cond_wait(&g_recvFcond, &g_recFCmutex);
        pthread_mutex_unlock(&g_recFCmutex);
        pthread_cleanup_pop(0);

        FD_ZERO(&rset);
        pthread_cleanup_push(releaseLock, &g_recFMutex);
        pthread_mutex_lock(&g_recFMutex);
        cur = g_pRecFileList;
        while (cur != NULL) {
            if (cur->state == FILE_TRANSFER) {
                FD_SET(cur->sock, &rset);
                if (cur->sock > maxfd)
                    maxfd = cur->sock;
            }
            cur = cur->next;
        }
        pthread_mutex_unlock(&g_recFMutex);
        pthread_cleanup_pop(0);

        ret = select(maxfd + 1, &rset, NULL, NULL, NULL);
        switch (ret) {
        case -1:
            printf("select return -1\n");
            break;
        case 0:
            printf("select return 0\n");
            break;
        default:

        pthread_cleanup_push(releaseLock, &g_recFMutex);
        pthread_mutex_lock(&g_recFMutex);
        pre = cur = g_pRecFileList;
        while (cur != NULL) {
            if (cur->state == FILE_TRANSFER && FD_ISSET(cur->sock, &rset) > 0) {
                pthread_mutex_lock(&g_rfReadnCountmutex);
                g_rfReadnCount.reading = 1;
                g_rfReadnCount.count = 0;
                g_rfReadnCount.sock = cur->sock;
                pthread_mutex_unlock(&g_rfReadnCountmutex);
                left = cur->file.size - cur->offset;
                if (left < NH_BLOCKLEN)
                    left += 4;
                else
                    left = sizeof(buf);
                len = readn(cur->sock, buf, left);
                pthread_mutex_lock(&g_rfReadnCountmutex);
                g_rfReadnCount.reading = 0;
                g_rfReadnCount.count = 0;
                g_rfReadnCount.sock = -1;
                pthread_mutex_unlock(&g_rfReadnCountmutex);
                if (len <= 0)
                    cur->state = FILE_ERROR;
                else {
                    if (len > 4)
                        len -= 4;
                    blockstate = *(int *)buf;
                    if (blockstate == FILE_TRANSFER || blockstate == FILE_COMPLETE) {
                        if (fwrite(buf + 4, 1, len, cur->fp) == (size_t)len) {
                            cur->offset += len;
                            if (cur->offset == cur->file.size)
                                cur->state = FILE_COMPLETE;
                            if (*(int *)buf != cur->state)
                                cur->state = FILE_ERROR;
                        } else
                            cur->state = FILE_ERROR;
                    } else if (blockstate == FILE_CANCELLED)
                        cur->state = FILE_CANCELLED;
                    else if (blockstate == FILE_ERROR)
                        cur->state = FILE_ERROR;
                    else
                        printf("transfer a unkonow state %d\n", blockstate);
                }

                if (cur->state == FILE_COMPLETE) {
                    if (g_pFileTransfer_Fuc != NULL)
                        g_pFileTransfer_Fuc(4, cur->file.id, cur->offset);
                    state = FILE_COMPLETE;
                } else if (cur->state == FILE_CANCELLED) {
                    printf("nh_newgetFileData curnode->state == CANCELLED1\n");
                    if (g_pFileTransfer_Fuc != NULL)
                        g_pFileTransfer_Fuc(0, cur->file.id, cur->offset);
                    state = FILE_CANCELLED;
                    printf("nh_newgetFileData curnode->state == CANCELLED2\n");
                } else if (cur->state == FILE_ERROR) {
                    if (g_pFileTransfer_Fuc != NULL)
                        g_pFileTransfer_Fuc(3, cur->file.id, cur->offset);
                    state = FILE_ERROR;
                } else if (cur->state == FILE_TRANSFER) {
                    if (cur->transfcom == FILE_CANCELLED) {
                        cur->state = FILE_CANCELLED;
                        state = FILE_CANCELLED;
                    } else {
                        state = FILE_TRANSFER;
                        if (g_pFileTransfer_Fuc != NULL)
                            g_pFileTransfer_Fuc(5, cur->file.id, cur->offset);
                    }
                }
                memset(pack, 0, sizeof(pack));
                memcpy(pack, &state, 4);
                memcpy(pack + 4, &cur->offset, 4);
                writen(cur->sock, pack, sizeof(pack));

                if (cur->state == FILE_CANCELLED || cur->state == FILE_COMPLETE || cur->state == FILE_ERROR) {
                    close(cur->sock);
                    fclose(cur->fp);
                    if (cur->state != FILE_COMPLETE)
                        remove(cur->path);
                    pthread_mutex_lock(&g_recFCmutex);
                    g_recvfilecount--;
                    printf("nh_newgetFileData count is %d\n", g_recvfilecount);
                    pthread_mutex_unlock(&g_recFCmutex);
                    if (g_pRecFileList == cur) {
                        g_pRecFileList = cur->next;
                        free(cur->path);
                        free(cur);
                        pre = cur = g_pRecFileList;
                    } else {
                        pre->next = cur->next;
                        free(cur->path);
                        free(cur);
                        cur = pre->next;
                    }
                    continue;
                }
            }
            pre = cur;
            cur = cur->next;
        }
        pthread_mutex_unlock(&g_recFMutex);
        pthread_cleanup_pop(0);
        }
    }
    return NULL;
}

/* Sends a message in as many packets as it needs.
 * vendor: tests the length for 1 (error) instead of the result of msgCreate(). So a last part of one byte is never sent:
 *         a text whose length is a multiple of 1459 stays incomplete at the receiver, and an empty one is not sent. */
int nh_sendMsgNode(MsgNode *node)
{
    char buf[1500];
    int len, sent = 0, offset = 0, total;

    if (node == NULL)
        return 1;
    printf("node is :\n");
    printf("data is offset, curmsgnode, len : %d, %d, %d\n", node->offset, node->curlen, node->length);
    while (sent < node->length) {
        len = 0;
        memset(buf, 0, sizeof(buf));
        total = msgCreate(node, buf, offset, &len);
        if (len == 1) {
            printf("msgCreate fail\n");
            return 1;
        }
        sendto(g_msgSock, buf, total, 0, (struct sockaddr *)&node->peer, sizeof(node->peer));
        sent += len;
        offset = sent;
    }
    return 0;
}

int nh_sendMsg(struct sockaddr_in *peer, PackId qid, char *msg, int len, NH_U32 command)
{
    MsgNode *node, *p;

    if (peer == NULL)
        return 1;
    node = (MsgNode *)malloc(sizeof(MsgNode));
    initMsgNode(node, command);
    memcpy(&node->peer, peer, sizeof(node->peer));
    memcpy(&node->qid, &qid, 8);
    node->data = (char *)malloc(len + 1);
    memset(node->data, 0, len + 1);
    memcpy(node->data, msg, len);
    node->offset = 0;
    node->curlen = len + 1;
    node->length = len + 1;
    node->count = 0;
    node->state = 0;
    node->next = NULL;
    pthread_cleanup_push(releaseLock, &g_sndMMutex);
    pthread_mutex_lock(&g_sndMMutex);
    if (g_pSndMsgList == NULL)
        g_pSndMsgList = node;
    else {
        p = g_pSndMsgList;
        while (p->next != NULL)
            p = p->next;
        p->next = node;
    }
    sem_post(&g_sndMsgSem);
    pthread_mutex_unlock(&g_sndMMutex);
    pthread_cleanup_pop(0);
    return 0;
}

/* Fetches a file: opens it and asks the sender for it. The blocks come to nh_newgetFileData(). 1: error, *cur is freed.
 * vendor: g_recFMutex is held during the connection; a file that cannot be locked leaves the socket open and
 *         returns 0; the existing file is lost if the sender does not answer. */
int nh_loadFileRecv(GsNode *cur)
{
    int command, relcommand, sock, error = 0, ret = 0;
    PackId qid;
    char answer[20];
    char pack[NH_PACKLEN];
    FILE *fp;
    GsNode *p;

    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock == -1) {
        printf("nh_loadFileRecv open sock fail\n");
        pthread_mutex_lock(&g_recFMutex);
        error = 1;
    } else {
        pthread_mutex_lock(&g_recFMutex);
        cur->sock = sock;
        if (access(cur->path, F_OK) == 0) {
            fp = fopen(cur->path, "r");
            if (fp == NULL) {
                printf("nh_loadFileRecv getFile: read file create error.\n");
                error = 1;
                goto closesock;
            }
            if (flock(fp->_fileno, LOCK_EX | LOCK_NB) < 0) {
                printf("read open flock fail\n");
                fclose(fp);
                error = 1;
                goto closesock;
            }
            fclose(fp);
            printf("lock success\n");
        }
        fp = fopen(cur->path, "w");
        if (fp == NULL) {
            printf("nh_loadFileRecv getFile: file create error.\n");
            error = 1;
            goto closesock;
        }
        if (flock(fp->_fileno, LOCK_EX | LOCK_NB) < 0) {
            printf("open flock fail\n");
            fclose(fp);
            goto end;
        }
        printf("lock success\n");
        cur->fp = fp;
        if (connect(sock, (struct sockaddr *)&cur->peer, sizeof(cur->peer)) < 0) {
            printf("nh_loadFileRecv File connect error.\n");
            error = 1;
            goto closefile;
        }
        command = NH_GETFILEDATA;
        memcpy(pack, &command, 4);
        memcpy(pack + 4, &cur->file.id, 8);
        if (writen(sock, pack, sizeof(pack)) < 0) {
            printf("nh_loadFileRecv write have some problem\n");
            ret = 1;
        }
        if (readn(sock, pack, sizeof(pack)) <= 0) {
            printf("nh_loadFileRecv read have some problem\n");
            error = 1;
            goto closefile;
        }
        printf("nh_loadFileRecv read size suc\n");
        memcpy(&command, pack, 4);
        if (command == NH_FILESIZE) {
            if (cur->file.size != *(int *)(pack + 4)) {
                printf("nh_loadFileRecv size is error \n");
                cur->file.size = *(int *)(pack + 4);
            }
            cur->state = FILE_TRANSFER;
            printf("nh_loadFileRecv size is  %ld\n", (long)cur->file.size);
            if (ret != 1)
                goto end;
        }
closefile:
        fclose(fp);
        remove(cur->path);
closesock:
        close(sock);
    }
    if (error == 1) {
        relcommand = 2;
        memset(answer, 0, sizeof(answer));
        memcpy(answer, &relcommand, 4);
        memcpy(answer + 4, &cur->file.id, 8);
        qid.id = cur->file.id.id;
        qid.time = 0;
        nh_sendMsg(&cur->peer, qid, answer, sizeof(answer), NH_RELEASEFILES | NH_OPT_CHECK);
    }
    if (g_pRecFileList == cur) {
        g_pRecFileList = cur->next;
        free(cur->path);
        free(cur);
    } else {
        p = g_pRecFileList;
        while (p != NULL) {
            if (p->next == cur)
                break;
            p = p->next;
        }
        if (p != NULL) {
            p->next = cur->next;
            free(cur->path);
            free(cur);
        } else
            printf("nh_loadFileRecv no find filenode\n");
    }
    ret = 1;
end:
    pthread_mutex_unlock(&g_recFMutex);
    return ret;
}

/* command 0: do not send the file, 1: receive it as path, 2: do not receive it.
 * vendor: a file that is not found gives 0, as if it had worked. */
int nh_fileTransfCtrl(FileCommand command, PackId file, char *path)
{
    int ret = 0, len;
    GsNode *cur, *pre;
    PackId qid;
    char answer[20];
    char *newpath;

    switch (command) {
    case CANCELSEND_CMD:
        printf("nh_fileTransfCtrl CANCELSEND_CMD1\n");
        pthread_mutex_lock(&g_sndFMutex);
        printf("nh_fileTransfCtrl CANCELSEND_CMD2\n");
        pre = cur = g_pSndFileList;
        while (cur != NULL) {
            if (cur->file.id.time == file.time && cur->file.id.id == file.id)
                break;
            pre = cur;
            cur = cur->next;
        }
        if (cur != NULL) {
            if (cur->state == FILE_READY) {
                memset(answer, 0, sizeof(answer));
                memcpy(answer, &command, 4);
                memcpy(answer + 4, &file, 8);
                qid.id = cur->file.id.id;
                qid.time = 0;
                nh_sendMsg(&cur->peer, qid, answer, sizeof(answer), NH_RELEASEFILES | NH_OPT_CHECK);
                if (cur == g_pSndFileList)
                    g_pSndFileList = cur->next;
                else
                    pre->next = cur->next;
                free(cur->path);
                free(cur);
            } else if (cur->state == FILE_TRANSFER) {
                cur->transfcom = FILE_CANCELLED;
            } else {
                printf("nh_fileTransfCtrl error curfile->state %d\n", cur->state);
                cur->transfcom = FILE_CANCELLED;
                ret = 1;
            }
        }
        pthread_mutex_unlock(&g_sndFMutex);
        break;
    case ACCEPT_CMD:
        if (path == NULL) {
            printf("please input filename\n");
            ret = 1;
            break;
        }
        pthread_mutex_lock(&g_recFMutex);
        cur = g_pRecFileList;
        while (cur != NULL) {
            if (cur->file.id.time == file.time && cur->file.id.id == file.id)
                break;
            cur = cur->next;
        }
        if (cur != NULL) {
            len = strlen(path) * 2;
            newpath = (char *)malloc(len);
            memset(newpath, 0, len);
            code_convert(g_localcodeset, g_transcodeset, path, strlen(path), newpath, len);
            printf("local filePath is %s\n", newpath);
            printfhexdump(len, newpath);
            cur->path = newpath;
            if (cur->state == FILE_READY) {
                pthread_mutex_unlock(&g_recFMutex);
                ret = nh_loadFileRecv(cur);
                if (ret == 0) {
                    pthread_mutex_lock(&g_recFCmutex);
                    g_recvfilecount++;
                    printf("nh_fileTransfCtrl increase file recv count is %d\n", g_recvfilecount);
                    if (g_recvfilecount > 0)
                        pthread_cond_signal(&g_recvFcond);
                    pthread_mutex_unlock(&g_recFCmutex);
                }
                break;
            }
        }
        pthread_mutex_unlock(&g_recFMutex);
        goto nofile;
    case REJECTACCEPT_CMD:
        pthread_mutex_lock(&g_recFMutex);
        pre = cur = g_pRecFileList;
        while (cur != NULL) {
            if (cur->file.id.time == file.time && cur->file.id.id == file.id)
                break;
            pre = cur;
            cur = cur->next;
        }
        if (cur != NULL) {
            if (cur->state == FILE_READY) {
                memset(answer, 0, sizeof(answer));
                memcpy(answer, &command, 4);
                memcpy(answer + 4, &file, 8);
                qid.id = cur->file.id.id;
                qid.time = 0;
                nh_sendMsg(&cur->peer, qid, answer, sizeof(answer), NH_RELEASEFILES | NH_OPT_CHECK);
                if (g_pRecFileList == cur)
                    g_pRecFileList = cur->next;
                else
                    pre->next = cur->next;
                free(cur->path);
                free(cur);
            } else if (cur->state == FILE_TRANSFER) {
                cur->transfcom = FILE_CANCELLED;
            } else {
                printf("nh_fileTransfCtrl error curfile->state %d\n", cur->state);
                cur->transfcom = FILE_CANCELLED;
                ret = 1;
            }
        }
        pthread_mutex_unlock(&g_recFMutex);
        break;
    default:
        printf("nh_fileTransfCtrl erro comd %d\n", command);
        break;
    }
end:
    printf("nh_fileTransfCtrl  ret \n");
    return ret;
nofile:
    printf("nh_fileTransfCtrl no find proc file\n");
    ret = 1;
    goto end;
}

/* Sends g_userInfo to one device or to all. */
int nh_changeState(struct sockaddr_in *peer, NH_U32 command)
{
    MsgNode *node, *p;
    char *data;

    if (peer == NULL)
        return 1;
    node = (MsgNode *)malloc(sizeof(MsgNode));
    initMsgNode(node, command);
    memcpy(&node->peer, peer, sizeof(node->peer));
    data = (char *)malloc(sizeof(UserInfo) + 1);
    memset(data, 0, sizeof(UserInfo) + 1);
    pthread_mutex_lock(&g_userInfoMutex);
    memcpy(data, &g_userInfo, sizeof(UserInfo));
    pthread_mutex_unlock(&g_userInfoMutex);
    node->data = data;
    node->offset = 0;
    node->curlen = sizeof(UserInfo) + 1;
    node->length = sizeof(UserInfo) + 1;
    node->next = NULL;
    node->count = 0;
    node->state = 0;
    pthread_cleanup_push(releaseLock, &g_sndMMutex);
    pthread_mutex_lock(&g_sndMMutex);
    if (g_pSndMsgList == NULL)
        g_pSndMsgList = node;
    else {
        p = g_pSndMsgList;
        while (p->next != NULL)
            p = p->next;
        p->next = node;
    }
    sem_post(&g_sndMsgSem);
    pthread_mutex_unlock(&g_sndMMutex);
    pthread_cleanup_pop(0);
    return 0;
}

/* Offers a file to another device.
 * vendor: the name is copied without a limit and a path without '/' is read before its start; the name goes out in
 *         the code of the application, only the local path is converted. */
int nh_sendFile(struct sockaddr_in *peer, PackId qid, PackId file, char *path)
{
    int ret = 0, len, newlen;
    GsNode *cur, *q;
    MsgNode *node, *p;
    char *newpath;
    struct stat st;

    pthread_mutex_lock(&g_sndFMutex);
    cur = g_pSndFileList;
    while (cur != NULL) {
        if (cur->file.id.time == file.time && cur->file.id.id == file.id) {
            printf("fid exist\n");
            ret = 1;
        }
        cur = cur->next;
    }
    pthread_mutex_unlock(&g_sndFMutex);
    if (ret == 1)
        return ret;
    if (path == NULL || peer == NULL) {
        printf("filepath or aim is null\n");
        ret = 1;
        return ret;
    }
    len = strlen(path);
    printf("filePath is :\n");
    printfhexdump(len, path);
#ifdef __mips__
    newlen = len * 2;
#else
    newlen = len * 2 + 1;
#endif
    newpath = (char *)malloc(newlen);
    memset(newpath, 0, newlen);
    code_convert(g_localcodeset, g_transcodeset, path, strlen(path), newpath, newlen);
    printf("local filePath is %s\n", newpath);
    printfhexdump(newlen, newpath);
    if (stat(newpath, &st) < 0) {
        printf("get fileattr fail\n");
        ret = 1;
        return ret;
    }
    if (!S_ISREG(st.st_mode)) {
        printf("file not regfile\n");
        ret = 1;
        return ret;
    }

    node = (MsgNode *)malloc(sizeof(MsgNode));
    initMsgNode(node, NH_SENDMSG | NH_OPT_CHECK | NH_OPT_FILE);
    memcpy(&node->peer, peer, sizeof(node->peer));
    memcpy(&node->qid, &qid, 8);
    cur = (GsNode *)malloc(sizeof(GsNode));
    initGsnode(cur);
    memcpy(&cur->peer, peer, sizeof(cur->peer));
    memcpy(&cur->id, &node->id, 8);
    cur->path = newpath;
    cur->state = FILE_READY;
    cur->transfcom = 0;
    cur->fp = NULL;
    cur->offset = 0;
    cur->next = NULL;
#ifdef __mips__
    while (path[len] != '/')
        len--;
#else
    while (len >= 0 && path[len] != '/')
        len--;
#endif
    memcpy(&cur->file.id, &file, 8);
#ifdef __mips__
    memcpy(cur->file.name, path + len + 1, strlen(path) - len);
#else
    memset(cur->file.name, 0, sizeof(cur->file.name));
    strncpy(cur->file.name, path + len + 1, sizeof(cur->file.name) - 1);
#endif
    cur->file.size = st.st_size;
    cur->file.mtime = st.st_mtime;
    cur->file.unused = 0;
    node->data = (char *)malloc(sizeof(FileInfo) + 1);
    memset(node->data, 0, sizeof(FileInfo) + 1);
    memcpy(node->data, &cur->file, sizeof(FileInfo));
    node->offset = 0;
    node->curlen = sizeof(FileInfo) + 1;
    node->length = sizeof(FileInfo) + 1;
    node->next = NULL;
    node->count = 0;
    node->state = 0;
    pthread_mutex_lock(&g_sndFMutex);
    if (g_pSndFileList == NULL)
        g_pSndFileList = cur;
    else {
        q = g_pSndFileList;
        while (q->next != NULL)
            q = q->next;
        q->next = cur;
    }
    pthread_mutex_unlock(&g_sndFMutex);
    pthread_cleanup_push(releaseLock, &g_sndMMutex);
    pthread_mutex_lock(&g_sndMMutex);
    if (g_pSndMsgList == NULL)
        g_pSndMsgList = node;
    else {
        p = g_pSndMsgList;
        while (p->next != NULL)
            p = p->next;
        p->next = node;
    }
    sem_post(&g_sndMsgSem);
    pthread_mutex_unlock(&g_sndMMutex);
    pthread_cleanup_pop(0);
    ret = 0;
    return ret;
}

/* Thread, every half second: sends messages without an answer again after 1 and 2 seconds and gives them up after 3,
 * forgets received ones after 5, and ends reads that take 5 seconds. */
void *nhtimer_handler(void *arg)
{
    struct timeval tv;
    MsgNode *cur, *pre, *next, *p;

    while (1) {
        tv.tv_sec = 0;
        tv.tv_usec = 500000;
        if (select(0, NULL, NULL, NULL, &tv) != 0) {
            printf("nhtimer_handler() select return is not timeout\n");
            continue;
        }

        pthread_mutex_lock(&g_sndProcMsgMutex);
        cur = pre = g_pSndProMsgList;
        while (cur != NULL) {
            if (cur->state == 0) {
                cur->state = 1;
                pre = cur;
                cur = cur->next;
            } else {
                cur->count++;
                if (cur->count == 2 || cur->count == 4) {
                    if (g_pSndProMsgList == cur) {
                        g_pSndProMsgList = cur->next;
                        pre = cur->next;
                        next = cur->next;
                    } else {
                        pre->next = cur->next;
                        next = cur->next;
                    }
                    cur->next = NULL;
                    pthread_mutex_lock(&g_sndMMutex);
                    if (g_pSndMsgList == NULL)
                        g_pSndMsgList = cur;
                    else {
                        p = g_pSndMsgList;
                        while (p->next != NULL)
                            p = p->next;
                        p->next = cur;
                    }
                    sem_post(&g_sndMsgSem);
                    pthread_mutex_unlock(&g_sndMMutex);
                    cur = next;
                } else if (cur->count == 6) {
                    if (cur == g_pSndProMsgList) {
                        g_pSndProMsgList = cur->next;
                        pre = cur->next;
                        next = cur->next;
                    } else {
                        pre->next = cur->next;
                        next = cur->next;
                    }
                    printf("nhtimer_handler() send msgnode fail\n");
                    free(cur->data);
                    free(cur);
                    cur = next;
                } else {
                    pre = cur;
                    cur = cur->next;
                }
            }
        }
        pthread_mutex_unlock(&g_sndProcMsgMutex);

        pthread_mutex_lock(&g_recProcMsgMutex);
        cur = pre = g_pRecProcMsgList;
        while (cur != NULL) {
            cur->count++;
            if (cur->count == 10) {
                printf("nhtimer_handler release this pack %lu, %lu\n", (unsigned long)cur->id.id,
                       (unsigned long)cur->id.time);
                if (g_pRecProcMsgList == cur) {
                    g_pRecProcMsgList = cur->next;
                    pre = cur->next;
                    next = cur->next;
                } else {
                    pre->next = cur->next;
                    next = cur->next;
                }
                free(cur->data);
                free(cur);
                cur = next;
                continue;
            }
            pre = cur;
            cur = cur->next;
        }
        pthread_mutex_unlock(&g_recProcMsgMutex);

        pthread_mutex_lock(&g_rfReadnCountmutex);
        if (g_rfReadnCount.reading == 1) {
            g_rfReadnCount.count++;
            if (g_rfReadnCount.count == 10 && g_rfReadnCount.sock != -1)
                shutdown(g_rfReadnCount.sock, SHUT_RDWR);
        }
        pthread_mutex_unlock(&g_rfReadnCountmutex);

        pthread_mutex_lock(&g_sfReadnCountmutex);
        if (g_sfReadnCount.reading == 1) {
            g_sfReadnCount.count++;
            if (g_sfReadnCount.count == 10 && g_sfReadnCount.sock != -1)
                shutdown(g_sfReadnCount.sock, SHUT_RDWR);
        }
        pthread_mutex_unlock(&g_sfReadnCountmutex);
    }
    return NULL;
}

void sigalarm_handler(int sig)
{
    while (1) {
        usleep(2000000);
        printf("timer signal.. %d\n", sig);
    }
}

/* The list of the users in the network. The callers hold g_usrMutex. */

/* 1: the user is already there */
int u_insertUser(User **list, User *user)
{
    User *p = *list;

    if (p == NULL) {
        *list = user;
        user->next = NULL;
        return 0;
    }
    while (1) {
        if (p->peer.sin_addr.s_addr == user->peer.sin_addr.s_addr)
            return 1;
        if (p->next == NULL)
            break;
        p = p->next;
    }
    p->next = user;
    user->next = NULL;
    return 0;
}

int u_listUsers(User *list)
{
    while (list != NULL) {
        printf("name id are : %u\n", list->peer.sin_addr.s_addr);
        list = list->next;
    }
    return 0;
}

int u_destroyList(User **list)
{
    User *p = *list, *next;

    while (p != NULL) {
        next = p->next;
        free(p);
        p = next;
    }
    *list = NULL;
    return 0;
}

int u_delUser(NH_U32 id, User **list)
{
    User *p = *list, *pre = p;

    while (p != NULL) {
        if (p->peer.sin_addr.s_addr == id) {
            if (p == *list)
                *list = p->next;
            else
                pre->next = p->next;
            free(p);
            return 0;
        }
        pre = p;
        p = p->next;
    }
    return 1;
}

/* 0: found */
int u_findUser(NH_U32 id, User *list, User *found)
{
    User *p = list;
    int ret = 1;

    while (p != NULL) {
        if (p->peer.sin_addr.s_addr == id) {
            if (found != NULL)
                *found = *p;
            ret = 0;
            break;
        }
        p = p->next;
    }
    return ret;
}
