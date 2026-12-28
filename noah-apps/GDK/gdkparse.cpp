// GDKPARSE: which points, lines, angles .. a step of a solution speaks of.
//
// Reconstructed from the GDK binary. The function's name is the vendor's (dynamic symbols); all others are ours.
// The text's bytes are GBK, a byte a character: a Chinese character or a sign such as "⊥" is two of them.

#include "gdkparse.h"
#include <iostream>
#include <stdio.h>
#include <string.h>

// The words and signs that may stand for a figure or between two of them.
static const QString s_words[36] = {
    "∥", "⊥", "∽", "≌", "∠", "=", "△", "点", "角", "圆心", "线", "边", "弦", "高", "径", "圆", "连", "延",
    "方形", "边形", "菱形", "梯形", "+", "-", "×", "÷", ":", "≤", "≥", "≠", "·", "~", "*", "&lt;", "&gt;", "□"
};

#define IS(s, t) qstrcmp(s, t) == 0
// A point is a letter, or a letter with a prime.
#define PRIME(p) IS(text[1].mid(p, 1), "'") || IS(text[1].mid(p, 1), "\"")
#define LETTER(s) ("a" <= s && s <= "z") || ("A" <= s && s <= "Z")
// RE: vendor: up to "z", also for the big letters
#define LETTER_z(s) ("a" <= s && s <= "z") || ("A" <= s && s <= "z")
#define LETTER2(s) (s >= "a" && s <= "z") || (s >= "A" && s <= "Z")
#define DIGIT(s) s >= "0" && s <= "9"

