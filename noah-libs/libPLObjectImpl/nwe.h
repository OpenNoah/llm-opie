/* nwe.c: where the words are in a lesson of animations (.nwe, already decrypted). */
#ifndef NWE_H
#define NWE_H

#ifdef __cplusplus
extern "C" {
#endif

/* Fills table with six numbers for each word: place and size of the word, of its explanation
   and of its sound. Returns the number of words, 0: not such a file, -1: more than size numbers.
   RE: vendor: the length of the file is not known here. */
int anasyleNoahNwe(unsigned char *data, unsigned int *table, unsigned int size);
/* The same with the sounds' section in a buffer of its own; not used */
int anasyleNoahNweTidy(unsigned char *data, unsigned char *sounds, unsigned int *table, unsigned int size);

#ifdef __cplusplus
}
#endif

#endif
