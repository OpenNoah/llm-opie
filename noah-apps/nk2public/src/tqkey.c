/*
 * tqkey.c: the second object of the vendor's cipher library (see tqcrypt.h): the book
 * cipher's keys, the registration code and the encyclopedia cipher.
 *
 * Reconstructed from the HandBookcase binary. The vendor built this library with GCC 3.3.1
 * -O2; built the same way, every function is identical but build_tq_regcode_prog.
 */
#include <stdlib.h>
#include <string.h>
#include "tqcrypt.h"
#include "tqtables.h"

/* A book's id: the digits between the quotes that start at buf[7]. */
int get_tq_id(char *id, const unsigned char *buf, unsigned long max, unsigned long size,
              unsigned long *len)
{
    unsigned long n, i;

    if (size < 10)
        return 0;
    n = 0;
    if (buf[7] != '"')
        return 0;
    i = 8;
    memset(id, 0, max);
    while (i < size && buf[i] != '"' && n < max) {
        if (buf[i] < '0' || buf[i] > '9')
            return 0;
        id[n++] = buf[i++];
    }
    *len = n;
    return 1;
}

unsigned char get_tq_encrypt_intXor(unsigned long offset)
{
    unsigned char x = offset;

    x ^= offset >> 8;
    x ^= offset >> 16;
    x ^= offset >> 24;
    return x;
}

int get_tq_first_encrypt_leng(unsigned long offset, unsigned long size)
{
    unsigned char len = offset;

    if (len < 24)
        len = 24;
    if (size < len)
        len = size;
    return len;
}

/* A 16-bit CRC of data: CRC-16/CCITT for bits 16, otherwise with the low halves of the
   CRC-32 table. */
