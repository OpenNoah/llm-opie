/*
 * udglobal.h: what the windows of userdic share. The vendor's three window
 * objects each hold a copy of the table, so it was static in a header; the
 * header's name and the table's are ours, the globals' names the vendor's.
 */
#ifndef UDGLOBAL_H
#define UDGLOBAL_H

/* The word shown or edited (from 0 on) and the number of words. */
extern short g_UD_dwWordIndex;
extern short g_UD_DICT_WORD_NUM;

/* The phonetics as stored (one byte, 33..78) and as shown: characters of the
   firmware's font in a user-defined part of GBK. */
static const char s_phonetics[46][2][3] = {
    { "!", "\246\127" }, { "\"", "\246\152" }, { "#", "\246\122" }, { "$", "\246\121" },
    { "%", "\246\172" }, { "&", "\246\131" }, { "'", "\246\132" }, { "(", "\246\137" },
    { ")", "\246\135" }, { "*", "\246\136" }, { "+", "\246\120" }, { ",", "\246\153" },
    { "-", "\246\123" }, { ".", "\246\155" }, { "/", "\246\156" }, { "0", "\246\157" },
    { "1", "\246\160" }, { "2", "\246\161" }, { "3", "\246\162" }, { "4", "\246\163" },
    { "5", "\246\164" }, { "6", "\246\165" }, { "7", "\246\166" }, { "8", "\246\167" },
    { "9", "\246\171" }, { ":", "\246\133" }, { ";", "\246\173" }, { "<", "\246\174" },
    { "=", "\246\175" }, { ">", "\246\176" }, { "?", "\246\200" }, { "@", "\246\201" },
    { "A", "\246\202" }, { "B", "\246\116" }, { "C", "\246\134" }, { "D", "\246\204" },
    { "E", "\246\125" }, { "F", "\246\126" }, { "G", "\246\130" }, { "H", "\246\117" },
    { "I", "," }, { "J", "\246\151" }, { "K", "[" }, { "L", "]" },
    { "M", "\246\103" }, { "N", " " },
};

#endif
