// What the windows of network have in common. In the vendor's program every file has its own copies of these functions.
#ifndef NETUTIL_H
#define NETUTIL_H

#include <qstring.h>
#include <qtextcodec.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <sys/socket.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#include "noah_net_manager.h"

#define GB(s)  QTextCodec::codecForName("gb2312")->toUnicode(s)
#define GBK(s) QTextCodec::codecForName("gbk")->toUnicode(s)

extern int cEquipment;          // the device that is selected, see noah_net_manager.h
extern QString currentItem;     // the network that is selected
extern int attributeflag;       // 1: AttributeWidget shows the addresses in use

static QString getGateway(int device);
static QString autoGetIP(int device);
static QString getMask(QString ip);
static unsigned int calcMask(unsigned int ip);

// the mask of the class the address is in
static QString getMask(QString ip)
{
    unsigned int n;
    int len;
    int ret;
    unsigned int mask;
    in_addr addr;
    QString s = "";
    char text[20];

    len = 0;
    memset(text, 0, 20);
    strcpy(text, QTextCodec::codecForName("gbk")->fromUnicode(ip));
    len = strlen(text);
    ret = inet_pton(AF_INET, text, &addr);
    if (ret > 0) {
        n = addr.s_addr;
        mask = calcMask(n);
        s = GBK(inet_ntoa(*(in_addr *)&mask));
        return s;
    }
    // Vendor bug: no return here. The compiler of the device returns s all the same
#ifndef __mips__
    return s;
#endif
}

static unsigned int calcMask(unsigned int ip)
{
    unsigned int mask;

    ip = htonl(ip);
    if ((ip & 0xc0000000) == 0xc0000000)
        mask = ntohl(IN_CLASSC_NET);
    else if (ip & 0x80000000)
        mask = ntohl(IN_CLASSB_NET);
    else if ((ip & 0x80000000) == 0)
        mask = ntohl(IN_CLASSA_NET);
    else
        mask = 0;
    return mask;
}

static QString autoGetIP(int device)
{
    char line[100] = { 0 };
    FILE *f = NULL;
    QString s = "";
    if (device == NetInnerWireless) {
        f = popen("udhcpc --now --quit --interface=spiwlan0 --script=/etc/udhcpc.script |awk '/Lease of/{print $3}'", "r");
    } else if (device == NetUsbWireless) {
        f = popen("udhcpc --now --quit --interface=rausb0 --script=/etc/udhcpc.script |awk '/Lease of/{print $3}'", "r");
    } else if (device == NetWire) {
        system("ifconfig eth0 down;ifconfig eth0 up");
        f = popen("udhcpc --now --quit --interface=eth0 --script=/etc/udhcpc.script |awk '/Lease of/{print $3}'", "r");
    }
    if (f) {
        s = fgets(line, 100, f);
        pclose(f);
        return s;
    }
    return NULL;
}

static QString getGateway(int device)
{
    char line[100] = { 0 };
    FILE *f = NULL;
    QString s = "";
    if (device == NetInnerWireless)
        f = popen("ip route | busybox grep spiwlan0   | awk '/via /{print $3}'", "r");
    else if (device == NetUsbWireless)
        f = popen("ip route | busybox grep rausb0   | awk '/via /{print $3}'", "r");
    else if (device == NetWire)
        f = popen("ip route | busybox grep eth0   | awk '/via /{print $3}'", "r");
    if (f) {
        s = fgets(line, 100, f);
        pclose(f);
        return s;
    }
    // Vendor bug: no return here. The compiler of the device returns s all the same
#ifndef __mips__
    return s;
#endif
}

#endif
