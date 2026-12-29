/*
 * noahplayprog.c: the vendor's protection of movies, see noahplay.h.
 *
 * The first edition has the keys at the start: 16 bytes, two DES keys. In the second they
 * are bytes picked from the first 2048; those are left out when the rest is encrypted.
 * From dwResource on, a movie is only combined with one byte, aucXor[0].
 */
#include <stdlib.h>
#include <string.h>
#include "d3des.h"
#include "noahplay.h"
#include "noahtables.h"

/* ends a function that has the buffer p */
#define NOAH_FAIL { \
        noahFree(&p); \
        return 0; \
    }
#define NOAH_END { \
        noahFree(&p); \
        return 1; \
    }
#define NOAH_COPY(to, from, toPos, fromPos, len) \
    if (!getStrFromStr(to, from, toPos, fromPos, len)) \
        return 0;
#define NOAH_DECRYPT(str) \
    if (!Dn3des(str, 8, play->aucKey1, play->aucKey2)) \
        return 0;

int createNePlayProg(NOAH_READ read, void *arg, unsigned int len, char *id, T_NFI *play)
{
    unsigned char buf[256];
    unsigned int value = 0;
    int done = 0;

    play->dwLength = len;
    play->read = read;
    play->pArg = arg;
    memset(buf, 0, 256);
    if (!read(0, buf, 256, (unsigned int *)&done, arg))
        return 0;
    if (done < 128)
        return 0;
    char str[9] = { 0 };
    NOAH_COPY(str, buf, 0, 0, 8)
    play->nStatus = NOAH_OLD;
    play->dwFieldSize = 4;
    play->dwNone = 0xffffffff;
    play->dwFields = 8;
    play->nOk = 0;
#ifndef NOAH_PLAY_FIRST
    play->aucXor[0] = 0;
    play->aucXor[1] = 0;
#endif
    if (!memcmp(str, "NEPLAYER", 9)) {
        memset(play->aucVersion, 0, 32);        /* and the keys */
        NOAH_COPY(play->aucVersion, buf, 0, 8, 5)
        if (memcmp(play->aucVersion, "V0.99", 6) && memcmp(play->aucVersion, "V1.00", 6))
            return 0;
        if (!memcmp(play->aucVersion, "V0.99", 6)) {
            play->dwFieldSize = 3;
            play->dwFields = 10;
            play->dwNone = 0xffffff;
        }
        if (buf[31] == 0xff
            && ((!memcmp(play->aucVersion, "V0.99", 6) && buf[64] == 10)
                || (!memcmp(play->aucVersion, "V1.00", 6) && buf[64] == 8))
            && GetIntValueFromStr(&value, buf, play->dwFieldSize + 65, play->dwFieldSize, 128, 0)
            && value == play->dwNone
            && GetIntValueFromStr(&value, buf, play->dwFieldSize * 2 + 65, play->dwFieldSize, 128, 0)
            && value == play->dwNone) {
            play->nOk = 1;
            play->nStatus = NOAH_PLAIN;
            return 1;
        }
    } else
        play->nStatus = NOAH_SECOND;
    if (play->nStatus == NOAH_SECOND) {
        if (!get2EditonEnryptBasalInfo(read, arg, len, id, play))
            return 0;
    } else if (play->nStatus == NOAH_OLD) {
        if (!get1EditonEnryptBasalInfo(read, arg, len, id, play))
            return 0;
    }
    return 1;
}

int noah_decryptProg(NOAH_READ read, void *arg, unsigned int total, unsigned int pos, unsigned int len,
                     unsigned char *buf, T_NFI *play, unsigned int *done)
{
    memset(buf, 0, len);
    if (!play->nOk)
        return 0;
    switch (play->nStatus) {
    case NOAH_PLAIN:
        if (!read(pos, buf, len, done, arg))
            return 0;
        break;
    case NOAH_FIRST:
    case NOAH_FIRST_SOUND:
        if (!noah_decrypt_first_edition(read, arg, total, pos, len, buf, play, done))
            return 0;
        break;
    case NOAH_SECOND:
        if (!noah_decrypt_secend_edition(read, arg, total, pos, len, buf, play, done))
            return 0;
        break;
    default:
        return 0;
    }
    return 1;
}

int getStrFromStr(void *to, const void *from, unsigned int toPos, unsigned int fromPos, unsigned int len)
{
    unsigned int i;

    for (i = 0; i < len; i++)
        ((unsigned char *)to)[toPos++] = ((const unsigned char *)from)[fromPos++];
    return i == len;
}

/* not used */
int setIntValueToStr(unsigned int value, unsigned char *str, unsigned int pos, unsigned int n, unsigned int size,
                     int highFirst)
{
    unsigned int i = 0;
    unsigned int to = pos;

    if (pos >= size)
        return 0;
    if (!highFirst)
        for (; i < n && i + pos < size; i++)
            str[to++] = value >> (i * 8);
    else
        for (; i < n && i + pos < size; i++)
            str[to++] = value >> ((n - 1 - i) * 8);
    return 1;
}

int GetIntValueFromStr(unsigned int *value, const void *str, unsigned int pos, int n, unsigned int size, long highFirst)
{
    int i;
    unsigned int from;

    if (pos >= size)
        return 0;
    *value = 0;
    from = pos;
    i = 0;
    if (!highFirst)
        for (; i < n && i + pos < size; i++)
            *value += ((const unsigned char *)str)[from++] << (i * 8);
    else
        for (; i < n && i + pos < size; i++)
            *value += ((const unsigned char *)str)[from++] << ((n - 1 - i) * 8);
    return 1;
}

