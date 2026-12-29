/*
 * znbdc.c: ZNBDC_*, WM* and others, the intelligent word trainer (智能背单词).
 * The words come from fjxx.c (GradeLearn.bin, grades 1 to 24) and grade.c
 * (FenJDict.bin, grades 25 to 31); a grade is divided into teams of 30 words.
 * What the user did is in ZNBDCMemory.ini, 0x37df bytes, which is written
 * here:
 *   +0x00  the positions of the settings, the history and the review list, 0
 *   +0x10  the settings (5 bytes)
 *   +0x15  the positions of the 31 grades: the number of teams (16 bits) and
 *          a struct ZnbdcTime for each
 *   then   the history: 1281 struct ZnbdcTeam
 *   then   the review list: the day it was made (struct ZnbdcTime) and 1281
 *          struct ZnbdcTeam
 * Names of variables, parameters and fields are ours.
 */
#include "engine.h"

#include <time.h>

int FJXX_GetEntryByIndex(unsigned int grade, unsigned int index, void *entry);
unsigned int FJXX_GetEntryCount(unsigned int grade);
int FJXX_DictInit(const char *file);
int FJXX_DictFinal(void);
int GRADE_GetEntryByIndex(unsigned int grade, unsigned int index, void *entry);
unsigned int GRADE_GetEntryCount(unsigned int grade);
int GRADE_DictInit(const char *file);
int GRADE_DictFinal(void);

#define GRADES          31
#define TEAMWORDS       30
#define TEAMS           1281            /* of all grades (GRADTEAMCOUNT) */
#define CONFIGSIZE      0x37df
#define CONFIGFILE      "ZNBDCMemory.ini"

/* The open configuration (5 bytes, packed). */
struct ZnbdcConfig {
    unsigned char inited;
    FILE *fp;
} __attribute__((packed));

/* A team of words. */
struct ZnbdcTeam {
    unsigned char grade;        /* 1 to 31, 0: free */
    unsigned short team;        /* from 1 on */
} __attribute__((packed));

/* When a team was learnt last. */
struct ZnbdcTime {
    unsigned short year;
    unsigned char month;
    unsigned char day;
    unsigned char level;        /* how often, at most 7 */
} __attribute__((packed));

/* An entry of the history or review list as the program gets it. */
struct ZnbdcItem {
    struct ZnbdcTeam team;
    struct ZnbdcTime time;
} __attribute__((packed));

struct ZnbdcSetting {
    unsigned char b[5];
};

/* An entry of the two dictionaries, and how GetEntryByGradTeamIndex returns
   both. */
struct FjxxEntry {
    char word[0xff];
    char pinyin[0xff];
    char text[0x200];
};

struct GradeEntry {
    char word[0x80];
    char attr[0x80];
    char pinyin[0xff];
    char text[0xff];
};

struct ZnbdcEntry {
    char word[0xff];
    char pinyin[0xff];
    char text[0x200];
    char attr[0x80];            /* grades 25 to 31 only */
};

/* The number in grade.c of grades 25 to 31. */
int GRADEMAP[7] = { 5, 6, 14, 15, 16, 12, 13 };

static struct ZnbdcConfig *s_config;
static unsigned int s_teams;
static unsigned int s_history;
static unsigned int s_review;

unsigned int znbdc_GetFenzuCount(unsigned int grade);

int WMReadUserSetting(struct ZnbdcSetting *setting);
int WMModifyUserSetting(struct ZnbdcSetting *setting);
int userRemoveAllHistory(void);
int userRemoveHistory(struct ZnbdcTeam *which);
unsigned short GetHistoryCount(void);
static int ZnbdcGetTime(struct ZnbdcTeam *team, struct ZnbdcTime *time);
static int ZnbdcClearTime(struct ZnbdcTeam *team);
int GetHistory(struct ZnbdcItem *items, unsigned short count);
int removeReview(struct ZnbdcTeam *which);
int userRemoveReview(struct ZnbdcTeam *team);
static unsigned int ZnbdcGetEntryCount(unsigned int grade);
int userRemoveAllReview(void);
unsigned int znbdc_GetFenzuCountIndex(unsigned int grade, unsigned short *last);
int GetEntryByGradTeamIndex(struct ZnbdcTeam *which, int index, struct ZnbdcEntry *entry);
int WMModifySleightHistory(struct ZnbdcTeam *team);
static int ZnbdcIsDue(struct ZnbdcTeam *team);
int WMScanReviewLib(void);
int GetReview(struct ZnbdcItem *items, unsigned short count);
unsigned short GetReviewCount(void);
int WMResetConfig(const char *file);
int ZNBDC_DictFinal(void);
int ZNBDC_DictInit(const char *grade, int unused, const char *fjxx, const char *config);

/* Puts a team in the first free place of the history, if it is not there. */
static int ZnbdcAddHistory(struct ZnbdcTeam *which)
{
    unsigned int addr = 0;
    struct ZnbdcTeam *team;
    FILE *fp;
    int i;

    fp = s_config->fp;
    if (fp == 0) {
        puts("ERR:增加学习历史记录时打开配置文件失败!");
        return 0;
    }
    fseek(fp, 4, SEEK_SET);
    if (fread(&addr, 4, 1, fp) != 1) {
        puts("ERR:增加历史记录时读取地址失败!");
        return 0;
    }
    fseek(fp, addr, SEEK_SET);
    team = malloc(sizeof(*team));
    for (i = 0; i < TEAMS; i++) {
        memset(team, 0, sizeof(*team));
        fread(team, sizeof(*team), 1, fp);
        if (which->grade == team->grade && team->team == which->team)
            break;
        if (team->grade == 0 || team->team == 0) {
            fseek(fp, -3, SEEK_CUR);
            fwrite(which, sizeof(*which), 1, fp);
            break;
        }
    }
    free(team);
    return 1;
}