int getCrc(const unsigned char *data, unsigned long len, unsigned char *hi, unsigned char *lo,
           int bits)
{
    /* RE: the vendor copies both tables to the stack on every call */
    unsigned int crc32Table[256] = {
    0x00000000UL, 0x77073096UL, 0xee0e612cUL, 0x990951baUL, 0x076dc419UL, 0x706af48fUL,
    0xe963a535UL, 0x9e6495a3UL, 0x0edb8832UL, 0x79dcb8a4UL, 0xe0d5e91eUL, 0x97d2d988UL,
    0x09b64c2bUL, 0x7eb17cbdUL, 0xe7b82d07UL, 0x90bf1d91UL, 0x1db71064UL, 0x6ab020f2UL,
    0xf3b97148UL, 0x84be41deUL, 0x1adad47dUL, 0x6ddde4ebUL, 0xf4d4b551UL, 0x83d385c7UL,
    0x136c9856UL, 0x646ba8c0UL, 0xfd62f97aUL, 0x8a65c9ecUL, 0x14015c4fUL, 0x63066cd9UL,
    0xfa0f3d63UL, 0x8d080df5UL, 0x3b6e20c8UL, 0x4c69105eUL, 0xd56041e4UL, 0xa2677172UL,
    0x3c03e4d1UL, 0x4b04d447UL, 0xd20d85fdUL, 0xa50ab56bUL, 0x35b5a8faUL, 0x42b2986cUL,
    0xdbbbc9d6UL, 0xacbcf940UL, 0x32d86ce3UL, 0x45df5c75UL, 0xdcd60dcfUL, 0xabd13d59UL,
    0x26d930acUL, 0x51de003aUL, 0xc8d75180UL, 0xbfd06116UL, 0x21b4f4b5UL, 0x56b3c423UL,
    0xcfba9599UL, 0xb8bda50fUL, 0x2802b89eUL, 0x5f058808UL, 0xc60cd9b2UL, 0xb10be924UL,
    0x2f6f7c87UL, 0x58684c11UL, 0xc1611dabUL, 0xb6662d3dUL, 0x76dc4190UL, 0x01db7106UL,
    0x98d220bcUL, 0xefd5102aUL, 0x71b18589UL, 0x06b6b51fUL, 0x9fbfe4a5UL, 0xe8b8d433UL,
    0x7807c9a2UL, 0x0f00f934UL, 0x9609a88eUL, 0xe10e9818UL, 0x7f6a0dbbUL, 0x086d3d2dUL,
    0x91646c97UL, 0xe6635c01UL, 0x6b6b51f4UL, 0x1c6c6162UL, 0x856530d8UL, 0xf262004eUL,
    0x6c0695edUL, 0x1b01a57bUL, 0x8208f4c1UL, 0xf50fc457UL, 0x65b0d9c6UL, 0x12b7e950UL,
    0x8bbeb8eaUL, 0xfcb9887cUL, 0x62dd1ddfUL, 0x15da2d49UL, 0x8cd37cf3UL, 0xfbd44c65UL,
    0x4db26158UL, 0x3ab551ceUL, 0xa3bc0074UL, 0xd4bb30e2UL, 0x4adfa541UL, 0x3dd895d7UL,
    0xa4d1c46dUL, 0xd3d6f4fbUL, 0x4369e96aUL, 0x346ed9fcUL, 0xad678846UL, 0xda60b8d0UL,
    0x44042d73UL, 0x33031de5UL, 0xaa0a4c5fUL, 0xdd0d7cc9UL, 0x5005713cUL, 0x270241aaUL,
    0xbe0b1010UL, 0xc90c2086UL, 0x5768b525UL, 0x206f85b3UL, 0xb966d409UL, 0xce61e49fUL,
    0x5edef90eUL, 0x29d9c998UL, 0xb0d09822UL, 0xc7d7a8b4UL, 0x59b33d17UL, 0x2eb40d81UL,
    0xb7bd5c3bUL, 0xc0ba6cadUL, 0xedb88320UL, 0x9abfb3b6UL, 0x03b6e20cUL, 0x74b1d29aUL,
    0xead54739UL, 0x9dd277afUL, 0x04db2615UL, 0x73dc1683UL, 0xe3630b12UL, 0x94643b84UL,
    0x0d6d6a3eUL, 0x7a6a5aa8UL, 0xe40ecf0bUL, 0x9309ff9dUL, 0x0a00ae27UL, 0x7d079eb1UL,
    0xf00f9344UL, 0x8708a3d2UL, 0x1e01f268UL, 0x6906c2feUL, 0xf762575dUL, 0x806567cbUL,
    0x196c3671UL, 0x6e6b06e7UL, 0xfed41b76UL, 0x89d32be0UL, 0x10da7a5aUL, 0x67dd4accUL,
    0xf9b9df6fUL, 0x8ebeeff9UL, 0x17b7be43UL, 0x60b08ed5UL, 0xd6d6a3e8UL, 0xa1d1937eUL,
    0x38d8c2c4UL, 0x4fdff252UL, 0xd1bb67f1UL, 0xa6bc5767UL, 0x3fb506ddUL, 0x48b2364bUL,
    0xd80d2bdaUL, 0xaf0a1b4cUL, 0x36034af6UL, 0x41047a60UL, 0xdf60efc3UL, 0xa867df55UL,
    0x316e8eefUL, 0x4669be79UL, 0xcb61b38cUL, 0xbc66831aUL, 0x256fd2a0UL, 0x5268e236UL,
    0xcc0c7795UL, 0xbb0b4703UL, 0x220216b9UL, 0x5505262fUL, 0xc5ba3bbeUL, 0xb2bd0b28UL,
    0x2bb45a92UL, 0x5cb36a04UL, 0xc2d7ffa7UL, 0xb5d0cf31UL, 0x2cd99e8bUL, 0x5bdeae1dUL,
    0x9b64c2b0UL, 0xec63f226UL, 0x756aa39cUL, 0x026d930aUL, 0x9c0906a9UL, 0xeb0e363fUL,
    0x72076785UL, 0x05005713UL, 0x95bf4a82UL, 0xe2b87a14UL, 0x7bb12baeUL, 0x0cb61b38UL,
    0x92d28e9bUL, 0xe5d5be0dUL, 0x7cdcefb7UL, 0x0bdbdf21UL, 0x86d3d2d4UL, 0xf1d4e242UL,
    0x68ddb3f8UL, 0x1fda836eUL, 0x81be16cdUL, 0xf6b9265bUL, 0x6fb077e1UL, 0x18b74777UL,
    0x88085ae6UL, 0xff0f6a70UL, 0x66063bcaUL, 0x11010b5cUL, 0x8f659effUL, 0xf862ae69UL,
    0x616bffd3UL, 0x166ccf45UL, 0xa00ae278UL, 0xd70dd2eeUL, 0x4e048354UL, 0x3903b3c2UL,
    0xa7672661UL, 0xd06016f7UL, 0x4969474dUL, 0x3e6e77dbUL, 0xaed16a4aUL, 0xd9d65adcUL,
    0x40df0b66UL, 0x37d83bf0UL, 0xa9bcae53UL, 0xdebb9ec5UL, 0x47b2cf7fUL, 0x30b5ffe9UL,
    0xbdbdf21cUL, 0xcabac28aUL, 0x53b39330UL, 0x24b4a3a6UL, 0xbad03605UL, 0xcdd70693UL,
    0x54de5729UL, 0x23d967bfUL, 0xb3667a2eUL, 0xc4614ab8UL, 0x5d681b02UL, 0x2a6f2b94UL,
    0xb40bbe37UL, 0xc30c8ea1UL, 0x5a05df1bUL, 0x2d02ef8dUL,
    };
    unsigned int crc16Table[256] = {
    0x00000000UL, 0x00001021UL, 0x00002042UL, 0x00003063UL, 0x00004084UL, 0x000050a5UL,
    0x000060c6UL, 0x000070e7UL, 0x00008108UL, 0x00009129UL, 0x0000a14aUL, 0x0000b16bUL,
    0x0000c18cUL, 0x0000d1adUL, 0x0000e1ceUL, 0x0000f1efUL, 0x00001231UL, 0x00000210UL,
    0x00003273UL, 0x00002252UL, 0x000052b5UL, 0x00004294UL, 0x000072f7UL, 0x000062d6UL,
    0x00009339UL, 0x00008318UL, 0x0000b37bUL, 0x0000a35aUL, 0x0000d3bdUL, 0x0000c39cUL,
    0x0000f3ffUL, 0x0000e3deUL, 0x00002462UL, 0x00003443UL, 0x00000420UL, 0x00001401UL,
    0x000064e6UL, 0x000074c7UL, 0x000044a4UL, 0x00005485UL, 0x0000a56aUL, 0x0000b54bUL,
    0x00008528UL, 0x00009509UL, 0x0000e5eeUL, 0x0000f5cfUL, 0x0000c5acUL, 0x0000d58dUL,
    0x00003653UL, 0x00002672UL, 0x00001611UL, 0x00000630UL, 0x000076d7UL, 0x000066f6UL,
    0x00005695UL, 0x000046b4UL, 0x0000b75bUL, 0x0000a77aUL, 0x00009719UL, 0x00008738UL,
    0x0000f7dfUL, 0x0000e7feUL, 0x0000d79dUL, 0x0000c7bcUL, 0x000048c4UL, 0x000058e5UL,
    0x00006886UL, 0x000078a7UL, 0x00000840UL, 0x00001861UL, 0x00002802UL, 0x00003823UL,
    0x0000c9ccUL, 0x0000d9edUL, 0x0000e98eUL, 0x0000f9afUL, 0x00008948UL, 0x00009969UL,
    0x0000a90aUL, 0x0000b92bUL, 0x00005af5UL, 0x00004ad4UL, 0x00007ab7UL, 0x00006a96UL,
    0x00001a71UL, 0x00000a50UL, 0x00003a33UL, 0x00002a12UL, 0x0000dbfdUL, 0x0000cbdcUL,
    0x0000fbbfUL, 0x0000eb9eUL, 0x00009b79UL, 0x00008b58UL, 0x0000bb3bUL, 0x0000ab1aUL,
    0x00006ca6UL, 0x00007c87UL, 0x00004ce4UL, 0x00005cc5UL, 0x00002c22UL, 0x00003c03UL,
    0x00000c60UL, 0x00001c41UL, 0x0000edaeUL, 0x0000fd8fUL, 0x0000cdecUL, 0x0000ddcdUL,
    0x0000ad2aUL, 0x0000bd0bUL, 0x00008d68UL, 0x00009d49UL, 0x00007e97UL, 0x00006eb6UL,
    0x00005ed5UL, 0x00004ef4UL, 0x00003e13UL, 0x00002e32UL, 0x00001e51UL, 0x00000e70UL,
    0x0000ff9fUL, 0x0000efbeUL, 0x0000dfddUL, 0x0000cffcUL, 0x0000bf1bUL, 0x0000af3aUL,
    0x00009f59UL, 0x00008f78UL, 0x00009188UL, 0x000081a9UL, 0x0000b1caUL, 0x0000a1ebUL,
    0x0000d10cUL, 0x0000c12dUL, 0x0000f14eUL, 0x0000e16fUL, 0x00001080UL, 0x000000a1UL,
    0x000030c2UL, 0x000020e3UL, 0x00005004UL, 0x00004025UL, 0x00007046UL, 0x00006067UL,
    0x000083b9UL, 0x00009398UL, 0x0000a3fbUL, 0x0000b3daUL, 0x0000c33dUL, 0x0000d31cUL,
    0x0000e37fUL, 0x0000f35eUL, 0x000002b1UL, 0x00001290UL, 0x000022f3UL, 0x000032d2UL,
    0x00004235UL, 0x00005214UL, 0x00006277UL, 0x00007256UL, 0x0000b5eaUL, 0x0000a5cbUL,
    0x000095a8UL, 0x00008589UL, 0x0000f56eUL, 0x0000e54fUL, 0x0000d52cUL, 0x0000c50dUL,
    0x000034e2UL, 0x000024c3UL, 0x000014a0UL, 0x00000481UL, 0x00007466UL, 0x00006447UL,
    0x00005424UL, 0x00004405UL, 0x0000a7dbUL, 0x0000b7faUL, 0x00008799UL, 0x000097b8UL,
    0x0000e75fUL, 0x0000f77eUL, 0x0000c71dUL, 0x0000d73cUL, 0x000026d3UL, 0x000036f2UL,
    0x00000691UL, 0x000016b0UL, 0x00006657UL, 0x00007676UL, 0x00004615UL, 0x00005634UL,
    0x0000d94cUL, 0x0000c96dUL, 0x0000f90eUL, 0x0000e92fUL, 0x000099c8UL, 0x000089e9UL,
    0x0000b98aUL, 0x0000a9abUL, 0x00005844UL, 0x00004865UL, 0x00007806UL, 0x00006827UL,
    0x000018c0UL, 0x000008e1UL, 0x00003882UL, 0x000028a3UL, 0x0000cb7dUL, 0x0000db5cUL,
    0x0000eb3fUL, 0x0000fb1eUL, 0x00008bf9UL, 0x00009bd8UL, 0x0000abbbUL, 0x0000bb9aUL,
    0x00004a75UL, 0x00005a54UL, 0x00006a37UL, 0x00007a16UL, 0x00000af1UL, 0x00001ad0UL,
    0x00002ab3UL, 0x00003a92UL, 0x0000fd2eUL, 0x0000ed0fUL, 0x0000dd6cUL, 0x0000cd4dUL,
    0x0000bdaaUL, 0x0000ad8bUL, 0x00009de8UL, 0x00008dc9UL, 0x00007c26UL, 0x00006c07UL,
    0x00005c64UL, 0x00004c45UL, 0x00003ca2UL, 0x00002c83UL, 0x00001ce0UL, 0x00000cc1UL,
    0x0000ef1fUL, 0x0000ff3eUL, 0x0000cf5dUL, 0x0000df7cUL, 0x0000af9bUL, 0x0000bfbaUL,
    0x00008fd9UL, 0x00009ff8UL, 0x00006e17UL, 0x00007e36UL, 0x00004e55UL, 0x00005e74UL,
    0x00002e93UL, 0x00003eb2UL, 0x00000ed1UL, 0x00001ef0UL,
    };
    unsigned short crc = 0;
    unsigned long i;

    if (len == 0)
        return 0;
    *hi = 0;
    *lo = 0;
    i = 0;
    if (bits == 16) {
        while (len-- != 0)
            crc = crc16Table[(crc >> 8) ^ data[i++]] ^ (crc << 8);
    } else {
        while (len-- != 0)
            crc = crc32Table[(crc >> 8) ^ data[i++]] ^ (crc << 8);
    }
    *hi = crc >> 8;
    *lo = crc;
    return 1;
}

