// The search engine of the book packs: see read_zip.h.

#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include "CLucene.h"
#include "CLucene/util/Misc.h"
#include "CLucene/store/ZIPDirectory.h"
#include "TcharAnalyzer.h"
#include "read_zip.h"

using namespace lucene::analysis;
using namespace lucene::analysis::standard;
using namespace lucene::index;
using namespace lucene::queryParser;
using namespace lucene::search;
using namespace lucene::store;
using namespace lucene::util;

read_zip::read_zip()
{
    m_mode = 3;
    m_and = 0;
    m_titleQuery = 0;
    m_textQuery = 0;
    for (int i = 0; i < MaxTerms; i++)
        m_terms[i] = 0;
    m_nterms = 0;
    m_open = false;
    m_status = 0;
    m_pos = 0;
    m_total = 0;
    m_fp = 0;
}

// Residual: order of two argument moves.
ResultCount read_zip::Search(char *file, wchar_t *text, int mode, int type, int *status)
{
    Misc::currentTimeMillis();
    if (m_open)
        close();
    StandardAnalyzer an;
    strcpy(m_file, file);
    m_total = 0;
    m_pos = 0;
    m_status = status;
    *m_status = 0;
    m_mode = mode;
    if (text[0] == 0) {
        *m_status = 10006;
        m_mode = 3;
        return 0;
    }
    bool ok = read_data();      // the last file stays open, m_fp is overwritten
    if (ok) {
        int i;
        for (i = 0; text[i]; i++)
            if (text[i] != ' ')
                break;
        if (text[i] == 0) {
            *m_status = 10006;
            m_mode = 4;
            ok = false;
        }
    }
    if (!ok)
        return 0;

    m_dir = new ZIPDirectory(m_file);
    m_searcher = new IndexSearcher(m_dir);

    if (mode == 1) {
        m_analyzer = new TcharAnalyzer(text);
        m_query = new BooleanQuery();
        m_allTerm = new Term(L"bbaa", L"1");
        m_allQuery = new TermQuery(m_allTerm);
        m_phrase = new PhraseQuery();
        m_phrase->setSlop(200);

        m_analyzer->analyzer();
        wchar_t *word = m_analyzer->getNextWord();
        int words = m_analyzer->getWordCount();
        m_and = m_analyzer->addAnd();
        if (words == 1 && m_and == 0) {
            m_textQuery = QueryParser::parse(text, L"content", &an);
            m_hits = m_searcher->search(m_textQuery);
        } else {
            m_query->add(m_allQuery, false, false, false);
            // m_nterms is not set to 0 for a second search with the same engine.
            if (word) {
                Term *term = new Term(L"content", word);
                for (;;) {
                    m_terms[m_nterms] = term;
                    m_phrase->add(term);
                    m_nterms++;
                    word = m_analyzer->getNextWord();
                    if (!word || m_nterms == MaxTerms - 1)
                        break;
                    term = new Term(L"content", word);
                }
            }
            if (m_nterms > 0)
                m_query->add(m_phrase, false, true, false);
            m_and = m_analyzer->addAnd();
            if (m_and == 1) {
                m_textQuery = QueryParser::parse(m_analyzer->getAndString(), L"content", &an);
                TCHAR *s = m_textQuery->toString(L"content");
                if (s[0] != 0) {
                    m_query->add(m_textQuery, false, true, false);
                } else if (m_nterms == 0) {
                    // Nothing to search for: a query without results.
                    delete m_textQuery;
                    m_textQuery = QueryParser::parse(L"omygod", L"itaqi", &an);
                    m_query->add(m_textQuery, false, true, false);
                }
                delete[] s;
            }
            m_hits = m_searcher->search(m_query);
        }
        m_open = true;
    } else if (mode == 0) {
        // Spaces -> " OZZ " (AND).
        int n = 0;
        int spaces = 0;
        for (int i = 0; text[i]; i++) {
            if (text[i] == ' ')
                spaces++;
            n++;
        }
        wchar_t *s = (wchar_t *)malloc((n + spaces * 4 + 1) * sizeof(wchar_t));
        n = 0;
        for (int i = 0; text[i]; i++) {
            if (text[i] == ' ') {
                s[n] = ' ';
                s[n + 1] = 'O';
                s[n + 2] = 'Z';
                s[n + 3] = 'Z';
                s[n + 4] = ' ';
                n += 5;
            } else {
                s[n] = text[i];
                n++;
            }
        }
        s[n] = 0;

        BooleanQuery *query = new BooleanQuery();
        switch (type) {
#define TYPE_CASE(c, name) \
        case c: { \
            Term *term = new Term(L"nandu", name); \
            TermQuery *termQuery = new TermQuery(term); \
            m_titleQuery = QueryParser::parse(s, L"zsd", &an); \
            query->add(termQuery, false, true, false); \
            query->add(m_titleQuery, false, true, false); \
            m_hits = m_searcher->search(query); \
            delete query; \
            delete termQuery; \
            delete term; \
            break; \
        }
        TYPE_CASE('1', L"1")
        TYPE_CASE('2', L"2")
        TYPE_CASE('3', L"3")
        TYPE_CASE('4', L"4")
        TYPE_CASE('5', L"5")
        TYPE_CASE('6', L"6")
#undef TYPE_CASE
        default:
            m_titleQuery = QueryParser::parse(s, L"zsd", &an);
            m_hits = m_searcher->search(m_titleQuery);
            delete query;
            break;
        }
        m_open = true;
        free(s);
#ifndef __mips__
    } else if (mode == 3 || mode == 5 || mode == 6) {
        // Not of the vendor's: GDK's searches in the points of knowledge, for which it wants a
        // libbtsoft_gdk.so that the firmware does not have.  Any of the words, the best first.
        m_mode = 0;
        m_titleQuery = QueryParser::parse(text, mode == 3 ? L"da" : mode == 5 ? L"ts" : L"cx", &an);
        m_hits = m_searcher->search(m_titleQuery);
        m_open = true;
#endif
    } else {
        *m_status = 10006;      // the directory and the searcher stay
        return 0;
    }

    m_total = m_hits->length();
    if (m_total == 0) {
        close();
        *m_status = 10005;
        return 0;
    }
    return m_total;
}