/* A team was learnt today: its date and level. Returns 1, 0 on failure.
   Vendor quirk: the memory for the date is not freed. */
static int ZnbdcSetTime(struct ZnbdcTeam *team)
{
    int addr = 0;
    int count;
    time_t now;
    struct tm tm;
    struct ZnbdcTime *date;
    FILE *fp;

    fp = s_config->fp;
    if (fp == 0) {
        printf("ERR: 配置文件%s不存在!\n", CONFIGFILE);
        return 0;
    }
    fseek(fp, 0, SEEK_END);
    if (ftell(fp) != CONFIGSIZE) {
        printf("ERR: 配置文件%s错误!\n", CONFIGFILE);
        return 0;
    }
    count = 0;
#ifndef __mips__
    if (team->grade > 31)
        return 0;
#endif
    addr = team->grade * 4 + 0x11;
    fseek(fp, addr, SEEK_SET);
    addr = 0;
    if (fread(&addr, 4, 1, fp) != 1) {
        printf("ERR:地址%d读取错误!\n", addr);
        return 0;
    }
    fseek(fp, addr, SEEK_SET);
    if (fread(&count, 2, 1, fp) != 1 || count < team->team) {
        printf("ERR:分级%d的分组数%d读取错误,或者传入的分级分组非法!\n", team->grade, count);
        return 0;
    }
    addr = (team->team - 1) * 5 + addr + 2;
    fseek(fp, addr, SEEK_SET);
    date = malloc(sizeof(*date));
    if (date == 0)
        return 0;
    memset(date, 0, sizeof(*date));
    if (fread(date, sizeof(*date), 1, fp) != 1) {
        puts("ERR:读取历史信息失败!");
        return 0;
    }
    fseek(fp, -5, SEEK_CUR);
    time(&now);
    tm = *localtime(&now);
    date->year = tm.tm_year + 1900;
    date->month = tm.tm_mon + 1;
    date->day = tm.tm_mday;
    if (date->level < 7)
        date->level++;
    fwrite(date, sizeof(*date), 1, fp);
    return 1;
}

/* Puts a team in the first free place of the review list, if it is not
   there. */
static int ZnbdcAddReview(struct ZnbdcTeam *which)
{
    unsigned int addr = 0;
    struct ZnbdcTeam *team;
    FILE *fp;
    int i;

    fp = s_config->fp;
    if (fp == 0) {
        puts("ERR:增加复习队列时打开配置文件失败!");
        return 0;
    }
    fseek(fp, 0, SEEK_END);
    if (ftell(fp) != CONFIGSIZE) {
        printf("ERR: 配置文件%s错误!\n", CONFIGFILE);
        return 0;
    }
    fseek(fp, 8, SEEK_SET);
    if (fread(&addr, 4, 1, fp) != 1) {
        puts("ERR:增加复习队列时读取地址失败!");
        return 0;
    }
    addr += sizeof(struct ZnbdcTime);
    fseek(fp, addr, SEEK_SET);
    team = malloc(sizeof(*team));
    for (i = 0; i < TEAMS; i++) {
        memset(team, 0, sizeof(*team));
        fread(team, sizeof(*team), 1, fp);
        if (feof(fp)) {
            puts("ERR:增加复习队列时读取文件异常结束!");
            return 0;
        }
        if (which->grade == team->grade && team->team == which->team)
            break;
        if (team->grade == 0 || team->team == 0) {
            fseek(fp, -3, SEEK_CUR);
            fwrite(which, sizeof(*which), 1, fp);
            break;
        }
    }
    free(team);
    return 1;
}

static int ZnbdcConfigFinal(void)
{
    if (s_config) {
        if (s_config->inited) {
            if (fclose(s_config->fp)) {
                printf("CONFIG_DictFinal:fclose");
                return 0;
            }
            free(s_config);
            s_config = 0;
        } else {
            printf("ERR:ptDict->bInited的值为%d!\n", s_config->inited);
            return 0;
        }
    }
    return 1;
}

/* Opens the configuration; one of the wrong size is replaced. */
static int ZnbdcConfigInit(const char *file)
{
    FILE *fp;
    unsigned short i;
    int n;
    int len;
    long size;
    unsigned char ok;

    if (s_config && s_config->inited)
        return 1;
    fp = fopen(file, "rb+");
    if (fp == 0) {
        fp = fopen(file, "wb+");
        if (fp == 0) {
            puts("ERR:配置文件不存在且不能够创建!");
            return 0;
        }
    } else {
        fseek(fp, 0, SEEK_END);
        size = ftell(fp);
        len = 0xcf;
        for (i = 1; i <= GRADES; i++) {
            n = znbdc_GetFenzuCount(i);
            if (n == 0) {
                puts("ERR:获取分组数失败!");
                return 0;
            }
            len += n * 5;
        }
        len += TEAMS * 3 * 2 + 5;
        if (size == len) {
            s_config = malloc(sizeof(*s_config));
            if (s_config == 0) {
                puts("T_ZnbdcEngine:out of memory");
                return 0;
            }
            memset(s_config, 0, sizeof(*s_config));
            s_config->fp = fp;
            s_config->inited = 1;
            return 1;
        }
        puts("WAR:配置文件长度变化了，重新生成配置文件!");
        fclose(fp);
        remove(file);
        fp = fopen(file, "wb+");
        if (fp == 0) {
            puts("ERR:新建配置文件打开失败!");
            return 0;
        }
    }
    fclose(fp);
    puts("WAR:需要重新生成配置文件!");
    ok = WMResetConfig(file);
    if (ok == 0)
        return 0;
    return 1;
}

