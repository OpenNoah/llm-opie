/* nhcommon.c: packets, lists of parts, network addresses and other helpers. */
#include <ctype.h>
#include <errno.h>
#include <iconv.h>
#include <net/if.h>
#include <sys/ioctl.h>
#include <sys/time.h>
#include <unistd.h>
#include "nhipmsg.h"

int code_convert(const char *to, const char *from, char *in, size_t inlen, char *out, size_t outlen)
{
    iconv_t cd;
    int ret = 0;

    printf("to_c & from_c are %s, %s\n", to, from);
    cd = iconv_open(to, from);
    if (cd == (iconv_t)-1) {
        printf("open iconv_open fail\n");
        return -1;
    }
    memset(out, 0, outlen);
    if (iconv(cd, &in, &inlen, &out, &outlen) == (size_t)-1) {
        printf("convert fail\n");
        ret = -1;
    }
    iconv_close(cd);
    return ret;
}

int u2g(char *in, size_t inlen, char *out, size_t outlen)
{
    return code_convert("gb2312", "utf-8", in, inlen, out, outlen);
}

int g2u(char *in, size_t inlen, char *out, size_t outlen)
{
    return code_convert("utf-8", "gb2312", in, inlen, out, outlen);
}

int initGsnode(GsNode *node)
{
    if (node == NULL)
        return 1;
    memset(node, 0, sizeof(GsNode));
    node->sock = -1;
    node->state = FILE_READY;
    return 0;
}

/* One packet with the part of the message from offset on. Returns its length, 1: error. */
int msgCreate(MsgNode *node, char *buf, int offset, int *len)
{
    int curlen;

    if (node == NULL || buf == NULL)
        return 1;
    if (offset >= node->length)
        return 1;
    memcpy(buf, g_msgHead, NH_TAGLEN);
    memcpy(buf + 5, &node->id, 8);
    memcpy(buf + 13, &node->qid, 8);
    memcpy(buf + 21, &node->command, 4);
    memcpy(buf + 25, &node->state, 4);
    memcpy(buf + 29, &offset, 4);
    if (node->length - offset >= 1460)
        curlen = 1459;
    else
        curlen = node->length - offset;
    memcpy(buf + 33, &curlen, 4);
    memcpy(buf + 37, &node->length, 4);
    memcpy(buf + 41, node->data + offset, curlen);
    *len = curlen;
    return curlen + NH_HEADLEN;
}

/* Puts the part *node to the others of its message. *whole is set if the message is complete.
 * vendor: a part before the first one takes the first one's place, which is lost (and leaked);
 *         the test for a NULL *node comes after its first use; parts of messages that never become complete stay. */
