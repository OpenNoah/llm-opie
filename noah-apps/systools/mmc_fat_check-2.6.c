/*
 * mmc_fat_check: prints the device of the memory card that is to be mounted, for hotplug and mmc_hotplug.sh. It reads
 * /proc/partitions only and does not open the card: "FAT" is not checked.
 * The first partition of 1 to 4 is taken. One block is an extended partition: then number 5, or nothing.
 */
#include <stdio.h>
#include <string.h>

/* Never called */
static int is_dos_partition(int t)
{
    return (t == 1 || t == 4 || t == 6 ||
            t == 0x0b || t == 0x0c || t == 0x0e);
}

int main(int argc, char **argv)
{
    static int counter = 0;
    static int csz[10] = { 0 };         /* blocks: the card, partitions 1 to 5 */
    char line[250] = { 0 };
    int unused1 = 0;
    char unused2[10] = { 0 };
    int major, minor, blocks;
    char name[100] = { 0 };
    int unused3;
    int unused4 = 0;
    int total = 0;
    unsigned int used = 0;
    FILE *fp;

    major = 0;
    minor = 0;
    blocks = 0;
    fp = NULL;
    fp = fopen("/proc/partitions", "r");
    if (fp) {
        while (fgets(line, 250, fp)) {
            counter++;
            if (counter > 0 && counter < 9)     /* RE: the head and the first partitions of the flash */
                continue;
            if (counter >= 15)
                break;
            if (sscanf(line, " %d %d %d %[^\n ]", &major, &minor, &blocks, name) != 4)
                continue;
            if (strcmp(name, "mmcblk0") == 0) {
                total = blocks;
                csz[0] = blocks;
            } else if (strncmp(name, "mmcblk0", 7) == 0) {
                used += blocks;
                if (strcmp(name, "mmcblk0p1") == 0)
                    csz[1] = blocks;
                else if (strcmp(name, "mmcblk0p2") == 0)
                    csz[2] = blocks;
                else if (strcmp(name, "mmcblk0p3") == 0)
                    csz[3] = blocks;
                else if (strcmp(name, "mmcblk0p4") == 0)
                    csz[4] = blocks;
                else if (strcmp(name, "mmcblk0p5") == 0)
                    csz[5] = blocks;
            }
        }
        fclose(fp);
    }

    if (csz[1]) {
        if (csz[1] > 1)
            printf("/dev/mmcblk0p1");
        else if (csz[1] == 1) {
            if (csz[5])
                printf("/dev/mmcblk0p5");
        }
    } else if (csz[2]) {
        if (csz[2] > 1)
            printf("/dev/mmcblk0p2");
        else if (csz[2] == 1) {
            if (csz[5])
                printf("/dev/mmcblk0p5");
        }
    } else if (csz[3]) {
        if (csz[3] > 1)
            printf("/dev/mmcblk0p3");
        else if (csz[3] == 1) {
            if (csz[5])
                printf("/dev/mmcblk0p5");
        }
    } else if (csz[4]) {
        if (csz[4] > 1)
            printf("/dev/mmcblk0p4");
        else if (csz[4] == 1) {
            if (csz[5])
                printf("/dev/mmcblk0p5");
        }
    } else
        printf("/dev/mmcblk0");
    return 0;
}
