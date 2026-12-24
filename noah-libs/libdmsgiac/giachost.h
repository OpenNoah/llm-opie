#ifndef GIACHOST_H
#define GIACHOST_H

// The names of giacdevice.h on top of a current Giac (2.1.0 with patches/giac-2.1.0.patch, built with -DDOUBLEVAL).
// Each function states why it gives what the device's Giac 0.6.3 gave. Where the two disagree about a result, the
// mathematically right one is taken: np1501/notes/55-dms.md, section 7, lists them. Errors, and results that dmsgiac.cpp
// would read behind the end of, are thrown as std::exception; dmsgiacfunction.cpp catches them.

#include <ctype.h>
#include <math.h>
#include <stdio.h>
#include <string.h>
#include <cmath>
#include <set>
#include <stdexcept>
#include <vector>

#include "config.h"
#include "giac.h"

namespace giac { gen _logarithmic_regression(const gen &g, const context *contextptr); }   // exported, in no header

namespace dmsgiac
{

using giac::vecteur;
using giac::context;
using giac::_INT_;
using giac::_DOUBLE_;
using giac::_ZINT;
using giac::_VECT;
using giac::_FRAC;

// The device's Giac had one global context. 2.1.0 is broken without one of its own: history_in(0) and purge() with
// context 0 use address 0 or freed memory.
static context *const theContext = new context;

// g with f() applied to each leaf; nothing is evaluated
template <class F> giac::gen eachLeaf(const giac::gen &g, F f)
{
    if (g.type == giac::_VECT) {
        vecteur v(*g._VECTptr);
        for (size_t i = 0; i < v.size(); i++)
            v[i] = eachLeaf(v[i], f);
        return giac::gen(v, g.subtype);
    }
    if (g.type == giac::_SYMB) {
        giac::gen r = giac::symbolic(g._SYMBptr->sommet, eachLeaf(g._SYMBptr->feuille, f));
        r.subtype = g.subtype;
        return r;
    }
    return f(g);
}

inline giac::gen realToDouble(const giac::gen &g)
{
    if (g.type == giac::_REAL || (g.type == giac::_CPLX && g._CPLXptr->type == giac::_REAL))
        return giac::evalf_double(g, 1, theContext);
    return g;
}

// g with f() applied to each function call, the innermost first; f() returns false to leave it
template <class F> giac::gen eachCall(const giac::gen &g, F f)
{
    if (g.type == giac::_VECT) {
        vecteur v(*g._VECTptr);
        for (size_t i = 0; i < v.size(); i++)
            v[i] = eachCall<F>(v[i], f);     // <F>: a reference stays one
        return giac::gen(v, g.subtype);
    }
    if (g.type != giac::_SYMB)
        return g;
    giac::gen argument = eachCall<F>(g._SYMBptr->feuille, f), r;
    if (f(g._SYMBptr->sommet, argument, r))
        return r;
    r = giac::symbolic(g._SYMBptr->sommet, argument);
    r.subtype = g.subtype;
    return r;
}

// 0.6.3 drops an imaginary part up to 1e-10 (measured: 9e-11 goes, 1.1e-10 stays), which y=b*a^x needs for y<0.
inline giac::gen withoutRest(const giac::gen &leaf)
{
    if (leaf.type != giac::_CPLX || leaf._CPLXptr[1].type != giac::_DOUBLE_)
        return leaf;
    double im = fabs(leaf._CPLXptr[1]._DOUBLE_val);
    return im <= 1e-10 || im <= 1e-13 * fabs(giac::evalf_double(*leaf._CPLXptr, 1, theContext)._DOUBLE_val) ? *leaf._CPLXptr : leaf;
}

inline bool constant(const giac::gen &g, double *value)
{
    if (!giac::is_zero(giac::_size(giac::_lname(g, theContext), theContext)))
        return false;
    giac::gen d = withoutRest(giac::evalf_double(giac::eval(g, 1, theContext), 1, theContext));
    if (d.type != giac::_DOUBLE_)
        return false;
    *value = d._DOUBLE_val;
    return true;
}

// asin(2) has no value for dms: a name that prints the same, undef if the argument is a double. 2.1.0 has a complex
// logarithm. acos(-3) is 1/2*pi+asin(3) there.
inline bool arcOutside(const giac::unary_function_ptr &f, const giac::gen &argument, giac::gen &r)
{
    double v;
    if ((f != giac::at_asin && f != giac::at_acos) || !constant(argument, &v) || fabs(v) <= 1)
        return false;
    giac::gen a = giac::eval(argument, 1, theContext);
    if (giac::has_num_coeff(a)) {
        r = giac::undef;
        return true;
    }
    bool negative = v < 0;
    std::string name = f == giac::at_acos && !negative ? "acos(" : "asin(";
    r = giac::identificateur(name + (negative ? -a : a).print(theContext) + ")");
    if (negative)
        r = f == giac::at_acos ? giac::cst_pi / 2 + r : -r;
    return true;
}

// (-8)^(1/3) is -2, as for dms's own parser; 2.1.0 has the complex root 1+i*sqrt(3). (-223.7)^(-35513.5) is 0, 2.1.0
// has undef there.
inline bool realRoot(const giac::unary_function_ptr &f, const giac::gen &argument, giac::gen &r)
{
    double value;
    if (f != giac::at_pow || argument.type != giac::_VECT || argument._VECTptr->size() != 2
        || !constant(argument._VECTptr->front(), &value) || value >= 0 || !constant(argument._VECTptr->back(), &value))
        return false;
    giac::gen base = giac::eval(argument._VECTptr->front(), 1, theContext);
    giac::gen power = giac::eval(argument._VECTptr->back(), 1, theContext);
    if (power.type == giac::_DOUBLE_ && giac::evalf_double(base, 1, theContext)._DOUBLE_val < 0
        && pow(-giac::evalf_double(base, 1, theContext)._DOUBLE_val, value) == 0) {
        r = 0.0;
        return true;
    }
    if (power.type != giac::_FRAC || !giac::is_integer(power._FRACptr->den) || giac::is_zero(giac::smod(power._FRACptr->den, 2)))
        return false;
    r = giac::pow(-base, power, theContext);
    if (!giac::is_zero(giac::smod(power._FRACptr->num, 2)))
        r = -r;
    return true;
}

// x^2.0 is x^2, so that y=x^2.0 is a parabola. 0.6.3 has exp(2.0*ln(x)) and loses its left half.
inline bool wholePower(const giac::unary_function_ptr &f, const giac::gen &argument, giac::gen &r)
{
    double value;
    if (f != giac::at_pow || argument.type != giac::_VECT || argument._VECTptr->size() != 2
        || argument._VECTptr->back().type != giac::_DOUBLE_ || constant(argument._VECTptr->front(), &value))
        return false;
    value = argument._VECTptr->back()._DOUBLE_val;
    if (value != floor(value) || fabs(value) > 1000)
        return false;
    r = giac::symbolic(f, giac::makesequence(argument._VECTptr->front(), (int)value));
    return true;
}

// 0.6.3 reads every number with a point as a double. 2.1.0 makes a multiprecision number of one with more digits than
// decimal_digits, and cuts it to these; with 40 digits nothing is cut, and the conversion rounds as strtod() does.
inline giac::gen parse(const std::string &s)
{
    int digits = giac::decimal_digits(theContext);
    giac::gen g;
    giac::set_decimal_digits(40, theContext);
    try {
        g = giac::gen(s, theContext);
    } catch (...) {
        giac::set_decimal_digits(digits, theContext);
        throw;
    }
    giac::set_decimal_digits(digits, theContext);
    if (giac::first_error_line(theContext))     // 0.6.3 gives undef for wrong syntax, 2.1.0 what it could read
        return giac::undef;
    return eachCall(eachCall(eachCall(eachLeaf(g, realToDouble), realRoot), arcOutside), wholePower);
}

// The symbols are the same, their names are not.
inline giac::gen deviceName(const giac::gen &g)
{
    static const giac::gen undefined = giac::identificateur("undefined"), inf = giac::identificateur("inf");
    if (g.type == giac::_IDNT) {
        if (!strcmp(g._IDNTptr->id_name, "undef"))
            return undefined;
        if (!strcmp(g._IDNTptr->id_name, "infinity"))
            return inf;
    }
    return g;
}

class gen : public giac::gen
{
public:
    gen() {}
    gen(int i) : giac::gen(i) {}
    gen(double d) : giac::gen(d) {}
    gen(const giac::gen &g) : giac::gen(g) {}
    gen(const vecteur &v) : giac::gen(v, 0) {}
    gen(const std::string &s) : giac::gen(parse(s)) {}
};

inline std::string TEXT(const giac::gen &g)
{
    return eachLeaf(g, deviceName).print(theContext);
}

// 0.6.3 throws errors, 2.1.0 returns them as a string of subtype -1.
inline gen checked(const giac::gen &g)
{
    if (g.type == giac::_STRNG && g.subtype == -1)
        throw std::runtime_error(*g._STRNGptr);
    return g;
}

// The device reads behind the end of a list that is too short, or takes the pointer of something else for a list.
inline size_t SIZE(const giac::gen &g)
{
    if (g.type != giac::_VECT)
        throw std::runtime_error("no list");
    return g._VECTptr->size();
}

inline gen ITEM(const giac::gen &g, size_t i)
{
    if (i >= SIZE(g))
        throw std::runtime_error("list too short");
    return (*g._VECTptr)[i];
}

// The device takes the bytes of whatever it is for a double.
inline double NUMBER(const giac::gen &g)
{
    giac::gen d = giac::evalf_double(g, 1, theContext);
    if (d.type != giac::_DOUBLE_ || std::isnan(d._DOUBLE_val))
        throw std::runtime_error("no number");
    return d._DOUBLE_val;
}

// 0.6.3 takes a plain list for the arguments of a function, 2.1.0 wants a sequence.
inline gen ARGUMENTS(const vecteur &v)
{
    return giac::gen(v, giac::_SEQ__VECT);
}

inline vecteur &historyIn() { return giac::history_in(theContext); }
inline vecteur &historyOut() { return giac::history_out(theContext); }
#define history_in historyIn()
#define history_out historyOut()

using giac::child_id;
using giac::ctrl_c_signal_handler;
using giac::secure_run;

// The same settings, kept in the context.
inline void withsqrt(bool b, int) { giac::withsqrt(b, theContext); }
inline void read_env(int, bool verbose) { giac::read_env(theContext, verbose); }
inline int decimalDigits() { return giac::decimal_digits(theContext); }
#define decimal_digits decimalDigits()
inline void set_decimal_digits(int n) { giac::set_decimal_digits(n, theContext); }

inline std::string gen2mathml(const gen &g) { return giac::gen2mathml(eachLeaf(g, deviceName), theContext); }
inline std::string gen2string(const gen &g) { return TEXT(g); }
inline std::string gen2string(const vecteur &v) { return TEXT(giac::gen(v, 0)); }

// Same function, but the context is an argument and errors come back as a value.
#define GIAC_FUNCTION(f) inline gen f(const gen &g, int = 0) { return checked(giac::f(g, theContext)); }
GIAC_FUNCTION(fPart)
GIAC_FUNCTION(_comb)
GIAC_FUNCTION(_correlation)
GIAC_FUNCTION(_covariance)
GIAC_FUNCTION(_iquorem)
GIAC_FUNCTION(_mean)
GIAC_FUNCTION(_normald)
GIAC_FUNCTION(_perm)
GIAC_FUNCTION(_poisson)
GIAC_FUNCTION(_simplify)
GIAC_FUNCTION(_string)
#undef GIAC_FUNCTION

inline gen _subst(const gen &g)
{
    return giac::is_undef(g) ? g : checked(giac::_subst(g, theContext));
}

// Of something undefined 0.6.3 gives the whole expression as the only coefficient.
inline gen _coeff(const gen &g, int = 0)
{
    giac::gen first = g.type == giac::_VECT && !g._VECTptr->empty() ? g._VECTptr->front() : giac::gen(g);
    bool undefined = false;
    eachLeaf(first, [&](const giac::gen &leaf) {
        if (giac::is_undef(leaf) || (leaf.type == giac::_IDNT && !strcmp(leaf._IDNTptr->id_name, "undefined")))
            undefined = true;
        return leaf;
    });
    return undefined ? gen(vecteur(1, first)) : checked(giac::_coeff(g, theContext));
}

// The probability of an impossible number of hits. 0.6.3 puts it into gamma functions; the dialogs do not allow it.
inline gen _binomial(const gen &g, int = 0)
{
    giac::gen r = giac::_binomial(g, theContext);
    return r.type == giac::_STRNG ? gen(giac::undef) : gen(r);
}

// A double as the fraction it is
inline giac::gen exactly(const giac::gen &g)
{
    double value = NUMBER(g);
    if (!std::isfinite(value))
        throw std::runtime_error("no number");
    int exponent;
    double m = ldexp(frexp(value, &exponent), 53);
    giac::gen power = giac::pow(giac::gen(2), giac::gen(exponent > 53 ? exponent - 53 : 53 - exponent), theContext);
    giac::gen whole = giac::gen((longlong)m);
    return exponent > 53 ? giac::gen(whole * power) : giac::rdiv(whole, power, theContext);
}

// The least squares polynomial with n coefficients (at most one for each different x), highest power first. Computed with
// fractions: with x from 1e-6 to 1e4 both Giacs lose all digits, 2.1.0 then has C_0 or 0 for the coefficients.
inline vecteur leastSquares(const vecteur &x, const vecteur &y, size_t n)
{
    std::vector<vecteur> m(n, vecteur(n + 1, giac::gen(0)));    // the normal equations, lowest power first
    for (size_t k = 0; k < x.size(); k++) {
        vecteur power(1, giac::gen(1));
        for (size_t i = 1; i < 2 * n; i++)
            power.push_back(power.back() * x[k]);
        for (size_t i = 0; i < n; i++) {
            for (size_t j = 0; j < n; j++)
                m[i][j] = m[i][j] + power[i + j];
            m[i][n] = m[i][n] + power[i] * y[k];
        }
    }
    for (size_t i = 0; i < n; i++)          // positive definite: no pivot is 0
        for (size_t row = 0; row < n; row++) {
            if (row == i)
                continue;
            giac::gen factor = giac::rdiv(m[row][i], m[i][i], theContext);
            for (size_t j = i; j <= n; j++)
                m[row][j] = m[row][j] - factor * m[i][j];
        }
    vecteur v;
    for (size_t i = n; i-- > 0;)
        v.push_back(giac::rdiv(m[i][n], m[i][i], theContext));
    return v;
}

// The two lists as fractions; returns the number of different x.
inline size_t readPoints(const gen &xs, const gen &ys, vecteur &x, vecteur &y)
{
    if (SIZE(xs) == 0 || SIZE(xs) != SIZE(ys))
        throw std::runtime_error("no points");
    std::set<double> different;
    for (size_t i = 0; i < SIZE(xs); i++) {
        x.push_back(exactly(ITEM(xs, i)));
        y.push_back(exactly(ITEM(ys, i)));
        different.insert(NUMBER(ITEM(xs, i)));
    }
    return different.size();
}

// If there are fewer different x than coefficients, there are many solutions (0.6.3 gives one of them or a text with
// constants C_0); here the one with the lowest degree.
inline gen _polynomial_regression(const gen &g, int = 0)
{
    vecteur x, y;
    size_t different = readPoints(ITEM(g, 0), ITEM(g, 1), x, y), size = (size_t)NUMBER(ITEM(g, 2)) + 1;
    vecteur some = leastSquares(x, y, different < size ? different : size), v(size - some.size(), giac::gen(0.0));
    for (size_t i = 0; i < some.size(); i++)
        v.push_back(giac::evalf_double(some[i], 1, theContext));
    return gen(v);
}

// The two numbers of a curve; dms has a message if there is none (ln(x) for x <= 0). 0.6.3 gives undef or complex numbers.
inline gen curve(const giac::gen &g)
{
    gen r = eachLeaf(checked(g), withoutRest);
    for (size_t i = 0; i < 2; i++)
        if (!std::isfinite(NUMBER(ITEM(r, i))))
            throw std::runtime_error("no curve");
    return r;
}

inline gen _linear_regression(const gen &g, int = 0) { return curve(giac::_linear_regression(g, theContext)); }
inline gen _logarithmic_regression(const gen &g, int = 0) { return curve(giac::_logarithmic_regression(g, theContext)); }
inline gen _exponential_regression(const gen &g, int = 0) { return curve(giac::_exponential_regression(g, theContext)); }
inline gen _power_regression(const gen &g, int = 0) { return curve(giac::_power_regression(g, theContext)); }

inline giac::gen arcValue(const giac::gen &g)
{
    if (g.type == giac::_IDNT && (!strncmp(g._IDNTptr->id_name, "asin(", 5) || !strncmp(g._IDNTptr->id_name, "acos(", 5)))
        return gen(NAN);
    return g;
}

// u^(n/2) as sqrt(u)^n. normal() of 2.1.0 has sqrt(u^2) = abs(u), but (u^2)^(1/2) = u, which is wrong for u < 0:
// ((x-1)^2)^(1/2) would be drawn as a line. 0.6.3 has abs() for both.
inline bool halfPower(const giac::unary_function_ptr &f, const giac::gen &argument, giac::gen &r)
{
    if (f != giac::at_pow || argument.type != giac::_VECT || argument._VECTptr->size() != 2)
        return false;
    giac::gen power = argument._VECTptr->back();
    double value;
    if (power.type != giac::_FRAC && constant(power, &value))
        power = giac::eval(power, 1, theContext);
    if (power.type != giac::_FRAC || power._FRACptr->den != giac::gen(2))
        return false;
    r = giac::pow(giac::symbolic(*giac::at_sqrt, argument._VECTptr->front()), power._FRACptr->num, theContext);
    return true;
}

// dms computes the texts with a parser of its own, so their form matters. 0.6.3 has these forms:
// u^-2 as 1/u^2: the parser knows no sign behind ^.
inline bool negativePower(const giac::unary_function_ptr &f, const giac::gen &argument, giac::gen &r)
{
    if (f != giac::at_pow || argument.type != giac::_VECT || argument._VECTptr->size() != 2)
        return false;
    giac::gen base = argument._VECTptr->front(), power = argument._VECTptr->back();
    if ((power.type != _INT_ && power.type != _DOUBLE_ && power.type != _FRAC) || !giac::is_strictly_positive(-power, theContext))
        return false;
    r = giac::symbolic(*giac::at_inv, giac::is_minus_one(power) ? base : giac::symbolic(*giac::at_pow, giac::makesequence(base, -power)));
    return true;
}

// u^0.5 as exp(0.5*ln(u)): for a quotient u < 0 the parser gives |u|^0.5.
inline bool realPower(const giac::unary_function_ptr &f, const giac::gen &argument, giac::gen &r)
{
    if (f != giac::at_pow || argument.type != giac::_VECT || argument._VECTptr->size() != 2)
        return false;
    giac::gen base = argument._VECTptr->front(), power = argument._VECTptr->back();
    double value;
    if (power.type != _DOUBLE_ || power._DOUBLE_val == floor(power._DOUBLE_val) || constant(base, &value)
        || giac::is_zero(giac::recursive_normal(base, theContext)))
        return false;
    r = giac::symbolic(*giac::at_exp, power * giac::symbolic(*giac::at_ln, base));
    return true;
}

inline bool beginsWithPower(const giac::gen &g)
{
    if (g.is_symb_of_sommet(giac::at_prod) && g._SYMBptr->feuille.type == giac::_VECT && !g._SYMBptr->feuille._VECTptr->empty())
        return beginsWithPower(g._SYMBptr->feuille._VECTptr->front());
    return g.is_symb_of_sommet(giac::at_pow);
}

// -ln(x)^2 as -1*ln(x)^2: the parser takes the sign before the power. Not behind another term, where it is a difference.
inline bool negatedPower(const giac::unary_function_ptr &f, const giac::gen &argument, giac::gen &r)
{
    if (f == giac::at_neg && beginsWithPower(argument)) {
        r = giac::symbolic(*giac::at_prod, giac::makesequence(-1, argument));
        return true;
    }
    if (f != giac::at_plus || argument.type != giac::_VECT)
        return false;
    vecteur v(*argument._VECTptr);
    for (size_t i = 1; i < v.size(); i++)
        if (v[i].is_symb_of_sommet(giac::at_prod) && v[i]._SYMBptr->feuille.type == giac::_VECT
            && v[i]._SYMBptr->feuille._VECTptr->size() == 2 && v[i]._SYMBptr->feuille._VECTptr->front() == giac::gen(-1))
            v[i] = giac::symbolic(*giac::at_neg, v[i]._SYMBptr->feuille._VECTptr->back());
    r = giac::symbolic(f, giac::gen(v, argument.subtype));
    return true;
}

inline giac::gen deviceForm(const giac::gen &g)
{
    return eachCall(eachCall(eachCall(g, realPower), negativePower), negatedPower);
}

// asin(sin(x)) stays: 2.1.0 makes a formula with pi of it, which is wrong as dms computes in degrees. round(x) stays:
// floor(x+1/2) is another value at -5.5.
struct KeptCalls {
    vecteur names, calls;

