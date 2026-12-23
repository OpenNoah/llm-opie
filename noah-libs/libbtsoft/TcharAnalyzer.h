// TcharAnalyzer: splits a query into its English words and its other text (the two are
// searched differently, see read_zip::Search()). Text is UCS-4, 0-terminated.
//
// Reconstructed from libbtsoft.so.

#ifndef TCHARANALYZER_H
#define TCHARANALYZER_H

#include <wchar.h>

class TcharAnalyzer
{
public:
    TcharAnalyzer(wchar_t *text);
    ~TcharAnalyzer();

    int analyzer();             // takes the English words out of the text
    wchar_t *getNextWord();     // 0: no more words
    int getWordCount();
    int addAnd();               // spaces -> " OZZ " (AND); 0 if only spaces are left
    wchar_t *getAndString();    // the text after addAnd()

private:
    enum { MaxWords = 200 };    // 199 used

    int getLength(wchar_t *text);
    int tchar_strcpy(wchar_t *dst, wchar_t *src);
    int continuReadTchar(wchar_t *text, wchar_t **start, int *last);
    wchar_t *isMath(wchar_t *text);
    void addWord(wchar_t *start, int last);

    wchar_t *m_text;
    wchar_t *m_words[MaxWords];
    int m_length;
    int m_next;
    int m_words_n;
    int m_count;
};

#endif // TCHARANALYZER_H