/* Eight bytes; fewer are not encrypted. */
int Dn3des(void *data, unsigned int len, char *key1, char *key2)
{
    if (len < 8)
        return 1;
    if (len == 8) {
        unsigned char a[9] = { 0 };
        unsigned char b[9] = { 0 };

        deskey((unsigned char *)key1, DE1);
        des(data, a);
        deskey((unsigned char *)key2, EN0);
        des(a, b);
        deskey((unsigned char *)key1, DE1);
        des(b, data);
        return 1;
    }
    return 0;
}

int get1EditonEnryptBasalInfo(NOAH_READ read, void *arg, unsigned int len, char *id, T_NFI *play)
{
    unsigned char buf[256];
    unsigned char str[9];
    unsigned char high, low, key;
    unsigned char c1, c2;
    unsigned int done;
    unsigned int i, pos;

    done = 0;
    high = 0;
    low = 0;
    key = 0;
    if (!read(0, buf, 256, &done, arg))
        return 0;
    memset(play->aucKey1, 0, 9);
    memset(play->aucKey2, 0, 9);
    memset(str, 0, 9);
    NOAH_COPY(play->aucKey1, buf, 0, 0, 8)
    NOAH_COPY(play->aucKey2, buf, 0, 8, 8)
    NOAH_COPY(str, buf, 0, 72, 8)
    NOAH_DECRYPT(str)
    if (!GetIntValueFromStr(&play->dwCheck, str, play->dwFieldSize * 3 - 7, play->dwFieldSize, 8, 0))
        return 0;
    if (play->dwFieldSize == 4) {
        NOAH_COPY(str, buf, 0, 80, 8)
        NOAH_DECRYPT(str)
        play->dwCheck += str[0] << 24;
    }
    if (play->dwCheck == play->dwNone)
        play->nStatus = NOAH_FIRST;
    else
        play->nStatus = NOAH_FIRST_SOUND;
    NOAH_COPY(str, buf, 0, 24, 8)
    NOAH_DECRYPT(str)
    play->aucXor[0] = str[4] ^ str[5];
    if (play->nStatus == NOAH_FIRST_SOUND) {
        /* the check: the ID's CRC, inverted, in the bytes 8 and 9 at dwCheck */
        pos = (play->dwCheck + 8) / 8 * 8;
        if (!read(pos, str, 8, &done, arg))
            return 0;
        NOAH_DECRYPT(str)
        if (pos + 8 >= play->dwCheck + 10) {
            c1 = str[play->dwCheck + 8 - pos];
            c2 = str[play->dwCheck + 9 - pos];
        } else {
            c1 = str[7];
            if (!read((play->dwCheck + 8) / 8 * 8 + 8, str, 8, &done, arg))
                return 0;
            NOAH_DECRYPT(str)
            c2 = str[0];
        }
        c1 = ~c1;
        c2 = ~c2;
        high = strlen(id);
        if (!GetPid(id, high, &high, &low, &key))
            return 0;
        if (high != c1 || low != c2)
            return 0;
        play->aucXor[1] = key;
    }
    play->nOk = 1;
    for (pos = 80; pos < 128; pos += 8) {
        NOAH_COPY(str, buf, 0, pos, 8)
        NOAH_DECRYPT(str)
        NOAH_COPY(buf, str, pos, 0, 8)
    }
    pos = play->dwFieldSize * 5 + 65;
    for (i = play->dwFields - 5; i; i--) {
        if (!GetIntValueFromStr(&play->dwResource, buf, pos, play->dwFieldSize, 128, 0))
            return 0;
        if (play->dwResource != play->dwNone)
            break;
        pos += play->dwFieldSize;
    }
    return 1;
}

