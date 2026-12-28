// Cuts a text into <mi>, <mn> and <mo>; "#12#" stands for a box and stays as it is (libAskEdit.so).
#include "textparser.h"
#include "mathmltemplets.h"

#include <qregexp.h>

int TextParser::segmentLength = 0;

TextParser::TextParser()
{
}

TextParser::~TextParser()
{
}

signed char TextParser::getFirstType(char c, QString s)
{
    if (c == '#') {
        if (validateID(s))
            return 2;
        return -1;
    }
    if (c >= '0' && c <= '9')
        return 0;
    if ((c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z'))
        return 1;
    return -1;
}

bool TextParser::validateID(const QString &s)
{
    if (!s.isNull() && s.length() >= 3 && s.left(1) == "#") {
        int i = s.right(s.length() - 1).find("#");
        if (i >= 0) {
            int n = s.mid(0, i + 2).contains(QRegExp("#\\d+#"));
            return n > 0;
        }
    }
    return FALSE;
}

QString TextParser::getSegment(signed char type, QString s)
{
    QString seg = "";
    QString pattern = "";
    QString start = "";
    QString end = "";
    switch (type) {
    case 0:
        pattern = "\\d+";
        start = "<mn>";
        end = "</mn>";
        break;
    case 1:
        pattern = "[a-zA-Z]+";
        start = "<mi>";
        end = "</mi>";
        break;
    case 2:
        pattern = "#\\d+#";
        break;
    default:
        start = "<mo>";
        end = "</mo>";
        break;
    }
    if (pattern == "")
        seg = s.left(1);
    else {
        QRegExp r(pattern);
        int len = 0;
        int i = r.match(s, 0, &len);
        if (i >= 0)
            seg = s.mid(i, len);
    }
    segmentLength = seg.length();
    return start + seg + end;
}

QString TextParser::parseText(QString s)
{
    QString r = "";
    if (s.isNull() || s == "") {
        r = MT_TEMPLET;
        segmentLength = 0;
        return r;
    }
    if ((int)s.length() > 0) {
        signed char type = getFirstType(s.at(0).latin1(), s);
        QString seg = getSegment(type, s);
        r += seg;
        s = s.right(s.length() - segmentLength);
        if (s.length() != 0)
            r += parseText(s);
    }
    return r;
}
