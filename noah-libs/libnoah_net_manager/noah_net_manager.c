/* The network functions: almost all of them run the script /sbin/noah_net_manager.sh with the name of the function
 * and the number of the device (1 = eth0, 2 = rausb0, 3 = spiwlan0).
 *
 * The firmware has two states of this library: lib/ and, with half of the functions, 3rdParty/ (NET_MANAGER_OLD).
 * The vendor compiled both without optimization. */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <net/if.h>
#include <netinet/in.h>
#include <sys/ioctl.h>
#include <sys/socket.h>
#include <linux/sockios.h>
#include <linux/types.h>

#include "noah_net_manager.h"

#define SCRIPT "/sbin/noah_net_manager.sh "

static unsigned short br_mac_hash(const unsigned char *mac);

unsigned int noah_net_valid(int device)
{
    char cmd[255] = { 0 };
    int ret = 0;
    sprintf(cmd, SCRIPT " %s %d", __FUNCTION__, device);
    printf("%s \n", cmd);
    ret = system(cmd);
    return ret / 256;
}

int noah_net_enable(int device)
{
    char cmd[255] = { 0 };
    int ret = 0;
    sprintf(cmd, SCRIPT " %s %d", __FUNCTION__, device);
    printf("%s \n", cmd);
    ret = system(cmd);
    return ret / 256;
}

int noah_net_disable(int device)
{
    char cmd[255] = { 0 };
    int ret = 0;
    sprintf(cmd, SCRIPT " %s %d", __FUNCTION__, device);
    printf("%s \n", cmd);
    ret = system(cmd);
    return ret / 256;
}

int noah_net_scan_site(int device, net_site *sites)
{
    int number, i = 0;
    number = 0;
    char cmd[255] = { 0 };
    int ret = 0;
    char line[255] = { 0 };
    FILE *f;
    sprintf(cmd, SCRIPT " %s %d", __FUNCTION__, device);
    printf("%s \n", cmd);
    if (device == 1)
        return 0;
    f = popen(cmd, "r");
    if (f) {
        while (fgets(line, sizeof(line), f)) {
            /* Vendor bug: the texts are not limited to their fields */
#ifdef __mips__
            sscanf(line, "%d %d %d %s %s %s %s %s", &sites[i].quality, &sites[i].channel, &number, sites[i].essid,
                   sites[i].mac, sites[i].enc, sites[i].auth, sites[i].type);
#else
            sscanf(line, "%d %d %d %49s %30s %79s %24s %9s", &sites[i].quality, &sites[i].channel, &number, sites[i].essid,
                   sites[i].mac, sites[i].enc, sites[i].auth, sites[i].type);
#endif
            i++;
            if (i >= 50)
                break;
        }
        pclose(f);
    }
    return i;
}

int noah_net_set_channel(int device, int channel)
{
    char cmd[255] = { 0 };
    int ret = 0;
    sprintf(cmd, SCRIPT " %s %d %d", __FUNCTION__, device, channel);
    printf("%s \n", cmd);
    ret = system(cmd);
    return ret / 256;
}

/* Vendor bug: the name and the key of the network go into the command line of a shell unquoted and unlimited; the
 * key is printed. */
int noah_net_set_param(int device, const char *essid, const char *auth, const char *enc, const char *type,
                       int channel, const char *key)
{
    char cmd[255] = { 0 };
    int ret = 0;
#ifndef NET_MANAGER_OLD
    if (key == NULL)
        key = " ";
#endif
    sprintf(cmd, "ESSID=%s AUTH=%s ENC=%s NETWORKTYPE=%s CHANNEL=%d PASSWD=%s " SCRIPT " %s %d ", essid, auth, enc,
            type, channel, key, __FUNCTION__, device);
    printf("%s \n", cmd);
    ret = system(cmd);
    return ret / 256;
}

int noah_net_check_connected(int device, const char *address)
{
    char cmd[255] = { 0 };
    int ret = 0;
    sprintf(cmd, SCRIPT " %s %d %s ", __FUNCTION__, device, address);
    printf("%s \n", cmd);
    ret = system(cmd);
    return ret / 256;
}

#ifndef NET_MANAGER_OLD
/* Up to the first space of the name: vendor bug */
const char *noah_net_connecting_essid(int device)
{
    static char essid[60];
    char cmd[255] = { 0 };
    char line[255] = { 0 };
    sprintf(cmd, SCRIPT " %s %d ", __FUNCTION__, device);
    printf("%s \n", cmd);
    FILE *f = NULL;
    memset(essid, 0, sizeof(essid));
    f = popen(cmd, "r");
    if (f) {
        if (fgets(line, sizeof(line), f))
            sscanf(line, "%s", essid);
        pclose(f);
    }
    return essid;
}
#endif