    bool operator()(const giac::unary_function_ptr &f, const giac::gen &argument, giac::gen &r);
};

// 0.6.3 divides each term by a constant denominator as soon as there is a double in the quotient.
inline giac::gen dividedTerms(const giac::gen &g)
{
    giac::gen n = giac::_numer(g, theContext), d = giac::_denom(g, theContext);
    if (giac::is_one(d) || giac::is_zero(d) || (d.type != _INT_ && d.type != _ZINT && d.type != _DOUBLE_) || !giac::has_num_coeff(g))
        return g;
    vecteur terms = giac::gen2vecteur(n);
    if (n.is_symb_of_sommet(giac::at_plus))
        terms = giac::gen2vecteur(n._SYMBptr->feuille);
    for (size_t i = 0; i < terms.size(); i++) {
        giac::gen factor = giac::has_num_coeff(terms[i]) || d.type == _DOUBLE_ ? giac::gen(1 / NUMBER(d)) : giac::inv(d, theContext);
        terms[i] = giac::recursive_normal(terms[i] * factor, theContext);
    }
    return terms.size() == 1 ? terms[0] : giac::gen(giac::symbolic(giac::at_plus, giac::gen(terms, giac::_SEQ__VECT)));
}

inline gen recursive_normal(const gen &g, int = 0)
{
    KeptCalls kept;
    giac::gen u = eachCall<KeptCalls &>(eachCall(eachCall(g, realPower), halfPower), kept);
    gen r = checked(giac::recursive_normal(u, theContext));
    if (giac::is_inf(r) && !giac::is_zero(giac::_size(giac::_lname(g, theContext), theContext)))
        return gen(giac::undef);        // x/0
    r = gen(dividedTerms(r));
    if (!kept.names.empty())
        r = gen(giac::subst(r, kept.names, kept.calls, true, theContext));
    return gen(deviceForm(r));
}

inline bool KeptCalls::operator()(const giac::unary_function_ptr &f, const giac::gen &argument, giac::gen &r)
{
    giac::gen inside;
    if (f == giac::at_round) {
        if (argument.type == giac::_VECT)
            return false;
        inside = recursive_normal(gen(argument));
    } else {
        if ((f != giac::at_asin && f != giac::at_acos && f != giac::at_atan) || argument.type != giac::_SYMB)
            return false;
        if (arcOutside(f, giac::recursive_normal(argument, theContext), r))     // acos(1000-x+x)
            return true;
        const giac::unary_function_ptr &inner = argument._SYMBptr->sommet;
        if (inner != giac::at_sin && inner != giac::at_cos && inner != giac::at_tan)
            return false;
        inside = giac::symbolic(inner, recursive_normal(gen(argument._SYMBptr->feuille)));
    }
    double value;
    if (constant(argument, &value))
        return false;
    names.push_back(giac::identificateur("kept" + std::string(names.size() + 1, 'j')));
    calls.push_back(giac::symbolic(f, inside));
    r = names.back();
    return true;
}

// u^(1/3) for u < 0 as dms has it, for integrals
inline bool realRootOfFunction(const giac::unary_function_ptr &f, const giac::gen &argument, giac::gen &r)
{
    if (f != giac::at_pow || argument.type != giac::_VECT || argument._VECTptr->size() != 2)
        return false;
    giac::gen base = argument._VECTptr->front(), power = giac::eval(argument._VECTptr->back(), 1, theContext);
    double value;
    if (power.type != _FRAC || !giac::is_integer(power._FRACptr->den) || giac::is_zero(giac::smod(power._FRACptr->den, 2))
        || constant(base, &value))
        return false;
    r = giac::symbolic(*giac::at_pow, giac::makesequence(giac::symbolic(*giac::at_abs, base), power));
    if (!giac::is_zero(giac::smod(power._FRACptr->num, 2)))
        r = giac::symbolic(*giac::at_sign, base) * r;
    return true;
}

// dms writes sgn(x), Giac knows sign(x). 0.6.3 does not end with sgn() in an integral.
inline bool sgnIsSign(const giac::unary_function_ptr &f, const giac::gen &argument, giac::gen &r)
{
    if (f != giac::at_of || argument.type != giac::_VECT || argument._VECTptr->size() != 2
        || argument._VECTptr->front().type != giac::_IDNT || strcmp(argument._VECTptr->front()._IDNTptr->id_name, "sgn"))
        return false;
    r = giac::symbolic(*giac::at_sign, argument._VECTptr->back());
    return true;
}

inline bool valueAt(const vecteur &v, double x, double *value)
{
    return constant(giac::subst(v[0], v[1], giac::gen(x), false, theContext), value);
}

// lg of the device's Giac: the decimal logarithm. A double gives a double, all else ln(x)/ln(10).
inline giac::gen lg(const giac::gen &g, const context *c)
{
    if (g.type == giac::_DOUBLE_ && g._DOUBLE_val > 0)
        return log10(g._DOUBLE_val);
    return giac::rdiv(giac::ln(g, c), giac::ln(giac::gen(10), c), c);
}

inline giac::gen lgDerivative(const giac::gen &g, const context *c)
{
    return giac::rdiv(giac::inv(g, c), giac::ln(giac::gen(10), c), c);
}

static const giac::partial_derivative_onearg theLgDerivative(lgDerivative);
static const giac::unary_function_eval theLg(0, &lg, &theLgDerivative, "lg");
static giac::unary_function_ptr atLg(&theLg, 0, true);

// ln, asin, acos and powers inside g: abs(ln(x-100)) has a value at 1, but only through a complex logarithm
inline void innerCalls(const giac::gen &g, vecteur &calls)
{
    if (g.type == _VECT) {
        for (size_t i = 0; i < g._VECTptr->size(); i++)
            innerCalls((*g._VECTptr)[i], calls);
    } else if (g.type == giac::_SYMB) {
        const giac::unary_function_ptr &f = g._SYMBptr->sommet;
        if (f == giac::at_ln || f == giac::at_asin || f == giac::at_acos || f == giac::at_sqrt || f == giac::at_pow || f == atLg)
            calls.push_back(g);
        innerCalls(g._SYMBptr->feuille, calls);
    }
}

// Is there an integral from a to b: the function has values everywhere (not asin(x) from -8 to 8) and does not diverge?
// 2.1.0 sees a pole in rational functions, but has 2.11 for exp(x)/x from -1 to 1, the difference of Ei() at the ends.
inline bool integrable(const vecteur &v)
{
    double a, b, point, near, nearer;
    if (!constant(v[2], &a) || !constant(v[3], &b) || a == b || !std::isfinite(a) || !std::isfinite(b))
        return true;
    vecteur calls(1, v[0]);
    innerCalls(v[0], calls);
    for (int i = 0; i < 97; i++)
        for (size_t j = 0; j < calls.size(); j++)
            if (!valueAt(giac::makevecteur(calls[j], v[1]), a + (b - a) * (i + 0.382) / 97, &near))
                return false;
    vecteur points;
    try {
        points = giac::gen2vecteur(giac::_singular(giac::makesequence(giac::eval(v[0], 1, theContext), v[1]), theContext));
    } catch (std::exception &) {
    }
    points.push_back(v[2]);
    points.push_back(v[3]);
    for (size_t i = 0; i < points.size(); i++) {
        if (!constant(points[i], &point))
            continue;
        for (int side = -1; side <= 1; side += 2)
            if ((point + side * 1e-4 - a) * (point + side * 1e-4 - b) < 0 && valueAt(v, point + side * 1e-4, &near)
                && valueAt(v, point + side * 1e-7, &nearer)
                && fabs(nearer) * 1e-7 > 0.5 * fabs(near) * 1e-4)       // does not grow slower than 1/x
                return false;
    }
    return true;
}

// The integral as a double. 2.1.0 gives two approximations if it is not sure of the last digits.
inline bool integralValue(const giac::gen &g, double *value)
{
    giac::gen d = giac::_evalf(g, theContext);
    if (d.type == _VECT && d._VECTptr->size() == 2 && (*d._VECTptr)[0].type == _DOUBLE_ && (*d._VECTptr)[1].type == _DOUBLE_
        && fabs((*d._VECTptr)[0]._DOUBLE_val - (*d._VECTptr)[1]._DOUBLE_val) <= 1e-6 * fabs((*d._VECTptr)[1]._DOUBLE_val))
        d = (*d._VECTptr)[1];
    if (d.type != _DOUBLE_ || std::isnan(d._DOUBLE_val))
        return false;
    *value = d._DOUBLE_val;
    return true;
}

// Integrals over jumps and poles are right in 2.1.0; 0.6.3 has the difference of the antiderivative at the ends.
inline gen _integrate(const gen &g, int = 0)
{
    if (g.type != giac::_VECT || g._VECTptr->size() != 4)
        return checked(giac::_integrate(g, theContext));
    vecteur args(*g._VECTptr), real;
    args[0] = eachCall(args[0], sgnIsSign);
    real = args;
    real[0] = eachCall(args[0], realRootOfFunction);
    giac::gen r = checked(giac::_integrate(giac::gen(args, giac::_SEQ__VECT), theContext));
    double value;
    bool found = integralValue(r, &value);
    if (!found && real[0] != args[0]) {
        r = checked(giac::_integrate(giac::gen(real, giac::_SEQ__VECT), theContext));
        found = integralValue(r, &value);
    }
    if (!found)
        return r;
    return integrable(real) ? gen(value) : gen(giac::undef);
}

// The derivative of an undefined constant is 0; 2.1.0 gives its arguments back.
inline gen _derive(const gen &g, int = 0)
{
    giac::gen r = giac::_derive(g, theContext);
    if (g.type != giac::_VECT && r.type == giac::_VECT && r._VECTptr->size() == 2 && giac::is_undef(r._VECTptr->front()))
        return gen(0);
    r = checked(r);
    if (r.print(theContext).find("'(") != std::string::npos)      // unknown: f'(x) here, diff(f(x),x) there, which dms looks for
        return gen(giac::identificateur("diff(" + TEXT(g) + ",x)"));
    return gen(deviceForm(r));
}

// 0.6.3 divides doubles: 1/0 is the double infinity (its text: infinity), 0/0 is nan (undef). 2.1.0 gives the symbols.
inline gen _evalf(const gen &g, int = 0)
{
    bool number = true;
    eachLeaf(g, [&](const giac::gen &leaf) {
        if (leaf.type == giac::_IDNT && leaf != giac::cst_pi)
            number = false;
        return leaf;
    });
    gen r = checked(giac::_evalf(eachLeaf(g, arcValue), theContext));
    return eachLeaf(r, [number](const giac::gen &leaf) {
        if (number && leaf.type == giac::_IDNT && !strcmp(leaf._IDNTptr->id_name, "infinity"))
            return giac::gen(HUGE_VAL);
        if (number && giac::is_undef(leaf))
            return giac::gen(NAN);
        return withoutRest(leaf);
    });
}

// icas_eval() of the device's libgiac is now part of the program xcas: evaluate one level, errors as a string.
inline void icas_eval(gen &g, gen &result, int &reading, std::string &, int)
{
    reading = 0;
    result = giac::protecteval(g, 1, theContext);
}

// The arguments of lagrange(): lists of numbers instead of lists of lists of one number. The polynomial through the points
// as its coefficients; undef for two points with the same x.
inline gen POINT(const vecteur &v) { return v[0]; }

inline gen _lagrange(const gen &g)
{
    vecteur x, y;
    if (readPoints(ITEM(g, 0), ITEM(g, 1), x, y) < x.size())
        return gen(giac::undef);
    return gen(leastSquares(x, y, x.size()));
}

// 0.6.3 puts .0 behind a double that is an integer, 2.1.0 behind one whose rounded text looks like one.
inline std::string coefficientText(const giac::gen &g)
{
    double value = NUMBER(g);
    char s[64];
    snprintf(s, sizeof(s), "%.*g", decimalDigits() > 16 ? 16 : decimalDigits(), value);
    if (value == floor(value) && fabs(value) < 2147483648.0 && !strchr(s, 'e'))
        strcat(s, ".0");
    return s;
}

// The device has the polynomial multiplied out as poly1[...], which dmsfunctionreal.cpp cuts off.
inline std::string polynomialText(const gen &g)
{
    const vecteur &v = *g._VECTptr;
    std::string s;
    int n = v.size();
    for (int i = 0; i < n; i++) {
        if (giac::is_exactly_zero(v[i]))
            continue;
        std::string t = coefficientText(v[i]);
        int power = n - 1 - i;
        if (!s.empty() && t[0] != '-')
            s += "+";
        if (power && fabs(giac::evalf_double(v[i], 1, theContext)._DOUBLE_val) == 1)
            s += t[0] == '-' ? "-x" : "x";
        else
            s += power ? t + "*x" : t;
        if (power > 1)
            s += "^" + TEXT(giac::gen(power));
    }
    if (s.empty())
        s = "0";
    return "poly1[" + s + "]";
}

// pcompose() with the solution of two parallel lines (relative determinant up to 1e-12) put in: solve() of 2.1.0 gives
// [infinity,y] for two horizontal ones. Different lines have no crossing; the device's solve() gives [] for all of them,
// and never a point. For the same line twice it gives the line, solved for y, or for x if it is vertical.
inline std::string crossingProgram(const char *text)
{
    std::string s(text);
    size_t begin = s.find("temp:=solve("), end = s.find(";", begin);
    std::string solve = s.substr(begin, end - begin);
    std::string test =
        "if(abs(M[j,0]*M[k,1]-M[j,1]*M[k,0])<=1e-12*(abs(M[j,0]*M[k,1])+abs(M[j,1]*M[k,0]))){"
        "if(abs(M[j,0]*M[k,2]-M[j,2]*M[k,0])<=1e-12*(abs(M[j,0]*M[k,2])+abs(M[j,2]*M[k,0]))"
        "&&abs(M[j,1]*M[k,2]-M[j,2]*M[k,1])<=1e-12*(abs(M[j,1]*M[k,2])+abs(M[j,2]*M[k,1]))){"
        "if(M[j,1]!=0){temp:=[[x1,(M[j,2]-M[j,0]*x1)/M[j,1]]];}else{temp:=[[M[j,2]/M[j,0],y1]];}"
        "}else{temp:=[];}}else{";
    return s.substr(0, begin) + test + solve + ";}" + s.substr(end);
}

}

#endif
