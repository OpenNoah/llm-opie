/*
 * necentry.h: the entry record of 新英汉 (NEC_GetEntryByIndex, 0xf0d bytes) as
 * far as searchall uses it. Offsets from the vendor binary, names ours.
 */
#ifndef NECENTRY_H
#define NECENTRY_H

/* Which attributes an entry has, and their addresses (50 bytes, packed). */
struct NecAttr {
    unsigned char hasPhrase;
    unsigned int phraseAddr;            /* +0x01 for NEC_GetPhraseAttr */
    char unknown1[15];
    unsigned char hasSynonym;           /* +0x14 */
    unsigned int synonymAddr;           /* +0x15 for NEC_GetSynonymAttr */
    unsigned char hasAntonym;           /* +0x19 */
    unsigned int antonymAddr;           /* +0x1a for NEC_GetAntonymAttr */
    char unknown2[15];
    unsigned char hasExample;           /* +0x2d */
    unsigned int exampleAddr;           /* +0x2e for NEC_GetExample* */
} __attribute__((packed));

struct NecEntry {
    char word[0x53];
    NecAttr attr;                       /* +0x53 */
    char text[0xf0d - 0x53 - 50];
} __attribute__((packed));

#endif