/* Encrypts the (up to) 8 bytes of buf after first with a key derived from the CRC and
   the cipher text; *len: the bytes done, key: the key for the rest. */
int get_tq_encrypt_key_arry(unsigned char *buf, unsigned char *key, unsigned long *len,
                            unsigned long first, unsigned long size, unsigned char hi,
                            unsigned char lo)
{
    unsigned long i = first;

    *len = 8;
    if (size - first < 8)
        *len = size - first;
    switch (*len) {
    case 1:
        key[0] = hi ^ lo;
        buf[i] ^= key[0];
        break;
    case 2:
        key[0] = hi ^ lo;
        buf[i] ^= key[0];
        i++;
        key[1] = (buf[i - 1] + 128) % 256;
        buf[i] ^= key[1];
        break;
    case 3:
        key[0] = hi ^ lo;
        buf[i] ^= key[0];
        i++;
        key[1] = (buf[i - 1] + 128) % 256;
        buf[i] ^= key[1];
        i++;
        key[2] = (buf[i - 1] + 112) % 256;
        buf[i] ^= key[2];
        break;
    case 4:
        key[0] = hi ^ lo;
        buf[i] ^= key[0];
        i++;
        key[1] = (buf[i - 1] + 128) % 256;
        buf[i] ^= key[1];
        i++;
        key[2] = (buf[i - 1] + 112) % 256;
        buf[i] ^= key[2];
        i++;
        key[3] = tq_sbox[(key[1] * 2 + key[2]) % 256];
        buf[i] ^= key[3];
        break;
    case 5:
        key[0] = hi ^ lo;
        buf[i] ^= key[0];
        i++;
        key[1] = (buf[i - 1] + 128) % 256;
        buf[i] ^= key[1];
        i++;
        key[2] = (buf[i - 1] + 112) % 256;
        buf[i] ^= key[2];
        i++;
        key[3] = tq_sbox[(key[1] * 2 + key[2]) % 256];
        buf[i] ^= key[3];
        i++;
        key[4] = (buf[i - 1] + 96) % 256;
        buf[i] ^= key[4];
        break;
    case 6:
        key[0] = hi ^ lo;
        buf[i] ^= key[0];
        i++;
        key[1] = (buf[i - 1] + 128) % 256;
        buf[i] ^= key[1];
        i++;
        key[2] = (buf[i - 1] + 112) % 256;
        buf[i] ^= key[2];
        i++;
        key[3] = tq_sbox[(key[1] * 2 + key[2]) % 256];
        buf[i] ^= key[3];
        i++;
        key[4] = (buf[i - 1] + 96) % 256;
        buf[i] ^= key[4];
        i++;
        key[5] = (buf[i - 1] + 80) % 256;
        buf[i] ^= key[5];
        break;
    case 7:
        key[0] = hi ^ lo;
        buf[i] ^= key[0];
        i++;
        key[1] = (buf[i - 1] + 128) % 256;
        buf[i] ^= key[1];
        i++;
        key[2] = (buf[i - 1] + 112) % 256;
        buf[i] ^= key[2];
        i++;
        key[3] = tq_sbox[(key[1] * 2 + key[2]) % 256];
        buf[i] ^= key[3];
        i++;
        key[4] = (buf[i - 1] + 96) % 256;
        buf[i] ^= key[4];
        i++;
        key[5] = (buf[i - 1] + 80) % 256;
        buf[i] ^= key[5];
        i++;
        key[6] = key[3] ^ buf[i - 1];
        buf[i] ^= key[6];
        break;
    case 8:
        key[0] = hi ^ lo;
        buf[i] ^= key[0];
        i++;
        key[1] = (buf[i - 1] + 128) % 256;
        buf[i] ^= key[1];
        i++;
        key[2] = (buf[i - 1] + 112) % 256;
        buf[i] ^= key[2];
        i++;
        key[3] = tq_sbox[(key[1] * 2 + key[2]) % 256];
        buf[i] ^= key[3];
        i++;
        key[4] = (buf[i - 1] + 96) % 256;
        buf[i] ^= key[4];
        i++;
        key[5] = (buf[i - 1] + 80) % 256;
        buf[i] ^= key[5];
        i++;
        key[6] = key[3] ^ buf[i - 1];
        buf[i] ^= key[6];
        i++;
        key[7] = key[0] ^ buf[i - 1];
        buf[i] ^= key[7];
        break;
    default:
        return 0;
    }
    return 1;
}

