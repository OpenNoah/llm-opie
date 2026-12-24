#ifndef GIACDEVICE_H
#define GIACDEVICE_H

// The part of Giac's interface that dmsgiac.cpp uses, as the device's libgiac.so (0.6.3) has it. No source of that
// version is known; names and types are those of the library's symbols, the layout of gen is that of Giac 0.6.1 and 0.7.1,
// checked against the library's code.

#include <iostream>
#include <string>
#include <sys/types.h>
#include <vector>

namespace giac
{

struct context;

template <class T> class dbgprint_vector : public std::vector<T>
{
public:
    dbgprint_vector() : std::vector<T>() {}
};

class gen;
struct mpz_t;
struct real_object;
struct identificateur;
struct symbolic;
struct fraction;
struct polynome;
struct sparse_poly1;
struct unary_function_ptr;
struct real_complex_rootof;
struct gen_user;
struct gen_map;
struct eqwdata;
struct grob;
typedef dbgprint_vector<gen> vecteur;

enum gen_unary_types {
    _INT_ = 0,
    _DOUBLE_ = 1,
    _ZINT = 2,
    _VECT = 7,
    _FRAC = 10
};

class gen
{
public:
    short subtype;
    short type;
    int *ref_count;
    union {
        int val;
        double _DOUBLE_val;
        mpz_t *_ZINTptr;
        real_object *_REALptr;
        gen *_CPLXptr;
        identificateur *_IDNTptr;
        symbolic *_SYMBptr;
        gen *_MODptr;
        gen *_EXTptr;
        fraction *_FRACptr;
        polynome *_POLYptr;
        vecteur *_VECTptr;
        sparse_poly1 *_SPOL1ptr;
        std::string *_STRNGptr;
        unary_function_ptr *_FUNCptr;
        real_complex_rootof *_ROOTptr;
        gen_user *_USERptr;
        gen_map *_MAPptr;
        eqwdata *_EQWptr;
        grob *_GROBptr;
        void *_POINTER_val;
    };

    gen() : subtype(0), type(_INT_), val(0) {}
    gen(int i) : subtype(0), type(_INT_), val(i) {}
    gen(double d) : type(_DOUBLE_), _DOUBLE_val(d) {}       // subtype is not set
    gen(const gen &g);
    gen(const vecteur &v, int s = 0);
    gen(const std::string &s);
    ~gen();
    gen &operator=(const gen &g);
    std::string print() const;
};

extern vecteur history_in, history_out;
extern bool secure_run;
extern pid_t child_id;
extern int decimal_digits;

void ctrl_c_signal_handler(int signum);
void set_decimal_digits(int n);
void withsqrt(bool b, const context *contextptr = 0);
std::string read_env(const context *contextptr, bool verbose = true);
std::string gen2mathml(const gen &g);
std::string gen2string(const gen &g);

gen recursive_normal(const gen &g, const context *contextptr = 0);
gen fPart(const gen &g, const context *contextptr = 0);
gen _binomial(const gen &g, const context *contextptr = 0);
gen _coeff(const gen &g);
gen _comb(const gen &g, const context *contextptr = 0);
gen _correlation(const gen &g, const context *contextptr = 0);
gen _covariance(const gen &g, const context *contextptr = 0);
gen _derive(const gen &g, const context *contextptr = 0);
gen _evalf(const gen &g, const context *contextptr = 0);
gen _exponential_regression(const gen &g, const context *contextptr = 0);
gen _integrate(const gen &g, const context *contextptr = 0);
gen _iquorem(const gen &g);
gen _lagrange(const gen &g);
gen _linear_regression(const gen &g, const context *contextptr = 0);
gen _logarithmic_regression(const gen &g, const context *contextptr = 0);
gen _mean(const gen &g);
gen _normald(const gen &g);
gen _perm(const gen &g);
gen _poisson(const gen &g);
gen _polynomial_regression(const gen &g, const context *contextptr = 0);
gen _power_regression(const gen &g, const context *contextptr = 0);
gen _simplify(const gen &g);
gen _string(const gen &g);
gen _subst(const gen &g);

}

namespace xcas
{

void icas_eval(giac::gen &g, giac::gen &result, int &reading_file, std::string &filename, giac::context *contextptr);

}

// What giachost.h has in another form
#define TEXT(g) (g).print()
#define ITEM(g, i) (*(g)._VECTptr)[i]
#define SIZE(g) (g)._VECTptr->size()
#define ARGUMENTS(v) v
#define POINT(v) v

#endif
