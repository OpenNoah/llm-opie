/*
 * np1kill: ends the programs that were started after the system start. /etc/init.d/rcS writes the list of the processes
 * of that time to /tmp/.proclist; all others get SIGKILL, except the names below.
 *   np1kill ap             not qpe, quicklauncher, runOpie and shells
 *   np1kill keep [FILE]    not the names in FILE (/mnt/Settings/.np1kill.conf)
 *   np1kill all            not runOpie and shells. Any other word does the same.
 * A second word "echo" prints the commands.
 * The names are searched in the last word of the command line as ps prints it. Without /tmp/.proclist nothing is
 * excluded by age. No check of the user or of the parent.
 *
 * NP1KILL_OLD: np1kill.old of the firmware, with "ps" instead of "/bin/busybox ps".
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define PROC_MAX        256
#define KEEP_MAX        256
#define KEEP_LEN        32

#ifdef NP1KILL_OLD
#define PS              "ps"
#else
#define PS              "/bin/busybox ps"
#endif

struct proc {
    int pid;
    int unused;
};

int num_of_keeps;
char keeps[KEEP_MAX][KEEP_LEN + 1];

int delete_file(void)
{
    return system("rm -rf /tmp/proclist?");
}

/* One name in each line; # or ; or a tab ends it. 1: no such file */
int init_keep_config(char *name)
{
    int len;
    int i;
    char *p;
    char *q;
    FILE *fp;
    char line[256];

    i = num_of_keeps = 0;
    fp = fopen(name, "r");
    if (fp == NULL)
        return 1;
    while (!feof(fp)) {
#ifdef __mips__
        fgets(line, 256, fp);           /* Vendor bug: the end of the file repeats the last line */
#else
        if (!fgets(line, 256, fp) || i >= KEEP_MAX)
            break;
#endif
        p = line;
        while (*p == ' ' || *p == '\t')
            p++;
        if (*p == '#')
            continue;
        q = p;
        while (*q) {
            if (*q == '\n' || *q == '#' || *q == '\t' || *q == ';')
                break;
            q++;
        }
        *q = 0;
        len = strlen(p) <= KEEP_LEN ? strlen(p) : KEEP_LEN;
        strncpy(keeps[i], p, len);      /* Vendor bug: no limit of i */
        keeps[i][KEEP_LEN] = 0;
        if (*p == 0)
            continue;
        i++;
    }
    num_of_keeps = i;
    fclose(fp);
    return 0;
}

int chk_keep_conf(char *name)
{
    int i;
    for (i = 0; i < num_of_keeps; i++) {
        if (strstr(name, keeps[i]))
            return 1;
    }
    return 0;
}

/* Lines "PID name"; the first is the head of ps. mode 2: keep, 1: ap, 0: all. Entries that are kept stay 0. */
int split(struct proc *procs, FILE *fp, int mode)
{
    int i = 1;
    char name[256];
    char number[16];
    int pid;

    fscanf(fp, "%s\t%s\n", number, name);
    while (!feof(fp)) {
        fscanf(fp, "%s\t%s\n", number, name);
        sscanf(number, "%d", &pid);
        if (mode == 2) {
            if (!chk_keep_conf(name))
                procs[i].pid = pid;
        } else if (mode == 1) {
            if (!strstr(name, "qpe") && !strstr(name, "quicklauncher") && !strstr(name, "runOpie") && !strstr(name, "-sh"))
                procs[i].pid = pid;
        } else {
            if (!strstr(name, "runOpie") && !strstr(name, "-sh"))
                procs[i].pid = pid;
        }
        i++;
        if (i >= PROC_MAX)
            break;
    }
    return i;
}

int killer_do(int mode, int echo)
{
    FILE *fp0, *fp1;
    int self;
    int i, j;
    int n0, n1;
    struct proc procs0[PROC_MAX];       /* of the system start */
    struct proc procs1[PROC_MAX];       /* now */
    char unused[256];
    char cmd[256];

    self = getpid();
    n0 = n1 = 0;
    for (i = 0; i < PROC_MAX; i++)
        procs0[i].pid = procs0[i].unused = procs1[i].pid = procs1[i].unused = 0;
    system("awk '{ print $1 \"\t\" $NF }'</tmp/.proclist  >/tmp/proclist0");
    system(PS " | awk '{print $1 \"\t\" $NF }' >/tmp/proclist1");
    fp0 = fopen("/tmp/proclist0", "r");
    if (fp0 == NULL) {
        delete_file();
        return 1;
    }
    fp1 = fopen("/tmp/proclist1", "r");
    if (fp1 == NULL) {
        fclose(fp0);
        delete_file();
        return 1;
    }
    n0 = split(procs0, fp0, mode);
    n1 = split(procs1, fp1, mode);
    fclose(fp0);
    fclose(fp1);
    delete_file();
    if (echo)
        system("ps");
    for (i = 0; i < n1; i++) {
        for (j = 0; j < n0; j++) {
            if (procs1[i].pid == procs0[j].pid) {
                procs1[i].pid = 0;
                break;
            }
        }
    }
    i = n1 - 2;                         /* without the last line, the awk of above */
    do {
        if (procs1[i].pid != 0 && procs1[i].pid != self) {
            sprintf(cmd, "kill -9 %d 2>/dev/null ", procs1[i].pid);
            system(cmd);
            if (echo)
                printf("%s\n", cmd);
        }
        i--;
    } while (i > 0);
#ifndef __mips__
    return 0;           /* the vendor's function has no result here, and main() does not use it */
#endif
}

char *defconf_name = "/mnt/Settings/.np1kill.conf";

int main(int argc, char **argv)
{
    int mode = 0;
    int echo = 0;

    if (argc == 1) {
        printf("Usage: %s [ap all media]\n", argv[0]);
        printf("cmd ap: kill qap\n");
        printf("cmd all: kill qap qpe quicklauncher\n");
        printf("np1kill keep\n", argv[0]);
        printf("        kill the process except that list in /mnt/Settings/.np1kill.conf file\n");
        printf("np1kill keep  <my.conf>\n", argv[0]);
        printf("        kill the process except that list in <my.conf> file\n");
        return 0;
    }
    if (argc == 3 && strstr(argv[2], "echo"))
        echo = 1;
    if (strstr(argv[1], "keep")) {
        mode = 2;
        if (argc == 3) {
            if (init_keep_config(argv[2]))
                return 0;
        } else {
            if (init_keep_config(defconf_name))
                return 0;
        }
    } else if (strstr(argv[1], "ap"))
        mode = 1;
    else if (strstr(argv[1], "all"))
        mode = 0;
    killer_do(mode, echo);
    return 0;
}