/* type 16: CRC-16; otherwise the low half of a CRC-32 table */
int np_getCrc(const unsigned char *data, int len, unsigned char *high, unsigned char *low, int type)
{
    unsigned int crc32Table[256] = {
        0x00000000, 0x77073096, 0xee0e612c, 0x990951ba, 0x076dc419, 0x706af48f,
        0xe963a535, 0x9e6495a3, 0x0edb8832, 0x79dcb8a4, 0xe0d5e91e, 0x97d2d988,
        0x09b64c2b, 0x7eb17cbd, 0xe7b82d07, 0x90bf1d91, 0x1db71064, 0x6ab020f2,
        0xf3b97148, 0x84be41de, 0x1adad47d, 0x6ddde4eb, 0xf4d4b551, 0x83d385c7,
        0x136c9856, 0x646ba8c0, 0xfd62f97a, 0x8a65c9ec, 0x14015c4f, 0x63066cd9,
        0xfa0f3d63, 0x8d080df5, 0x3b6e20c8, 0x4c69105e, 0xd56041e4, 0xa2677172,
        0x3c03e4d1, 0x4b04d447, 0xd20d85fd, 0xa50ab56b, 0x35b5a8fa, 0x42b2986c,
        0xdbbbc9d6, 0xacbcf940, 0x32d86ce3, 0x45df5c75, 0xdcd60dcf, 0xabd13d59,
        0x26d930ac, 0x51de003a, 0xc8d75180, 0xbfd06116, 0x21b4f4b5, 0x56b3c423,
        0xcfba9599, 0xb8bda50f, 0x2802b89e, 0x5f058808, 0xc60cd9b2, 0xb10be924,
        0x2f6f7c87, 0x58684c11, 0xc1611dab, 0xb6662d3d, 0x76dc4190, 0x01db7106,
        0x98d220bc, 0xefd5102a, 0x71b18589, 0x06b6b51f, 0x9fbfe4a5, 0xe8b8d433,
        0x7807c9a2, 0x0f00f934, 0x9609a88e, 0xe10e9818, 0x7f6a0dbb, 0x086d3d2d,
        0x91646c97, 0xe6635c01, 0x6b6b51f4, 0x1c6c6162, 0x856530d8, 0xf262004e,
        0x6c0695ed, 0x1b01a57b, 0x8208f4c1, 0xf50fc457, 0x65b0d9c6, 0x12b7e950,
        0x8bbeb8ea, 0xfcb9887c, 0x62dd1ddf, 0x15da2d49, 0x8cd37cf3, 0xfbd44c65,
        0x4db26158, 0x3ab551ce, 0xa3bc0074, 0xd4bb30e2, 0x4adfa541, 0x3dd895d7,
        0xa4d1c46d, 0xd3d6f4fb, 0x4369e96a, 0x346ed9fc, 0xad678846, 0xda60b8d0,
        0x44042d73, 0x33031de5, 0xaa0a4c5f, 0xdd0d7cc9, 0x5005713c, 0x270241aa,
        0xbe0b1010, 0xc90c2086, 0x5768b525, 0x206f85b3, 0xb966d409, 0xce61e49f,
        0x5edef90e, 0x29d9c998, 0xb0d09822, 0xc7d7a8b4, 0x59b33d17, 0x2eb40d81,
        0xb7bd5c3b, 0xc0ba6cad, 0xedb88320, 0x9abfb3b6, 0x03b6e20c, 0x74b1d29a,
        0xead54739, 0x9dd277af, 0x04db2615, 0x73dc1683, 0xe3630b12, 0x94643b84,
        0x0d6d6a3e, 0x7a6a5aa8, 0xe40ecf0b, 0x9309ff9d, 0x0a00ae27, 0x7d079eb1,
        0xf00f9344, 0x8708a3d2, 0x1e01f268, 0x6906c2fe, 0xf762575d, 0x806567cb,
        0x196c3671, 0x6e6b06e7, 0xfed41b76, 0x89d32be0, 0x10da7a5a, 0x67dd4acc,
        0xf9b9df6f, 0x8ebeeff9, 0x17b7be43, 0x60b08ed5, 0xd6d6a3e8, 0xa1d1937e,
        0x38d8c2c4, 0x4fdff252, 0xd1bb67f1, 0xa6bc5767, 0x3fb506dd, 0x48b2364b,
        0xd80d2bda, 0xaf0a1b4c, 0x36034af6, 0x41047a60, 0xdf60efc3, 0xa867df55,
        0x316e8eef, 0x4669be79, 0xcb61b38c, 0xbc66831a, 0x256fd2a0, 0x5268e236,
        0xcc0c7795, 0xbb0b4703, 0x220216b9, 0x5505262f, 0xc5ba3bbe, 0xb2bd0b28,
        0x2bb45a92, 0x5cb36a04, 0xc2d7ffa7, 0xb5d0cf31, 0x2cd99e8b, 0x5bdeae1d,
        0x9b64c2b0, 0xec63f226, 0x756aa39c, 0x026d930a, 0x9c0906a9, 0xeb0e363f,
        0x72076785, 0x05005713, 0x95bf4a82, 0xe2b87a14, 0x7bb12bae, 0x0cb61b38,
        0x92d28e9b, 0xe5d5be0d, 0x7cdcefb7, 0x0bdbdf21, 0x86d3d2d4, 0xf1d4e242,
        0x68ddb3f8, 0x1fda836e, 0x81be16cd, 0xf6b9265b, 0x6fb077e1, 0x18b74777,
        0x88085ae6, 0xff0f6a70, 0x66063bca, 0x11010b5c, 0x8f659eff, 0xf862ae69,
        0x616bffd3, 0x166ccf45, 0xa00ae278, 0xd70dd2ee, 0x4e048354, 0x3903b3c2,
        0xa7672661, 0xd06016f7, 0x4969474d, 0x3e6e77db, 0xaed16a4a, 0xd9d65adc,
        0x40df0b66, 0x37d83bf0, 0xa9bcae53, 0xdebb9ec5, 0x47b2cf7f, 0x30b5ffe9,
        0xbdbdf21c, 0xcabac28a, 0x53b39330, 0x24b4a3a6, 0xbad03605, 0xcdd70693,
        0x54de5729, 0x23d967bf, 0xb3667a2e, 0xc4614ab8, 0x5d681b02, 0x2a6f2b94,
        0xb40bbe37, 0xc30c8ea1, 0x5a05df1b, 0x2d02ef8d
    };
    unsigned int crc16Table[256] = {
        0x0000, 0x1021, 0x2042, 0x3063, 0x4084, 0x50a5, 0x60c6, 0x70e7,
        0x8108, 0x9129, 0xa14a, 0xb16b, 0xc18c, 0xd1ad, 0xe1ce, 0xf1ef,
        0x1231, 0x0210, 0x3273, 0x2252, 0x52b5, 0x4294, 0x72f7, 0x62d6,
        0x9339, 0x8318, 0xb37b, 0xa35a, 0xd3bd, 0xc39c, 0xf3ff, 0xe3de,
        0x2462, 0x3443, 0x0420, 0x1401, 0x64e6, 0x74c7, 0x44a4, 0x5485,
        0xa56a, 0xb54b, 0x8528, 0x9509, 0xe5ee, 0xf5cf, 0xc5ac, 0xd58d,
        0x3653, 0x2672, 0x1611, 0x0630, 0x76d7, 0x66f6, 0x5695, 0x46b4,
        0xb75b, 0xa77a, 0x9719, 0x8738, 0xf7df, 0xe7fe, 0xd79d, 0xc7bc,
        0x48c4, 0x58e5, 0x6886, 0x78a7, 0x0840, 0x1861, 0x2802, 0x3823,
        0xc9cc, 0xd9ed, 0xe98e, 0xf9af, 0x8948, 0x9969, 0xa90a, 0xb92b,
        0x5af5, 0x4ad4, 0x7ab7, 0x6a96, 0x1a71, 0x0a50, 0x3a33, 0x2a12,
        0xdbfd, 0xcbdc, 0xfbbf, 0xeb9e, 0x9b79, 0x8b58, 0xbb3b, 0xab1a,
        0x6ca6, 0x7c87, 0x4ce4, 0x5cc5, 0x2c22, 0x3c03, 0x0c60, 0x1c41,
        0xedae, 0xfd8f, 0xcdec, 0xddcd, 0xad2a, 0xbd0b, 0x8d68, 0x9d49,
        0x7e97, 0x6eb6, 0x5ed5, 0x4ef4, 0x3e13, 0x2e32, 0x1e51, 0x0e70,
        0xff9f, 0xefbe, 0xdfdd, 0xcffc, 0xbf1b, 0xaf3a, 0x9f59, 0x8f78,
        0x9188, 0x81a9, 0xb1ca, 0xa1eb, 0xd10c, 0xc12d, 0xf14e, 0xe16f,
        0x1080, 0x00a1, 0x30c2, 0x20e3, 0x5004, 0x4025, 0x7046, 0x6067,
        0x83b9, 0x9398, 0xa3fb, 0xb3da, 0xc33d, 0xd31c, 0xe37f, 0xf35e,
        0x02b1, 0x1290, 0x22f3, 0x32d2, 0x4235, 0x5214, 0x6277, 0x7256,
        0xb5ea, 0xa5cb, 0x95a8, 0x8589, 0xf56e, 0xe54f, 0xd52c, 0xc50d,
        0x34e2, 0x24c3, 0x14a0, 0x0481, 0x7466, 0x6447, 0x5424, 0x4405,
        0xa7db, 0xb7fa, 0x8799, 0x97b8, 0xe75f, 0xf77e, 0xc71d, 0xd73c,
        0x26d3, 0x36f2, 0x0691, 0x16b0, 0x6657, 0x7676, 0x4615, 0x5634,
        0xd94c, 0xc96d, 0xf90e, 0xe92f, 0x99c8, 0x89e9, 0xb98a, 0xa9ab,
        0x5844, 0x4865, 0x7806, 0x6827, 0x18c0, 0x08e1, 0x3882, 0x28a3,
        0xcb7d, 0xdb5c, 0xeb3f, 0xfb1e, 0x8bf9, 0x9bd8, 0xabbb, 0xbb9a,
        0x4a75, 0x5a54, 0x6a37, 0x7a16, 0x0af1, 0x1ad0, 0x2ab3, 0x3a92,
        0xfd2e, 0xed0f, 0xdd6c, 0xcd4d, 0xbdaa, 0xad8b, 0x9de8, 0x8dc9,
        0x7c26, 0x6c07, 0x5c64, 0x4c45, 0x3ca2, 0x2c83, 0x1ce0, 0x0cc1,
        0xef1f, 0xff3e, 0xcf5d, 0xdf7c, 0xaf9b, 0xbfba, 0x8fd9, 0x9ff8,
        0x6e17, 0x7e36, 0x4e55, 0x5e74, 0x2e93, 0x3eb2, 0x0ed1, 0x1ef0
    };
    unsigned short crc = 0;
    int i = 0;

    *high = 0;
    *low = 0;
    if (type == 16)
        while (len--)
            crc = crc16Table[(crc >> 8) ^ data[i++]] ^ (crc << 8);
    else
        while (len--)
            crc = crc32Table[(unsigned char)((crc >> 8) ^ data[i++])] ^ (crc << 8);
    *high = crc >> 8;
    *low = crc;
    return 1;
}

