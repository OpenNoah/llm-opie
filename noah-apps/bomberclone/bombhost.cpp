/* bombhost.cpp - host builds: in place of udp.c.  No socket is ever
 * opened: the game reads packets with almost no checks, and the device's
 * ad-hoc network needs its own wireless hardware. */
#include <qtextcodec.h>
#include <qpe/noahfileops.h>
#include "bombhost.h"

extern "C" {

struct _sockaddr;

void bombNoNetwork()
{
    QTextCodec *gbk = QTextCodec::codecForName("gbk");
    noahLeftOut(0, gbk->toUnicode("与局域网中的其他人一起玩泡泡堂。"),
                gbk->toUnicode("原程序对收到的网络数据几乎不作检查，并需要设备自己的无线点对点网络。"
                               "单人游戏和同一键盘的双人游戏可以使用。"));
}

void udp_close(int) {}
int udp_server(char *, int) { return -1; }
int udp_get(int, char *, int, struct _sockaddr *, int) { return -1; }
void udp_send(int, char *, int, struct _sockaddr *, int) {}
void udp_sendbroadcast(int, char *, int, struct _sockaddr *, int) {}
int dns_filladdr(char *, int, char *, int, int, struct _sockaddr *) { return -1; }
char *dns_net_getip(char *) { return 0; }

}
