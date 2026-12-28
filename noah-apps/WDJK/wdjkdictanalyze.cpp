#include <iostream>
#include <qstring.h>
#include <dlfcn.h>
#include <string.h>
#include "creadzip.h"
#include <qpe/noahrootfs.h>
#include "read_zip.h"
#include "wdjkdecoder.h"
#include "wdjkdictanalyze.h"
#include "wdjkwaiting.h"
#include "wdjkglobal.h"

#ifdef __mips__
#define READ_SHORT(p) (*(unsigned short *)(p))
typedef unsigned int SearchChar;
#else
// The numbers in the library stand at odd addresses too.
static inline unsigned short readShort(const unsigned char *p)
{
    return p[0] | p[1] << 8;
}
#define READ_SHORT(p) readShort(p)
typedef wchar_t SearchChar;             // has two bytes on some systems
#endif

bool WDJKDictAnalyze::ifCancel = false;
bool WDJKDictAnalyze::StopSearchThread = false;
Tag_DictInfo *WDJKDictAnalyze::m_pinfo = 0;

WDJKDictAnalyze::WDJKDictAnalyze(const char *path)
{
    ifCancel = false;
    m_path = 0;
    if (path) {
        m_path = new char[strlen(path) + 1];
        if (m_path)
            strcpy(m_path, path);
    }
    m_pinfo = 0;
    CReadZip zip(m_path);
    int size;
    if (zip.init()) {
        if (zip.search_file("topic.math/data", &gs_dataOffset, &size) != 0)
            gs_dataOffset = -1;
    } else {
        gs_dataOffset = -1;
    }
}

WDJKDictAnalyze::~WDJKDictAnalyze()
{
    if (m_path)
        delete[] m_path;
}

void WDJKDictAnalyze::unused()
{
}

void WDJKDictAnalyze::clear()
{
    if (m_pinfo) {
        if (m_pinfo->map) {
            NK2_UnmapDict(m_pinfo->map);
            delete m_pinfo->map;
        }
        if (m_pinfo->tree2)
            delete[] m_pinfo->tree2;
        if (m_pinfo->tree1)
            delete[] m_pinfo->tree1;
        if (m_pinfo->names)
            delete[] m_pinfo->names;
        delete m_pinfo;
        m_pinfo = 0;
    }
}

void WDJKDictAnalyze::DeleteVTSentence(std::vector<Tag_Sentence> *page)
{
    if (page) {
        for (unsigned int i = 0; i < page->size(); i++) {
            Tag_Sentence sentence = (*page)[i];
            if (sentence.translation)
                delete[] sentence.translation;
            if (sentence.sentence)
                delete[] sentence.sentence;
        }
        page->clear();
        delete page;
    }
}

// words ends with 0; returns how many stay. The functions down to removeIndexes() belong
// to the older index libraries and are not used (vendor).
unsigned int WDJKDictAnalyze::removeWord(char **words, const char *word)
{
    unsigned int n = 0;
    while (words[n])
        n++;
    unsigned int num = n;
    for (unsigned int i = 0; i < num; i++) {
        char *p = words[i];
        if (strcmp(p, word) == 0) {
            if (p)
                delete[] p;
            unsigned int j;
            for (j = 0; j < num - 1; j++)
                words[j] = words[j + 1];
            words[j] = 0;
            num--;
        }
    }
    return num;
}

unsigned int WDJKDictAnalyze::removeSameWords(char **words)
{
    unsigned int n;
    for (n = 0; words[n]; n++)
        ;
    unsigned int num = n;
    for (unsigned int i = 0; i < num; i++) {
        for (unsigned int j = i + 1; j < num; j++) {
            char *p = words[j];
            if (strcmp(words[i], p) == 0) {
                if (p)
                    delete[] p;
                num--;
                unsigned int k;
                for (k = j; k < num; k++)
                    words[k] = words[k + 1];
                words[k] = 0;
                j--;
            }
        }
    }
    return num;
}

