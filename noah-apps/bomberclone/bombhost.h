/* bombhost.h - included before each source in host builds: files are the
 * device's (noahcfile.h), the settings in /mnt/Settings. */
#ifndef BOMBHOST_H
#define BOMBHOST_H
#include <dirent.h>
#include "noahcfile.h"

static inline DIR *bombOpendir(const char *p)
{
    char b[PATH_MAX];
    return opendir(noahCPath(p, b, sizeof b));
}
#define opendir(p) bombOpendir(p)
#define getenv(name) ((char *)"/mnt/Settings")      /* only HOME */

/* The menu of the network game: why it is left out */
#ifdef __cplusplus
extern "C"
#endif
void bombNoNetwork(void);
#endif
