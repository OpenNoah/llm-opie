/*
 * md5.c: the public MD5 of RSA Data Security, Inc., as the vendor linked it.
 * Not the vendor's own work:
 *
 * Copyright (C) 1990, RSA Data Security, Inc. All rights reserved.
 *
 * License to copy and use this software is granted provided that it is
 * identified as the "RSA Data Security, Inc. MD5 Message-Digest Algorithm" in
 * all material mentioning or referencing this software or this function.
 *
 * License is also granted to make and use derivative works provided that such
 * works are identified as "derived from the RSA Data Security, Inc. MD5
 * Message-Digest Algorithm" in all material mentioning or referencing the
 * derived work.
 *
 * RSA Data Security, Inc. makes no representations concerning either the
 * merchantability of this software or the suitability of this software for any
 * particular purpose. It is provided "as is" without express or implied
 * warranty of any kind.
 *
 * These notices must be retained in any copies of any part of this
 * documentation and/or software.
 */
#include "md5.h"

static unsigned char PADDING[64] = { 0x80 };

#define F(x, y, z) (((x) & (y)) | ((~x) & (z)))
#define G(x, y, z) (((x) & (z)) | ((y) & (~z)))
#define H(x, y, z) ((x) ^ (y) ^ (z))
#define I(x, y, z) ((y) ^ ((x) | (~z)))

#define ROTATE_LEFT(x, n) (((x) << (n)) | ((x) >> (32 - (n))))

#define FF(a, b, c, d, x, s, ac) \
    { (a) += F((b), (c), (d)) + (x) + (UINT4)(ac); (a) = ROTATE_LEFT((a), (s)); (a) += (b); }
#define GG(a, b, c, d, x, s, ac) \
    { (a) += G((b), (c), (d)) + (x) + (UINT4)(ac); (a) = ROTATE_LEFT((a), (s)); (a) += (b); }
#define HH(a, b, c, d, x, s, ac) \
    { (a) += H((b), (c), (d)) + (x) + (UINT4)(ac); (a) = ROTATE_LEFT((a), (s)); (a) += (b); }
#define II(a, b, c, d, x, s, ac) \
    { (a) += I((b), (c), (d)) + (x) + (UINT4)(ac); (a) = ROTATE_LEFT((a), (s)); (a) += (b); }

void MD5Init(MD5_CTX *mdContext)
{
    mdContext->i[0] = mdContext->i[1] = (UINT4)0;

    /* Load magic initialization constants. */
    mdContext->buf[0] = (UINT4)0x67452301;
    mdContext->buf[1] = (UINT4)0xefcdab89;
    mdContext->buf[2] = (UINT4)0x98badcfe;
    mdContext->buf[3] = (UINT4)0x10325476;
}

/* Basic MD5 step. Transform buf based on in. */
static void Transform(UINT4 *buf, UINT4 *in)
{
    UINT4 a = buf[0], b = buf[1], c = buf[2], d = buf[3];

    /* Round 1 */
    FF(a, b, c, d, in[0], 7, 0xd76aa478U);
    FF(d, a, b, c, in[1], 12, 0xe8c7b756U);
    FF(c, d, a, b, in[2], 17, 0x242070dbU);
    FF(b, c, d, a, in[3], 22, 0xc1bdceeeU);
    FF(a, b, c, d, in[4], 7, 0xf57c0fafU);
    FF(d, a, b, c, in[5], 12, 0x4787c62aU);
    FF(c, d, a, b, in[6], 17, 0xa8304613U);
    FF(b, c, d, a, in[7], 22, 0xfd469501U);
    FF(a, b, c, d, in[8], 7, 0x698098d8U);
    FF(d, a, b, c, in[9], 12, 0x8b44f7afU);
    FF(c, d, a, b, in[10], 17, 0xffff5bb1U);
    FF(b, c, d, a, in[11], 22, 0x895cd7beU);
    FF(a, b, c, d, in[12], 7, 0x6b901122U);
    FF(d, a, b, c, in[13], 12, 0xfd987193U);
    FF(c, d, a, b, in[14], 17, 0xa679438eU);
    FF(b, c, d, a, in[15], 22, 0x49b40821U);
    /* Round 2 */
    GG(a, b, c, d, in[1], 5, 0xf61e2562U);
    GG(d, a, b, c, in[6], 9, 0xc040b340U);
    GG(c, d, a, b, in[11], 14, 0x265e5a51U);
    GG(b, c, d, a, in[0], 20, 0xe9b6c7aaU);
    GG(a, b, c, d, in[5], 5, 0xd62f105dU);
    GG(d, a, b, c, in[10], 9, 0x02441453U);
    GG(c, d, a, b, in[15], 14, 0xd8a1e681U);
    GG(b, c, d, a, in[4], 20, 0xe7d3fbc8U);
    GG(a, b, c, d, in[9], 5, 0x21e1cde6U);
    GG(d, a, b, c, in[14], 9, 0xc33707d6U);
    GG(c, d, a, b, in[3], 14, 0xf4d50d87U);
    GG(b, c, d, a, in[8], 20, 0x455a14edU);
    GG(a, b, c, d, in[13], 5, 0xa9e3e905U);
    GG(d, a, b, c, in[2], 9, 0xfcefa3f8U);
    GG(c, d, a, b, in[7], 14, 0x676f02d9U);
    GG(b, c, d, a, in[12], 20, 0x8d2a4c8aU);
    /* Round 3 */
    HH(a, b, c, d, in[5], 4, 0xfffa3942U);
    HH(d, a, b, c, in[8], 11, 0x8771f681U);
    HH(c, d, a, b, in[11], 16, 0x6d9d6122U);
    HH(b, c, d, a, in[14], 23, 0xfde5380cU);
    HH(a, b, c, d, in[1], 4, 0xa4beea44U);
    HH(d, a, b, c, in[4], 11, 0x4bdecfa9U);
    HH(c, d, a, b, in[7], 16, 0xf6bb4b60U);
    HH(b, c, d, a, in[10], 23, 0xbebfbc70U);
    HH(a, b, c, d, in[13], 4, 0x289b7ec6U);
    HH(d, a, b, c, in[0], 11, 0xeaa127faU);
    HH(c, d, a, b, in[3], 16, 0xd4ef3085U);
    HH(b, c, d, a, in[6], 23, 0x04881d05U);
    HH(a, b, c, d, in[9], 4, 0xd9d4d039U);
    HH(d, a, b, c, in[12], 11, 0xe6db99e5U);
    HH(c, d, a, b, in[15], 16, 0x1fa27cf8U);
    HH(b, c, d, a, in[2], 23, 0xc4ac5665U);
    /* Round 4 */
    II(a, b, c, d, in[0], 6, 0xf4292244U);
    II(d, a, b, c, in[7], 10, 0x432aff97U);
    II(c, d, a, b, in[14], 15, 0xab9423a7U);
    II(b, c, d, a, in[5], 21, 0xfc93a039U);
    II(a, b, c, d, in[12], 6, 0x655b59c3U);
    II(d, a, b, c, in[3], 10, 0x8f0ccc92U);
    II(c, d, a, b, in[10], 15, 0xffeff47dU);
    II(b, c, d, a, in[1], 21, 0x85845dd1U);
    II(a, b, c, d, in[8], 6, 0x6fa87e4fU);
    II(d, a, b, c, in[15], 10, 0xfe2ce6e0U);
    II(c, d, a, b, in[6], 15, 0xa3014314U);
    II(b, c, d, a, in[13], 21, 0x4e0811a1U);
    II(a, b, c, d, in[4], 6, 0xf7537e82U);
    II(d, a, b, c, in[11], 10, 0xbd3af235U);
    II(c, d, a, b, in[2], 15, 0x2ad7d2bbU);
    II(b, c, d, a, in[9], 21, 0xeb86d391U);

    buf[0] += a;
    buf[1] += b;
    buf[2] += c;
    buf[3] += d;
}

