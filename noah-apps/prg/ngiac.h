#ifndef NGIAC_H
#define NGIAC_H

// The part of libngiac.so and libxcas.so that prg and cas use: Giac 0.8.1 with the vendor's changes (printforparse and
// printforlog are not in the public version). Names and types are those of the libraries' symbols; the layout of gen
// is that of Giac 0.7.1, checked against the code. np1501/notes/62-tools.md, section prg.

#ifdef __mips__

#include <iostream>
#include <string>
#include <vector>
#include <sys/types.h>

namespace giac
{

class context
{
public:
    context();
    ~context();
    void *ptr;
    int   unused[7];        // the vendor's object has 32 bytes in all
};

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
    gen(const std::string &s, const context *contextptr);
    ~gen();
    gen &operator=(const gen &g);
    std::string print() const;
    std::string print(const context *contextptr) const;
};

typedef std::vector<gen> vecteur;

extern bool secure_run;
extern pid_t child_id;
extern std::string printforparse;       // what a program has printed; the vendor's
extern std::string printforlog;         // messages of the evaluation; the vendor's

vecteur &history_in(const context *contextptr);
vecteur &history_out(const context *contextptr);
int &decimal_digits(const context *contextptr);
void set_decimal_digits(int n, const context *contextptr);
bool &angle_radian(const context *contextptr);
void angle_radian(bool b, const context *contextptr);
bool &complex_mode(const context *contextptr);
void complex_mode(bool b, const context *contextptr);
void withsqrt(bool b, const context *contextptr);
bool is_context_busy(const context *contextptr);
void kill_thread(bool b, const context *contextptr);
std::string gen2tex(const gen &e, const context *contextptr);
void ctrl_c_signal_handler(int signum);
std::string read_env(const context *contextptr, bool verbose = true);

}

namespace xcas
{

void icas_eval(giac::gen &g, giac::gen &result, int &reading_file, std::string &filename, giac::context *contextptr);

}

// The global context of the library
#define DEVICE_CONTEXT 0

#else

#include "ngiachost.h"

#endif

#endif // NGIAC_H
