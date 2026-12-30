// The search in a sentence library.

#ifndef WDJKDICTANALYZE_H
#define WDJKDICTANALYZE_H

#include <vector>
#include "nk2dictmmap.h"
#include "wdjkglobal.h"

// An index library of the older kind, held in memory. Nothing opens one any more (vendor),
// clear() still frees it. Names ours, after what the unused functions do with it.
struct Tag_DictInfo
{
    NK2DictMap    *map;
    unsigned char *tree1;
    unsigned char *tree2;
    int            reserved;
    unsigned char *names;
    unsigned int   wordNum;
    unsigned int   sentenceNum;
    int            reserved2;
    unsigned int   indexOffset;         // three bytes for each word
    int            reserved3;
    unsigned int   wordOffset;
};

class WDJKDictAnalyze
{
public:
    WDJKDictAnalyze(const char *path);
    ~WDJKDictAnalyze();
    void GetSentences(const char *keyword);
    static void DeleteVTSentence(std::vector<Tag_Sentence> *page);
    static void clear();
    void unused();                      // empty (vendor), name ours

    static bool ifCancel;
    static bool StopSearchThread;
private:
    typedef std::vector<unsigned long> IndexList;

    unsigned int removeWord(char **words, const char *word);
    unsigned int removeSameWords(char **words);
    char **splitWords(const char *text, int *num);
    Tag_Sentence getSentence(unsigned char *dict, unsigned long offset);
    IndexList searchMinorDict(unsigned char *dict, const char *word);
    void getMinorDictWord(unsigned char *dict, unsigned long offset, char *word, unsigned char size);
    std::vector<IndexList> findCommon(std::vector<IndexList> &groups, std::vector<IndexList> &lists,
                                      IndexList &all);
    void removeIndexes(IndexList &indexes, std::vector<IndexList> &lists);

    char *m_path;
    static Tag_DictInfo *m_pinfo;
};

#endif // WDJKDICTANALYZE_H
