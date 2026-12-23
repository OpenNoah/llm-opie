/*
 * tjengine.h: the part of libDictEngine's picture dictionary engine (TJ_*,
 * *.tjd) that graphicdic uses. Signatures from the library's code (tj.c, which
 * also describes the file); the parameter names are ours. Classes and groups
 * (pictures) are numbered from 1 on.
 */
#ifndef TJENGINE_H
#define TJENGINE_H

extern "C" {
int TJ_EngineInit(const char *file);
int TJ_EngineUninit(void);
unsigned char TJ_GetMainClassNum(void);
unsigned char TJ_GetPicGroupNumFrmClassID(unsigned char classId);
/* The names (GBK) of n classes from id on, 15 bytes each / of n groups of a
   class, 17 bytes each. Returns the number of names. */
unsigned char TJ_GetNMainName(unsigned char id, char n, char *buf);
unsigned char TJ_GetNPicGroupNames(unsigned char classId, unsigned char id, char n, char *buf);
/* A picture's record; *len is the size of buf on input and of the data on
   output. pic: a link from another picture's record. */
int TJ_GetPicData(unsigned char classId, unsigned char id, char *buf, int *len);
int TJ_GetLinkedPicData(unsigned int pic, char *buf, int *len);
/* len bytes of mp3 at off. */
int TJ_GetSoundData(int off, int len, char *buf);
}

#endif