/* The CRC of a device's ID and the key made of it. */
int GetPid(const char *id, unsigned int len, unsigned char *high, unsigned char *low, unsigned char *key)
{
    unsigned char buf[256];
    unsigned int i = 0;

    memset(buf, 0, 256);
    *key = 0;
    if (len < 5 || len > 256)
        return 0;
    for (i = 0; i < len; i++)
        buf[i] = id[i];
    if (len == 12 && buf[4] == '9')
        strcpy((char *)buf, "991090061125");
    if (!np_getCrc(buf, len, high, low, 16))
        return 0;
    switch (buf[len - 2] % 10) {
    case 0:
    case 5:
        *key = *high;
        break;
    case 1:
    case 6:
        *key = *low;
        break;
    case 2:
    case 7:
        *key = *high + *low;
        break;
    case 3:
    case 8:
        *key = *high & *low;
        break;
    case 4:
    case 9:
        *key = *high ^ *low;
        break;
    }
    if (buf[strlen((char *)buf) - 2] % 10 >= 5)
        *key = ~*key;
    return 1;
}

int noah_decrypt_first_edition(NOAH_READ read, void *arg, unsigned int total, unsigned int pos, unsigned int len,
                               unsigned char *buf, T_NFI *play, unsigned int *done)
{
    unsigned char str[9];
    unsigned char *p;
    unsigned int got;
    unsigned int cur;
    unsigned int n;             /* bytes in buf */
    unsigned int i, k, m;

    got = 0;
    p = 0;
    if (!noahMalloc(&p, 0x8001))
        return 0;
    if (pos < play->dwResource && (pos & 7))
        cur = pos & ~7;
    else
        cur = pos;
    if (cur < play->dwResource && (pos & 7) && cur < total) {
        if (!read(cur, str, 8, &got, arg))
            NOAH_FAIL
        if (cur >= 16 && cur + 8 <= play->dwResource)
            Dn3des(str, 8, play->aucKey1, play->aucKey2);
        n = 8 - (pos - cur);
        if (len < n)
            n = len;
        if (!getStrFromStr(buf, str, 0, pos - cur, n))
            NOAH_FAIL
        cur += 8;
    } else
        n = 0;
    /* the keys */
    while (cur < 16 && cur < total) {
        if (!read(cur, str, 8, &got, arg))
            NOAH_FAIL
        if (len - n > 8)
            m = 8;
        else
            m = len - n;
        if (!getStrFromStr(buf, str, n, 0, m))
            NOAH_FAIL
        n += m;
        cur += 8;
    }
    while (cur < play->dwResource && n < len && cur < total) {
        m = play->dwResource - cur;
        if (len - n < m) {
            m = len - n;
            if (m & 7) {
                if (cur + m - (m & 7) + 8 > play->dwResource)
                    m = play->dwResource - cur;
                else
                    m = m - (m & 7) + 8;
            }
        }
        if (m > 0x8000)
            m = 0x8000;
        if (!read(cur, p, m, &got, arg))
            NOAH_FAIL
        cur += got;
        i = 0;
        while (i < got) {
            if (got - i < 8)
                k = got - i;
            else
                k = 8;
            if (!getStrFromStr(str, p, 0, i, k))
                NOAH_FAIL
            i += k;
            Dn3des(str, k, play->aucKey1, play->aucKey2);
            if (len - n < k)
                m = len - n;
            else
                m = k;
            if (!getStrFromStr(buf, str, n, 0, m))
                NOAH_FAIL
            n += m;
        }
    }
    if (n < len && cur < total) {
        m = len - n;
        k = n;
        while (m) {
            if (m > 0x8000)
                i = 0x8000;
            else
                i = m;
            if (!read(cur, p, i, &got, arg))
                NOAH_FAIL
            if (!getStrFromStr(buf, p, n, 0, got))
                NOAH_FAIL
            cur += got;
            m -= got;
            n += got;
            if (got < i)
                break;
        }
        *done = n;
        for (; k < *done; k++)
            buf[k] ^= play->aucXor[0];
    }
    *done = n;
    if (play->nStatus == NOAH_FIRST_SOUND) {
        /* all but the head and the check */
        for (n = 0; n < *done && n + pos < play->dwFields * play->dwFieldSize + 65; n++)
            ;
        for (; n < *done && n + pos < play->dwCheck; n++)
            buf[n] ^= play->aucXor[1];
        for (; n < *done && n + pos < play->dwCheck + 10; n++)
            ;
        for (; n < *done; n++)
            buf[n] ^= play->aucXor[1];
    }
    noahFree(&p);
    return 1;
}

