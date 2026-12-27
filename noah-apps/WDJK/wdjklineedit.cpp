#include <qtextcodec.h>
#include <ctype.h>
#include <string.h>
#include "wdjklineedit.h"

WDJKLineEdit::WDJKLineEdit(QWidget *parent, const char *name)
    : QLineEdit(parent, name)
{
    setMaxLength(30);
}

WDJKLineEdit::~WDJKLineEdit()
{
}

void WDJKLineEdit::keyPressEvent(QKeyEvent *e)
{
    int key = e->key();
    QString text = e->text();
    if (key == Key_Return || key == Key_Enter)
        emit pressed();
    else if (key == Key_Escape)
        emit clickKeyEscape();
    else if (key == Key_Backspace)
        backspace();
    else if (key == Key_Delete)
        del();
    else if (text.length() == 0)
        QLineEdit::keyPressEvent(e);
    else if (isalnum(*text.latin1()) || IsChinese(text.unicode()) || text == " ")
        insert(text);
}

void WDJKLineEdit::mouseReleaseEvent(QMouseEvent *e)
{
    emit clickLineEdit();
    QLineEdit::mouseReleaseEvent(e);
}

void WDJKLineEdit::paintEvent(QPaintEvent *e)
{
    QLineEdit::paintEvent(e);
}

char *WDJKLineEdit::getText()
{
    QString str = text().simplifyWhiteSpace().lower();
    if (str == "")
        return 0;
    int len = strlen(str.local8Bit());
    char *buf = new char[len + 1];
    memset(buf, 0, len + 1);
    strcpy(buf, str.local8Bit());
    buf[len] = 0;
    return buf;
}

bool WDJKLineEdit::IsChineseComma(const unsigned char *s)
{
    return s[0] == 0xA3 && s[1] == 0xAC;        // ，
}

// 。．？；］“”（）
static const unsigned short s_otherSymbols[] = {
    0xA1A3, 0xA3AE, 0xA3BF, 0xA3BB, 0xA3DD, 0xA1B0, 0xA1B1, 0xA3A8, 0xA3A9
};

int WDJKLineEdit::IsChineseOtherSymbol(const unsigned char *s)
{
    for (int i = 0; i < 9; i++) {
        if (((s[0] << 8) | s[1]) == s_otherSymbols[i])
            return -1;                          // vendor: -1 for yes
    }
    return 0;
}

bool WDJKLineEdit::IsChineseAlpha(const unsigned char *s)
{
    return s[0] == 0xA3 && ((s[1] >= 0xC1 && s[1] <= 0xDA) || (s[1] >= 0xE1 && s[1] <= 0xFA));
}

bool WDJKLineEdit::IsChineseNumeral(const unsigned char *s)
{
    return s[0] == 0xA3 && s[1] >= 0xB0 && s[1] <= 0xB9;
}

bool WDJKLineEdit::IsChinese(const QChar *c)
{
    QString s(*c);
    char gbk[3] = "";
    strcpy(gbk, QTextCodec::codecForName("gbk")->fromUnicode(s));
    bool ret = false;
    if (!IsChineseComma((const unsigned char *)gbk) &&
        !IsChineseOtherSymbol((const unsigned char *)gbk) &&
        !IsChineseAlpha((const unsigned char *)gbk) &&
        !IsChineseNumeral((const unsigned char *)gbk)) {
        unsigned char b = gbk[0];
        if (b >= 0x81 && b <= 0xA0)
            ret = true;
        else
            ret = b >= 0xAA && b <= 0xFE;
    }
    return ret;
}