/* An address of 169.254.0.0/16 made from the hardware address */
const char *noah_net_calc_ip(int device)
{
    static char sIp[20] = "0.0.0.0";
    unsigned char mac[20] = { 0 };
    const char *name = NULL;
    struct ifreq ifr;
    int fd;
    unsigned short hash;
#ifdef NET_MANAGER_OLD
    if (device == 2) {
        name = "rausb0";
#else
    memset(sIp, 0, sizeof(sIp));
    strcpy(sIp, "0.0.0.0");
    if (device == 2)
        name = "rausb0";
    else if (device == 3)
        name = "spiwlan0";
    else
        return sIp;
#endif
    fd = socket(AF_INET, SOCK_STREAM, 0);
    memset(&ifr, 0, sizeof(ifr));
    strncpy(ifr.ifr_name, name, IFNAMSIZ);
    ioctl(fd, SIOCGIFHWADDR, &ifr);
    mac[0] = ifr.ifr_hwaddr.sa_data[0];
    mac[1] = ifr.ifr_hwaddr.sa_data[1];
    mac[2] = ifr.ifr_hwaddr.sa_data[2];
    mac[3] = ifr.ifr_hwaddr.sa_data[3];
    mac[4] = ifr.ifr_hwaddr.sa_data[4];
    mac[5] = ifr.ifr_hwaddr.sa_data[5];
    close(fd);
    hash = br_mac_hash(mac);
    sprintf(sIp, "169.254.%d.%d", hash >> 8, hash & 0xff);
#ifdef NET_MANAGER_OLD
        return sIp;
    }
#endif
    return sIp;
}

static unsigned short br_mac_hash(const unsigned char *mac)
{
    unsigned int hash;
    hash = mac[0];
    hash = (hash << 2) ^ mac[1];
    hash = (hash << 2) ^ mac[2];
    hash = (hash << 2) ^ mac[3];
    hash = (hash << 2) ^ mac[4];
    hash = (hash << 2) ^ mac[5];
    hash ^= hash >> 8;
    return hash;
}

#ifndef NET_MANAGER_OLD
int noah_net_set_base_param(int device, const char *ip, const char *netmask, const char *gateway)
{
    char cmd[255] = { 0 };
    int ret = 0;
    if (netmask == NULL)
        netmask = " ";
    if (gateway == NULL)
        gateway = " ";
    sprintf(cmd, SCRIPT " %s %d %s %s %s", __FUNCTION__, device, ip, netmask, gateway);
    printf("%s \n", cmd);
    ret = system(cmd);
    return ret / 256;
}

/* text: the first word of the script's answer. 1: there was one. Vendor bug: no script if text is 0 */
int noah_net_autoconf(int device, char *text)
{
    char cmd[255] = { 0 };
    int ret = 0;
    char line[255] = { 0 };
    sprintf(cmd, SCRIPT " %s %d ", __FUNCTION__, device);
    printf("%s \n", cmd);
    FILE *f = NULL;
    if (text) {
        f = popen(cmd, "r");
        if (f) {
            if (fgets(line, sizeof(line), f)) {
                sscanf(line, "%s", text);
                ret = 1;
            }
            pclose(f);
        }
    }
    return ret;
}

/* what: 1 = own address, 2 = of the other end, 3 = broadcast, 4 = mask */
const char *noah_net_get_address(int device, int what)
{
    static char address[50];
    const char *name = NULL;
    struct ifreq ifr;
    struct sockaddr_in *sin;
    int fd;
    memset(address, 0, sizeof(address));
    if (device == 1)
        name = "eth0";
    else if (device == 2)
        name = "rausb0";
    else if (device == 3)
        name = "spiwlan0";
    else
        return NULL;
    fd = socket(AF_INET, SOCK_DGRAM, 0);
    strcpy(ifr.ifr_name, name);
    ioctl(fd, SIOCGIFFLAGS, &ifr);
    if (!(ifr.ifr_flags & IFF_UP)) {
        close(fd);
        return NULL;
    }
    if (what == 1) {
        ioctl(fd, SIOCGIFADDR, &ifr);
        sin = (struct sockaddr_in *)&ifr.ifr_addr;
        strcpy(address, inet_ntoa(((struct sockaddr_in *)&ifr.ifr_addr)->sin_addr));
    } else if (what == 2) {
        ioctl(fd, SIOCGIFDSTADDR, &ifr);
        sin = (struct sockaddr_in *)&ifr.ifr_dstaddr;
        strcpy(address, inet_ntoa(((struct sockaddr_in *)&ifr.ifr_dstaddr)->sin_addr));
    } else if (what == 3) {
        ioctl(fd, SIOCGIFBRDADDR, &ifr);
        sin = (struct sockaddr_in *)&ifr.ifr_broadaddr;
        strcpy(address, inet_ntoa(((struct sockaddr_in *)&ifr.ifr_broadaddr)->sin_addr));
    } else if (what == 4) {
        ioctl(fd, SIOCGIFNETMASK, &ifr);
        sin = (struct sockaddr_in *)&ifr.ifr_netmask;
        strcpy(address, inet_ntoa(((struct sockaddr_in *)&ifr.ifr_netmask)->sin_addr));
    } else {
        ioctl(fd, SIOCGIFADDR, &ifr);
        sin = (struct sockaddr_in *)&ifr.ifr_addr;
        strcpy(address, inet_ntoa(((struct sockaddr_in *)&ifr.ifr_addr)->sin_addr));
    }
    close(fd);
    return address;
}

