/*
 * formula: the 72-record token table of the vendor .data (1440 bytes at 0xa0870, 20 bytes per
 * record): the type (-1 unused; 3 numeric key; 4..9 function and operator tokens; others RE)
 * and the token text (GB2312). Index = the key argument of FormulaButton. Generated from
 * libscical.so.
 */
struct FormulaRec formula[72] = {
    {  3, "0" },    /* 0 */
    {  3, "1" },
    {  3, "2" },
    {  3, "3" },
    {  3, "4" },
    {  3, "5" },
    {  3, "6" },
    {  3, "7" },
    {  3, "8" },
    {  3, "9" },
    { -1, "" },    /* 10 */
    {  3, "A" },
    {  3, "B" },
    {  3, "C" },
    {  3, "D" },
    {  3, "E" },
    {  3, "F" },
    {  9, "\246\320" },
    {  4, "exp(" },
    {  4, "sin(" },
    {  4, "cos(" },    /* 20 */
    {  4, "tan(" },
    {  5, "\241\314" },
    {  4, "sqrt(" },
    {  5, "^(" },
    {  5, "^2" },
    {  4, "ln(" },
    {  4, "log(" },
    {  6, "!" },
    {  4, "inv(" },
    { -1, "" },    /* 30 */
    { -1, "" },
    { -1, "" },
    { -1, "" },
    {  5, "/" },
    {  5, "mod" },
    {  5, "and" },
    {  5, "x" },
    {  5, "or" },
    {  5, "xor" },
    {  5, "-" },    /* 40 */
    {  5, "lsh" },
    {  4, "not" },
    {  7, "-" },
    {  8, "." },
    {  5, "+" },
    { -1, "" },
    {  4, "int(" },
    { -1, "" },
    { -1, "" },
    { -1, "" },    /* 50 */
    { -1, "" },
    { -1, "" },
    { -1, "" },
    {  1, "(" },
    {  2, ")" },
    {  4, "sinh(" },
    {  4, "asin(" },
    {  4, "asinh(" },
    {  4, "cosh(" },
    {  4, "acos(" },    /* 60 */
    {  4, "acosh(" },
    {  4, "tanh(" },
    {  4, "atan(" },
    {  4, "atanh(" },
    { -1, "" },
    {  4, "10^(" },
    {  6, "%" },
    {  9, "e" },
    { -1, "deg(" },
    { -1, "" },    /* 70 */
    {  4, "round(" },
};
