// Signs of the text and their names in MathML; wide and narrow letters (libAskEdit.so).
#include "replaces.h"

#include <qregexp.h>

const QString Replaces::table[74][2] = {
    { QString(QChar(0x03bb)), "&lambda;" },
    { QString(QChar(0x03bc)), "&mu;" },
    { QString(QChar(0x03bd)), "&nu;" },
    { QString(QChar(0x03be)), "&xi;" },
    { QString(QChar(0x03bf)), "&omicron;" },
    { QString(QChar(0x03c0)), "&pi;" },
    { QString(QChar(0x03c1)), "&rho;" },
    { QString(QChar(0x03c4)), "&tau;" },
    { QString(QChar(0x03c5)), "&upsilon;" },
    { QString(QChar(0x03c6)), "&phi;" },
    { QString(QChar(0x03c7)), "&chi;" },
    { QString(QChar(0x03c8)), "&psi;" },
    { QString(QChar(0x03c9)), "&omega;" },
    { QString(QChar(0x0393)), "&Gamma;" },
    { QString(QChar(0x0394)), "&Delta;" },
    { QString(QChar(0x0398)), "&Theta;" },
    { QString(QChar(0x039b)), "&Lambda;" },
    { QString(QChar(0x039e)), "&Xi;" },
    { QString(QChar(0x03a0)), "&Pi;" },
    { QString(QChar(0x03a3)), "&Sigma;" },
    { QString(QChar(0x2211)), "&sum;" },
    { QString(QChar(0x03a5)), "&Upsilon;" },
    { QString(QChar(0x03a6)), "&Phi;" },
    { QString(QChar(0x03a8)), "&Psi;" },
    { QString(QChar(0x03a9)), "&Omega;" },
    { QString(QChar(0x03b1)), "&alpha;" },
    { QString(QChar(0x03b2)), "&beta;" },
    { QString(QChar(0x03b3)), "&gamma;" },
    { QString(QChar(0x03b4)), "&delta;" },
    { QString(QChar(0x03b5)), "&epsilon;" },
    { QString(QChar(0x03b6)), "&zeta;" },
    { QString(QChar(0x03b7)), "&eta;" },
    { QString(QChar(0x03b8)), "&theta;" },
    { QString(QChar(0x03b9)), "&iota;" },
    { QString(QChar(0x03ba)), "&kappa;" },
    { QString(QChar(0x2229)), "&cap;" },
    { QString(QChar(0x2264)), "&le;" },
    { QString(QChar(0x2265)), "&ge;" },
    { QString(QChar(0xff1e)), "&gt;" },
    { QString(QChar(0xff1c)), "&lt;" },
    { QString(QChar(0x2220)), "&ang;" },
    { QString(QChar(0x221e)), "&infin;" },
    { QString(QChar(0x222e)), "&conint;" },
    { QString(QChar(0x2192)), "&rarr;" },
    { QString(QChar(0x2190)), "&larr;" },
    { QString(QChar(0x2191)), "&uarr;" },
    { QString(QChar(0x2193)), "&darr;" },
    { QString(QChar(0x2198)), "&searr;" },
    { QString(QChar(0x2199)), "&swarr;" },
    { QString(QChar(0x2196)), "&nwarr;" },
    { QString(QChar(0x2197)), "&nearr;" },
    { QString(QChar(0x00d7)), "&times;" },
    { QString(QChar(0x00f7)), "&divide;" },
    { QString(QChar(0x002e)), "&sdot;" },
    { QString(QChar(0x00b1)), "&plusmn;" },
    { QString(QChar(0x2572)), "&setmn;" },
    { QString(QChar(0x2016)), "&par;" },
    { QString(QChar(0x25cb)), "&compfn;" },
    { QString(QChar(0x22a5)), "&perp;" },
    { QString(QChar(0x226e)), "&nlt;" },
    { QString(QChar(0x226f)), "&ngt;" },
    { QString(QChar(0x222a)), "&cup;" },
    { QString(QChar(0x2229)), "&cap;" },
    { QString(QChar(0x2261)), "&equiv;" },
    { QString(QChar(0x2248)), "&ap;" },
    { QString(QChar(0x2260)), "&neq;" },
    { QString(QChar(0x2208)), "&isin;" },
    { QString(QChar(0x222b)), "&int;" },
    { QString(QChar(0x02c9)), "&macr;" },
    { QString(QChar(0x03c6)), "&Phi;" },
    { QString(QChar(0x2228)), "&or;" },
    { QString(QChar(0x2227)), "&and;" },
    { QString(QChar(0x03c3)), "&sigma;" },
    { QString(QChar(0x2312)), "&arc;" },
};