char **WDJKDictAnalyze::splitWords(const char *text, int *num)
{
    int len = strlen(text);
    if (len == 0)
        return 0;
    int n = 1;
    int i;
    for (i = 0; i < len; i++) {
        if (text[i] == ' ')
            n++;
    }
    *num = n;
    char **words = new char *[n];
    int start = 0;
    int size;
    n = 0;
    for (i = 0; i < len; i++) {
        if (text[i] == ' ') {
            size = i - start;
            words[n] = new char[size + 1];
            memcpy(words[n], text + start, size);
            words[n][size] = 0;
            start = i + 1;
            n++;
        }
    }
    size = i - start;
    words[n] = new char[size + 1];
    memcpy(words[n], text + start, size);
    words[n][size] = 0;
    return words;
}

void WDJKDictAnalyze::getMinorDictWord(unsigned char *dict, unsigned long offset, char *word, unsigned char size)
{
    if (word == 0 || offset >= m_pinfo->map->length)
        return;
    memset(word, 0, size);
    for (int i = 0; i < size - 1 && offset + i < m_pinfo->map->length; i++) {
        word[i] = *(dict + offset + i);
        if (word[i] == '\t') {
            word[i] = 0;
            break;
        }
    }
}

// An entry: the size of the packed text (2 bytes) and the text, "sentence\ttranslation".
Tag_Sentence WDJKDictAnalyze::getSentence(unsigned char *dict, unsigned long offset)
{
    Tag_Sentence sentence;
    if (offset >= m_pinfo->map->length) {
        sentence.sentence = 0;
        sentence.translation = 0;
        return sentence;
    }
    char *first = 0;
    char *second = 0;
    unsigned short size = READ_SHORT(dict + offset);
    unsigned char *data = new unsigned char[size + 1];
    memset(data, 0, size + 1);
    offset += 2;
    memcpy(data, dict + offset, size);
    WDJKDecoder decoder;
    std::vector<char> text;
    if (decoder.unzip_mixedstring(m_pinfo->tree1, m_pinfo->tree2, 2, data, size, '\n', text)) {
        unsigned int pos = 0;
        for (unsigned int i = 0; i < text.size(); i++) {
            if (text[i] == '\t') {
                pos = i;
                break;
            }
        }
#ifndef __mips__
        if (pos == 0 || text.size() < pos + 2) {        // vendor bug: copies without end
            delete[] data;
            sentence.sentence = 0;
            sentence.translation = 0;
            return sentence;
        }
#endif
        int len = text.size() - pos - 1;
        first = new char[pos + 1];
        second = new char[len + 1];
        unsigned int j;
        for (j = 0; j < pos - 1; j++)
            first[j] = text[j + 1];
        first[j] = 0;
        for (j = 0; j < len - 1; j++)
            second[j] = text[j + pos + 2];
        second[j] = 0;
    }
    if (data)
        delete[] data;
    sentence.sentence = first;
    sentence.translation = second;
    return sentence;
}

// The numbers of the sentences with word, by a binary search.
WDJKDictAnalyze::IndexList WDJKDictAnalyze::searchMinorDict(unsigned char *dict, const char *word)
{
    IndexList indexes;
    unsigned int high = m_pinfo->wordNum - 1;
    unsigned int low = 0;
    for (unsigned int n = 0; n <= m_pinfo->wordNum / 2; n++) {
        if (ifCancel)
            break;
        unsigned int mid = (low + high) / 2;
        unsigned long at = m_pinfo->indexOffset + mid * 3;
        char buf[255] = "\0";
        unsigned char *p = dict + at;
        unsigned long offset = p[0] + (((p[2] << 8) + p[1]) << 8) + m_pinfo->wordOffset;
        getMinorDictWord(dict, offset, buf, 255);
        int cmp = strcmp(buf, word);
        if (cmp > 0) {
            if (low == high)
                break;
            if (mid == high)
                high = mid - 1;
            else
                high = mid;
        } else if (cmp < 0) {
            if (low == high)
                break;
            if (mid == low)
                low = mid + 1;
            else
                low = mid;
        } else {
            offset += 1 + strlen(buf);
            unsigned short num = READ_SHORT(dict + offset);
            if (num == 0 || low == high)
                break;
            int last = -1;
            offset += 2;
            for (unsigned short i = 0; i < num; i++) {
                unsigned char *p = dict + offset;
                int index = p[0] + (((p[2] << 8) + p[1]) << 8);
                if (last != index && index < (int)m_pinfo->sentenceNum) {
                    last = index;
                    indexes.push_back(index);
                }
                offset += 4;
            }
            break;
        }
    }
    return indexes;
}

