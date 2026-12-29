/*
 * flushcache DEVICE: writes the buffers of a block device out and drops them (BLKFLSBUF, for root).
 * The vendor's busybox runs "/sbin/flushcache /dev/ubiblock6" (the user's disk) at the end of each sync.
 */
#include <stdio.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/ioctl.h>
#include <linux/fs.h>

int main(int argc, char **argv)
{
    int fd;

    if (argc != 2) {
        printf("Usage:%s device name(full path)\n", argv[0]);
        return -1;
    }
    fd = open(argv[1], O_RDONLY);
    if (fd == -1) {
        printf("Open %s failed\n", argv[1]);
        return -1;
    }
    if (ioctl(fd, BLKFLSBUF) == -1)
        printf("flush catche failed\n");
    close(fd);
    return 0;
}