/* the next byte of a key: number c * n of the start of the movie, if there is one */
unsigned char GetKeySuffix(const unsigned char *buf, unsigned int total, unsigned char c, unsigned int n, int *found)
{
    *found = 1;
    if (total + 1 < c * n) {
        *found = 0;
        return c;
    }
    return buf[c * n];
}

/* The keys of the second edition, and the places of their bytes, sorted. */
/* residual: "n = 3" and "i = 1" are set a few instructions later than in the vendor's */
int Get3desKey(NOAH_READ read, void *arg, unsigned int total, char *key1, char *key2, unsigned int *place,
               unsigned int *places, const unsigned char *table)
{
    unsigned char buf[2048];
    unsigned int done = 0;
    int found = 1;
    unsigned int n;
    unsigned int i, j, t;

    memset(key1, 0, 9);
    memset(key2, 0, 9);
    place[0] = 28;
    place[1] = 29;
    place[2] = 30;
    memset(buf, 0, 2048);
    if (!read(0, buf, 2048, &done, arg))
        return 0;
    n = 3;
    key1[0] = table[buf[28] ^ buf[29]];
    for (i = 1; i < 8; i++) {
        key1[i] = table[GetKeySuffix(buf, total, key1[i - 1], i, &found)];
        if (found)
            place[n++] = (unsigned char)key1[i - 1] * i;
    }
    key2[0] = table[buf[30]];
    for (i = 1; i < 8; i++) {
        key2[i] = table[GetKeySuffix(buf, total, key2[i - 1], i, &found)];
        if (found)
            place[n++] = (unsigned char)key2[i - 1] * i;
    }
    for (i = 0; i < n - 1; i++)
        for (j = i + 1; j < n; j++)
            if (place[i] > place[j]) {
                t = place[i];
                place[i] = place[j];
                place[j] = t;
            }
    for (i = 0; i < n - 1;)
        if (place[i] == place[i + 1]) {
            for (j = i + 1; j < n; j++)
                place[j] = place[j + 1];
            n--;
        } else
            i++;
    *places = n;
    return 1;
}

/*
 * Collects up to want bytes at off of src (address base in the movie) that are not
 * part of a key. Those that are go to keys, keyPlaces has where they were.
 */
int GetStrFromStr_secend_decrypt(unsigned char *to, unsigned int *got, unsigned int *used, unsigned char *keys,
                                 unsigned char *keyPlaces, unsigned int want, const unsigned char *src,
                                 unsigned int base, unsigned int off, unsigned int len, unsigned int *next, T_NFI *play)
{
    unsigned int n = 0;

    *got = 0;
    *used = 0;
    memset(to, 0, 9);
    memset(keys, 0, 32);
    memset(keyPlaces, 0, 32);
    while (*got < want && *used + off < len) {
        if (*next < play->dwPlaces && play->adwPlace[*next] == *used + base + off) {
            keys[n] = src[off + *used];
            keyPlaces[n] = *used;
            n++;
            (*used)++;
            (*next)++;
        } else
            to[(*got)++] = src[off + (*used)++];
    }
    return 1;
}

/* The reverse, after decrypting: puts str and the key bytes together again, without the first skip bytes. */
/* residual: *pos and its copy are in each other's register */
int setStrToStr_secend_decrypt(const unsigned char *str, const unsigned char *keys, const unsigned char *keyPlaces,
                               unsigned int base, unsigned int skip, unsigned int used, unsigned int got,
                               unsigned char *buf, unsigned int *pos, unsigned int len, T_NFI *play)
{
    unsigned int i = 0;
    unsigned int n = 0;
    unsigned int k = 0;

    if (used == got) {
        i = skip;
        if (used + *pos < len)
            n = used;
        else
            n = len - *pos;
        for (; k < n && i < used; k++)
            buf[(*pos)++] = str[i++];
    } else {
        for (i = 0; i < skip; i++)
            if (keyPlaces[n] == i)
                n++;
            else
                k++;
        for (; i < used && *pos < len; i++)
            if (keyPlaces[n] == i)
                buf[(*pos)++] = keys[n++];
            else
                buf[(*pos)++] = str[k++];
    }
    return 1;
}