/* Divides the decimal digits num[0..len) by 16 in place; returns the remainder. */
int divi(char *num, int len)
{
    int r = 0;
    int i;

    for (i = 0; i < len; i++) {
        r = r * 10 + num[i];
        if (r >= 16) {
            num[i] = r / 16;
            r -= num[i] * 16;
        } else {
            num[i] = 0;
        }
    }
    return r;
}

/* The 16-letter registration code of id (up to 8 digits) and the 12-digit serial.
   RE: differs from the vendor's in the registers of the lines that split n into bytes. */
int build_tq_regcode_prog(const char *id, const char *serial, char *code)
{
    char idBuf[32] = { 0 };
    char tmp[32];
    char ser[32] = { 0 };
    char magic[5] = "PLLX";
    unsigned char k[5];
    unsigned char m[4][4];
    int idLen, serLen, i, j, c, sum;
    int n;

    strcpy(idBuf, id);
    strcpy(ser, serial);
    idLen = strlen(idBuf);
    serLen = strlen(ser);
    if (idLen == 0 || idLen > 8 || serLen != 12)
        return 0;
    if (idLen != 8) {
        /* zero-padded to 8 digits */
        memset(tmp, 0, sizeof(tmp));
        for (i = 0; i < 8; i++)
            tmp[i] = '0';
        j = idLen - 1;
        i = 7;
        for (;; i--, j--) {
            tmp[i] = idBuf[j];
            if (j == 0)
                break;
        }
        strcpy(idBuf, tmp);
        idLen = 8;
    }
    for (i = 0; i < idLen; i++)
        if (idBuf[i] < '0' || idBuf[i] > '9')
            return 0;
    for (i = 0; i < serLen; i++)
        if (ser[i] < '0' || ser[i] > '9')
            return 0;
    n = strtol(idBuf, 0, 10);
    k[0] = n % 256;
    k[1] = (n & 0xff00) >> 8;
    k[2] = (n & 0xff0000) >> 16;
    k[3] = (k[0] + k[1] + k[2]) % 256;
    k[2] = k[0] ^ k[1];
    k[1] = k[0];
    k[4] = 0;
    for (i = 0; i < 4; i++)
        k[i] ^= magic[i];
    c = 0;
    for (i = 0; i < serLen; i++)
        c += ser[i];
    for (i = 0; i < 4; i++)
        k[i] += c;
    sum = 0;
    for (i = 0; i < 4; i++)
        sum += k[i];
    m[0][0] = k[0];
    m[0][1] = ser[0];
    m[0][2] = ser[10];
    m[0][3] = ser[7];
    m[1][0] = ser[11];
    m[1][1] = k[1];
    m[1][2] = ser[1];
    m[1][3] = ser[6];
    m[2][0] = ser[2];
    m[2][1] = ser[3];
    m[2][2] = k[2];
    m[2][3] = ser[8];
    m[3][0] = ser[9];
    m[3][1] = ser[4];
    m[3][2] = ser[5];
    m[3][3] = k[3];
    /* row 0: the column sums */
    for (i = 0; i < 4; i++)
        m[0][i] = (m[0][i] + m[1][i] + m[2][i] + m[3][i]) % 26 + 'A';
    /* row 1: the row sums (in place: later rows see the new values) */
    for (i = 0; i < 4; i++)
        m[1][i] = (m[i][0] + m[i][1] + m[i][2] + m[i][3]) % 26 + 'A';
    for (i = 0; i < 4; i++)
        m[2][i] = (k[i] + m[2][i] + ser[10] + ser[11]) % 26 + 'A';
    m[3][0] = (sum + ser[10]) % 26 + 'A';
    m[3][1] = (ser[7] + ser[1] + ser[3] + ser[9] + k[0]) % 26 + 'A';
    m[3][2] = (ser[0] + ser[4] + ser[6] + ser[11] + k[1]) % 26 + 'A';
    m[3][3] = (ser[2] + ser[7] + ser[10] + k[3] + k[2]) % 26 + 'A';
    for (i = 0; i < 4; i++)
        for (j = 0; j < 4; j++)
            code[i * 4 + j] = m[i][j];
    return 1;
}