/* grade: FenJDict.bin, fjxx: GradeLearn.bin, config: ZNBDCMemory.ini. Returns
   1, 0 on failure. Residual, 2 lines, in ZnbdcConfigInit, which is inlined
   here: the vendor cuts the grade to 16 bits after each step; it ends at 32. */
int ZNBDC_DictInit(const char *grade, int unused, const char *fjxx, const char *config)
{
    int r;

    r = GRADE_DictInit(grade);
    if (r == 0) {
        printf("ERR: 分级引擎(> 24)初始化失败,返回值:%d!\n", r);
        return 0;
    }
    r = FJXX_DictInit(fjxx);
    if (r == 0) {
        printf("ERR: 分级引擎(<=24)初始化失败,返回值:%d!\n", r);
        return 0;
    }
    r = ZnbdcConfigInit(config);
    if (r == 0) {
        printf("ERR: 配置文件引擎初始化失败,返回值:%d!\n", r);
        return 0;
    }
    return 1;
}

/* A team was learnt today. Returns 1, 0 on failure. Vendor quirk: the grade is
   not checked; one above 31 takes its position from the data behind the table
   and can overwrite any part of the file. */
int WMModifySleightHistory(struct ZnbdcTeam *team)
{
    if (ZnbdcSetTime(team) == 0)
        return 0;
    return ZnbdcAddHistory(team);
}

/* Returns 1, 0 on failure. */
int ZNBDC_DictFinal(void)
{
    int r;

    r = GRADE_DictFinal();
    if (r == 0) {
        printf("ERR: 分级引擎(>24)销毁失败,返回值:%d!\n", r);
        return 0;
    }
    r = FJXX_DictFinal();
    if (r == 0) {
        printf("ERR: 分级引擎(<=24)销毁失败,返回值:%d!\n", r);
        return 0;
    }
    r = ZnbdcConfigFinal();
    if (r == 0) {
        printf("ERR: 配置文件引擎销毁失败,返回值:%d!\n", r);
        return 0;
    }
    return 1;
}

/* Writes a new configuration to the existing file and opens it. Returns 1, 0
   on failure. */
/* Residual, 24 lines: s_config is read again before the memset, and the order of the
   first stores into setting. The harness takes 29 of the vendor's 32 branch directions;
   the others are s_config allocated without memory, and two loops without teams. */
int WMResetConfig(const char *file)
{
    unsigned short teams = 0;
    unsigned int addr = 0;
    struct ZnbdcSetting *setting;
    struct ZnbdcTime *time;
    struct ZnbdcTeam *team;
    FILE *fp;
    int table;
    int i;
    int r;
    unsigned short k;

    puts("WAR:重新生成配置文件!");
    fp = fopen(file, "rb+");
    if (fp == 0)
        return 0;
    if (s_config == 0) {
        s_config = malloc(sizeof(*s_config));
        if (s_config == 0) {
            puts("T_ZnbdcEngine:out of memory");
            return 0;
        }
    }
    memset(s_config, 0, sizeof(*s_config));
    s_config->fp = fp;
    for (k = 0; k < 4; k++)
        fwrite(&addr, 4, 1, fp);
    addr = ftell(fp);
    fseek(fp, 0, SEEK_SET);
    fwrite(&addr, 4, 1, fp);
    fseek(fp, addr, SEEK_SET);
    setting = malloc(sizeof(*setting));
    if (setting == 0)
        return 0;
    setting->b[0] = 1;
    setting->b[1] = 1;
    setting->b[2] = 0;
    setting->b[3] = 0;
    setting->b[4] = 0;
    r = fwrite(setting, 1, 5, fp);
    fflush(fp);
    if (r != 5) {
        remove(CONFIGFILE);
        free(setting);
        return 0;
    }
    free(setting);
    time = malloc(sizeof(*time));
    if (time == 0)
        return 0;
    memset(time, 0, sizeof(*time));
    fseek(fp, 0x15, SEEK_SET);
    table = ftell(fp);
    addr = 0;
    for (k = 0; k < GRADES; k++)
        fwrite(&addr, 1, 4, fp);
    s_teams = 0;
    for (i = 1; i <= GRADES; i++) {
        addr = ftell(fp);
        fseek(fp, table + (i - 1) * 4, SEEK_SET);
        fwrite(&addr, 4, 1, fp);
        fflush(fp);
        fseek(fp, addr, SEEK_SET);
        teams = znbdc_GetFenzuCount(i & 0xffff);
        printf("dict id i  count is %d, %d\n", i, teams);
        s_teams += teams;
        fwrite(&teams, 2, 1, fp);
        for (k = 0; k < teams; k++)
            fwrite(time, sizeof(*time), 1, fp);
    }
    if (s_teams != TEAMS) {
        printf("WAR:GRADTEAMCOUNT宏定义需修改为:%d", s_teams);
        return 0;
    }
    s_history = ftell(fp);
    fseek(fp, 4, SEEK_SET);
    fwrite(&s_history, 4, 1, fp);
    fseek(fp, s_history, SEEK_SET);
    team = malloc(sizeof(*team));
    memset(team, 0, sizeof(*team));
    for (k = 0; k < s_teams; k++)
        fwrite(team, sizeof(*team), 1, fp);
    s_review = ftell(fp);
    fseek(fp, 8, SEEK_SET);
    fwrite(&s_review, 4, 1, fp);
    fseek(fp, s_review, SEEK_SET);
    fwrite(time, sizeof(*time), 1, fp);
    for (k = 0; k < s_teams; k++)
        fwrite(team, sizeof(*team), 1, fp);
    free(time);
    free(team);
    s_config->inited = 1;
    puts("WAR:重新生成配置文件成功!");
    return 1;
}