tagGdkParse GDKPARSE(QString str)
{
    QString text[4];            // 1: the whole text
    QString kinds[30];          // 0: the figure found, the others are not used
    QString before[30];         // the points before the word, a character each
    QString after[30];          // the points after it
    int found[36];
    tagGdkParse result;
    for (int i = 0; i < 60; i++)
        result.a[i] = 0;
    for (int i = 0; i < 60; i++)
        result.b[i] = 0;
    for (int i = 0; i < 30; i++) {
        result.s2[i] = "";
        result.s4[i] = "";
        result.s3[i] = "";
        result.s5[i] = "";
        result.s1[i] = "";
        before[i] = "";
        after[i] = "";
        kinds[i] = "";
    }
    text[1] = str;
    text[2] = str;
    int first = 0;
    int pos;
    for (int i = 0; i < 36; i++) {
        found[i] = str.find(s_words[i]);
        if (found[0] == -1)
            first = 1000;
        else
            first = found[0];
    }
    for (int i = 1; i < 36; i++) {
        if (found[i] != -1 && found[i] < first)
            first = found[i];
    }
    if (first == 1000)
        pos = -1;
    else
        pos = first;
    int at = 0;                 // where the word stands in the whole text
    int count = 0;
    while (pos != -1) {
        text[0] = str.mid(0, pos);
        at += pos;
        QString kind2("");
        QString kind4("");
        if (at != -1) {
            kinds[0] = "";
            for (int i = 0; i < 30; i++) {
                before[i] = "";
                after[i] = "";
            }
            if (IS(text[1].mid(at, 2), "点") || IS(text[1].mid(at, 2), "圆心")) {
                int skip;
                if (IS(text[1].mid(at, 4), "圆心"))
                    skip = 2;
                else
                    skip = 0;
                if (PRIME(at + skip + 3)) {
                    after[0] = text[1].mid(at + skip + 2, 1);
                    after[1] = text[1].mid(at + skip + 3, 1);
                } else {
                    after[0] = text[1].mid(at + skip + 2, 1);
                    after[1] = "";
                }
                after[2] = "";
                if (LETTER(after[0])) {
                    if (skip == 0)
                        kinds[0] = text[1].mid(at, 2);
                    else if (skip == 2)
                        kinds[0] = text[1].mid(at, 4);
                }
            } else if (IS(text[1].mid(at, 4), "方形") || IS(text[1].mid(at, 2), "□") ||
                       IS(text[1].mid(at, 4), "边形") || IS(text[1].mid(at, 4), "菱形") ||
                       IS(text[1].mid(at, 4), "梯形")) {
                int skip;
#ifndef __mips__
                skip = 0;              // RE: the vendor leaves it unset when no test below is true
#endif
                if (IS(text[1].mid(at - 2, 6), "正方形") || IS(text[1].mid(at - 2, 6), "长方形") ||
                    IS(text[1].mid(at - 2, 6), "四边形") || IS(text[1].mid(at, 4), "菱形") ||
                    IS(text[1].mid(at, 4), "梯形"))
                    skip = 3;
                else if (IS(text[1].mid(at, 2), "□"))
                    skip = 1;
                int p = skip + at;
                if (PRIME(p + 2)) {
                    if (PRIME(p + 4)) {
                        if (PRIME(p + 6)) {
                            if (PRIME(p + 8)) {
                                after[0] = text[1].mid(p + 1, 1);
                                after[1] = text[1].mid(p + 2, 1);
                                after[2] = text[1].mid(p + 3, 1);
                                after[3] = text[1].mid(p + 4, 1);
                                after[4] = text[1].mid(p + 5, 1);
                                after[5] = text[1].mid(p + 6, 1);
                                after[6] = text[1].mid(p + 7, 1);
                                after[7] = text[1].mid(p + 8, 1);
                            } else {
                                after[0] = text[1].mid(p + 1, 1);
                                after[1] = text[1].mid(p + 2, 1);
                                after[2] = text[1].mid(p + 3, 1);
                                after[3] = text[1].mid(p + 4, 1);
                                after[4] = text[1].mid(p + 5, 1);
                                after[5] = text[1].mid(p + 6, 1);
                                after[6] = text[1].mid(p + 7, 1);
                            }
                        } else {
                            if (PRIME(p + 7)) {
                                after[0] = text[1].mid(p + 1, 1);
                                after[1] = text[1].mid(p + 2, 1);
                                after[2] = text[1].mid(p + 3, 1);
                                after[3] = text[1].mid(p + 4, 1);
                                after[4] = text[1].mid(p + 5, 1);
                                after[5] = text[1].mid(p + 6, 1);
                                after[6] = text[1].mid(p + 7, 1);
                            } else {
                                after[0] = text[1].mid(p + 1, 1);
                                after[1] = text[1].mid(p + 2, 1);
                                after[2] = text[1].mid(p + 3, 1);
                                after[3] = text[1].mid(p + 4, 1);
                                after[4] = text[1].mid(p + 5, 1);
                                after[5] = text[1].mid(p + 6, 1);
                            }
                        }
                    } else {
                        if (PRIME(p + 5)) {
                            if (PRIME(p + 7)) {
                                after[0] = text[1].mid(p + 1, 1);
                                after[1] = text[1].mid(p + 2, 1);
                                after[2] = text[1].mid(p + 3, 1);
                                after[3] = text[1].mid(p + 4, 1);
                                after[4] = text[1].mid(p + 5, 1);
                                after[5] = text[1].mid(p + 6, 1);
                                after[6] = text[1].mid(p + 7, 1);
                            } else {
                                after[0] = text[1].mid(p + 1, 1);
                                after[1] = text[1].mid(p + 2, 1);
                                after[2] = text[1].mid(p + 3, 1);
                                after[3] = text[1].mid(p + 4, 1);
                                after[4] = text[1].mid(p + 5, 1);
                                after[5] = text[1].mid(p + 6, 1);
                                after[6] = text[1].mid(p + 7, 1);
                            }
                        } else {
                            if (PRIME(p + 6)) {
                                after[0] = text[1].mid(p + 1, 1);
                                after[1] = text[1].mid(p + 2, 1);
                                after[2] = text[1].mid(p + 3, 1);
                                after[3] = text[1].mid(p + 4, 1);
                                after[4] = text[1].mid(p + 5, 1);
                                after[5] = text[1].mid(p + 6, 1);
                                after[6] = text[1].mid(p + 7, 1);
                            } else {
                                after[0] = text[1].mid(p + 1, 1);
                                after[1] = text[1].mid(p + 2, 1);
                                after[2] = text[1].mid(p + 3, 1);
                                after[3] = text[1].mid(p + 4, 1);
                                after[4] = text[1].mid(p + 5, 1);
                                after[5] = text[1].mid(p + 6, 1);
                            }
                        }
                    }
                } else {
                    if (PRIME(p + 3)) {
                        if (PRIME(p + 5)) {
                            if (PRIME(p + 7)) {
                                after[0] = text[1].mid(p + 1, 1);
                                after[1] = text[1].mid(p + 2, 1);
                                after[2] = text[1].mid(p + 3, 1);
                                after[3] = text[1].mid(p + 4, 1);
                                after[4] = text[1].mid(p + 5, 1);
                                after[5] = text[1].mid(p + 6, 1);
                                after[6] = text[1].mid(p + 7, 1);
                            } else {
                                after[0] = text[1].mid(p + 1, 1);
                                after[1] = text[1].mid(p + 2, 1);
                                after[2] = text[1].mid(p + 3, 1);
                                after[3] = text[1].mid(p + 4, 1);
                                after[4] = text[1].mid(p + 5, 1);
                                after[5] = text[1].mid(p + 6, 1);
                            }
                        } else {
                            if (PRIME(p + 6)) {
                                after[0] = text[1].mid(p + 1, 1);
                                after[1] = text[1].mid(p + 2, 1);
                                after[2] = text[1].mid(p + 3, 1);
                                after[3] = text[1].mid(p + 4, 1);
                                after[4] = text[1].mid(p + 5, 1);
                                after[5] = text[1].mid(p + 6, 1);
                            } else {
                                after[0] = text[1].mid(p + 1, 1);
                                after[1] = text[1].mid(p + 2, 1);
                                after[2] = text[1].mid(p + 3, 1);
                                after[3] = text[1].mid(p + 4, 1);
                                after[4] = text[1].mid(p + 5, 1);
                            }
                        }
                    } else {
                        if (PRIME(p + 4)) {
                            if (PRIME(p + 6)) {
                                after[0] = text[1].mid(p + 1, 1);
                                after[1] = text[1].mid(p + 2, 1);
                                after[2] = text[1].mid(p + 3, 1);
                                after[3] = text[1].mid(p + 4, 1);
                                after[4] = text[1].mid(p + 5, 1);
                                after[5] = text[1].mid(p + 6, 1);
                            } else {
                                after[0] = text[1].mid(p + 1, 1);
                                after[1] = text[1].mid(p + 2, 1);
                                after[2] = text[1].mid(p + 3, 1);
                                after[3] = text[1].mid(p + 4, 1);
                                after[4] = text[1].mid(p + 5, 1);
                            }
                        } else {
                            if (PRIME(p + 5)) {
                                after[0] = text[1].mid(p + 1, 1);
                                after[1] = text[1].mid(p + 2, 1);
                                after[2] = text[1].mid(p + 3, 1);
                                after[3] = text[1].mid(p + 4, 1);
                                after[4] = text[1].mid(p + 5, 1);
                            } else {
                                after[0] = text[1].mid(p + 1, 1);
                                after[1] = text[1].mid(p + 2, 1);
                                after[2] = text[1].mid(p + 3, 1);
                                after[3] = text[1].mid(p + 4, 1);
                            }
                        }
                    }
                }
                if (LETTER(after[0])) {
                    if (IS(text[1].mid(at - 2, 6), "正方形") || IS(text[1].mid(at - 2, 6), "长方形") ||
                        IS(text[1].mid(at - 2, 6), "四边形"))
                        kinds[0] = text[1].mid(at - 2, 6);
                    else if (IS(text[1].mid(at, 4), "菱形") || IS(text[1].mid(at, 4), "梯形"))
                        kinds[0] = text[1].mid(at, 4);
                    else if (IS(text[1].mid(at, 2), "□"))
                        kinds[0] = text[1].mid(at, 2);
                }
            } else if (IS(text[1].mid(at, 2), "线") || IS(text[1].mid(at, 2), "∠") || IS(text[1].mid(at, 2), "角") ||
                       IS(text[1].mid(at, 2), "△") || IS(text[1].mid(at, 2), "∽") || IS(text[1].mid(at, 2), "≌") ||
                       IS(text[1].mid(at, 2), "圆")) {
                int skip;
                int start;
#ifndef __mips__
                start = 0;             // RE: unset in the vendor's when skip is 2, and then without effect
#endif
                if (IS(text[1].mid(at - 2, 6), "三角形") || IS(text[1].mid(at, 2), "∽") ||
                    IS(text[1].mid(at, 2), "≌") || IS(text[1].mid(at, 4), "线段")) {
                    skip = 2;
                } else {
                    skip = 0;
                    start = at;
                }
                if (IS(text[1].mid(at, 2), "∽") || IS(text[1].mid(at, 2), "≌")) {
                    if (PRIME(at - 1)) {
                        if (PRIME(at - 3)) {
                            if (PRIME(at - 5)) {
                                before[0] = text[1].mid(at - 6, 1);
                                before[1] = text[1].mid(at - 5, 1);
                                before[2] = text[1].mid(at - 4, 1);
                                before[3] = text[1].mid(at - 3, 1);
                                before[4] = text[1].mid(at - 2, 1);
                                before[5] = text[1].mid(at - 1, 1);
                            } else {
                                before[0] = "";
                                before[1] = text[1].mid(at - 5, 1);
                                before[2] = text[1].mid(at - 4, 1);
                                before[3] = text[1].mid(at - 3, 1);
                                before[4] = text[1].mid(at - 2, 1);
                                before[5] = text[1].mid(at - 1, 1);
                            }
                        } else {
                            if (PRIME(at - 4)) {
                                before[0] = "";
                                before[1] = text[1].mid(at - 5, 1);
                                before[2] = text[1].mid(at - 4, 1);
                                before[3] = text[1].mid(at - 3, 1);
                                before[4] = text[1].mid(at - 2, 1);
                                before[5] = text[1].mid(at - 1, 1);
                            } else {
                                if (LETTER_z(text[1].mid(at - 4, 1))) {
                                    before[0] = "";
                                    before[1] = "";
                                    before[2] = text[1].mid(at - 4, 1);
                                    before[3] = text[1].mid(at - 3, 1);
                                    before[4] = text[1].mid(at - 2, 1);
                                    before[5] = text[1].mid(at - 1, 1);
                                } else {
                                    before[0] = "";
                                    before[1] = "";
                                    before[2] = "";
                                    before[3] = "";
                                    before[4] = text[1].mid(at - 2, 1);
                                    before[5] = text[1].mid(at - 1, 1);
                                }
                            }
                        }
                    } else {
                        if (PRIME(at - 2)) {
                            if (PRIME(at - 4)) {
                                before[0] = "";
                                before[1] = text[1].mid(at - 5, 1);
                                before[2] = text[1].mid(at - 4, 1);
                                before[3] = text[1].mid(at - 3, 1);
                                before[4] = text[1].mid(at - 2, 1);
                                before[5] = text[1].mid(at - 1, 1);
                            } else {
                                before[0] = "";
                                before[1] = "";
                                before[2] = text[1].mid(at - 4, 1);
                                before[3] = text[1].mid(at - 3, 1);
                                before[4] = text[1].mid(at - 2, 1);
                                before[5] = text[1].mid(at - 1, 1);
                            }
                        } else {
                            if (PRIME(at - 3)) {
                                before[0] = "";
                                before[1] = "";
                                before[2] = text[1].mid(at - 4, 1);
                                before[3] = text[1].mid(at - 3, 1);
                                before[4] = text[1].mid(at - 2, 1);
                                before[5] = text[1].mid(at - 1, 1);
                            } else {
                                before[0] = "";
                                before[1] = "";
                                before[2] = "";
                                before[3] = text[1].mid(at - 3, 1);
                                before[4] = text[1].mid(at - 2, 1);
                                before[5] = text[1].mid(at - 1, 1);
                                if (LETTER_z(before[4])) {
                                    before[0] = "";
                                    before[1] = "";
                                    before[2] = "";
                                    before[3] = text[1].mid(at - 3, 1);
                                    before[4] = text[1].mid(at - 2, 1);
                                    before[5] = text[1].mid(at - 1, 1);
                                } else {
                                    before[0] = "";
                                    before[1] = "";
                                    before[2] = "";
                                    before[3] = "";
                                    before[4] = "";
                                    before[5] = text[1].mid(at - 1, 1);
                                }
                            }
                        }
                    }
                }
                if ((text[1].mid(start, 9).find("∽") == -1 && text[1].mid(start - 4, 4).find("∽") == -1
                     && text[1].mid(start, 9).find("≌") == -1 && text[1].mid(start - 4, 4).find("≌") == -1) || skip != 0) {
                    int p = skip + at;
                    if (PRIME(p + 3)) {
                        if (PRIME(p + 5)) {
                            if (PRIME(p + 7)) {
                                after[0] = text[1].mid(p + 2, 1);
                                after[1] = text[1].mid(p + 3, 1);
                                after[2] = text[1].mid(p + 4, 1);
                                after[3] = text[1].mid(p + 5, 1);
                                after[4] = text[1].mid(p + 6, 1);
                                after[5] = text[1].mid(p + 7, 1);
                            } else {
                                after[0] = text[1].mid(p + 2, 1);
                                after[1] = text[1].mid(p + 3, 1);
                                after[2] = text[1].mid(p + 4, 1);
                                after[3] = text[1].mid(p + 5, 1);
                                after[4] = text[1].mid(p + 6, 1);
                                after[5] = "";
                            }
                        } else {
                            if (PRIME(p + 6)) {
                                after[0] = text[1].mid(p + 2, 1);
                                after[1] = text[1].mid(p + 3, 1);
                                after[2] = text[1].mid(p + 4, 1);
                                after[3] = text[1].mid(p + 5, 1);
                                after[4] = text[1].mid(p + 6, 1);
                                after[5] = "";
                            } else {
                                if (LETTER_z(text[1].mid(p + 4, 1))) {
                                    after[0] = text[1].mid(p + 2, 1);
                                    after[1] = text[1].mid(p + 3, 1);
                                    after[2] = text[1].mid(p + 4, 1);
                                    after[3] = text[1].mid(p + 5, 1);
                                    after[4] = "";
                                    after[5] = "";
                                } else {
                                    after[0] = text[1].mid(p + 2, 1);
                                    after[1] = text[1].mid(p + 3, 1);
                                    after[2] = "";
                                    after[3] = "";
                                    after[4] = "";
                                    after[5] = "";
                                }
                            }
                        }
                    } else {
                        if (PRIME(p + 4)) {
                            if (PRIME(p + 6)) {
                                after[0] = text[1].mid(p + 2, 1);
                                after[1] = text[1].mid(p + 3, 1);
                                after[2] = text[1].mid(p + 4, 1);
                                after[3] = text[1].mid(p + 5, 1);
                                after[4] = text[1].mid(p + 6, 1);
                                after[5] = "";
                            } else {
                                after[0] = text[1].mid(p + 2, 1);
                                after[1] = text[1].mid(p + 3, 1);
                                after[2] = text[1].mid(p + 4, 1);
                                after[3] = text[1].mid(p + 5, 1);
                                after[4] = "";
                                after[5] = "";
                            }
                        } else {
                            if (PRIME(p + 5)) {
                                after[0] = text[1].mid(p + 2, 1);
                                after[1] = text[1].mid(p + 3, 1);
                                after[2] = text[1].mid(p + 4, 1);
                                after[3] = text[1].mid(p + 5, 1);
                                after[4] = "";
                                after[5] = "";
                            } else {
                                after[0] = text[1].mid(p + 2, 1);
                                after[1] = text[1].mid(p + 3, 1);
                                after[2] = text[1].mid(p + 4, 1);
                                after[3] = "";
                                after[4] = "";
                                after[5] = "";
                                if (LETTER_z(after[1])) {
                                    after[0] = text[1].mid(p + 2, 1);
                                    after[1] = text[1].mid(p + 3, 1);
                                    after[2] = text[1].mid(p + 4, 1);
                                    after[3] = "";
                                    after[4] = "";
                                    after[5] = "";
                                } else {
                                    after[0] = text[1].mid(p + 2, 1);
                                    after[1] = "";
                                    after[2] = "";
                                    after[3] = "";
                                    after[4] = "";
                                    after[5] = "";
                                }
                            }
                        }
                    }
                    if (LETTER_z(after[0])) {
                        if (IS(text[1].mid(at, 2), "∠") || (IS(text[1].mid(at, 2), "角")
                                && qstrcmp(text[1].mid(at - 2, 6), "三角形") != 0)) {
                            kinds[0] = "角";
                        } else if (IS(text[1].mid(at, 2), "△") || IS(text[1].mid(at - 2, 6), "三角形")) {
                            kinds[0] = "三角形";
                        } else if (IS(text[1].mid(at, 2), "∽") || IS(text[1].mid(at, 2), "≌")) {
                            kind2 = "三角形";
                            kind4 = "三角形";
                            kinds[0] = text[1].mid(at, 2);
                        } else if (IS(text[1].mid(at, 2), "圆")) {
                            kinds[0] = "圆";
                        } else if (IS(text[1].mid(at, 4), "线段")) {
                            kinds[0] = "线段";
                        } else if (IS(text[1].mid(at, 2), "线")) {
                            kinds[0] = "线";
                        }
                    }
                }
            } else if (IS(text[1].mid(at, 2), "边") || IS(text[1].mid(at, 2), "弦") || IS(text[1].mid(at, 2), "高") ||
                       IS(text[1].mid(at, 2), "∥") || IS(text[1].mid(at, 2), "⊥") || IS(text[1].mid(at, 2), "径") ||
                       IS(text[1].mid(at, 2), "连") || IS(text[1].mid(at, 2), "延")) {
                int skip;
#ifndef __mips__
                skip = 0;              // RE: the vendor leaves it unset when no test below is true
#endif
                if ((IS(text[1].mid(at, 2), "连") && qstrcmp(text[1].mid(at, 4), "连接") != 0
                     && qstrcmp(text[1].mid(at, 4), "连结") != 0)
                    || (IS(text[1].mid(at, 2), "延") && qstrcmp(text[1].mid(at, 4), "延长") != 0)
                    || IS(text[1].mid(at, 2), "边") || IS(text[1].mid(at, 2), "径") || IS(text[1].mid(at, 2), "弦") ||
                       IS(text[1].mid(at, 2), "高") || IS(text[1].mid(at, 2), "∥") || IS(text[1].mid(at, 2), "⊥"))
                    skip = -2;
                else if (IS(text[1].mid(at, 4), "连接") || IS(text[1].mid(at, 4), "连结") ||
                         IS(text[1].mid(at, 4), "线段") || IS(text[1].mid(at, 4), "延长"))
                    skip = 0;
                if (IS(text[1].mid(at, 2), "∥") || IS(text[1].mid(at, 2), "⊥")) {
                    if (PRIME(at - 3)) {
                        if (PRIME(at - 1)) {
                            before[0] = text[1].mid(at - 4, 1);
                            before[1] = text[1].mid(at - 3, 1);
                            before[2] = text[1].mid(at - 2, 1);
                            before[3] = text[1].mid(at - 1, 1);
                        } else {
                            before[0] = "";
                            before[1] = text[1].mid(at - 3, 1);
                            before[2] = text[1].mid(at - 2, 1);
                            before[3] = text[1].mid(at - 1, 1);
                        }
                    } else {
                        if (PRIME(at - 1)) {
                            before[0] = "";
                            before[1] = text[1].mid(at - 3, 1);
                            before[2] = text[1].mid(at - 2, 1);
                            before[3] = text[1].mid(at - 1, 1);
                        } else {
                            before[0] = "";
                            before[1] = text[1].mid(at - 3, 1);
                            before[2] = text[1].mid(at - 2, 1);
                            before[3] = text[1].mid(at - 1, 1);
                        }
                    }
                }
                int p = skip + at;
                if (PRIME(p + 5)) {
                    if (PRIME(p + 7)) {
                        after[0] = text[1].mid(p + 4, 1);
                        after[1] = text[1].mid(p + 5, 1);
                        after[2] = text[1].mid(p + 6, 1);
                        after[3] = text[1].mid(p + 7, 1);
                    } else {
                        after[0] = text[1].mid(p + 4, 1);
                        after[1] = text[1].mid(p + 5, 1);
                        after[2] = text[1].mid(p + 6, 1);
                        after[3] = "";
                    }
                } else {
                    if (PRIME(p + 6)) {
                        after[0] = text[1].mid(p + 4, 1);
                        after[1] = text[1].mid(p + 5, 1);
                        after[2] = text[1].mid(p + 6, 1);
                        after[3] = "";
                    } else {
                        after[0] = text[1].mid(p + 4, 1);
                        after[1] = text[1].mid(p + 5, 1);
                        after[2] = "";
                        after[3] = "";
                    }
                }
                if (LETTER_z(after[0])) {
                    if (skip == 0)
                        kinds[0] = text[1].mid(at, 4);
                    else if (skip == -2)
                        kinds[0] = text[1].mid(at, 2);
                }
            } else if (IS(text[1].mid(at, 1), "=") || IS(text[1].mid(at, 1), "+") || IS(text[1].mid(at, 1), "-") ||
                       IS(text[1].mid(at, 1), ":") || IS(text[1].mid(at, 1), "*") || IS(text[1].mid(at, 1), "~") ||
                       IS(text[1].mid(at, 2), "×") || IS(text[1].mid(at, 2), "÷") || IS(text[1].mid(at, 2), "·") ||
                       IS(text[1].mid(at, 2), "≤") || IS(text[1].mid(at, 2), "≥") || IS(text[1].mid(at, 2), "≠") ||
                       IS(text[1].mid(at, 4), "&lt;") || IS(text[1].mid(at, 4), "&gt;")) {
                if (qstrcmp(text[1].mid(at - 3, 2), "∠") != 0 && qstrcmp(text[1].mid(at - 5, 2), "∠") != 0
                    && qstrcmp(text[1].mid(at - 6, 2), "∠") != 0 && qstrcmp(text[1].mid(at - 7, 2), "∠") != 0
                    && qstrcmp(text[1].mid(at - 8, 2), "∠") != 0) {
                    if (PRIME(at - 1)) {
                        if (PRIME(at - 3)) {
                            before[0] = text[1].mid(at - 4, 1);
                            before[1] = text[1].mid(at - 3, 1);
                            before[2] = text[1].mid(at - 2, 1);
                            before[3] = text[1].mid(at - 1, 1);
                        } else {
                            before[0] = "";
                            before[1] = text[1].mid(at - 3, 1);
                            before[2] = text[1].mid(at - 2, 1);
                            before[3] = text[1].mid(at - 1, 1);
                        }
                    } else {
                        if (PRIME(at - 2)) {
                            before[0] = "";
                            before[1] = text[1].mid(at - 3, 1);
                            before[2] = text[1].mid(at - 2, 1);
                            before[3] = text[1].mid(at - 1, 1);
                        } else {
                            before[0] = "";
                            before[1] = "";
                            before[2] = text[1].mid(at - 2, 1);
                            before[3] = text[1].mid(at - 1, 1);
                        }
                    }
                }
                int skip;
#ifndef __mips__
                skip = 0;              // RE: the vendor leaves it unset when no test below is true
#endif
                if (IS(text[1].mid(at, 1), "=") || IS(text[1].mid(at, 1), "+") || IS(text[1].mid(at, 1), "-") ||
                    IS(text[1].mid(at, 1), ":") || IS(text[1].mid(at, 1), "*") || IS(text[1].mid(at, 1), "~"))
                    skip = 0;
                else if (IS(text[1].mid(at, 2), "×") || IS(text[1].mid(at, 2), "÷") ||
                         IS(text[1].mid(at, 2), "·") || IS(text[1].mid(at, 2), "≤") ||
                         IS(text[1].mid(at, 2), "≥") || IS(text[1].mid(at, 2), "≠"))
                    skip = 1;
                else if (IS(text[1].mid(at, 4), "&lt;") || IS(text[1].mid(at, 4), "&gt;"))
                    skip = 3;
                int p = skip + at;
                if (text[1].mid(p + 1, 2).find("∠") != 0 && text[1].mid(p + 2, 2).find("∠") != 0
                    && text[1].mid(p + 3, 2).find("∠") != 0) {
                    if (LETTER2(text[1].mid(p + 1, 1))) {
                        if (PRIME(p + 2)) {
                            if (PRIME(p + 4)) {
                                after[0] = text[1].mid(p + 1, 1);
                                after[1] = text[1].mid(p + 2, 1);
                                after[2] = text[1].mid(p + 3, 1);
                                after[3] = text[1].mid(p + 4, 1);
                            } else {
                                after[0] = text[1].mid(p + 1, 1);
                                after[1] = text[1].mid(p + 2, 1);
                                after[2] = text[1].mid(p + 3, 1);
                                after[3] = "";
                            }
                        } else {
                            if (PRIME(p + 3)) {
                                after[0] = text[1].mid(p + 1, 1);
                                after[1] = text[1].mid(p + 2, 1);
                                after[2] = text[1].mid(p + 3, 1);
                                after[3] = "";
                            } else {
                                after[0] = text[1].mid(p + 1, 1);
                                after[1] = text[1].mid(p + 2, 1);
                                after[2] = "";
                                after[3] = "";
                            }
                        }
                    } else if (DIGIT(text[1].mid(p + 1, 1)) && (LETTER2(text[1].mid(p + 2, 1)))) {
                        if (PRIME(p + 3)) {
                            if (PRIME(p + 5)) {
                                after[0] = text[1].mid(p + 2, 1);
                                after[1] = text[1].mid(p + 3, 1);
                                after[2] = text[1].mid(p + 4, 1);
                                after[3] = text[1].mid(p + 5, 1);
                            } else {
                                after[0] = text[1].mid(p + 2, 1);
                                after[1] = text[1].mid(p + 3, 1);
                                after[2] = text[1].mid(p + 4, 1);
                                after[3] = "";
                            }
                        } else {
                            if (PRIME(p + 4)) {
                                after[0] = text[1].mid(p + 2, 1);
                                after[1] = text[1].mid(p + 3, 1);
                                after[2] = text[1].mid(p + 4, 1);
                                after[3] = "";
                            } else {
                                after[0] = text[1].mid(p + 2, 1);
                                after[1] = text[1].mid(p + 3, 1);
                                after[2] = "";
                                after[3] = "";
                            }
                        }
                    } else if (DIGIT(text[1].mid(p + 1, 1)) && DIGIT(text[1].mid(p + 2, 1))
                               && (LETTER2(text[1].mid(p + 3, 1)))) {
                        if (PRIME(p + 4)) {
                            if (PRIME(p + 6)) {
                                after[0] = text[1].mid(p + 3, 1);
                                after[1] = text[1].mid(p + 4, 1);
                                after[2] = text[1].mid(p + 5, 1);
                                after[3] = text[1].mid(p + 6, 1);
                            } else {
                                after[0] = text[1].mid(p + 3, 1);
                                after[1] = text[1].mid(p + 4, 1);
                                after[2] = text[1].mid(p + 5, 1);
                                after[3] = "";
                            }
                        } else {
                            if (PRIME(p + 5)) {
                                after[0] = text[1].mid(p + 3, 1);
                                after[1] = text[1].mid(p + 4, 1);
                                after[2] = text[1].mid(p + 5, 1);
                                after[3] = "";
                            } else {
                                after[0] = text[1].mid(p + 3, 1);
                                after[1] = text[1].mid(p + 4, 1);
                                after[2] = "";
                                after[3] = "";
                            }
                        }
                    }
                }
                if (LETTER_z(after[0])) {
                    if (IS(text[1].mid(at, 4), "&lt;") || IS(text[1].mid(at, 4), "&gt;"))
                        kinds[0] = text[1].mid(at, 4);
                    // RE: vendor: "≠" is missing here, half of the sign is taken
                    else if (IS(text[1].mid(at, 2), "×") || IS(text[1].mid(at, 2), "÷") ||
                             IS(text[1].mid(at, 2), "·") || IS(text[1].mid(at, 2), "≤") ||
                             IS(text[1].mid(at, 2), "≥"))
                        kinds[0] = text[1].mid(at, 2);
                    else
                        kinds[0] = text[1].mid(at, 1);
                }
            }
            QString points("");
            QString points2("");
            for (int i = 0; i < 8; i++) {
                if (LETTER2(before[i]) || IS(before[i], "'") || IS(before[i], "\""))
                    points = points + before[i];
            }
            for (int i = 0; i < 8; i++) {
                if (LETTER2(after[i]) || IS(after[i], "'") || IS(after[i], "\""))
                    points2 = points2 + after[i];
            }
#ifdef __mips__
            if (kinds[0] != "") {
#else
            if (kinds[0] != "" && count < 30) {         // Vendor bug: not tested
#endif
                result.s2[count] = kind2;
                result.s3[count] = points;
                result.s1[count] = kinds[0];
                result.s4[count] = kind4;
                result.s5[count] = points2;
                if (IS(result.s1[count], "点") || IS(result.s1[count], "圆心") || IS(result.s1[count], "圆")) {
                    result.a[count] = 0;
                    result.b[count] = 0;
                } else if (IS(result.s1[count], "线段") || IS(result.s1[count], "连接") || IS(result.s1[count], "连结") ||
                           IS(result.s1[count], "延长") || IS(result.s1[count], "弦") || IS(result.s1[count], "高") ||
                           IS(result.s1[count], "线") || IS(result.s1[count], "边") || IS(result.s1[count], "径")) {
                    result.a[count] = 1;
                    result.b[count] = 0;
                } else if (IS(result.s1[count], "⊥") || IS(result.s1[count], "∥") || IS(result.s1[count], "=") ||
                           IS(result.s1[count], "+") || IS(result.s1[count], "-") || IS(result.s1[count], ":") ||
                           IS(result.s1[count], "×") || IS(result.s1[count], "÷") || IS(result.s1[count], "*") ||
                           IS(result.s1[count], "~") || IS(result.s1[count], "·") || IS(result.s1[count], "≤") ||
                           IS(result.s1[count], "≥") || IS(result.s1[count], "&gt;") ||
                           IS(result.s1[count], "&lt;") || IS(result.s1[count], "∠") || IS(result.s1[count], "角")) {
                    result.a[count] = 2;
                    result.b[count] = 0;
                } else if (IS(result.s1[count], "△") || IS(result.s1[count], "三角形")) {
                    result.a[count] = 3;
                    result.b[count] = 1;
                } else if (IS(result.s1[count], "四边形") || IS(result.s1[count], "正方形") ||
                           IS(result.s1[count], "长方形") || IS(result.s1[count], "菱形") ||
                           IS(result.s1[count], "梯形")) {
                    result.a[count] = 4;
                    result.b[count] = 1;
                } else if (IS(result.s1[count], "∽") || IS(result.s1[count], "≌")) {
                    result.a[count] = 6;
                    result.b[count] = 2;
                }
                count++;
            }
            str = str.remove(0, pos + 1);
            at++;
        }
        for (int i = 0; i < 36; i++) {
            found[i] = str.find(s_words[i]);
            if (found[0] == -1)
                first = 1000;
            else
                first = found[0];
        }
        for (int i = 1; i < 36; i++) {
            if (found[i] != -1 && found[i] < first)
                first = found[i];
        }
        if (first == 1000)
            pos = -1;
        else
            pos = first;
    }
    result.count = count;
    return result;
}
