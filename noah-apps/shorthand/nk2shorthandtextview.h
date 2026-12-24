#ifndef NK2SHORTHANDTEXTVIEW_H
#define NK2SHORTHANDTEXTVIEW_H

#include <qlist.h>
#include <qpen.h>
#include <qwidget.h>
#include "nk2shorthandinput.h"

class QTimer;

#define HAND_ROWS 7             // of a page
#define HAND_COLS 9

// The text: pages of 7 rows of 9 words.
class NK2ShortHandTextView : public QWidget
{
    Q_OBJECT
public:
    NK2ShortHandTextView(QString &fileName, QWidget *parent = 0, const char *name = 0);
    NK2ShortHandTextView(QWidget *parent = 0, const char *name = 0);
    ~NK2ShortHandTextView();

    void setReadOnly(bool readOnly);
    bool isReadOnly();
    QString getPageInfo();
    char getCurPage() const { return m_curPage; }
    char getPageNum() const { return m_pageNum; }

signals:
    void fileChange();
    void sendRowColSignal(char row, char col);
    void sendPageInfoSignal(char page, char pages);

public slots:
    bool saveFile(QString &fileName);
    void loadFile(QString &fileName);
    void addWord(T_HandFont &font);
    void removeOneWord();
    void curorFlash();
    void DealSpacekey();
    void DealEnterkey();
    void DealUpkey();
    void DealDownkey();
    void DealLeftkey();
    void DealRightkey();
    void DealPageUpkey();
    void DealPageDownkey();
    void DealDeletekey();

protected:
    void paintEvent(QPaintEvent *e);
    void mousePressEvent(QMouseEvent *e);
    void keyPressEvent(QKeyEvent *e);

private:
    void initializeDisplay();
    void initOneWord(T_HandFont *font);
    void handfontCopy(T_HandFont &from, T_HandFont *to);
    void initCurorTable(char row, char col);
    void erasePartTable(char row, char col);
    void drawBackLine();
    void drawOneWord(int x, int y, T_HandFont *font);
    void drawPageWord();
    void drawPartPageWord();
    void eraseCuror();
    int getPageStartPos(int page);
    int getAllPageNum();
    // of a word seen from the cursor: 1 behind it, 2 before it, 0 the same
    int getDirection(int row, int col) const
    {
        if (row > m_curRow)
            return 1;
        if (row < m_curRow)
            return 2;
        if (col > m_curCol)
            return 1;
        if (col < m_curCol)
            return 2;
        return 0;
    }
    void addOnePage();
    void decOnePage();
    void addOneWord(T_HandFont *font);
    void addOneWCurorPos(bool added);
    void decOneWCurorPos(bool removed);
    void addOneLCurorPos();
    void decOneLCurorPos();

    QString m_fileName;
    bool m_curorShown;
    bool m_readOnly;
    char m_curCol;
    char m_curRow;
    char m_curPage;             // from 1
    char m_pageNum;
    int m_pageStart;            // the first word of the page
    int m_curPos;               // words before the cursor
    QColor m_color;
    QPen m_pen;
    QTimer *m_pTimer;
    QList<T_HandFont> m_wordList;
    T_HandFont *m_pWord;
    int m_table[HAND_ROWS][HAND_COLS];      // types of the words on the page, 0: none
};

#endif
