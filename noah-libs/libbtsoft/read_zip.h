// The search engine of the book packs. read_zip searches the CLucene index in a pack; a
// result is the place (offset and size) of a topic in the pack.
//
// SearchQuestion is the interface for the callers, which load the library with dlopen():
// create() makes the engine and destroy() deletes it. The callers have their own copy of
// the class (NOHSearchFunc in nk2noh.cpp), so the order of the virtual functions matters.
//
// Reconstructed from libbtsoft.so.

#ifndef READ_ZIP_H
#define READ_ZIP_H

#include <stdio.h>
#include <wchar.h>

class TcharAnalyzer;

namespace lucene {
namespace search {
class Query;
class BooleanQuery;
class PhraseQuery;
class TermQuery;
class IndexSearcher;
class Hits;
}
namespace store {
class ZIPDirectory;
}
namespace index {
class Term;
}
}

// The callers read an unsigned long; with int, half of it would be undefined on 64 bits.
#ifdef __LP64__
typedef long ResultCount;
#else
typedef int ResultCount;
#endif

class SearchQuestion
{
public:
    // Searches text (UCS-4, 0-terminated). mode 0: titles, type '1' to '6' limits it to
    // one kind of topic; mode 1: contents. Returns the number of results; if that is 0,
    // *status is 10001: cannot open the file, 10005: nothing found, 10006: bad arguments.
    // The pointer is kept.
#ifdef __mips__
    virtual ResultCount Search(char *file, wchar_t *text, int mode, int type, int *status) {}
#else
    virtual ResultCount Search(char *file, wchar_t *text, int mode, int type, int *status) { return 0; }
#endif
    // The next result; 0: no more.
#ifdef __mips__
    virtual int NextResult(int *offset, int *size) {}
#else
    virtual int NextResult(int *offset, int *size) { return 0; }
#endif
    virtual ~SearchQuestion() {}
};

class read_zip : public SearchQuestion
{
public:
    read_zip();
    ~read_zip()
    {
        close();
        if (m_fp)
            fclose(m_fp);
    }

    ResultCount Search(char *file, wchar_t *text, int mode, int type, int *status);
    int NextResult(int *offset, int *size);

private:
    enum { MaxTerms = 200 };    // 199 used

    void close();
    int read_data();
    int search_data(int index, int *offset, int *size);

    int m_mode;                 // of the open search; 3: none
    char m_file[260];
    int m_count;                // topics in the pack
    int m_and;                  // result of TcharAnalyzer::addAnd()
    FILE *m_fp;
    int *m_status;
    int m_tables;               // distance of the topic offsets from the end of the pack
    bool m_open;
    int m_pos;
    int m_total;
    lucene::index::Term *m_terms[MaxTerms];
    int m_nterms;
    lucene::search::Query *m_titleQuery;
    lucene::search::Query *m_textQuery;
    lucene::search::Hits *m_hits;
    lucene::search::IndexSearcher *m_searcher;
    lucene::store::ZIPDirectory *m_dir;
    lucene::search::BooleanQuery *m_query;
    lucene::search::PhraseQuery *m_phrase;
    lucene::index::Term *m_allTerm;
    lucene::search::TermQuery *m_allQuery;
    TcharAnalyzer *m_analyzer;
};

extern "C" {
SearchQuestion *create();
void destroy(SearchQuestion *engine);
}

#endif // READ_ZIP_H