int get2EditonEnryptBasalInfo(NOAH_READ read, void *arg, unsigned int total, char *id, T_NFI *play)
{
    unsigned char high = 0, low = 0, key = 0, c;
    char str[32];
    unsigned char *p;
    unsigned int done, done2;
    unsigned int i;
    unsigned char inverse;      /* vendor: set, never read */

    done = done2 = 0;
    c = 0;
    if (!noahMalloc(&p, 0x8001))
        return 0;
    if (!Get3desKey(read, arg, total, play->aucKey1, play->aucKey2, play->adwPlace, &play->dwPlaces, aucKeyTable))
        NOAH_FAIL
    memset(p, 0, 0x8000);
    play->dwResource = play->dwFields * play->dwFieldSize + 85;
    if (!noah_decrypt_secend_edition(read, arg, total, 0, play->dwFields * play->dwFieldSize + 65, p, play, &done))
        NOAH_FAIL
    memset(str, 0, 32);
    if (!getStrFromStr(str, p, 0, 0, 9))
        NOAH_FAIL
    if (memcmp(str, "NEPLAYERV", 10)) {
        play->nStatus = NOAH_BAD;
        NOAH_FAIL
    }
    play->dwFields = p[64];
    if (play->dwFields != 8) {
        play->dwFieldSize = 3;
        play->dwNone = 0xffffff;
    }
    if (!GetIntValueFromStr(&play->dwCheck, p, play->dwFieldSize * 3 + 65, play->dwFieldSize,
                            play->dwFields * play->dwFieldSize + 65, 0))
        NOAH_FAIL
    for (i = 5; i < play->dwFields; i++) {
        if (!GetIntValueFromStr(&play->dwResource, p, play->dwFieldSize * i + 65, play->dwFieldSize,
                                play->dwFields * play->dwFieldSize + 65, 0))
            NOAH_FAIL
        if (play->dwResource != play->dwNone)
            break;
    }
    if (play->dwResource == play->dwNone)
        play->dwResource = total;
    if (!noah_decrypt_secend_edition(read, arg, total, play->dwCheck, 10, p, play, &done))
        NOAH_FAIL
    if (!GetPid(aucCommonId, strlen(aucCommonId), &high, &low, &key))
        NOAH_FAIL
    high = ~high;
    inverse = low = ~low;
    if (p[8] != high || p[9] != low) {
        if (!GetPid(id, strlen(id), &high, &low, &key))
            NOAH_FAIL
        high = ~high;
        inverse = low = ~low;
        if (p[8] != high || p[9] != low)
            NOAH_END           /* for another device: nOk stays 0 */
    }
    play->nOk = 1;
    if (!read(30, &c, 1, &done2, arg))
        NOAH_FAIL
#ifdef NOAH_PLAY_FIRST
    play->aucXor[0] = 0;
    play->aucXor[1] = 0;
#endif
    switch ((total % 10) * (c % 10) % 10) {
    case 0:
    case 5:
        play->aucXor[0] = aucKeyTable[high];
        break;
    case 1:
    case 6:
        play->aucXor[0] = aucKeyTable[low];
        break;
    case 2:
    case 7:
        play->aucXor[0] = aucKeyTable[(high + low) & 0xff];
        break;
    case 3:
    case 8:
        play->aucXor[0] = aucKeyTable[high & low];
        break;
    case 4:
    case 9:
        play->aucXor[0] = aucKeyTable[(high ^ low) & 0xff];
        break;
    }
    if (total % 100 / 10 * c % 10 >= 5)
        play->aucXor[0] = ~play->aucXor[0];
    noahFree(&p);
    return 1;
}

/* Is the byte before place *next at address a? */
#define NOAH_PLACE_BEFORE(a) (next && play->adwPlace[next - 1] == (a))

