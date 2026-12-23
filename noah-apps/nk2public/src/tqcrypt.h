/*
 * tqcrypt.h: the vendor's book-data cipher and registration-code library (C; two objects,
 * tqcrypt.c and tqkey.c, linked at the end of the apps). The function names are the
 * vendor's (the binary's dynamic symbols; the names of the functions the app never calls
 * are those of the same library in libprecise.so); parameter names ours.
 */
#ifndef TQCRYPT_H
#define TQCRYPT_H

#include <stdio.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Reads len bytes at offset of the data behind ctx into buf; *got: the bytes read.
   0: failed. */
typedef int (*TQReadFunc)(void *ctx, unsigned long offset, unsigned long len,
                          unsigned char *buf, unsigned long *got);

/* The keys of an encyclopedia pack (encyclopedical_decypt_index). */
struct TQPackKeys {
    unsigned char key[8];           /* index key */
    unsigned char keyB[8];          /* text key */
    unsigned int indexLen;
    unsigned int textLen;
    unsigned int indexOffset;
    unsigned int textOffset;
};
extern struct TQPackKeys bdt;

/* tqcrypt.c */
int check_512png_tail256B(unsigned char *png);
/* Decrypts size bytes of buf in place; offset is buf's position in the encrypted
   stream. 1: success. */
int decrypt_one_tq(unsigned char *buf, unsigned long offset, unsigned long size);
int noah_check_Data_And_512png(unsigned char *png, TQReadFunc read, void *ctx,
                               unsigned long size);
int check_Data_And_512png(unsigned char *png, const char *id, TQReadFunc read, void *ctx,
                          unsigned long size);
int checkForSetup(const char *id, const char *serial, const char *code, unsigned char *png,
                  TQReadFunc read, void *ctx, unsigned long size);
int checkRegCode(const char *id, const char *serial, const char *code);
int checkNoahZip(TQReadFunc read, void *unused, unsigned long size, void *ctx);
int encyclopedical_decypt_index(void *ctx, TQReadFunc read, unsigned long *len,
                                unsigned char *buf);
int encyclopedical_decypt_hfm(void *ctx, TQReadFunc read, void *unused, unsigned char *buf);
int getDataID(char *id, unsigned long *len, unsigned char *png);
int buildRecode(const char *id, const char *list, char *code);
int encrypt_tq(unsigned long offset, unsigned long size, unsigned char *buf);

/* tqkey.c */
int get_tq_id(char *id, const unsigned char *buf, unsigned long max, unsigned long size,
              unsigned long *len);
unsigned char get_tq_encrypt_intXor(unsigned long offset);
int get_tq_first_encrypt_leng(unsigned long offset, unsigned long size);
int getCrc(const unsigned char *data, unsigned long len, unsigned char *hi, unsigned char *lo,
           int bits);
int get_tq_encrypt_key_arry(unsigned char *buf, unsigned char *key, unsigned long *len,
                            unsigned long first, unsigned long size, unsigned char hi,
                            unsigned char lo);
int divi(char *num, int len);
int build_tq_regcode_prog(const char *id, const char *serial, char *code);
int get_tq_decrypt_key_arry(unsigned char *buf, unsigned char *key, unsigned long *len,
                            unsigned long first, unsigned long size, unsigned char hi,
                            unsigned char lo);
int get_tq_regfile_encrypt_key(const unsigned char *png, int size, unsigned char *key);
int noahStrCmp(const unsigned char *a, const unsigned char *b, unsigned long len,
               unsigned long start);
void getEncyclopedicalEncyptKeyA(FILE *fp, long offset, unsigned char *key);
void getEncyclopedicalEncyptKeyB(const unsigned char *src, unsigned char *key);
void DecyclopedicalEncypt(unsigned char *buf, unsigned long len, const unsigned char *key);
void EncyclopedicalEncypt(unsigned char *buf, unsigned long len, const unsigned char *key);

#ifdef __cplusplus
}
#endif

#endif
