#ifndef VLCRYPT_H
#define VLCRYPT_H

typedef unsigned char uchar;

void  dealAhead33Byte(uchar* buf, uchar key, unsigned int len);
void  getTailKey(uchar* key, uchar* buf, unsigned int len);
void  reCreateKey(uchar* key);
void  dealTailData(uchar* buf, uchar* key, unsigned int len);
int   vlDerypt(uchar* buf, unsigned int len, uchar key);   /* vendor spelling */
uchar getAhead33ByteXor(unsigned int len);
uchar vlEncrypt(uchar* buf, unsigned int len);

#endif /* VLCRYPT_H */
