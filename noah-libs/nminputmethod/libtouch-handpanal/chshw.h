/*
 * libchshw.so (NP1501 3rdParty/): the Hanwang handwriting recogniser, a third-party
 * binary. Only what libtouch-handpanal uses, worked out from the caller and the binary;
 * the names of the types' members are ours.
 */
#ifndef CHSHW_H
#define CHSHW_H

typedef struct tagTHWPoint {
    short x;
    short y;            // (-1, 0) ends a stroke, (-1, -1) the character
} SamplePoint;

typedef struct tagTHWAttribute {
    int iCandidateNum;  // the most candidates to return
    int iRange;         // HW_RANGE_*
    char *pRam;         // work buffer
    char *pRom;         // the dictionary (CHS_Unicode_LittleEndian.dic)
} THWAttribute;

// The character sets the plugin selects, by the key that does.
#define HW_RANGE_CHINESE    0x203
#define HW_RANGE_ALPHA      0x60
#define HW_RANGE_LOWER      0x40
#define HW_RANGE_DIGIT      0x10
#define HW_RANGE_SYMBOL     0x180

// Recognises one character: its candidates (UTF-16, ended by 0xffff if fewer than
// returned); returns their number, or less than 1.
extern "C" int HWRecognize( SamplePoint *trace, THWAttribute *attr, ushort *result );

#endif