/* Once a day: puts all teams that are due on the review list. Returns 1, 0 on
   failure. */
int WMScanReviewLib(void)
{
    unsigned int addr;
    time_t now;
    struct tm tm;
    struct ZnbdcTime *date;
    struct ZnbdcTeam *team;
    FILE *fp;
    int i;
    int k;
    int n;

    fp = s_config->fp;
    if (fp == 0) {
        puts("ERR:扫描复习队列时打开配置文件失败!");
        return 0;
    }
    addr = 0;
    fseek(fp, 0, SEEK_END);
    if (ftell(fp) != CONFIGSIZE) {
        printf("ERR: 配置文件%s错误!\n", CONFIGFILE);
        return 0;
    }
    fseek(fp, 8, SEEK_SET);
    if (fread(&addr, 4, 1, fp) != 1) {
        puts("ERR:扫描复习队列时读取地址失败!");
        return 0;
    }
    fseek(fp, addr, SEEK_SET);
    date = malloc(sizeof(*date));
    memset(date, 0, sizeof(*date));
    fread(date, sizeof(*date), 1, fp);
    time(&now);
    memcpy(&tm, localtime(&now), sizeof(tm));
    if (date->day == tm.tm_mday && date->month == tm.tm_mon + 1 && date->year == tm.tm_year + 1900) {
        free(date);
        return 1;
    }
    date->year = tm.tm_year + 1900;
    date->month = tm.tm_mon + 1;
    date->day = tm.tm_mday;
    fseek(fp, -5, SEEK_CUR);
    fwrite(date, sizeof(*date), 1, fp);
    free(date);
    team = malloc(sizeof(*team));
    memset(team, 0, sizeof(*team));
    for (i = 1; i <= GRADES; i++) {
        team->grade = i;
        n = znbdc_GetFenzuCount(team->grade);
        if (n == 0) {
            puts("ERR:获取分组失败!");
            return 0;
        }
        for (k = 1; k <= n; k++) {
            team->team = k;
            ZnbdcIsDue(team);
            if (ZnbdcIsDue(team)) {
                if (ZnbdcAddReview(team) == 0) {
                    puts("ERR:增加复习分级分组失败!");
                    free(team);
                    return 0;
                }
            }
        }
    }
    free(team);
    return 1;
}

/* The number of words of a grade, -1 on failure. */
static unsigned int ZnbdcGetEntryCount(unsigned int grade)
{
    int id = (short)grade;
    unsigned int n;

    if (id < 1 || id > GRADES) {
        printf("ERR:传入的分级序号:%d不对!\n", id);
        return -1;
    }
    if (id >= 25)
        n = GRADE_GetEntryCount(GRADEMAP[id - 25]);
    else
        n = FJXX_GetEntryCount(id);
    printf("znbdc_GetEntryCount id count %d, %d\n", grade, n);
    if (n == 0)
        return -1;
    return n;
}

/* The number of teams of a grade, 0 on failure; *last gets the number of
   words in the last one. */
unsigned int znbdc_GetFenzuCountIndex(unsigned int grade, unsigned short *last)
{
    unsigned int n;
    unsigned int teams;

    n = ZnbdcGetEntryCount(grade);
    if (n == 0 || n == -1) {
        printf("ERR:获取分级:%d的主词个数失败!\n", grade);
        return 0;
    }
    teams = n / TEAMWORDS;
    if (n % TEAMWORDS != 0) {
        teams++;
        *last = n % TEAMWORDS;
    } else {
        *last = TEAMWORDS;
    }
    return teams;
}

int userRemoveAllReview(void)
{
    unsigned int addr = 0;
    struct ZnbdcTeam *team;
    FILE *fp;
    int i;
    unsigned int k;
    unsigned int n;

    team = malloc(sizeof(*team));
    if (team == 0) {
        puts("ERR:删除所有复习信息是分配内存失败!");
        return 0;
    }
    fp = s_config->fp;
    if (fp == 0) {
        puts("ERR:删除复习队列时打开配置文件失败!");
        return 0;
    }
    fseek(fp, 0, SEEK_END);
    if (ftell(fp) != CONFIGSIZE) {
        printf("ERR: 配置文件%s错误!\n", CONFIGFILE);
        return 0;
    }
    fseek(fp, 8, SEEK_SET);
    if (fread(&addr, 4, 1, fp) != 1) {
        puts("ERR:删除复习队列时读取地址失败!");
        return 0;
    }
    addr += sizeof(struct ZnbdcTime);
    fseek(fp, addr, SEEK_SET);
    memset(team, 0, sizeof(*team));
    for (i = 1; i <= TEAMS; i++) {
        if (fwrite(team, sizeof(*team), 1, fp) != 1) {
            puts("ERR:删除复习队列失败!");
            free(team);
            return 0;
        }
    }
    for (i = 1; i <= GRADES; i++) {
        team->grade = i & 0xff;
        n = znbdc_GetFenzuCount(team->grade);
        if (n == 0) {
            puts("ERR:获取分级分组数失败!");
            return 0;
        }
        for (k = 1; k <= n; k++) {
            team->team = k;
            ZnbdcClearTime(team);
        }
    }
    free(team);
    return 1;
}