/* The key for decrypting the (up to) 8 bytes of buf after first (see
   get_tq_encrypt_key_arry); buf is not changed. */
int get_tq_decrypt_key_arry(unsigned char *buf, unsigned char *key, unsigned long *len,
                            unsigned long first, unsigned long size, unsigned char hi,
                            unsigned char lo)
{
    unsigned long i = first;

    *len = 8;
    if (size - first < 8)
        *len = size - first;
    switch (*len) {
    case 1:
        key[0] = hi ^ lo;
        break;
    case 2:
        key[0] = hi ^ lo;
        i++;
        key[1] = (buf[i - 1] + 128) % 256;
        break;
    case 3:
        key[0] = hi ^ lo;
        i++;
        key[1] = (buf[i - 1] + 128) % 256;
        i++;
        key[2] = (buf[i - 1] + 112) % 256;
        break;
    case 4:
        key[0] = hi ^ lo;
        i++;
        key[1] = (buf[i - 1] + 128) % 256;
        i++;
        key[2] = (buf[i - 1] + 112) % 256;
        i++;
        key[3] = tq_sbox[(key[1] * 2 + key[2]) % 256];
        break;
    case 5:
        key[0] = hi ^ lo;
        i++;
        key[1] = (buf[i - 1] + 128) % 256;
        i++;
        key[2] = (buf[i - 1] + 112) % 256;
        i++;
        key[3] = tq_sbox[(key[1] * 2 + key[2]) % 256];
        i++;
        key[4] = (buf[i - 1] + 96) % 256;
        break;
    case 6:
        key[0] = hi ^ lo;
        i++;
        key[1] = (buf[i - 1] + 128) % 256;
        i++;
        key[2] = (buf[i - 1] + 112) % 256;
        i++;
        key[3] = tq_sbox[(key[1] * 2 + key[2]) % 256];
        i++;
        key[4] = (buf[i - 1] + 96) % 256;
        i++;
        key[5] = (buf[i - 1] + 80) % 256;
        break;
    case 7:
        key[0] = hi ^ lo;
        i++;
        key[1] = (buf[i - 1] + 128) % 256;
        i++;
        key[2] = (buf[i - 1] + 112) % 256;
        i++;
        key[3] = tq_sbox[(key[1] * 2 + key[2]) % 256];
        i++;
        key[4] = (buf[i - 1] + 96) % 256;
        i++;
        key[5] = (buf[i - 1] + 80) % 256;
        i++;
        key[6] = key[3] ^ buf[i - 1];
        break;
    case 8:
        key[0] = hi ^ lo;
        i++;
        key[1] = (buf[i - 1] + 128) % 256;
        i++;
        key[2] = (buf[i - 1] + 112) % 256;
        i++;
        key[3] = tq_sbox[(key[1] * 2 + key[2]) % 256];
        i++;
        key[4] = (buf[i - 1] + 96) % 256;
        i++;
        key[5] = (buf[i - 1] + 80) % 256;
        i++;
        key[6] = key[3] ^ buf[i - 1];
        i++;
        key[7] = key[0] ^ buf[i - 1];
        break;
    default:
        return 0;
    }
    return 1;
}

