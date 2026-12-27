/* main.c: the vendor's own test, left in the library. */
#include <unistd.h>
#include "nhipmsg.h"

int main(void)
{
    UserInfo info;

    memset(&info, 0, sizeof(info));
    gethostsockaddr(&info.id);
    info.state = 0;
    info.image = 1;
    strncpy(info.number, "hello i come sdfdkill", 20);
    strncpy(info.name, "DaQing petrol univers", 20);
    strcpy(info.text, "lalallawwww oooo dfsldfjsldf,, sdfsdfsdfsdf  sdfsdfsdfsdfsdfsdfsdfsdfsdfsdf sdfsdf ");
    UI_InitDevice(&info);
    usleep(200000);
    while (1)
        ;
    return 0;
}
