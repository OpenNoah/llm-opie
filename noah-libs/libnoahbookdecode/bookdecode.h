/* libnoahbookdecode.so. The vendor's header is not known: names of the types and arguments are ours. */
#ifndef BOOKDECODE_H
#define BOOKDECODE_H

/* 32 bits on every host; the vendor's type is unsigned long */
#if defined(__LP64__) || defined(_WIN64)
typedef unsigned int BOOK_U32;
#else
typedef unsigned long BOOK_U32;
#endif

/* The start of a book file, as far as this library uses it */
typedef struct {
    unsigned char unknown1[19];
    unsigned char key;
    unsigned char unknown2[4];
    unsigned char encoded;              /* 0: the file is not encrypted */
} BookHead;

#ifdef __cplusplus
extern "C" {
#endif

unsigned short StudyGETWORD(const unsigned char *p);
BOOK_U32 StudyGet3ByteToDWord(const unsigned char *p);
BOOK_U32 StudyGet4ByteToDWord(const unsigned char *p);

int DecryptMainIndex(const BookHead *head, BOOK_U32 offset, unsigned char *data, BOOK_U32 size);
int DecryptPageIndex(const BookHead *head, BOOK_U32 offset, unsigned char *data, BOOK_U32 size);
int DecryptParagraphIndex(const BookHead *head, BOOK_U32 offset, unsigned char *data, BOOK_U32 size);
int DecryptTextData(const BookHead *head, BOOK_U32 offset, unsigned char *data, BOOK_U32 size);
int DecryptVoiceData(const BookHead *head, BOOK_U32 offset, unsigned char *data, BOOK_U32 size);
int DecryptLessonIndexData(const BookHead *head, BOOK_U32 offset, unsigned char *data, BOOK_U32 size);

unsigned char GetEncodeByte(unsigned int index);
BOOK_U32 EncodeMainIndex(BOOK_U32 offset, unsigned char key, BOOK_U32 value);
void EncodePageIndex(BOOK_U32 offset, unsigned char key, unsigned char *data, unsigned short size);
void EncodeParagraphIndex(BOOK_U32 offset, unsigned char key, unsigned char *data, unsigned short size);
void EncodeTextData(BOOK_U32 offset, unsigned char key, unsigned char *data, BOOK_U32 size);
void EncodeVoiceData(BOOK_U32 offset, unsigned char key, unsigned char *data, BOOK_U32 size);
void EncodeLessonIndexData(BOOK_U32 offset, unsigned char key, unsigned char *data, BOOK_U32 size);
BOOK_U32 DecodeMainIndex(BOOK_U32 offset, unsigned char key, BOOK_U32 value);
void DecodePageIndex(BOOK_U32 offset, unsigned char key, unsigned char *data, unsigned short size);
void DecodeParagraphIndex(BOOK_U32 offset, unsigned char key, unsigned char *data, unsigned short size);
void DecodeTextData(BOOK_U32 offset, unsigned char key, unsigned char *data, BOOK_U32 size);
void DecodeVoiceData(BOOK_U32 offset, unsigned char key, unsigned char *data, BOOK_U32 size);
void DecodeLessonIndexData(BOOK_U32 offset, unsigned char key, unsigned char *data, BOOK_U32 size);

#ifdef __cplusplus
}
#endif

#endif