/* The key of a registration picture (512 bytes): a chain through the picture's bytes. */
int get_tq_regfile_encrypt_key(const unsigned char *png, int size, unsigned char *key)
{
    if (size != 0x200)
        return 0;
    memset(key, 0, 8);
    key[0] = png[0x19];
    key[1] = png[key[0]];
    key[2] = png[key[1]];
    key[3] = png[key[2]];
    key[0] = tq_sbox[key[0]];
    key[1] = tq_sbox[key[1]];
    key[2] = tq_sbox[key[2]];
    key[3] = tq_sbox[key[3]];
    key[4] = tq_sbox[png[key[0]]];
    key[5] = tq_sbox[png[key[2]]];
    key[6] = tq_sbox[png[key[3]]];
    key[7] = tq_sbox[png[key[6]]];
    return 1;
}

int noahStrCmp(const unsigned char *a, const unsigned char *b, unsigned long len,
               unsigned long start)
{
    unsigned long i;

    for (i = start; i < len; i++) {
        if (a[i] > b[i])
            return 1;
        if (a[i] < b[i])
            return -1;
    }
    return 0;
}

void getEncyclopedicalEncyptKeyA(FILE *fp, long offset, unsigned char *key)
{
    unsigned char head[32];
    int i, j;

    fseek(fp, offset, SEEK_SET);
    memset(head, 0, sizeof(head));
    fread(head, 32, 1, fp);
    for (i = 0; i < 8; i++)
        for (j = 0; j < 4; j++)
            key[i] ^= head[i * 4 + j];
}