static void removeKnown(std::vector<unsigned long> known, std::vector<unsigned long> &list)
{
    std::vector<unsigned long> rest;
    for (unsigned int i = 0; i < list.size(); i++) {
        bool found = FALSE;
        for (unsigned int j = 0; j < known.size(); j++) {
            if (known[j] == list[i]) {
                found = TRUE;
                break;
            }
        }
        if (!found)
            rest.push_back(list[i]);
    }
    list.clear();
    list = rest;
}

// For each group of lists: what is in all of them goes to all and out of the lists.
std::vector<WDJKDictAnalyze::IndexList> WDJKDictAnalyze::findCommon(std::vector<IndexList> &groups,
                                                                    std::vector<IndexList> &lists, IndexList &all)
{
    for (unsigned int i = 0; i < groups.size(); i++) {
        IndexList common;
        IndexList group = groups[i];
        if (group.size() == 0)
            continue;
        IndexList first = lists[group[0]];
        for (IndexList::iterator it = first.begin(); it != first.end(); ++it) {
            bool inAll = TRUE;
            for (unsigned int j = 1; j < group.size(); j++) {
                IndexList &list = lists[group[j]];
                bool found = FALSE;
                unsigned long index = *it;
                for (unsigned int k = 0; k < list.size(); k++) {
                    if (index == list[k]) {
                        found = TRUE;
                        break;
                    }
                }
                if (!found) {
                    inAll = FALSE;
                    break;
                }
            }
            if (inAll) {
                common.push_back(*it);
                all.push_back(*it);
            }
        }
        for (unsigned int j = 0; j < group.size(); j++)
            removeKnown(common, lists[group[j]]);
    }
    return std::vector<IndexList>();
}

void WDJKDictAnalyze::removeIndexes(IndexList &indexes, std::vector<IndexList> &lists)
{
    std::vector<IndexList> result;
    for (unsigned int i = 0; i < lists.size(); i++) {
        IndexList list = lists[i];
        IndexList rest;
        for (IndexList::iterator it = list.begin(); it != list.end(); ++it) {
            unsigned int j;
            for (j = 0; j < indexes.size(); j++) {
                if (*it == indexes[j])
                    break;
            }
            if (j == indexes.size())
                rest.push_back(*it);
        }
        result.push_back(rest);
    }
    lists = result;
}

void WDJKDictAnalyze::GetSentences(const char *keyword)
{
    ifCancel = false;
    StopSearchThread = false;
    pthread_mutex_lock(&recmutex);
    MaxPages = 0;
    MaxLines = 0;
    pagesNum = 0;
    for (unsigned int i = 0; i < SentencePages.size(); i++)
        DeleteVTSentence(SentencePages[i]);
    SentencePages.clear();
    pthread_mutex_unlock(&recmutex);
    if (keyword == 0)
        return;
    if (gs_dataOffset == -1) {
        WDJKWaiting::threadStop = true;
        return;
    }
    if (ghandle == 0)
        return;
    int status = 0;
    if (BTCreate == 0 || BTDestroy == 0) {
        dlclose(ghandle);
        return;
    }
    QString str = QString::fromLocal8Bit(keyword);
    SearchChar *text = new SearchChar[str.length() + 1];
    for (unsigned int i = 0; i < str.length(); i++)
        text[i] = str.at(i).unicode();
    text[str.length()] = 0;
    if (sqSearch)
        BTDestroy(sqSearch);
    sqSearch = BTCreate();
#ifdef NOAH_HOST_PORT
    // Vendor bug: the engine keeps the pointer, longer than m_path lives
    static QCString s_path;
    s_path = noahHostPathC(m_path);
    s_path.detach();
    resultNum = sqSearch->Search(s_path.data(), (wchar_t *)text, 1, 0, &status);
#else
    resultNum = sqSearch->Search(m_path, (wchar_t *)text, 1, 0, &status);
#endif
    switch (status) {
    case 10001:
    case 10002:
    case 10003:
    case 10004:
    case 10005:
    case 10006:
        break;
    default:
        MaxPages = resultNum / 10 + (resultNum % 10 ? 1 : 0);
        getNext10();
        break;
    }
    if (text)
        delete[] text;
    WDJKWaiting::threadStop = true;
}
