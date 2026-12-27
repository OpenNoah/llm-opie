/* libvideodecryptkey.so. The vendor's header is not known: names of the types and arguments are ours. */
#ifndef VIDEODECRYPTKEY_H
#define VIDEODECRYPTKEY_H

/* 32 bits on every host; the vendor's types are long */
#if defined(__LP64__) || defined(_WIN64)
typedef unsigned int VIDEO_U32;
typedef int VIDEO_S32;
#else
typedef unsigned long VIDEO_U32;
typedef long VIDEO_S32;
#endif

#ifdef __cplusplus
extern "C" {
#endif

/* A film inside a file starts at offset with a head of 10240 bytes. */
VIDEO_U32 GetVideoFileStartOffset(const char *file, VIDEO_U32 offset);
VIDEO_U32 GetVideoFileLength(const char *file, VIDEO_U32 offset);
/* The key stream of the film: 32768 bytes, with the second function 65536. 0: done */
int GetDecryptKey(const char *file, VIDEO_U32 offset, unsigned char *key);
int GetDecryptKey_(const char *file, VIDEO_U32 offset, unsigned char *key);
/* n words with the key k: encrypts, with a negative n decrypts */
VIDEO_S32 xxtea(VIDEO_S32 *v, VIDEO_S32 n, VIDEO_S32 *k);

#ifdef __cplusplus
}
#endif

#endif