void getEncyclopedicalEncyptKeyB(const unsigned char *src, unsigned char *key)
{
    unsigned long i, j;

    for (i = 0; i < 4; i++)
        for (j = 0; j < 4; j++)
            key[i] ^= src[i * 8 + j];
    key[4] = src[0x21];
    key[5] = src[0x22];
    key[6] = src[0x23];
    key[7] = 0;
    for (i = 0; i < 7; i++)
        key[7] ^= key[i];
}

void DecyclopedicalEncypt(unsigned char *buf, unsigned long len, const unsigned char *key)
{
    unsigned char c[8];
    unsigned char *p;
    unsigned long i, j;

    for (i = 0; i + 7 < len; i += 8) {
        for (j = 0; j < 8; j++)
            c[j] = buf[i + j];
        p = buf + i;
        p[0] ^= key[0];
        p[2] ^= key[2];
        p[2] ^= c[0];
        p[6] ^= key[6];
        p[6] ^= c[2];
        p[1] ^= key[1];
        p[1] ^= c[6];
        p[5] ^= key[5];
        p[5] ^= p[0];
        p[3] ^= key[4];
        p[3] ^= c[1];
        p[4] ^= key[3];
        p[3] ^= p[2];
        p[7] ^= key[7];
        for (j = 0; j < 7 && buf[i + j] == 0; j++)
            ;
        if (j == 7)
            p[7] ^= 0x23;
        else
            p[7] ^= buf[j + i];
    }
}

void EncyclopedicalEncypt(unsigned char *buf, unsigned long len, const unsigned char *key)
{
    unsigned char c[8];
    unsigned char *p;
    unsigned long i, j;

    for (i = 0; i + 7 < len; i += 8) {
        for (j = 0; j < 8; j++)
            c[j] = buf[i + j];
        p = buf + i;
        p[0] ^= key[0];
        p[2] ^= key[2];
        p[2] ^= p[0];
        p[6] ^= key[6];
        p[6] ^= p[2];
        p[1] ^= key[1];
        p[1] ^= p[6];
        p[5] ^= key[5];
        p[5] ^= c[0];
        p[3] ^= key[4];
        p[3] ^= p[1];
        p[4] ^= key[3];
        p[3] ^= c[2];
        p[7] ^= key[7];
        for (j = 0; j < 7 && c[j] == 0; j++)
            ;
        if (j == 7)
            p[7] ^= 0x23;
        else
            p[7] ^= c[j];
    }
}