const char *noah_net_get_ip_address(int device)
{
    return noah_net_get_address(device, 1);
}

const char *noah_net_get_dest_address(int device)
{
    return noah_net_get_address(device, 2);
}

const char *noah_net_get_broad_address(int device)
{
    return noah_net_get_address(device, 3);
}

const char *noah_net_get_netmask_address(int device)
{
    return noah_net_get_address(device, 4);
}

/* The mask that belongs to the class of an address */
static unsigned int get_netmask(unsigned int address)
{
    unsigned int mask;
    address = htonl(address);
    if ((address & 0xc0000000) == 0xc0000000)
        mask = ntohl(0xffffff00);
    else if (address & 0x80000000)
        mask = ntohl(0xffff0000);
    else if (!(address & 0x80000000))
        mask = ntohl(0xff000000);
    else
        mask = 0;
    return mask;
}

/* Not called */
static const char *get_broadcast(const char *ip)
{
    static char address[50] = "0.0.0.0";
    struct in_addr in;
    unsigned int broadcast;
    unsigned int mask;
    unsigned int addr;
    memset(address, 0, sizeof(address));
    strcpy(address, "0.0.0.0");
    addr = inet_aton(ip, &in);
    if (addr == 0) {
        printf("bad IP address: %s \n", ip);
        return address;
    }
    addr = in.s_addr;
    mask = get_netmask(addr);
    broadcast = (addr & mask) | ~mask;
    strcpy(address, inet_ntoa(*(struct in_addr *)&broadcast));
    return address;
}

/* key 0: an open network. 1: done, on the wireless device inside or else on the one at USB */
int noah_net_adhoc_create_group(const char *essid, const char *key)
{
    int ret = 0;
    const char *ip;
    const char *auth;
    const char *enc;
    if (key) {
        auth = "OPEN";
        enc = "WEP";
    } else {
        auth = "OPEN";
        enc = "NONE";
    }
    system("  killall -9 noah_wifi_auto_connect > /dev/null 2>&1 ");
    ret = noah_net_valid(3);
    if (ret) {
        noah_net_set_param(3, essid, auth, enc, "Adhoc", 0, key);
        ip = noah_net_calc_ip(3);
        noah_net_set_base_param(3, ip, "255.255.0.0", NULL);
    } else {
        ret = noah_net_valid(2);
        if (ret) {
            noah_net_set_param(2, essid, auth, enc, "Adhoc", 0, key);
            ip = noah_net_calc_ip(2);
            noah_net_set_base_param(2, ip, "255.255.0.0", NULL);
        }
    }
    return ret;
}

struct ethtool_value { __u32 cmd; __u32 data; };        /* of linux/ethtool.h */
#define ETHTOOL_GLINK 10

/* 1: a cable is in. Only for eth0 */
int noah_net_get_link_status(int device)
{
    int fd = -1;
    const char *name;
    struct ifreq ifr;
    struct ethtool_value value;
    if (device == 1) {
        name = "eth0";
        memset(&ifr, 0, sizeof(ifr));
        strcpy(ifr.ifr_name, name);
        fd = socket(AF_INET, SOCK_DGRAM, 0);
    } else {
        return 0;
    }
    if (fd < 0)
        return 0;
    value.cmd = ETHTOOL_GLINK;
    ifr.ifr_data = (char *)&value;
    if (ioctl(fd, SIOCETHTOOL, &ifr) == 0) {
        close(fd);              /* Vendor bug: only if ioctl() worked */
        if (value.data)
            return 1;
    }
    /* Vendor bug: no result */
#ifndef __mips__
    return 0;
#endif
}
#endif
