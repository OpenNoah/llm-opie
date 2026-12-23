/*
 * noahplay.h: the vendor's protection of movies (.nwf). Movies are encrypted with keys in
 * their own head; one more key comes from the ID of the device, or from a common one.
 * There are movies without protection as well.
 */
#ifndef NOAHPLAY_H
#define NOAHPLAY_H

/* The caller's read function: len bytes at pos; their number to *done; 0 = failure */
typedef int (*NOAH_READ)(unsigned int pos, unsigned char *buf, unsigned int len, unsigned int *done, void *arg);
/* gets a decrypted part of the resources of a disc */
typedef int (*NOAH_WRITE)(unsigned int pos, unsigned char *buf, unsigned int len, void *arg);

/* the kinds of movies */
enum {
    NOAH_PLAIN = 0,
    NOAH_FIRST = 1,             /* the instructions are encrypted, */
    NOAH_FIRST_SOUND = 2,       /* and for this device only */
    NOAH_SECOND = 3,
    NOAH_BAD = 4,
    NOAH_OLD = 256              /* no "NEPLAYER" at the start: the first edition */
};

#define NOAH_KEY_PLACES 24

/* What is known of the movie */
typedef struct {
    unsigned int nStatus;
    unsigned int dwLength;
    unsigned int dwPlaces;      /* bytes that are in keys: not encrypted twice */
    unsigned int adwPlace[NOAH_KEY_PLACES];
    unsigned int dwFields;      /* addresses in the head: their number, bytes, value for none */
    unsigned int dwFieldSize;
    unsigned int dwNone;
    unsigned int dwCheck;       /* where the check of the device's ID is */
    unsigned int dwReserved;
    unsigned int dwResource;    /* the resources start here: only one byte is used on them */
    unsigned int adwReserved[7];
    int nOk;
    void *pArg;
    NOAH_READ read;
    unsigned char aucXor[2];
    char aucVersion[16];
    char aucKey1[9];
    char aucKey2[9];
} T_NFI;

/* ---- noahplay.c: what libNeplayerEngine calls ---- */
extern T_NFI nfi;
int createNePlay(NOAH_READ read, unsigned int len, char *id, void *arg);
int noah_decrypt(unsigned int pos, unsigned int len, unsigned char *buf, unsigned int *done);
int getXorValueForPlay(unsigned char *key);

/* ---- noahplaymips.c: the same with the movie as an argument or without ---- */
int createNePlayProgMips(NOAH_READ read, unsigned int len, char *id, void *arg);
int noah_decrypt_prog_mips(NOAH_READ read, void *arg, unsigned int total, unsigned int pos, unsigned int len,
                           unsigned char *buf, unsigned int *done);
int noah_validate_play_prog_mips(unsigned int a, unsigned int b, unsigned int c);
int getXorValueForPlayProg(unsigned char *key);
int noah_dvd_resouce_setup_prog(NOAH_READ read, void *arg, NOAH_WRITE write, void *writeArg, unsigned int total,
                                char *serial, char *mark);
int noah_decrypt_resource_area_mips(unsigned char *buf, unsigned int pos, unsigned int len);

/* ---- noahplayprog.c; all return 1, 0 = failure ---- */
int createNePlayProg(NOAH_READ read, void *arg, unsigned int len, char *id, T_NFI *play);
int noah_decryptProg(NOAH_READ read, void *arg, unsigned int total, unsigned int pos, unsigned int len,
                     unsigned char *buf, T_NFI *play, unsigned int *done);
int getStrFromStr(void *to, const void *from, unsigned int toPos, unsigned int fromPos, unsigned int len);
int setIntValueToStr(unsigned int value, unsigned char *str, unsigned int pos, unsigned int n, unsigned int size,
                     int highFirst);
int GetIntValueFromStr(unsigned int *value, const void *str, unsigned int pos, int n, unsigned int size, long highFirst);
int Dn3des(void *data, unsigned int len, char *key1, char *key2);
int En3des(void *data, unsigned int len, char *key1, char *key2);
int get1EditonEnryptBasalInfo(NOAH_READ read, void *arg, unsigned int len, char *id, T_NFI *play);
int np_getCrc(const unsigned char *data, int len, unsigned char *high, unsigned char *low, int type);
int GetPid(const char *id, unsigned int len, unsigned char *high, unsigned char *low, unsigned char *key);
int noah_decrypt_first_edition(NOAH_READ read, void *arg, unsigned int total, unsigned int pos, unsigned int len,
                               unsigned char *buf, T_NFI *play, unsigned int *done);
int Get3desKey(NOAH_READ read, void *arg, unsigned int total, char *key1, char *key2, unsigned int *place,
               unsigned int *places, const unsigned char *table);
int get2EditonEnryptBasalInfo(NOAH_READ read, void *arg, unsigned int total, char *id, T_NFI *play);
int noah_decrypt_secend_edition(NOAH_READ read, void *arg, unsigned int total, unsigned int pos, unsigned int len,
                                unsigned char *buf, T_NFI *play, unsigned int *done);
int noah_validate_play_prog(unsigned int a, unsigned int b, unsigned int c, T_NFI *play);
int noah_format_login_mark(unsigned char *data, unsigned int len, char *serial, unsigned char *mark,
                           const char *alphabet);
int Get3desKeyForDVD(NOAH_READ read, void *arg, unsigned int total, char *key1, char *key2, const unsigned char *table);
int deryptDvdResource(NOAH_READ read, void *arg, unsigned int total, char *key1, char *key2, unsigned int pos,
                      unsigned int len, unsigned int *done, unsigned char *buf);
int np_divi(signed char *number, int len);
int noahMalloc(void *p, unsigned int size);
int noahFree(void *p);

#endif
