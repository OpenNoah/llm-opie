/* Decrypts the parts of a study book in place. offset: position of the data in the file. 0: nothing to do. */

#include "bookdecode.h"

unsigned short StudyGETWORD(const unsigned char *p)
{
    unsigned short value;
    if (!p)
        return 0;
    value = p[0];
    value += p[1] << 8;
    return value;
}

BOOK_U32 StudyGet3ByteToDWord(const unsigned char *p)
{
    if (!p)
        return 0;
    return p[0] + (p[1] << 8) + (p[2] << 16);
}

BOOK_U32 StudyGet4ByteToDWord(const unsigned char *p)
{
    if (!p)
        return 0;
    return p[0] + (p[1] << 8) + (p[2] << 16) + (p[3] << 24);
}

int DecryptMainIndex(const BookHead *head, BOOK_U32 offset, unsigned char *data, BOOK_U32 size)
{
    BOOK_U32 i, value, position;
    if (!head || !data || !head->encoded)
        return 0;
    for (i = 0, position = offset; i < size; i += 4) {
        value = StudyGet4ByteToDWord(data + i);
        value = EncodeMainIndex(position, head->key, value);
        data[i] = value;
        data[i + 1] = value >> 8;
        data[i + 2] = value >> 16;
        data[i + 3] = value >> 24;
        position += 4;
    }
    return 1;
}

int DecryptPageIndex(const BookHead *head, BOOK_U32 offset, unsigned char *data, BOOK_U32 size)
{
    if (!head || !data || !head->encoded)
        return 0;
    EncodePageIndex(offset, head->key, data, size);
    return 1;
}

int DecryptParagraphIndex(const BookHead *head, BOOK_U32 offset, unsigned char *data, BOOK_U32 size)
{
    if (!head || !data || !head->encoded)
        return 0;
    EncodeParagraphIndex(offset, head->key, data, size);
    return 1;
}

int DecryptTextData(const BookHead *head, BOOK_U32 offset, unsigned char *data, BOOK_U32 size)
{
    if (!head || !data || !head->encoded)
        return 0;
    EncodeTextData(offset, head->key, data, size);
    return 1;
}

int DecryptVoiceData(const BookHead *head, BOOK_U32 offset, unsigned char *data, BOOK_U32 size)
{
    if (!head || !data || !head->encoded)
        return 0;
    EncodeVoiceData(offset, head->key, data, size);
    return 1;
}

int DecryptLessonIndexData(const BookHead *head, BOOK_U32 offset, unsigned char *data, BOOK_U32 size)
{
    if (!head || !data || !head->encoded)
        return 0;
    EncodeLessonIndexData(offset, head->key, data, size);
    return 1;
}
