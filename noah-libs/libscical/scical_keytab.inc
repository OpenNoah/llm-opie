/*
 * Key translation tables of libscical.so (CalKeyTransC / CalKeyTransS), generated from the
 * vendor binary by decoding each jump-table target (gp-relative tables at the anchor
 * 0x60000 - 24860 for the 143-entry table, and 0x60000 - 25648 for the 127-entry table).
 *
 * kKeyTransC[i]  : result for key 0x20 + i (the vendor's two-level dispatch; the shift
 *                  table of 70 entries gives the same results, so shift only clears iShift)
 * kKeyTransCond  : entries whose result is -1 when iCalSort == 3 (vendor: a load of the
 *                  iCalSort global and a compare with 3); the value is the result otherwise.
 * kKeyTransS[i]  : result for key 0x30 + i.
 */
static const short kKeyTransC[143] = {
    56, 57, 58, 59, 60, 61, 62, 63,
    64, -1, -1, -1, -1, -1, -1, -1,
    0, 1, 2, 3, 4, 5, 6, 7,
    8, 9, -1, -1, -1, -1, -1, -1,
    -1, 11, 12, 13, 14, 15, 16, 43,
    44, 45, 46, 47, 48, 49, 50, 51,
    52, 54, 55, 65, 66, 67, 68, 69,
    70, 71, 52, -1, -1, -1, -1, -1,
    -1, 17, 18, 19, 20, 21, 22, 23,
    24, 25, 26, 27, 28, 29, 30, 31,
    32, 33, 34, 35, 36, 37, 38, 39,
    40, 41, 42, -1, -1, -1, -1, -1,
    -1, -1, -1, -1, -1, -1, -1, -1,
    -1, -1, -1, -1, -1, -1, -1, -1,
    -1, -1, -1, -1, -1, -1, -1, -1,
    -1, -1, -1, -1, -1, -1, -1, -1,
    -1, -1, -1, -1, -1, -1, -1, -1,
    -1, -1, -1, -1, -1, -1, 10,
};
static const unsigned char kKeyTransCond[143] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0};
static const short kKeyTransS[127] = {
    0, 1, 2, 3, 4, 5, 6, 7,
    8, 9, -1, -1, -1, -1, -1, -1,
    -1, -1, 32, 28, -1, -1, -1, -1,
    -1, 37, 31, 30, 48, 43, 65, 34,
    46, -1, 67, -1, 44, 40, 33, -1,
    -1, 45, 23, -1, -1, -1, -1, -1,
    -1, -1, 32, 29, -1, -1, -1, -1,
    -1, 37, 31, 30, 48, 43, 65, 34,
    46, -1, 67, -1, 44, 40, 33, -1,
    -1, 45, 23, -1, -1, -1, -1, -1,
    -1, -1, -1, -1, -1, -1, -1, -1,
    -1, -1, -1, -1, -1, -1, -1, -1,
    -1, -1, -1, -1, -1, -1, -1, -1,
    -1, -1, -1, -1, -1, -1, -1, -1,
    -1, -1, -1, -1, -1, -1, -1, -1,
    -1, -1, -1, -1, -1, -1, 10,
};