int procSubPacket(MsgNode **node, MsgNode **whole)
{
    SubPacket *sub, *pre;
    MsgNode *p, *prenode, *next;
    int total, length;

#ifndef __mips__
    if (*node == NULL)
        return 1;
#endif
    (*node)->next = NULL;
    if (*node == NULL)
        return 1;
    sub = g_pSubPacketList;
    if (sub == NULL) {
        sub = (SubPacket *)malloc(sizeof(SubPacket));
        g_pSubPacketList = sub;
        sub->node = *node;
        sub->next = NULL;
        return 0;
    }
    pre = sub;
    while (1) {
        if (sub->node != NULL && sub->node->id.id == (*node)->id.id && sub->node->id.time == (*node)->id.time)
            break;
        if (sub->next == NULL) {
            pre = (SubPacket *)malloc(sizeof(SubPacket));
            pre->node = *node;
            pre->next = NULL;
            sub->next = pre;
            return 0;
        }
        pre = sub;
        sub = sub->next;
    }

    p = sub->node;
    prenode = p;
    while (p != NULL) {
        if (p->offset > (*node)->offset)
            break;
        if (p->offset == (*node)->offset) {
            printf("exist subpacket\n");
            return 1;
        }
        prenode = p;
        p = p->next;
    }
    if (p == sub->node) {
        (*node)->next = p->next;
        sub->node = *node;
    } else {
        (*node)->next = p;
        prenode->next = *node;
    }

    for (p = sub->node; p != NULL; p = p->next)
        printf("curnode offset, len, length is %d, %d, %d\n", p->offset, p->curlen, p->length);

    p = sub->node;
    if (p->offset != 0)
        return 0;
    printf("subpacket id time is %lu, %lu\n", (unsigned long)p->id.id, (unsigned long)p->id.time);
    total = p->offset;
    length = p->length;
    do {
        total += p->curlen;
        p = p->next;
    } while (p != NULL && p->offset == total);
    printf("offset len is %d, %d\n", total, length);
    if (total == length) {
        p = sub->node;
        *whole = (MsgNode *)malloc(sizeof(MsgNode));
        memset(*whole, 0, sizeof(MsgNode));
        memcpy(*whole, p, sizeof(MsgNode));
        (*whole)->offset = 0;
        (*whole)->curlen = (*whole)->length;
        (*whole)->data = (char *)malloc((*whole)->length);
        memset((*whole)->data, 0, (*whole)->length);
        while (p != NULL) {
            memcpy((*whole)->data + p->offset, p->data, p->curlen);
            next = p->next;
            free(p->data);
            free(p);
            p = next;
        }
        if (g_pSubPacketList == sub) {
            g_pSubPacketList = sub->next;
            free(sub);
        } else {
            pre->next = sub->next;
            free(sub);
        }
    }
    return 0;
}

int readn(int fd, void *buf, int n)
{
    char *p = (char *)buf;
    int total = 0, r;

    while (n > 0) {
        r = read(fd, p, n);
        if (r < 0) {
            if (errno == EINTR)
                continue;
            return -1;
        }
        if (r == 0)
            break;
        n -= r;
        p += r;
        total += r;
    }
    return total;
}

int writen(int fd, const void *buf, int n)
{
    const char *p = (const char *)buf;
    int total = 0, r;

    while (n > 0) {
        r = write(fd, p, n);
        if (r < 0) {
            if (errno == EINTR)
                continue;
            return -1;
        }
        n -= r;
        p += r;
        total += r;
    }
    return total;
}

/* The numbers of the packets start with the milliseconds of the day. */
int getpacknoid(NH_U32 *id)
{
    struct timeval tv;
    struct timezone tz;
    int t;

    gettimeofday(&tv, &tz);
    t = tv.tv_sec % 86400 * 1000 + tv.tv_usec / 1000;
    printf("time id is %ld\n", (long)t);
    if (id != NULL)
        *id = t;
    return 0;
}

/* 1: not a packet of ours */
int msgParser(MsgNode *node, char *buf, int len)
{
    char tag[6] = { 0 };
    int curlen;

    if (node == NULL || buf == NULL || (unsigned int)len < NH_HEADLEN)
        return 1;
    memset(node, 0, sizeof(MsgNode));
    memcpy(tag, buf, NH_TAGLEN);
    if (strcmp(tag, g_msgHead) != 0) {
        printf("pack tag is %s\n", tag);
        return 1;
    }
    memcpy(&node->id, buf + 5, 8);
    memcpy(&node->qid, buf + 13, 8);
    memcpy(&node->command, buf + 21, 4);
    memcpy(&node->state, buf + 25, 4);
    memcpy(&node->offset, buf + 29, 4);
    memcpy(&node->curlen, buf + 33, 4);
    memcpy(&node->length, buf + 37, 4);
    curlen = node->curlen;
    if (curlen + NH_HEADLEN != len) {
        printf("msgParse curmsgLen error %d, %d, %d\n", curlen + NH_HEADLEN, len, node->length);
        return 1;
    }
    node->data = (char *)malloc(curlen);
    memset(node->data, 0, curlen);
    memcpy(node->data, buf + 41, curlen);
    return 0;
}

