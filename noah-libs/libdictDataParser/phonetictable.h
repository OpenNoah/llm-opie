/*
 * phonetictable.h: the phonetic symbols, pairs of an ASCII code ('!' to
 * '}') and its GBK character. An initializer only: each user has its own
 * copy in the vendor's .data (ParserBase one, LmddEntryParser two).
 */
#ifndef PHONETICTABLE_H
#define PHONETICTABLE_H

#define PHONETIC_SYMBOLS { \
    "!", "\xa5\x8b", "\"", "\xa5\x8c", "#", "\xa5\x8d", "$", "\xa5\x8e", \
    "%", "\xa5\x8f", "&", "\xa5\x90", "'", "\xa5\x91", "(", "\xa5\x92", \
    ")", "\xa5\x93", "*", "\xa5\x94", "+", "\xa5\x95", ",", "\xa5\x96", \
    "-", "\xa5\x97", ".", "\xa5\x98", "/", "\xa5\x99", "0", "\xa5\x9a", \
    "1", "\xa5\x9b", "2", "\xa5\x9c", "3", "\xa5\x9d", "4", "\xa5\x9e", \
    "5", "\xa5\x9f", "6", "\xa5\xa0", "7", "\xa6@", "8", "\xa6""A", \
    "9", "\xa6""B", ":", "\xa6""C", ";", "\xa6""D", "<", "\xa6""E", \
    "=", "\xa6""F", ">", "\xa6G", "?", "\xa6H", "@", "\xa6I", \
    "A", "\xa6J", "B", "\xa6K", "C", "\xa6L", "D", "\xa6M", \
    "E", "\xa6N", "F", "\xa6O", "G", "\xa6P", "H", "\xa6Q", \
    "I", "\xa6R", "J", "\xa6S", "K", "\xa6T", "L", "\xa6U", \
    "M", "\xa6V", "N", "\xa6W", "O", "\xa6X", "P", "\xa6Y", \
    "Q", "\xa6Z", "R", "\xa6[", "S", "\xa6\\", "T", "\xa6]", \
    "U", "\xa6^", "V", "\xa6_", "W", "\xa6`", "X", "\xa6""a", \
    "Y", "\xa6""b", "Z", "\xa6""c", "[", "\xa6""d", "\\", "\xa6""e", \
    "]", "\xa6""f", "^", "\xa6g", "_", "\xa6h", "`", "\xa6i", \
    "a", "\xa6j", "b", "\xa6k", "c", "\xa6l", "d", "\xa6m", \
    "e", "\xa6n", "f", "\xa6o", "g", "\xa6p", "h", "\xa6q", \
    "i", "\xa6r", "j", "\xa6s", "k", "\xa6t", "l", "\xa6u", \
    "m", "\xa6v", "n", "\xa6w", "o", "\xa6x", "p", "\xa6y", \
    "q", "\xa6z", "r", "\xa6{", "s", "\xa6|", "t", "\xa6}", \
    "u", "\xa6~", "v", "\xa6\x80", "w", "\xa6\x81", "x", "\xa6\x82", \
    "y", "\xa6\x83", "z", "\xa6\x84", "{", "\xa6\x85", "|", "\xa6\x86", \
    "}", "\xa6\x87", \
}

#endif
