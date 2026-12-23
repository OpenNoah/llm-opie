// TcharAnalyzer: see TcharAnalyzer.h.

#include <stdlib.h>
#include <string.h>
#include "TcharAnalyzer.h"

TcharAnalyzer::TcharAnalyzer(wchar_t *text)
{
    m_next = 0;
    m_words_n = 0;
    m_count = 0;
    for (int i = 0; i < MaxWords; i++)
        m_words[i] = 0;
    m_text = 0;
    m_length = getLength(text);
    m_text = (wchar_t *)malloc((m_length + 1) * sizeof(wchar_t));
    if (m_text)
        tchar_strcpy(m_text, text);     // an empty text is not terminated
}

TcharAnalyzer::~TcharAnalyzer()
{
    if (m_text)
        free(m_text);
    for (int i = 0; i < m_words_n; i++)
        free(m_words[i]);
}

// Moves a word (lower-cased) to the list; its place in the text becomes spaces.
void TcharAnalyzer::addWord(wchar_t *start, int last)
{
    if (m_words_n == MaxWords - 1)
        return;
    wchar_t *word = (wchar_t *)malloc((last + 10) * sizeof(wchar_t));
    int i;
    for (i = 0; i <= last; i++) {
        if (start[i] >= 'A' && start[i] <= 'Z')
            start[i] += 32;
        word[i] = start[i];
        start[i] = ' ';
    }
    word[i] = 0;
    m_words[m_words_n] = word;
    m_words_n++;
    m_count++;
}

// At a tag: returns the text after the element(s) that start here, 0 if there is no
// end tag. Text that does not start with a tag is returned as it is.
// Residual: registers of the new p, operand order of one addition.
wchar_t *TcharAnalyzer::isMath(wchar_t *text)
{
    int n = 0;
    while (text[n])
        n++;
    char *s = new char[n + 1];
    s[n] = 0;
    for (int i = 0; i < n; i++)
        s[i] = text[i];

    char *p = s;
    while (*p == '<') {
        if (p[1] == '/') {
            delete[] s;
            return 0;
        }
        char *end = strchr(p, '>');
        if (!end) {
            delete[] s;
            return 0;
        }
        *end = 0;
        char *space = strchr(p, ' ');
        if (space)
            *space = 0;
        int len = strlen(p);
        if (len > 25) {
            delete[] s;
            return 0;
        }
        char tag[50];       // "</name>"
        strcpy(tag + 1, p);
        tag[0] = '<';
        tag[1] = '/';
        tag[len + 1] = '>';
        tag[len + 2] = 0;
        end = strstr(end + 1, tag);
        if (!end) {
            delete[] s;
            return 0;
        }
        end += len + 2;
        p = end;
    }
    n = p - s;
    delete[] s;
    return text + n;
}

// Residual: one argument is loaded in another delay slot.
int TcharAnalyzer::analyzer()
{
    wchar_t *p = m_text;
    wchar_t *start = 0;
    int last = 0;
    for (;;) {
        wint_t c = *p;
        if (c == 0)
            break;
        if (c == ' ') {
            p++;
            continue;
        }
        if (c == '<') {
            wchar_t *end = isMath(p);
            if (end) {
                p = end;
                continue;
            }
        }
        if ((c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z')) {
            if (p == m_text) {
                int r = continuReadTchar(p, &start, &last);
                if (r == 1) {
                    addWord(start, last);
                    p += last + 1;
                    continue;
                } else if (r == 0) {
                    p = start + 1;
                    continue;
                }
            }
            if (p[-1] == ' ') {
                int r = continuReadTchar(p, &start, &last);
                if (r == 1) {
                    addWord(start, last);
                    p += last + 1;
                    continue;
                } else if (r == 0) {
                    p = start + 1;
                    continue;
                }
            }
        }
        p++;
    }
    return 0;
}

// Reads up to the next separator. 1: English letters only, *start and *last (index of the
// last letter) are the word; 0: something else, *start is its last character.
int TcharAnalyzer::continuReadTchar(wchar_t *text, wchar_t **start, int *last)
{
    int n = 0;
    int english = 1;
    wchar_t *p = text;
    for (;;) {
        wchar_t c = *p;
        if (c == 0)
            break;
        if (c == ' ' || c == '.' || c == ',' || c == ':' || c == ';' || c == '"' || c == '\''
            || c == '!' || c == '?')
            break;
        n++;
        if (!((c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z')))
            english = 0;
        p++;
    }
    if (english == 1) {
        *start = text;
        *last = n - 1;
    }
    if (english == 0) {
        *start = p - 1;
        *last = 0;
    }
    return english;
}

wchar_t *TcharAnalyzer::getNextWord()
{
    wchar_t *word = 0;
    if (m_next != MaxWords - 1)
        word = m_words[m_next++];
    return word;
}

int TcharAnalyzer::getWordCount()
{
    return m_count;
}

int TcharAnalyzer::addAnd()
{
    int n = 0;
    int empty = 1;
    wchar_t *p = m_text;
    while (*p) {
        if (*p == ' ') {
            p++;
            while (p && *p == ' ')
                p++;
            n += 5;
        } else {
            p++;
            n++;
            empty = 0;
        }
    }
    if (empty)
        return 0;

    wchar_t *text = (wchar_t *)malloc((n + 1) * sizeof(wchar_t));
    wchar_t *q = text;
    p = m_text;
    while (*p) {
        if (*p == ' ') {
            p++;
            while (p && *p == ' ')
                p++;
            q[0] = ' ';
            q[1] = 'O';
            q[2] = 'Z';
            q[3] = 'Z';
            q[4] = ' ';
            q += 5;
        } else {
            *q = *p;
            p++;
            q++;
        }
    }
    *q = 0;
    free(m_text);
    m_text = text;
    return 1;
}

wchar_t *TcharAnalyzer::getAndString()
{
    return m_text;
}

int TcharAnalyzer::getLength(wchar_t *text)
{
    int n = 0;
    if (!text)
        return n;
    while (text[n])
        n++;
    return n;
}

int TcharAnalyzer::tchar_strcpy(wchar_t *dst, wchar_t *src)
{
    int n = getLength(src);
    if (!n)
        return 0;
    for (int i = 0; i < n; i++)
        dst[i] = src[i];
    dst[n] = 0;
    return 1;
}
