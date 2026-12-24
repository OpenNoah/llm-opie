/* Host port only (NOAH_HOST_PORT): what the school labs' program interpreter and
 * variable tables do not check on the device. Shared by VLE and VLM; VLC's
 * interpreter has the same checks in vlccal.cpp. */
#ifndef VLHOSTCHECK_H
#define VLHOSTCHECK_H

/* An array that answers an index outside of it (nametoindex and the like return
 * -1) with an empty element instead of the memory next to it. */
template<class T, int N> struct VlSafeArray {
    T v[N];
    T& operator[](int i)
    {
        if (i >= 0 && i < N)
            return v[i];
        static T none;
        static const T empty = none;    /* the numbers are 0: static storage */
        none = empty;
        return none;
    }
};

/* The same for a table of pointers: the empty element is a record. */
template<class T, int N> struct VlSafePtrArray {
    T* v[N];
    T*& operator[](int i)
    {
        if (i >= 0 && i < N)
            return v[i];
        static T record;
        static const T empty = record;
        static T* none;
        record = empty;
        none = &record;
        return none;
    }
};

#endif /* VLHOSTCHECK_H */

#if defined(VL_INTERPRETER) && !defined(LINE_BUF)
#include <string.h>
#include <time.h>

/* The length of a text for the buffers, the brackets, a text without the
 * expected characters: any of it ended in a hang or a crash; here it is an
 * error of the program's line. */
#define TEXT_MAX 480
#define LINE_BUF 500

static bool exprOk(const char* s)
{
    int depth = 0, n = 0, ops = 0;
    if (s == 0)
        return false;
    for (; s[n] != 0; n++) {
        if (s[n] == '(')
            depth++;
        else if (s[n] == ')' && --depth < 0)
            return false;
        if (strchr("+-*/,(", s[n]))
            ops++;
    }
    return depth == 0 && n < TEXT_MAX && ops < 200;
}

/* A call whose arguments start at k: name(...) */
static bool callOk(const char* s, int k)
{
    const int n = strlen(s);
    return n > k && s[k - 1] == '(' && s[n - 1] == ')';
}

/* 判断1:(...), 循环1:(...) */
static bool headOk(const char* s)
{
    const char* p = strchr(s, ':');
    p = p ? strchr(p, '(') : 0;
    return p && strchr(p, ')');
}

/* A function is called with brackets; without them it is a variable whose name
 * starts like one ("cost", "sin1"). */
static bool funcAt(const char* s, const char* name)
{
    const int n = strlen(name);
    return strncmp(s, name, n) == 0 && s[n] == '(';
}
#endif
