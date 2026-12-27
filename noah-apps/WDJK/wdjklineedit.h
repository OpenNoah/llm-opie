// The input line of the keyword: takes letters, digits, blanks and Chinese characters.

#ifndef WDJKLINEEDIT_H
#define WDJKLINEEDIT_H

#include <qlineedit.h>

class WDJKLineEdit : public QLineEdit
{
    Q_OBJECT
public:
    WDJKLineEdit(QWidget *parent = 0, const char *name = 0);
    ~WDJKLineEdit();
    char *getText();                    // new[] in the local code, 0 when empty
signals:
    void pressed();
    void clickKeyEscape();
    void clickLineEdit();
protected:
    void keyPressEvent(QKeyEvent *e);
    void mouseReleaseEvent(QMouseEvent *e);
    void paintEvent(QPaintEvent *e);
private:
    static bool IsChinese(const QChar *ch);
    static bool IsChineseComma(const unsigned char *s);
    static int  IsChineseOtherSymbol(const unsigned char *s);
    static bool IsChineseAlpha(const unsigned char *s);
    static bool IsChineseNumeral(const unsigned char *s);
};

#endif // WDJKLINEEDIT_H