int noah_decrypt_secend_edition(NOAH_READ read, void *arg, unsigned int total, unsigned int pos, unsigned int len,
                                unsigned char *buf, T_NFI *play, unsigned int *done)
{
    unsigned char block[32];
    unsigned char keys[32];
    unsigned char keyPlaces[32];
    unsigned char str[9];
    unsigned char *p;
    unsigned int got = 0;
    unsigned int next;
    unsigned int n8 = 0, used = 0;
    unsigned int n = 0;         /* bytes in buf */
    unsigned int cur = pos;
    unsigned int i, m, k, j;
    unsigned char key;

    p = 0;
    if (!noahMalloc(&p, 0x8001))
        return 0;
    if (total < pos)
        NOAH_FAIL
    for (next = 0; next < play->dwPlaces && play->adwPlace[next] < pos; next++)
        ;
    /* back to the start of a block of 8 bytes, key bytes not counted */
    if (pos < play->dwResource && ((pos - next) & 7))
        while (cur) {
#ifdef NOAH_PLAY_FIRST
            if (NOAH_PLACE_BEFORE(cur))
                next--;
            cur--;
            if (((cur - next) & 7) == 0)
                break;          /* also if a key byte stands before it */
#else
            if (((cur - next) & 7) == 0) {
                if (NOAH_PLACE_BEFORE(cur)) {
                    next--;
                    cur--;
                    continue;
                }
                break;
            }
            if (NOAH_PLACE_BEFORE(cur))
                next--;
            cur--;
#endif
        }
    if (pos != cur) {
        if (cur + 32 > total)
            k = total - cur;
        else
            k = 32;
        memset(block, 0, 32);
        if (!read(cur, block, k, &got, arg))
            NOAH_FAIL
        if (!GetStrFromStr_secend_decrypt(str, &n8, &used, keys, keyPlaces, 8, block, cur, 0, k, &next, play))
            NOAH_FAIL
        if (!Dn3des(str, n8, play->aucKey1, play->aucKey2))
            NOAH_FAIL
        if (!setStrToStr_secend_decrypt(str, keys, keyPlaces, cur, pos - cur, used, n8, buf, &n, len, play))
            NOAH_FAIL
        cur += used;
    }
    while (cur < play->dwResource && n < len && n + pos < total) {
        if (play->dwResource - cur > 0x8000)
            m = 0x8000;
        else
            m = play->dwResource - cur;
        if (!read(cur, p, m, &got, arg))
            NOAH_FAIL
        i = 0;
        str[8] = 0;
        while (i < got && n < len) {
            if (!GetStrFromStr_secend_decrypt(str, &n8, &used, keys, keyPlaces, 8, p, cur, i, got, &next, play))
                NOAH_FAIL
            if (n8 == 8) {
                if (!Dn3des(str, n8, play->aucKey1, play->aucKey2))
                    NOAH_FAIL
                if (!setStrToStr_secend_decrypt(str, keys, keyPlaces, cur, 0, used, n8, buf, &n, len, play))
                    NOAH_FAIL
                if (n >= len || i + 8 >= got)
                    cur += got;
            } else if (got + cur == play->dwResource) {
                if (!setStrToStr_secend_decrypt(str, keys, keyPlaces, cur, 0, used, n8, buf, &n, len, play))
                    NOAH_FAIL
                cur += got;
            } else {
                /* an incomplete block: again with the next part */
                cur = got + cur - used;
                k = used;
                for (j = k; j; j--)
                    if (NOAH_PLACE_BEFORE(cur - used + j))
                        next--;
            }
            i += used;
        }
        if (m != got) {
            *done = n;
            NOAH_END
        }
    }
    key = play->aucXor[0];
    for (next = 0; next < play->dwPlaces && play->adwPlace[next] < cur; next++)
        ;
    /* resources; key bytes among them are not combined */
    if (cur < 2048 && n < len) {
        m = 2048 - cur;
        if (m + n > len)
            m = len - n;
        if (!read(cur, p, m, &got, arg))
            NOAH_FAIL
        for (k = 0; k < got; k++)
            p[k] ^= key;
#ifdef __mips__
        for (; next <= play->dwPlaces; next++)          /* vendor: one too many */
#else
        for (; next < play->dwPlaces; next++)
#endif
            if (play->adwPlace[next] >= cur && play->adwPlace[next] < cur + m)
                p[play->adwPlace[next] - cur] ^= key;
        if (!setStrToStr_secend_decrypt(p, keys, keyPlaces, cur, 0, got, got, buf, &n, len, play))
            NOAH_FAIL
        cur += got;
        if (m != got) {
            *done = n;
            NOAH_END
        }
    }
    while (n < len) {
        if (n + 0x8000 <= len)
            m = 0x8000;
        else
            m = len - n;
        if (!read(cur, p, m, &got, arg))
            NOAH_FAIL
        for (k = 0; k < got; k++)
            p[k] ^= key;
        if (!setStrToStr_secend_decrypt(p, keys, keyPlaces, cur, 0, got, got, buf, &n, len, play))
            NOAH_FAIL
        cur += got;
        if (m != got) {
            *done = n;
            NOAH_END
        }
    }
    *done = n;
    noahFree(&p);
    return 1;
}

/* not used, as all that follows but noahMalloc() and noahFree() */
int noah_validate_play_prog(unsigned int a, unsigned int b, unsigned int c, T_NFI *play)
{
    if (a < 1000 || a > 9999)
        play->nOk = 0;
    if (c > 99)
        play->nOk = 0;
    return play->nOk;
}

/* Eight bytes, whatever len is; fewer are not encrypted. */
int En3des(void *data, unsigned int len, char *key1, char *key2)
{
    if (len > 0 && len < 8)
        return 1;
    unsigned char a[9] = { 0 };
    deskey((unsigned char *)key1, EN0);
    des(data, a);
    deskey((unsigned char *)key2, DE1);
    des(a, data);
    deskey((unsigned char *)key1, EN0);
    des(data, a);
    getStrFromStr(data, a, 0, 0, len);
    return 1;
}