/* Address of the device's network, and of all hosts in it (g_allHosts). 1: no network.
 * RE: SIOCGIFFLAGS writes only the first two bytes of the union, the address behind them stays. */
int gethostsockaddr(NH_U32 *addr)
{
    struct ifconf ifc;
    char buf[8192];
    struct ifreq *ifr;
    struct sockaddr_in *sin;
    int sock, num, i, j, dev, best = 255;

    sock = socket(AF_INET, SOCK_DGRAM, 0);
    if (sock < 0) {
        printf("getHostsockaddr_in socket error\n");
        return 1;
    }
    ifc.ifc_len = sizeof(buf);
    ifc.ifc_buf = buf;
    ioctl(sock, SIOCGIFCONF, &ifc);
    num = ifc.ifc_len / sizeof(struct ifreq);
    ifr = ifc.ifc_req;
    for (i = 0; i < num; i++, ifr++) {
        ioctl(sock, SIOCGIFFLAGS, ifr);
        if ((ifr->ifr_flags & (IFF_UP | IFF_LOOPBACK)) != IFF_UP)
            continue;
        dev = 255;
        for (j = 0; j < 3; j++) {
            if (strcmp(ifr->ifr_name, net_device[j]) == 0) {
                dev = j;
                break;
            }
        }
        sin = (struct sockaddr_in *)&ifr->ifr_addr;
        if (dev < best) {
            *addr = sin->sin_addr.s_addr;
            printf("%s (%s)\n", ifr->ifr_name, inet_ntoa(sin->sin_addr));
            ioctl(sock, SIOCGIFBRDADDR, ifr);
            g_allHosts = sin->sin_addr.s_addr;
            printf("broadcast is %s\n", inet_ntoa(sin->sin_addr));
            best = dev;
        } else if (dev == best && best != 255) {
            printf("read double net device %s\n", inet_ntoa(sin->sin_addr));
            printf("%s (%s)\n", ifr->ifr_name, inet_ntoa(sin->sin_addr));
            *addr = sin->sin_addr.s_addr;
            ioctl(sock, SIOCGIFBRDADDR, ifr);
            g_allHosts = sin->sin_addr.s_addr;
            printf("broadcast is %s\n", inet_ntoa(sin->sin_addr));
        }
    }
    close(sock);
    return best == 255;
}

void printfhexdump(int len, char *data)
{
    int offset = 0, n, i;

    while (len != 0) {
        printf("%04X : ", offset);
        if (len >= 16)
            n = 16;
        else
            n = len;
        len -= n;
        for (i = 0; i < n; i++)
            printf("%02X ", (unsigned char)data[i]);
        printf(": ");
        for (i = 0; i < n; i++)
            printf("%c", isprint((unsigned char)data[i]) ? (unsigned char)data[i] : '.');
        printf("\n");
        offset += n;
        data += 16;
    }
}
int printfmsgdata(MsgNode *node)
{
    if (node == NULL)
        return 1;
    printf("node user: id, qidtime, packtime is %lu, %lu, %lu\n",
           (unsigned long)node->id.id, (unsigned long)node->qid.time, (unsigned long)node->id.time);
    printf("msglen is %d\n", node->length);
    printf("msgdata ia :\n");
    printfhexdump(node->length, node->data);
    return 0;
}

int initMsgNode(MsgNode *node, NH_U32 command)
{
    if (node == NULL)
        return 1;
    memset(node, 0, sizeof(MsgNode));
    node->id.id = g_hostaddr;
    pthread_mutex_lock(&g_packNoIdmutex);
    g_PackNoID++;
    node->id.time = g_PackNoID;
    pthread_mutex_unlock(&g_packNoIdmutex);
    node->command = command;
    node->state = 0;
    return 0;
}

void releaseLock(void *lock)
{
    pthread_mutex_unlock((pthread_mutex_t *)lock);
}