/* The history; count has to be GetHistoryCount()'s. Returns 1, 0 on failure.
   Vendor quirks: only half of items is cleared and only four of the five
   bytes of time (sizeof a pointer, probably); the memory is not freed on most
   failures; a list with more than count entries is written past the end of
   items before the number is compared. */
/* Residual, 2 lines: the place of one lbu. */
int GetHistory(struct ZnbdcItem *items, unsigned short count)
{
    unsigned int addr;
    struct ZnbdcTime *time;
    struct ZnbdcTeam *team;
    FILE *fp;
    int i;
    struct ZnbdcItem *p;
    int r;
    unsigned short n;

    fp = s_config->fp;
    addr = 0;
    if (count == 0) {
        puts("WAR:传入的历史参数个数为0，不必获取纪录!");
        return 0;
    }
    if (items == 0) {
        puts("ERR:传入的指针为空!");
        return 0;
    }
    time = malloc(sizeof(*time));
    if (time == 0) {
        puts("ERR:获取复习队列时分配ptdatetimes的内存失败!");
        return 0;
    }
    fseek(fp, 4, SEEK_SET);
    if (fread(&addr, 4, 1, fp) != 1) {
        puts("ERR:获取复习队列地址失败!");
        return 0;
    }
    fseek(fp, addr, SEEK_SET);
    team = malloc(sizeof(*team));
    if (team == 0) {
        puts("ERR:内存分配失败!");
        return 0;
    }
    memset(items, 0, count * sizeof(items));
    n = 0;
    p = items;
    for (i = 0; i < TEAMS; i++) {
        fseek(fp, addr, SEEK_SET);
        memset(team, 0, sizeof(*team));
        r = fread(team, sizeof(*team), 1, fp);
        addr = ftell(fp);
        if (r != 1) {
            puts("ERR:读取历史队列失败!");
            return 0;
        }
        if (team->grade != 0 && team->team != 0) {
#ifndef __mips__
            if (n >= count) {
                puts("ERR:传入的个数与实际不符!");
                free(team);
                free(time);
                return 0;
            }
#endif
            p->team = *team;
            memset(time, 0, 4);      /* vendor: sizeof(time), a pointer, not the 5 bytes of *time */
            if (ZnbdcGetTime(team, time) == 0) {
                printf("ERR:获取分级%d分组%d的熟练度信息失败!\n", team->grade, team->team);
                return 0;
            }
            p->time.year = time->year;
            p->time.month = time->month;
            p->time.day = time->day;
            p->time.level = time->level;
            n++;
            p++;
        }
        if ((team->grade == 0 && team->team != 0) || (team->grade != 0 && team->team == 0)) {
            printf("ERR:历史队列有脏数据,分级:%d分组:%d!\n", team->grade, team->team);
            return 0;
        }
    }
    if (count != n) {
        puts("ERR:获取到的历史队列纪录个数不符!");
        free(team);
        free(time);
        return 0;
    }
    free(team);
    free(time);
    return 1;
}

/* Whether a team is due for review: 1, 2, 4... times learnt and at least 1,
   3, 7, 15, 30 or 60 days ago. Vendor quirks: a clock set back prints the
   error for too long a time and goes on with -1 days; the memory for the date
   is not freed unless the level is 0 or 7. */
static int ZnbdcIsDue(struct ZnbdcTeam *team)
{
    int addr = 0;
    int count;
    time_t now;
    struct tm tm;
    struct tm then;
    struct tm today;
    time_t t1;
    time_t t2;
    double diff;
    int days;
    int level;
    struct ZnbdcTime *date;
    FILE *fp;

    fp = s_config->fp;
    if (fp == 0) {
        printf("ERR: 配置文件%s不存在!\n", CONFIGFILE);
        return 0;
    }
    fseek(fp, 0, SEEK_END);
    if (ftell(fp) != CONFIGSIZE) {
        printf("ERR: 配置文件%s错误!\n", CONFIGFILE);
        return 0;
    }
    count = 0;
#ifndef __mips__
    if (team->grade > 31)
        return 0;
#endif
    addr = team->grade * 4 + 0x11;
    fseek(fp, addr, SEEK_SET);
    addr = 0;
    if (fread(&addr, 4, 1, fp) != 1) {
        printf("ERR:地址%d读取错误!\n", addr);
        return 0;
    }
    fseek(fp, addr, SEEK_SET);
    if (fread(&count, 2, 1, fp) != 1 || count < team->team) {
        printf("ERR:分级%d的分组数%d读取错误!\n", team->grade, count);
        return 0;
    }
    addr = (team->team - 1) * 5 + addr + 2;
    fseek(fp, addr, SEEK_SET);
    date = malloc(sizeof(*date));
    if (date == 0)
        return 0;
    memset(date, 0, sizeof(*date));
    fread(date, sizeof(*date), 1, fp);
    level = date->level;
    if (level == 0 || level == 7) {
        free(date);
        return 0;
    }
    memset(&then, 0, sizeof(then));
    memset(&today, 0, sizeof(today));
    then.tm_mday = date->day;
    then.tm_mon = date->month - 1;
    then.tm_year = date->year - 1900;
    t1 = mktime(&then);
    time(&now);
    tm = *localtime(&now);
    today.tm_mday = tm.tm_mday;
    today.tm_mon = tm.tm_mon;
    today.tm_year = tm.tm_year;
    t2 = mktime(&today);
    diff = difftime(t2, t1);
    if (diff > 4294967294.0) {
        printf("ERR:时间差%lf过大!\n", diff);
        days = -1;
    } else {
        days = (unsigned int)diff / 86400;
        if (days == 0)
            return 0;
    }
    if (level == 1) {
        if (days >= 1)
            return 1;
    } else if (level == 2) {
        if (days >= 3)
            return 1;
    } else if (level == 3) {
        if (days >= 7)
            return 1;
    } else if (level == 4) {
        if (days >= 15)
            return 1;
    } else if (level == 5) {
        if (days >= 30)
            return 1;
    } else if (level == 6) {
        if (days >= 60)
            return 1;
    }
    printf("ERR:熟练度:%d, 日期差:%d分级判读错误!\n", level, days);
    ftell(fp);
    return 0;
}