/* The mark of a disc: 20 characters in groups of 5, from a serial number and the disc's first 4096 bytes. */
int noah_format_login_mark(unsigned char *data, unsigned int len, char *serial, unsigned char *mark,
                           const char *alphabet)
{
    unsigned char buf[1024];
    unsigned char crc[8];
    unsigned char id[32];
    unsigned int n;
    unsigned int i;
    unsigned int j;
    unsigned int k;
    unsigned int sum;

    memset(buf, 0, 1024);
    strcpy((char *)buf, serial);
    n = strlen((char *)buf);
    if (n < 12)
        return 0;
    for (i = 0; i < n; i++)
        buf[i] -= '0';
    buf[n - 2] = 0;
    n -= 2;
    memset(id, 0, 32);
    /* the number in base 16, low digit first */
    k = 0;
    while (1) {
        for (i = 0; i < n && !buf[i]; i++)
            ;
        if (i == n)
            break;
        id[k++] = np_divi((signed char *)buf, n);
    }
    id[0] = id[0] + (id[1] << 4);
    id[1] = id[2] + (id[3] << 4);
    id[2] = id[4] + (id[5] << 4);
    id[3] = id[6] + (id[7] << 4);
    id[4] = id[8] + (id[9] << 4);
    n = strlen(serial);
    id[5] = ((unsigned char)serial[n - 2] - '0') * 10 + (unsigned char)serial[n - 1] - '0';
    memset(crc, 0, 8);
    for (n = 0; n < 4; n++) {
        memset(buf, 0, 1024);
        NOAH_COPY(buf, data, 0, n * 1024, 1024)
        if (!np_getCrc(buf, 1024, &crc[n * 2], &crc[n * 2 + 1], 16))
            return 0;
    }
    sum = 0;
    for (n = 0; n < 8; n++)
        sum += crc[n];
    sum &= 0xff;
    for (n = 0; n < 6; n++)
        id[n] = id[n] ^ sum;
    memset(buf, 0, 1024);
    for (n = 0; n < 8; n++)
        buf[n] = crc[n];
    for (n = 0; n < 6; n++)
        buf[n + 8] = id[n];
    for (n = 0; n < 14; n++)
        buf[14] += buf[n];
    for (n = 0; n < 5; n++) {
        mark[n * 4] = buf[n * 3] >> 2;
        mark[n * 4 + 1] = ((buf[n * 3] & 3) << 4) + (buf[n * 3 + 1] >> 4);
        mark[n * 4 + 2] = ((buf[n * 3 + 1] & 0xf) << 2) + ((buf[n * 3 + 2] & 0xc0) >> 6);
        mark[n * 4 + 3] = buf[n * 3 + 2] & 0x3f;
    }
    memset(id, 0, 32);
    for (n = 0; n < 20; n++)
        id[n] = alphabet[mark[n]];
    i = 0;
    for (j = 0; j < 20;) {
        mark[i++] = id[j++];
        if (j != 20 && j % 5 == 0)
            mark[i++] = '-';
    }
    return 1;
}

int Get3desKeyForDVD(NOAH_READ read, void *arg, unsigned int total, char *key1, char *key2, const unsigned char *table)
{
    unsigned int done = 0;
    unsigned char buf[16] = { 0 };
    unsigned int i;
    unsigned int n;

    for (n = 0; n < 8 && n * 1024 + 1024 < total; n++) {
        if (!read(n * 1024 + 1024, buf, 1, &done, arg))
            return 0;
        key1[n] = buf[0];
    }
    if (n != 8) {
        if (!read(total + n - 8, buf, 8 - n, &done, arg))
            return 0;
        for (i = 0; n < 8;)
            key1[n++] = buf[i++];
    }
    for (n = 0; n < 8; n++) {
        key1[n] = table[(unsigned char)key1[n]];
        key2[n] = table[(unsigned char)key1[n]];
    }
    return 1;
}

int deryptDvdResource(NOAH_READ read, void *arg, unsigned int total, char *key1, char *key2, unsigned int pos,
                      unsigned int len, unsigned int *done, unsigned char *buf)
{
    unsigned char str[9];
    unsigned int got = 0;
    unsigned char *p = 0;
    unsigned int cur = pos;
    unsigned int i, m;

    if (total < 4096)
        return 0;
    if (pos < 4096 && (pos & 7)) {
        /* vendor: % for /, so this reads the wrong bytes, and the length below is negative for pos > 64 */
        cur = pos % 8 * 8;
        if (!read(cur, str, 8, &got, arg))
            return 0;
        if ((cur & 0x3ff) && !Dn3des(str, got, key1, key2))
            return 0;
        NOAH_COPY(buf, str, 0, pos - cur, got + cur - pos)
        *done = got + cur - pos;
        cur = cur + got;
    }
    /* vendor: neither cur nor *done is advanced for the bytes that are not encrypted, so this does not end */
    while (cur < total && *done < len) {
        if (cur & 0x7ffff)
            m = 0x80000 - (cur & 0x7ffff);
        else
            m = 0x80000;
        if (len - *done < m)
            m = len - *done;
        if (total - cur < m)
            m = total - cur;
        if (!noahMalloc(&p, m + 1))
            return 0;
        if (!read(cur, p, m, &got, arg))
            NOAH_FAIL
        i = 0;
        /* the first 4096 bytes of 512 KB are encrypted */
        if ((cur & 0x7ffff) < 4096) {
            if (cur < 4096) {
                while (i < got && ((i + cur) & 0x7ffff) < 4096) {
                    if (!getStrFromStr(str, p, 0, i, 8))
                        NOAH_FAIL
                    /* vendor: got is not 8 here, so this fails */
                    if ((cur + i == 0 || ((cur + i) & 0x3ff)) && !Dn3des(str, got, key1, key2))
                        NOAH_FAIL
                    if (!getStrFromStr(buf, str, *done, 0, 8))
                        NOAH_FAIL
                    *done += 8;
                    i += 8;
                }
            } else {
                while (i < got && ((i + cur) & 0x7ffff) < 4096) {
                    if (!getStrFromStr(str, p, 0, i, 8))
                        NOAH_FAIL
                    if (!Dn3des(str, got, key1, key2))
                        NOAH_FAIL
                    if (!getStrFromStr(buf, str, *done, 0, 8))
                        NOAH_FAIL
                    *done += 8;
                    i += 8;
                }
            }
        }
        if (!getStrFromStr(buf, p, *done, i, got - i))
            NOAH_FAIL
        noahFree(&p);
    }
    return 1;
}

/* Divides a number of decimal digits by 16; returns the remainder. */
int np_divi(signed char *number, int len)
{
    int rest = 0;
    int i;

    for (i = 0; i < len; i++) {
        rest = rest * 10 + number[i];
        if (rest >= 16) {
            number[i] = rest / 16;
            rest -= number[i] * 16;
        } else
            number[i] = 0;
    }
    return rest;
}

/* p: address of the pointer */
int noahMalloc(void *p, unsigned int size)
{
    void *m = malloc(size);

    if (!m)
        return 0;
    memset(m, 0, size);
    *(void **)p = m;
    return 1;
}

int noahFree(void *p)
{
    free(*(void **)p);
    *(void **)p = 0;
    return 1;
}