// Reads the number of topics and finds the topic tables. The end of a pack is: topic
// offsets, topic sizes (4 bytes each), their number, ..., both with their distance.
int read_zip::read_data()
{
    m_fp = fopen(m_file, "rb");
    if (!m_fp) {
        *m_status = 10001;
        return 0;
    }
    int size = 0;
    fseek(m_fp, -4, SEEK_END);
    fread(&size, 4, 1, m_fp);
    m_tables = size + 4;
    fseek(m_fp, -m_tables, SEEK_END);
    int size2 = 0;
    fread(&size2, 4, 1, m_fp);
    m_tables = size + size2;
    fseek(m_fp, -m_tables, SEEK_END);
    fread(&m_count, 4, 1, m_fp);
    if (m_count > 320000)
        exit(1);
    m_tables -= m_count * 4;
    return 1;
}

int read_zip::NextResult(int *offset, int *size)
{
    if (!m_open || m_pos >= m_total)
        return 0;
    int index = m_hits->doc(m_pos);
    if (!search_data(index, offset, size))
        return 0;
    m_pos++;
    return 1;
}

int read_zip::search_data(int index, int *offset, int *size)
{
    int tables = m_tables;
    fseek(m_fp, index * 4 - (tables - m_count * 4), SEEK_END);
    fread(size, 4, 1, m_fp);
    fseek(m_fp, index * 4 - tables, SEEK_END);
    fread(offset, 4, 1, m_fp);
    return 1;
}

void read_zip::close()
{
    if (!m_open)
        return;
    switch (m_mode) {
    case 0:
        delete m_titleQuery;
        break;
    case 1:
        delete m_analyzer;
        delete m_allQuery;
        delete m_allTerm;
        delete m_query;
        delete m_phrase;
        delete m_textQuery;
        for (int i = 0; i < m_nterms; i++)
            delete m_terms[i];
        break;
    }
    delete m_hits;
    m_searcher->close();
    delete m_searcher;
    delete m_dir;
    m_mode = 3;
    m_open = false;
}

#ifdef __mips__
// The integrity check's input and expected output (48 bytes each; the same as in the
// VL* apps, where the check is explained).
static char s_checkSrc[49] = {
    0xe9, 0xa6, 0x75, 0x73, 0x00, 0xba, 0x1e, 0xb6, 0xf8, 0x8b, 0x8b, 0xd2,
    0xa6, 0xce, 0x8a, 0x47, 0xd3, 0x95, 0x95, 0xff, 0x55, 0x41, 0x38, 0xf5,
    0x94, 0x01, 0x89, 0xda, 0xdb, 0xaa, 0x01, 0x79, 0xd4, 0xc2, 0x05, 0xcc,
    0xf4, 0x55, 0x71, 0x13, 0xbd, 0x7f, 0x38, 0x59, 0x55, 0x4a, 0x3f, 0xaa
};
static char s_checkExpect[49] = {
    0x2b, 0x39, 0xd9, 0x1b, 0x6b, 0x83, 0xe2, 0x06, 0x04, 0x43, 0x4a, 0x73,
    0x74, 0xd4, 0x79, 0xe8, 0xd5, 0x7d, 0x29, 0xb1, 0xf0, 0x34, 0x9b, 0x67,
    0xe5, 0xcb, 0xd4, 0xf7, 0x81, 0x12, 0xb6, 0x2c, 0x4b, 0x90, 0x47, 0x37,
    0x94, 0xa9, 0x3d, 0x98, 0x6c, 0x87, 0x0d, 0x60, 0xdc, 0x06, 0x49, 0xb2
};

// The failure banner (the vendor's strings, typos included).
static inline void warnExit(int code)
{
    puts("WARING!!!");
    puts("NO COPYRIGTH BY NOAH (www.noahedu.com) FROM 2007 TO 2010");
    puts("PLEASE CALL FANYOOU,A SKYPE ACCOUNT,YOU WILL GET SOME HELP.");
    puts("BY FANYOOU@126.COM SKYPE:FANYOOU");
    puts("2007-07-18");
    exit(code);
}
#endif

SearchQuestion *create()
{
#ifdef __mips__
    char buf[56];       // 48 used
    char *expect = s_checkExpect;
    int code;
    memcpy(buf, s_checkSrc, 48);
    if (syscall(4322, buf, 48, 0) != 0) {
        puts("decode bad");
        code = 2;
        goto bad;
    }
    int i;
    for (i = 0; i < 48; i++)
        if (buf[i] != expect[i])
            break;
    if (i < 48) {
        puts("cmp bad");
        code = 1;
bad:
        warnExit(code);
    }
    puts("cmp ok");
#endif
    return new read_zip();
}

void destroy(SearchQuestion *engine)
{
    delete engine;
}
