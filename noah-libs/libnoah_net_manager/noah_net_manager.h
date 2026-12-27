/* libnoah_net_manager.so. The vendor's header is not known: names of the types and arguments are ours. */
#ifndef NOAH_NET_MANAGER_H
#define NOAH_NET_MANAGER_H

/* device: 1 = eth0 (USB), 2 = rausb0 (USB, wireless), 3 = spiwlan0 (wireless, inside) */

typedef struct net_site {
    char essid[50];
    char auth[25];
    char enc[80];
    char type[10];              /* "Infra" or "Adhoc" */
    char mac[31];
    int channel;
    int quality;                /* per cent */
} net_site;

#ifdef __cplusplus
extern "C" {
#endif

unsigned int noah_net_valid(int device);        /* 1: there is such a device */
int noah_net_enable(int device);                /* 1: done */
int noah_net_disable(int device);
int noah_net_scan_site(int device, net_site *sites);    /* up to 50 */
int noah_net_set_channel(int device, int channel);
int noah_net_set_param(int device, const char *essid, const char *auth, const char *enc, const char *type,
                       int channel, const char *key);
int noah_net_check_connected(int device, const char *address);
const char *noah_net_calc_ip(int device);
#ifndef NET_MANAGER_OLD
const char *noah_net_connecting_essid(int device);
int noah_net_set_base_param(int device, const char *ip, const char *netmask, const char *gateway);
int noah_net_autoconf(int device, char *text);
const char *noah_net_get_address(int device, int what);
const char *noah_net_get_ip_address(int device);
const char *noah_net_get_dest_address(int device);
const char *noah_net_get_broad_address(int device);
const char *noah_net_get_netmask_address(int device);
int noah_net_adhoc_create_group(const char *essid, const char *key);
int noah_net_get_link_status(int device);       /* 1: a cable is in */
#endif

#ifdef __cplusplus
}
#endif

#endif