const QString Replaces::asiicTable[80][2] = {
    { QString(QChar(0xff21)), "A" },
    { QString(QChar(0xff41)), "a" },
    { QString(QChar(0xff22)), "B" },
    { QString(QChar(0xff42)), "b" },
    { QString(QChar(0xff23)), "C" },
    { QString(QChar(0xff43)), "c" },
    { QString(QChar(0xff24)), "D" },
    { QString(QChar(0xff44)), "d" },
    { QString(QChar(0xff25)), "E" },
    { QString(QChar(0xff45)), "e" },
    { QString(QChar(0xff26)), "F" },
    { QString(QChar(0xff46)), "f" },
    { QString(QChar(0xff27)), "G" },
    { QString(QChar(0xff47)), "g" },
    { QString(QChar(0xff28)), "H" },
    { QString(QChar(0xff48)), "h" },
    { QString(QChar(0xff29)), "I" },
    { QString(QChar(0xff49)), "i" },
    { QString(QChar(0xff2a)), "J" },
    { QString(QChar(0xff4a)), "j" },
    { QString(QChar(0xff2b)), "K" },
    { QString(QChar(0xff4b)), "k" },
    { QString(QChar(0xff2c)), "L" },
    { QString(QChar(0xff4c)), "l" },
    { QString(QChar(0xff2d)), "M" },
    { QString(QChar(0xff4d)), "m" },
    { QString(QChar(0xff2e)), "N" },
    { QString(QChar(0xff4e)), "n" },
    { QString(QChar(0xff2f)), "O" },
    { QString(QChar(0xff4f)), "o" },
    { QString(QChar(0xff30)), "P" },
    { QString(QChar(0xff50)), "p" },
    { QString(QChar(0xff31)), "Q" },
    { QString(QChar(0xff51)), "q" },
    { QString(QChar(0xff32)), "R" },
    { QString(QChar(0xff52)), "r" },
    { QString(QChar(0xff33)), "S" },
    { QString(QChar(0xff53)), "s" },
    { QString(QChar(0xff34)), "T" },
    { QString(QChar(0xff54)), "t" },
    { QString(QChar(0xff35)), "U" },
    { QString(QChar(0xff55)), "u" },
    { QString(QChar(0xff36)), "V" },
    { QString(QChar(0xff56)), "v" },
    { QString(QChar(0xff37)), "W" },
    { QString(QChar(0xff57)), "w" },
    { QString(QChar(0xff38)), "X" },
    { QString(QChar(0xff58)), "x" },
    { QString(QChar(0xff39)), "Y" },
    { QString(QChar(0xff59)), "y" },
    { QString(QChar(0xff3a)), "Z" },
    { QString(QChar(0xff5a)), "z" },
    { QString(QChar(0xff11)), "1" },
    { QString(QChar(0xff12)), "2" },
    { QString(QChar(0xff13)), "3" },
    { QString(QChar(0xff14)), "4" },
    { QString(QChar(0xff15)), "5" },
    { QString(QChar(0xff16)), "6" },
    { QString(QChar(0xff17)), "7" },
    { QString(QChar(0xff18)), "8" },
    { QString(QChar(0xff19)), "9" },
    { QString(QChar(0xff10)), "0" },
    { QString(QChar(0xff01)), "!" },
    { QString(QChar(0xff20)), "@" },
    { QString(QChar(0xff03)), "#" },
    { QString(QChar(0xffe5)), "$" },
    { QString(QChar(0xff05)), "%" },
    { QString(QChar(0xff06)), "&" },
    { QString(QChar(0xff08)), "(" },
    { QString(QChar(0xff09)), ")" },
    { QString(QChar(0xff0d)), "-" },
    { QString(QChar(0xff0b)), "+" },
    { QString(QChar(0xff1d)), "=" },
    { QString(QChar(0xff5c)), "|" },
    { QString(QChar(0xff0c)), "," },
    { QString(QChar(0xff1f)), "?" },
    { QString(QChar(0xff1a)), ":" },
    { QString(QChar(0xff1b)), ";" },
    { QString(QChar(0xff5b)), "{" },
    { QString(QChar(0xff5d)), "}" },
};


QString Replaces::replaces(QString s)
{
    for (int i = 0; i < 74; i++) {
        if (table[i][0] == "=")
            continue;
        if (table[i][0] == ".")
            s = s.replace(QRegExp("\\."), table[i][1]);
        else
            s = s.replace(QRegExp(QString(table[i][0].local8Bit())), table[i][1]);
    }
    return s;
}

QString Replaces::unreplaces(QString s)
{
    for (int i = 0; i < 74; i++)
        s = s.replace(QRegExp(table[i][1]), table[i][0]);
    s = s.replace(QRegExp(QString(QChar(0xff1e))), "&gt;");
    s = s.replace(QRegExp(QString(QChar(0xff1c))), "&lt;");
    return s;
}

QString Replaces::replaceToSBCcase(QString s)
{
    for (int i = 0; i < 80; i++)
        s = s.replace(QRegExp(asiicTable[i][1]), QString(asiicTable[i][0].local8Bit()));
    return s;
}

QString Replaces::replaceToDBCcase(QString s)
{
    for (int i = 0; i < 80; i++)
        s = s.replace(QRegExp(QString(asiicTable[i][0].local8Bit())), asiicTable[i][1]);
    return s;
}
