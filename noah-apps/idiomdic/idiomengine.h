/*
 * idiomengine.h: PROVISIONAL local declarations of the library functions
 * and classes idiomdic (成语大辞典) uses that the library headers do not
 * declare yet (requested in the library agent's REQUESTS.md):
 *  - libDictEngine: Idiom* over $OPIEDIR/data/idiom.bin, and the CB*
 *    functions on the 诺亚词霸（汉） extension dictionary beyond
 *    dictengine.h's CBInit / CBSearchWordIndexByEnter;
 *  - libdictDataParser: IDIOMParser.
 * Signatures from idiomdic's call sites and the argument widths of the
 * libraries' code; the names of parameters and members are ours.
 */
#ifndef IDIOMENGINE_H
#define IDIOMENGINE_H

#include "dictengine.h"
#include "dictdataparser.h"

/* The idiom entry record that IdiomGetWordContentByIndex fills (0x620
   bytes). Packed: the vendor reads its ints with unaligned loads. Field names
   ours. */
struct IdiomEntry {
    char word[0x20];                /* +0x000 the headword (GBK) */
    int hasSee;                     /* +0x020 non-zero: the entry has a 另见 */
    char pinyin[0x80];              /* +0x024 */
    char expl[0x578];               /* +0x0a4 the explanation */
    unsigned int seeIndex;          /* +0x61c the 另见 entry's index */
} __attribute__((packed));

/* The 诺亚词霸（汉） extension dictionary's record that
   CBGetWordContentByIndex fills (0x83c8 bytes): which of the four attributes
   the headword has, and their addresses for CBGetDirAttrContentByIndex.
   Packed, as IdiomEntry. Only the fields idiomdic reads; names ours. */
struct CBAttr {
    unsigned int addr;              /* +0x000 */
    char rest[0x200];
} __attribute__((packed));

struct CBEntry {
    int hasAttr[4];                 /* +0x000 1: the attribute exists (0 提示, 1 同反义辨析,
                                       2 出处, 3 典故) */
    char head[0x2bc];               /* +0x010 */
    CBAttr attr[4];                 /* +0x2cc */
    char rest[0x83c8 - 0x2cc - 4 * 0x204];
} __attribute__((packed));

extern "C" {
int IdiomInit(const char *file);                        /* 1: success */
void IdiomUnInit();
unsigned int IdiomGetWordCount();
/* count headwords of 32 bytes each from index into buf (size bytes); returns
   the number read. */
unsigned int IdiomGetWordListByIndex(unsigned int index, unsigned short count, char *buf,
                                     unsigned int size);
/* The entry record (0x620 bytes): the headword at +0x00, the pinyin at
   +0x24, the explanation at +0xa4. Non-zero: success. */
int IdiomGetWordContentByIndex(unsigned int index, char *buf);
int IdiomSearchWordIndexByEnter(const char *word, unsigned int *index);  /* 1: found */

void CBUnInit();
int CBGetWordContentByIndex(unsigned int index, void *buf);
int CBGetDirAttrContentByIndex(unsigned int index, char *buf);
}

/* The idiom entry parser; 16 bytes. m_parts: 1 the headword, 8 the pinyin,
   2 the explanation (11 by default). */
class IDIOMParser : public ParserBase
{
public:
    IDIOMParser(const QString &imageDir, int fontSize);
    virtual ~IDIOMParser();
    virtual QString Parse(const void *entry) const;
    virtual QString ParseHeadword(const char *s) const;
    virtual QString CharToImageSrc(QChar c) const;
};

#endif