unsigned short GetReviewCount(void)
{
    unsigned int addr;
    struct ZnbdcTeam *team;
    FILE *fp;
    unsigned short n;
    int i;

    fp = s_config->fp;
    addr = 0;
    if (WMScanReviewLib() == 0) {
        puts("ERR:复习队列扫描更新失败!");
        return 0;
    }
    fseek(fp, 8, SEEK_SET);
    if (fread(&addr, 4, 1, fp) != 1) {
        puts("ERR:获取复习队列地址失败!");
        return 0;
    }
    addr += sizeof(struct ZnbdcTime);
    fseek(fp, addr, SEEK_SET);
    team = malloc(sizeof(*team));
    if (team == 0) {
        puts("ERR:内存分配失败!");
        return 0;
    }
    n = 0;
    for (i = 0; i < TEAMS; i++) {
        memset(team, 0, sizeof(*team));
        if (fread(team, sizeof(*team), 1, fp) != 1) {
            puts("ERR:读取复习队列失败!");
            return 0;
        }
        if (team->grade != 0 && team->team != 0)
            n++;
        if ((team->grade == 0 && team->team != 0) || (team->grade != 0 && team->team == 0)) {
            puts("ERR:复习队列有脏数据!");
            return 0;
        }
    }
    free(team);
    return n;
}

/* The number of teams of a grade, 0 on failure. */
unsigned int znbdc_GetFenzuCount(unsigned int grade)
{
    unsigned int n;
    unsigned int teams;

    n = ZnbdcGetEntryCount(grade);
    if (n == 0 || n == -1) {
        puts("ERR:获取主词个数失败!");
        return 0;
    }
    teams = n / TEAMWORDS;
    if (n % TEAMWORDS != 0)
        teams++;
    return teams;
}

static int ZnbdcClearTime(struct ZnbdcTeam *team)
{
    int addr = 0;
    int count;
    struct ZnbdcTime *time;
    FILE *fp;

    fp = s_config->fp;
    if (fp == 0) {
        printf("ERR: 配置文件%s不存在!\n", CONFIGFILE);
        return 0;
    }
    fseek(fp, 0, SEEK_END);
    if (ftell(fp) != CONFIGSIZE) {
        printf("ERR: 配置文件%s错误!\n", CONFIGFILE);
        return 0;
    }
    count = 0;
#ifndef __mips__
    if (team->grade > 31)
        return 0;
#endif
    addr = team->grade * 4 + 0x11;
    fseek(fp, addr, SEEK_SET);
    addr = 0;
    if (fread(&addr, 4, 1, fp) != 1) {
        printf("ERR:地址%d读取错误!\n", addr);
        return 0;
    }
    fseek(fp, addr, SEEK_SET);
    if (fread(&count, 2, 1, fp) != 1 || count < team->team) {
        printf("ERR:分级%d的分组数%d读取错误,或者传入的分级分组非法!\n", team->grade, count);
        return 0;
    }
    addr = (team->team - 1) * 5 + addr + 2;
    fseek(fp, addr, SEEK_SET);
    time = malloc(sizeof(*time));
    if (time == 0)
        return 0;
    memset(time, 0, sizeof(*time));
    if (fwrite(time, sizeof(*time), 1, fp) != 1) {
        puts("ERR:将历史信息置0失败!");
        free(time);
        return 0;
    }
    free(time);
    return 1;
}

/* Word index (1 to 30) of a team. Returns 1, 0 on failure. */
int GetEntryByGradTeamIndex(struct ZnbdcTeam *which, int index, struct ZnbdcEntry *entry)
{
    unsigned short last = 0;
    int grade;
    int team;
    int teams;
    struct FjxxEntry *fjxx;
    struct GradeEntry *gr;

    if (which == 0) {
        puts("ERR:分级分组指针为空!");
        return 0;
    }
    if (entry == 0) {
        puts("ERR:词条结构指针为空!");
        return 0;
    }
    if (index > TEAMWORDS) {
        printf("ERR:索引号大于%d!\n", TEAMWORDS);
        return 0;
    }
    grade = which->grade;
    team = which->team;
    teams = znbdc_GetFenzuCountIndex(grade, &last);
    if (team > teams || (team == teams && index > last)) {
        printf("ERR:传入的分级%d分组%d数据错误!\n", grade, team);
        return 0;
    }
    index += (team - 1) * TEAMWORDS;
    memset(entry, 0, sizeof(*entry));
    printf("i_index is %d\n", index);
    if (grade <= 24) {
        fjxx = malloc(sizeof(*fjxx));
        if (fjxx == 0) {
            puts("ERR:内存分配失败!");
            return 0;
        }
        memset(fjxx, 0, sizeof(*fjxx));
        if (FJXX_GetEntryByIndex(grade, index, fjxx) == 0) {
            puts("ERR:分级学习库(<=24)根据索引获取词条失败!");
            free(fjxx);
            return 0;
        }
        memcpy(entry->word, fjxx->word, sizeof(fjxx->word));
        memcpy(entry->pinyin, fjxx->pinyin, sizeof(fjxx->pinyin));
        memcpy(entry->text, fjxx->text, sizeof(fjxx->text));
        free(fjxx);
    } else {
        gr = malloc(sizeof(*gr));
        if (gr == 0) {
            puts("ERR:内存分配失败!");
            return 0;
        }
        memset(gr, 0, sizeof(*gr));
        if (GRADE_GetEntryByIndex(GRADEMAP[grade - 25], index, gr) == 0) {
            puts("ERR:分级学习库(>24)根据索引获取词条失败!");
            free(gr);
            return 0;
        }
        memcpy(entry->word, gr->word, sizeof(gr->word));
        memcpy(entry->pinyin, gr->pinyin, sizeof(gr->pinyin));
        memcpy(entry->text, gr->text, sizeof(gr->text));
        memcpy(entry->attr, gr->attr, sizeof(gr->attr));
        free(gr);
    }
    return 1;
}