void MD5Update(MD5_CTX *mdContext, unsigned char *inBuf, unsigned int inLen)
{
    UINT4 in[16];
    int mdi;
    unsigned int i, ii;

    /* compute number of bytes mod 64 */
    mdi = (int)((mdContext->i[0] >> 3) & 0x3F);

    /* update number of bits */
    if ((mdContext->i[0] + ((UINT4)inLen << 3)) < mdContext->i[0])
        mdContext->i[1]++;
    mdContext->i[0] += ((UINT4)inLen << 3);
    mdContext->i[1] += ((UINT4)inLen >> 29);

    while (inLen-- > 0) {
        /* add new character to buffer, increment mdi */
        mdContext->in[mdi++] = *inBuf++;

        /* transform if necessary */
        if (mdi == 0x40) {
            for (i = 0, ii = 0; i < 16; i++, ii += 4)
                in[i] = (((UINT4)mdContext->in[ii + 3]) << 24) |
                        (((UINT4)mdContext->in[ii + 2]) << 16) |
                        (((UINT4)mdContext->in[ii + 1]) << 8) |
                        ((UINT4)mdContext->in[ii]);
            Transform(mdContext->buf, in);
            mdi = 0;
        }
    }
}

void MD5Final(MD5_CTX *mdContext)
{
    UINT4 in[16];
    int mdi;
    unsigned int i, ii;
    unsigned int padLen;

    /* save number of bits */
    in[14] = mdContext->i[0];
    in[15] = mdContext->i[1];

    /* compute number of bytes mod 64 */
    mdi = (int)((mdContext->i[0] >> 3) & 0x3F);

    /* pad out to 56 mod 64 */
    padLen = (mdi < 56) ? (56 - mdi) : (120 - mdi);
    MD5Update(mdContext, PADDING, padLen);

    /* append length in bits and transform */
    for (i = 0, ii = 0; i < 14; i++, ii += 4)
        in[i] = (((UINT4)mdContext->in[ii + 3]) << 24) |
                (((UINT4)mdContext->in[ii + 2]) << 16) |
                (((UINT4)mdContext->in[ii + 1]) << 8) |
                ((UINT4)mdContext->in[ii]);
    Transform(mdContext->buf, in);

    /* store buffer in digest */
    for (i = 0, ii = 0; i < 4; i++, ii += 4) {
        mdContext->digest[ii] = (unsigned char)(mdContext->buf[i] & 0xFF);
        mdContext->digest[ii + 1] = (unsigned char)((mdContext->buf[i] >> 8) & 0xFF);
        mdContext->digest[ii + 2] = (unsigned char)((mdContext->buf[i] >> 16) & 0xFF);
        mdContext->digest[ii + 3] = (unsigned char)((mdContext->buf[i] >> 24) & 0xFF);
    }
}
