// WSTextBrowser: the rich-text view of the result windows. On top of NK2QTextBrowser it
// selects the word under a tap (emitting clickedTextSelected() for it, or linkClicked()
// for a link), finds text, and extracts the plain text of a page (for the TTS and the
// bookmarks). Function names are the vendor's (dynamic symbols); member names, parameter
// names and getPageText() (no symbol: never called) are ours.

#ifndef WSTEXTBROWSER_H
#define WSTEXTBROWSER_H

#include "nk2qtextbrowser.h"
#include "qrichtext_p.h"

class WSTextBrowser : public NK2QTextBrowser
{
    Q_OBJECT
public:
    WSTextBrowser(QWidget *parent = 0, const char *name = 0);
    ~WSTextBrowser();

    // Character classes of a GBK double-byte character.
    static bool IsChineseComma(const unsigned char *gbk);
    static int IsChineseOtherSymbol(const unsigned char *gbk);    // -1: yes
    static bool IsChineseAlpha(const unsigned char *gbk);
    static bool IsChineseNumeral(const unsigned char *gbk);
    // A Chinese character that can be part of a word (not punctuation, letters, digits).
    static bool IsChinese(const QChar *c);

    void resetHighlightedText();
    // Selects the next match of str after pos; FALSE: not found.
    bool findString(const QtTriple &pos, const QString &str);
    bool findNextString(const QString &str);
    bool findFirstString(const QString &str);

    // The plain text between two positions, laid out like selectedText(). atEnd: set when
    // the text ends before end.
    QString getMidText(const QtTriple &start, const QtTriple &end, bool *atEnd);
    // The first non-empty line of the visible page.
    QString getFirstLineOfCurPage();
    // The text of the visible page; getNextPageText() then returns the following pages.
    QString getCurPageText();
    QString getNextPageText();
    // The text of page page (height() pixels each).
    QString getPageText(int page);

signals:
    void linkClicked(const QString &link);
    void clickedTextSelected(const QString &text, const QRect &rect, const QPoint &pos,
                             bool pressed);

protected:
    void viewportMousePressEvent(QMouseEvent *e);
    void viewportMouseReleaseEvent(QMouseEvent *e);
    void viewportMouseMoveEvent(QMouseEvent *e);
    void keyPressEvent(QKeyEvent *e);

private slots:
    void procHighlighted(const QString &link);

private:
    QString m_highlighted;      // the link under the pen (highlighted())
    QtTriple m_findPos;         // the end of the last match
    bool m_noMove;              // pressed and not moved since
    int m_pageX;                // the bottom right corner of the last page extracted
    int m_pageY;
    bool m_pressed;
};

#endif