/* Takes a team off the review list; 1, 0 on failure or if it is not there. */
int removeReview(struct ZnbdcTeam *which)
{
    unsigned int addr = 0;
    struct ZnbdcTeam *team;
    FILE *fp;
    int i;

    fp = s_config->fp;
    if (fp == 0) {
        puts("ERR:删除复习队列时打开配置文件失败!");
        return 0;
    }
    fseek(fp, 0, SEEK_END);
    if (ftell(fp) != CONFIGSIZE) {
        printf("ERR: 配置文件%s错误!\n", CONFIGFILE);
        return 0;
    }
    fseek(fp, 8, SEEK_SET);
    if (fread(&addr, 4, 1, fp) != 1) {
        puts("ERR:删除复习队列时读取地址失败!");
        return 0;
    }
    addr += sizeof(struct ZnbdcTime);
    fseek(fp, addr, SEEK_SET);
    team = malloc(sizeof(*team));
    if (team == 0) {
        puts("ERR:内存分配失败!");
        return 0;
    }
    for (i = 0; i < TEAMS; i++) {
        memset(team, 0, sizeof(*team));
        fread(team, sizeof(*team), 1, fp);
        if (feof(fp)) {
            puts("ERR:删除复习队列时读取文件异常结束!");
            return 0;
        }
        if (team->grade == which->grade && team->team == which->team) {
            fseek(fp, -3, SEEK_CUR);
            memset(team, 0, sizeof(*team));
            fwrite(team, sizeof(*team), 1, fp);
            free(team);
            return 1;
        }
    }
    puts("ERR:该复习队列没有找到，删除复习队列失败!");
    free(team);
    return 0;
}

unsigned short GetHistoryCount(void)
{
    unsigned int addr;
    struct ZnbdcTeam *team;
    FILE *fp;
    int i;
    unsigned short n;

    fp = s_config->fp;
    addr = 0;
    fseek(fp, 4, SEEK_SET);
    if (fread(&addr, 4, 1, fp) != 1) {
        puts("ERR:获取复习队列地址失败!");
        return 0;
    }
    fseek(fp, addr, SEEK_SET);
    team = malloc(sizeof(*team));
    if (team == 0) {
        puts("ERR:内存分配失败!");
        return 0;
    }
    n = 0;
    for (i = 0; i < TEAMS; i++) {
        memset(team, 0, sizeof(*team));
        if (fread(team, sizeof(*team), 1, fp) != 1) {
            puts("ERR:读取历史队列失败!");
            return 0;
        }
        if (team->grade != 0 && team->team != 0)
            n++;
        if ((team->grade == 0 && team->team != 0) || (team->grade != 0 && team->team == 0)) {
            puts("ERR:历史队列有脏数据!");
            return 0;
        }
    }
    free(team);
    return n;
}

int userRemoveReview(struct ZnbdcTeam *team)
{
    if (removeReview(team) == 0) {
        puts("ERR:删除复习记录失败!");
        return 0;
    }
    if (ZnbdcClearTime(team) == 0) {
        printf("ERR:置0历史纪录失败");
        return 0;
    }
    return 1;
}

/* Returns 1 also if the team is not in the history. */
int userRemoveHistory(struct ZnbdcTeam *which)
{
    unsigned int addr = 0;
    struct ZnbdcTeam *team;
    FILE *fp;
    int i;

    fp = s_config->fp;
    if (fp == 0) {
        puts("ERR:增加学习历史记录时打开配置文件失败!");
        return 0;
    }
    fseek(fp, 4, SEEK_SET);
    if (fread(&addr, 4, 1, fp) != 1) {
        puts("ERR:增加历史记录时读取地址失败!");
        return 0;
    }
    fseek(fp, addr, SEEK_SET);
    team = malloc(sizeof(*team));
    for (i = 0; i < TEAMS; i++) {
        memset(team, 0, sizeof(*team));
        if (fread(team, sizeof(*team), 1, fp) != 1) {
            puts("ERR:读取历史纪录失败!");
            return 0;
        }
        if (team->grade == which->grade && team->team == which->team) {
            fseek(fp, -3, SEEK_CUR);
            memset(team, 0, sizeof(*team));
            if (fwrite(team, sizeof(*team), 1, fp) != 1) {
                puts("ERR:用户删除指定分级分组历史纪录失败!");
                free(team);
                return 0;
            }
            break;
        }
    }
    free(team);
    return 1;
}

