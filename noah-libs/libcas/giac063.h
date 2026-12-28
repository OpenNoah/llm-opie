#ifndef GIAC063_H
#define GIAC063_H

// The part of libgiac.so (Giac 0.6.3, np1501/notes/55-dms.md) that libcas uses. Names and types are those of the
// library's symbols. The later calculators (prg, cas) use Giac 0.8.1: ngiac.h.

#ifdef __mips__

#include <iostream>
#include <string>
#include <vector>
#include <sys/types.h>

namespace giac
{

class context;

class gen
{
public:
    short subtype;
    short type;
    int  *ref_count;
    union {
        int     val;
        double  _DOUBLE_val;
        void   *_POINTER_val;
    };

    gen() : subtype(0), type(0), val(0) {}
    gen(const gen &g);
    gen(const std::string &s);
    ~gen();
    gen &operator=(const gen &g);
};

typedef std::vector<gen> vecteur;

extern bool secure_run;
extern pid_t child_id;
extern vecteur history_in;
extern vecteur history_out;

void set_decimal_digits(int n);
void withsqrt(bool b, const context *contextptr);
void ctrl_c_signal_handler(int signum);
std::string read_env(const context *contextptr, bool verbose = true);
std::string gen2mathml(const gen &e);

}

namespace xcas
{

void icas_eval(giac::gen &g, giac::gen &result, int &reading_file, std::string &filename, giac::context *contextptr);

}

// The global context of the library
#define DEVICE_CONTEXT 0
#define GEN_ARGUMENTS(text) text

#else

// A current Giac behind the same names, by way of the header for 0.8.1
#include "ngiachost.h"

#define GEN_ARGUMENTS(text) text, DEVICE_CONTEXT
#define history_in history_in(DEVICE_CONTEXT)
#define history_out history_out(DEVICE_CONTEXT)

namespace giac
{

inline void set_decimal_digits(int n) { set_decimal_digits(n, DEVICE_CONTEXT); }
inline std::string gen2mathml(const gen &e) { return gen2mathml(e, DEVICE_CONTEXT); }

}

#endif

#endif // GIAC063_H