int userRemoveAllHistory(void)
{
    unsigned int addr = 0;
    struct ZnbdcTeam *team;
    FILE *fp;
    int i;

    fp = s_config->fp;
    if (fp == 0) {
        puts("ERR:删除学习历史记录时打开配置文件失败!");
        return 0;
    }
    fseek(fp, 4, SEEK_SET);
    if (fread(&addr, 4, 1, fp) != 1) {
        puts("ERR:删除历史记录时读取地址失败!");
        return 0;
    }
    fseek(fp, addr, SEEK_SET);
    team = malloc(sizeof(*team));
    memset(team, 0, sizeof(*team));
    for (i = 1; i <= TEAMS; i++) {
        if (fwrite(team, sizeof(*team), 1, fp) != 1) {
            puts("ERR:用户删除所有历史纪录失败!");
            free(team);
            return 0;
        }
    }
    free(team);
    return 1;
}

/* The review list; count has to be GetReviewCount()'s. As GetHistory. */
/* Residual, 2 lines: the place of one lbu. */
int GetReview(struct ZnbdcItem *items, unsigned short count)
{
    unsigned int addr;
    struct ZnbdcTime *time;
    struct ZnbdcTeam *team;
    FILE *fp;
    int i;
    struct ZnbdcItem *p;
    unsigned short n;

    fp = s_config->fp;
    addr = 0;
    if (count == 0) {
        puts("WAR:传入的复习参数个数为0，不必获取纪录!");
        return 0;
    }
    if (items == 0) {
        puts("ERR:传入的指针为空!");
        return 0;
    }
    time = malloc(sizeof(*time));
    if (time == 0) {
        puts("ERR:获取复习队列时分配ptdatetimes的内存失败!");
        return 0;
    }
    if (WMScanReviewLib() == 0) {
        puts("ERR:复习队列扫描更新失败!");
        return 0;
    }
    fseek(fp, 8, SEEK_SET);
    if (fread(&addr, 4, 1, fp) != 1) {
        puts("ERR:获取复习队列地址失败!");
        return 0;
    }
    addr += sizeof(struct ZnbdcTime);
    fseek(fp, addr, SEEK_SET);
    team = malloc(sizeof(*team));
    if (team == 0) {
        puts("ERR:内存分配失败!");
        return 0;
    }
    memset(items, 0, count * sizeof(items));
    n = 0;
    p = items;
    for (i = 0; i < TEAMS; i++) {
        fseek(fp, addr, SEEK_SET);
        memset(team, 0, sizeof(*team));
        if (fread(team, sizeof(*team), 1, fp) != 1) {
            puts("ERR:读取复习队列失败!");
            free(team);
            return 0;
        }
        addr = ftell(fp);
        if (team->grade != 0 && team->team != 0) {
#ifndef __mips__
            if (n >= count) {
                puts("ERR:传入的个数与实际不符!");
                free(team);
                free(time);
                return 0;
            }
#endif
            p->team = *team;
            memset(time, 0, 4);      /* vendor: sizeof(time), a pointer, not the 5 bytes of *time */
            if (ZnbdcGetTime(team, time) == 0) {
                printf("ERR:获取分级%d分组%d的熟练度信息失败!\n", team->grade, team->team);
                return 0;
            }
            p->time.year = time->year;
            p->time.month = time->month;
            p->time.day = time->day;
            p->time.level = time->level;
            n++;
            p++;
        }
        if ((team->grade == 0 && team->team != 0) || (team->grade != 0 && team->team == 0)) {
            puts("ERR:复习队列有脏数据!");
            return 0;
        }
    }
    if (count != n) {
        puts("ERR:传入的个数与实际不符!");
        free(team);
        free(time);
        return 0;
    }
    free(team);
    free(time);
    return 1;
}

/* When team was learnt; 1, 0 on failure. */
static int ZnbdcGetTime(struct ZnbdcTeam *team, struct ZnbdcTime *time)
{
    int addr = 0;
    int count;
    FILE *fp;

    fp = s_config->fp;
    if (fp == 0) {
        printf("ERR: 配置文件%s不存在!\n", CONFIGFILE);
        return 0;
    }
    fseek(fp, 0, SEEK_END);
    if (ftell(fp) != CONFIGSIZE) {
        printf("ERR: 配置文件%s错误!\n", CONFIGFILE);
        return 0;
    }
    count = 0;
#ifndef __mips__
    if (team->grade > 31)
        return 0;
#endif
    addr = team->grade * 4 + 0x11;
    fseek(fp, addr, SEEK_SET);
    addr = 0;
    if (fread(&addr, 4, 1, fp) != 1) {
        printf("ERR:地址%d读取错误!\n", addr);
        return 0;
    }
    fseek(fp, addr, SEEK_SET);
    if (fread(&count, 2, 1, fp) != 1 || count < team->team) {
        printf("ERR:分级%d的分组数%d读取错误,或者传入的分级分组非法!\n", team->grade, count);
        return 0;
    }
    addr = (team->team - 1) * 5 + addr + 2;
    fseek(fp, addr, SEEK_SET);
    if (fread(time, sizeof(*time), 1, fp) != 1) {
        puts("ERR:获取学习历史时间次数失败!");
        return 0;
    }
    return 1;
}

int WMModifyUserSetting(struct ZnbdcSetting *setting)
{
    FILE *fp;

    if (setting == 0) {
        puts("ERR:传入的指针为空!");
        return 0;
    }
    fp = s_config->fp;
    fseek(fp, 0x10, SEEK_SET);
    return fwrite(setting, sizeof(*setting), 1, fp) == 1;
}

int WMReadUserSetting(struct ZnbdcSetting *setting)
{
    FILE *fp;

    if (setting == 0) {
        puts("ERR:传入的指针为空!");
        return 0;
    }
    fp = s_config->fp;
    memset(setting, 0, sizeof(*setting));
    fseek(fp, 0x10, SEEK_SET);
    return fread(setting, sizeof(*setting), 1, fp) == 1;
}
