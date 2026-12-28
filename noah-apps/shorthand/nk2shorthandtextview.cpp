#include <qpe/noahrootfs.h>      // NOAH_PATH_C: host builds
#include <qpe/noahfileops.h>     // noahRename: host builds
#include <stdlib.h>
#include "nk2shorthandtextview.h"
#include <iostream>
#include <stdio.h>
#include <sys/vfs.h>
#include <unistd.h>
#include <qfile.h>
#include <qpainter.h>
#include <qtextcodec.h>
#include <qtimer.h>

#define FILE_HEAD "NP1000-速记秘书 version: v0.01  "
#define HEAD_SIZE 32
#ifdef __mips__
#define COMMAND_SIZE 128        // vendor bug: a file name of more than about 50 Chinese characters is longer
#else
#define COMMAND_SIZE 1024
#endif

#define WORD_SIZE 24            // of a word, in dots
#define WORD_STEP 26            // from one word to the next
#define WORD_LEFT 5
#define WORD_TOP  5

enum { HAND_NONE, HAND_WORD, HAND_SPACE, HAND_ENTER };

void NK2ShortHandTextView::eraseCuror()
{
    QPainter painter(this);
    int x = m_curCol * WORD_STEP + 3;
    int y = m_curRow * WORD_STEP + 5;
    painter.fillRect(x, y, 2, WORD_SIZE, QBrush(painter.backgroundColor()));
}

NK2ShortHandTextView::NK2ShortHandTextView(QWidget *parent, const char *name)
    : QWidget(parent, name)
{
    m_fileName = "";
    initializeDisplay();
}

void NK2ShortHandTextView::addOneWord(T_HandFont *font)
{
    emit fileChange();
    m_wordList.insert(m_curPos, font);
    drawPartPageWord();
    addOneWCurorPos(true);
}

NK2ShortHandTextView::~NK2ShortHandTextView()
{
    m_wordList.clear();
    m_pTimer->stop();
    if (m_pTimer)
        delete m_pTimer;
    m_pTimer = 0;
}

void NK2ShortHandTextView::initializeDisplay()
{
    setBackgroundColor(QColor(221, 222, 223));
    setFixedSize(251, 192);
    m_curorShown = false;
    m_readOnly = false;
    m_curCol = 0;
    m_curRow = 0;
    m_curPage = 1;
    m_pageNum = 1;
    m_pageStart = 0;
    m_curPos = 0;
    m_pTimer = new QTimer(this);
    m_pTimer->start(500);
    connect(m_pTimer, SIGNAL( timeout() ), this, SLOT( curorFlash() ));
    m_wordList = QList<T_HandFont>();
    m_pWord = 0;
    initCurorTable(0, 0);
}

void NK2ShortHandTextView::addWord(T_HandFont &font)
{
    m_pWord = new T_HandFont;
    handfontCopy(font, m_pWord);
    addOneWord(m_pWord);
}

bool NK2ShortHandTextView::isReadOnly()
{
    return m_readOnly;
}

void NK2ShortHandTextView::DealLeftkey()
{
    decOneWCurorPos(false);
}

void NK2ShortHandTextView::initOneWord(T_HandFont *font)
{
    font->type = 0;
    font->red = 0;
    font->green = 0;
    font->blue = 0;
    for (int i = 0; i < WORD_SIZE; i++)
        font->data[i] = 0;
}

void NK2ShortHandTextView::handfontCopy(T_HandFont &from, T_HandFont *to)
{
    to->type = from.type;
    to->red = from.red;
    to->green = from.green;
    to->blue = from.blue;
    for (int i = 0; i < WORD_SIZE; i++)
        to->data[i] = from.data[i];
}

// Clears the table from a word to the end of the page.
void NK2ShortHandTextView::initCurorTable(char row, char col)
{
    for (int i = row; i < HAND_ROWS; i++) {
        int j = i > row ? 0 : col;
        for (; j < HAND_COLS; j++)
            m_table[i][j] = HAND_NONE;
    }
}

// Clears the words on the screen from one to the end of the page.
void NK2ShortHandTextView::erasePartTable(char row, char col)
{
    QPainter painter(this);
    for (int i = row; i < HAND_ROWS; i++) {
        int j = i > row ? 0 : col;
        for (; j < HAND_COLS; j++)
            if (m_table[i][j] == HAND_WORD)
                painter.fillRect(j * WORD_STEP + WORD_LEFT, i * WORD_STEP + WORD_TOP, WORD_SIZE, WORD_SIZE,
                                 QBrush(painter.backgroundColor()));
    }
}

void NK2ShortHandTextView::DealRightkey()
{
    addOneWCurorPos(false);
}

void NK2ShortHandTextView::DealPageUpkey()
{
    int page = m_curPage - 1;
    if (page <= 0)
        return;
    int pos = getPageStartPos(page);
    if (pos != -1) {
        m_curPos = m_pageStart = pos;
        m_curPage = page;
        m_curCol = 0;
        m_curRow = 0;
        m_pageNum = getAllPageNum();
        repaint();
    }
    emit sendPageInfoSignal(m_curPage, m_pageNum);
}

void NK2ShortHandTextView::drawPageWord()
{
    initCurorTable(0, 0);
    int pos = m_pageStart;
    if (m_wordList.count() == 0)
        return;
    int col = 0;
    int row = 0;
    for (m_pWord = m_wordList.at(pos); m_pWord; m_pWord = m_wordList.next()) {
        m_table[row][col] = m_pWord->type;
        if (m_pWord->type == HAND_WORD) {
            drawOneWord(col * WORD_STEP + WORD_LEFT, row * WORD_STEP + WORD_TOP, m_pWord);
            col++;
        } else if (m_pWord->type == HAND_SPACE)
            col++;
        else if (m_pWord->type == HAND_ENTER) {
            row++;
            col = 0;
        }
        if (col >= HAND_COLS) {
            row++;
            col = 0;
        }
        if (row >= HAND_ROWS)
            break;
    }
}

void NK2ShortHandTextView::drawPartPageWord()
{
    int col = m_curCol;
    int row = m_curRow;
    erasePartTable(row, col);
    initCurorTable(row, col);
    if (m_curPos >= (int)m_wordList.count())
        return;
    if (m_wordList.count() == 0)
        return;
    for (m_pWord = m_wordList.at(m_curPos); m_pWord; m_pWord = m_wordList.next()) {
        m_table[row][col] = m_pWord->type;
        if (m_pWord->type == HAND_WORD) {
            drawOneWord(col * WORD_STEP + WORD_LEFT, row * WORD_STEP + WORD_TOP, m_pWord);
            col++;
        } else if (m_pWord->type == HAND_SPACE)
            col++;
        else if (m_pWord->type == HAND_ENTER) {
            row++;
            col = 0;
        }
        if (col >= HAND_COLS) {
            row++;
            col = 0;
        }
        if (row >= HAND_ROWS)
            break;
    }
}

// Not used.
QString NK2ShortHandTextView::getPageInfo()
{
    return tr("第") + QString::number(m_curPage) + tr("页,共") + QString::number(m_pageNum) + tr("页");
}

void NK2ShortHandTextView::curorFlash()
{
    QPainter painter(this);
    painter.setPen(black);
    int x = m_curCol * WORD_STEP + 3;
    int y = m_curRow * WORD_STEP + 5;
    m_curorShown = !m_curorShown;
    if (!m_curorShown)
        painter.drawRect(x, y, 2, WORD_SIZE);
    else
        painter.fillRect(x, y, 2, WORD_SIZE, QBrush(painter.backgroundColor()));
}

#ifdef NOAH_HOST_PORT           // the vendor's multiplies in 32 bits: 4 GB free are none
static bool diskIsFull()
{
    struct statfs buf;
    return statfs(NOAH_PATH_C("/mnt/UsrDisk"), &buf) != 0
           || (unsigned long long)buf.f_bsize * buf.f_bavail < 1024 * 1024;
}
#else
unsigned long GetDiskFreeSize(const char *path)
{
    struct statfs buf;
    sync();
    if (statfs(path, &buf) != 0)
        return 0;
    return buf.f_bsize * buf.f_bfree;
}
#endif

void NK2ShortHandTextView::drawBackLine()
{
    QPainter painter(this);
    painter.setPen(QPen(white, 1));
    for (int i = 0; i < HAND_ROWS; i++)
        painter.drawLine(4, i * WORD_STEP + 30, 242, i * WORD_STEP + 30);
}

void NK2ShortHandTextView::drawOneWord(int x, int y, T_HandFont *font)
{
    int red = font->red;
    int green = font->green;
    int blue = font->blue;
    QPainter painter(this);
    static QColor color;
    static QPen pen;
    color.setRgb(red, green, blue);
    pen.setColor(color);
    painter.setPen(pen);
    int px = x;
    int py = y;
    for (int i = 0; i < WORD_SIZE; i++) {
        unsigned int dots = font->data[i];
        int j;
        unsigned int mask = 1;
        for (j = 0; j < WORD_SIZE; j++) {
            if (dots & mask)
                painter.drawPoint(px, py);
            px++;
            mask <<= 1;
        }
        px = x;
        py++;
    }
}

int NK2ShortHandTextView::getAllPageNum()
{
    int col = 0;
    int row = 0;
    int num = 1;
    for (m_pWord = m_wordList.first(); m_pWord; m_pWord = m_wordList.next()) {
        if (row >= HAND_ROWS) {
            num++;
            row = 0;
        }
        if (m_pWord->type == HAND_WORD || m_pWord->type == HAND_SPACE)
            col++;
        else if (m_pWord->type == HAND_ENTER) {
            row++;
            col = 0;
        }
        if (col >= HAND_COLS) {
            row++;
            col = 0;
        }
    }
    return num;
}

void NK2ShortHandTextView::removeOneWord()
{
    char col = m_curCol;
    char row = m_curRow;
    if (col == 0 && row == 0) {
        if (m_curPage == 1)
            return;
        decOnePage();
        row = HAND_ROWS - 1;
        col = HAND_COLS - 1;
        while (m_table[row][col] == HAND_NONE) {
            if (col > 0)
                col--;
            else {
                col = 0;
                break;
            }
        }
        m_curCol = col;
        m_curRow = row;
        emit sendRowColSignal(row, m_curCol);
        m_curPos--;
        if (m_wordList.remove(m_curPos))
            drawPartPageWord();
    } else if (m_wordList.remove(m_curPos - 1)) {
        decOneWCurorPos(true);
        drawPartPageWord();
    }
}

void NK2ShortHandTextView::addOnePage()
{
    m_pageStart = m_curPos;
    m_curPage++;
    m_curCol = 0;
    m_curRow = 0;
    m_pageNum = getAllPageNum();
    if (m_pageNum < m_curPage)
        m_pageNum++;
    repaint();
    emit sendPageInfoSignal(m_curPage, m_pageNum);
}

void NK2ShortHandTextView::decOnePage()
{
    int pos = m_curPos;
    DealPageUpkey();
    m_curPos = pos;
}

void NK2ShortHandTextView::mousePressEvent(QMouseEvent *e)
{
    if (m_readOnly)
        return;
    int col = (e->x() - 4) / WORD_STEP;
    int row = (e->y() - 4) / WORD_STEP;
    if (col < 0 || col >= HAND_COLS || row < 0 || row >= HAND_ROWS)
        return;
    int direction = getDirection(row, col);
    if (direction == 1) {
        while (m_table[row][col] == HAND_NONE) {
            if (col > 0)
                col--;
            else if (row > 0) {
                row--;
                col = HAND_COLS - 1;
            } else {
                col = 0;
                break;
            }
        }
    } else if (direction == 2) {
        for (;;) {
#ifndef __mips__
            // The vendor's program looks at the place before the first one, too.
            if (row == 0 && col < 0) {
                col = 0;
                break;
            }
#endif
            if (m_table[row][col] != HAND_NONE)
                break;
            if (col < 0) {
                col = 0;
                break;
            }
            col--;
        }
    }
    direction = getDirection(row, col);
    eraseCuror();
    if (m_curCol != col || m_curRow != row) {
        if (direction == 1) {
            char c = m_curCol;
            char r = m_curRow;
            int num = 0;
            while (c != col || r != row) {
                if (m_table[r][c] != HAND_NONE)
                    num++;
                if (c < HAND_COLS - 1)
                    c++;
                else {
                    c = 0;
                    r++;
                }
            }
            m_curPos += num;
        } else if (direction == 2) {
            char c = col;
            char r = row;
            int num = 0;
            while (c != m_curCol || r != m_curRow) {
                if (m_table[r][c] != HAND_NONE)
                    num++;
                if (c < HAND_COLS - 1)
                    c++;
                else {
                    c = 0;
                    r++;
                }
            }
            m_curPos -= num;
        }
    }
    m_curCol = col;
    m_curRow = row;
    if (col >= HAND_COLS - 1) {
        if (m_table[row][col] != HAND_NONE) {
            if (++row >= HAND_ROWS) {
                row = m_curRow;
                col = m_curCol;
            } else
                col = 0;
        }
    } else if (m_table[row][col] == HAND_WORD || m_table[row][col] == HAND_SPACE)
        col++;
    else if (m_table[row][col] == HAND_ENTER) {
        if (++row >= HAND_ROWS) {
            row = m_curRow;
            col = m_curCol;
        } else
            col = 0;
    } else {
        row = m_curRow;
        col = m_curCol;
    }
    if (m_curCol != col || m_curRow != row)
        m_curPos++;
    m_curCol = col;
    m_curRow = row;
    emit sendRowColSignal(row, m_curCol);
}

void NK2ShortHandTextView::DealPageDownkey()
{
    int page = m_curPage + 1;
    int pos = getPageStartPos(page);
    if (pos != -1) {
        m_curPos = m_pageStart = pos;
        m_curPage = page;
        m_curCol = 0;
        m_curRow = 0;
        m_pageNum = getAllPageNum();
        repaint();
    }
    emit sendPageInfoSignal(m_curPage, m_pageNum);
}

void NK2ShortHandTextView::decOneWCurorPos(bool removed)
{
    char col = m_curCol;
    char row = m_curRow;
    if (m_curCol > 0)
        col = m_curCol - 1;
    else if (!removed) {
        if (row > 0)
            row--;
        else {
            if (m_curPage == 1)
                return;
            decOnePage();
            row = HAND_ROWS - 1;
        }
        col = HAND_COLS - 1;
        while (m_table[row][col] == HAND_NONE) {
#ifndef __mips__
            // The vendor's program runs on before the table.
            if (row * HAND_COLS + col <= 0)
                break;
#endif
            col--;
        }
    } else {
        if (row > 0)
            row--;
        else {
            if (m_curPage == 1)
                return;
            decOnePage();
            row = HAND_ROWS - 1;
        }
        col = HAND_COLS - 1;
        while (m_table[row][col] == HAND_NONE) {
            if (col > 0)
                col--;
            else {
                col = 0;
                break;
            }
        }
    }
    eraseCuror();
    if (m_curCol != col || m_curRow != row)
        m_curPos--;
    m_curCol = col;
    m_curRow = row;
    emit sendRowColSignal(row, m_curCol);
    if (m_pageNum != getAllPageNum() && (col != 0 || row != 0)) {
        m_pageNum = getAllPageNum();
        emit sendPageInfoSignal(m_curPage, m_pageNum);
    }
}

int NK2ShortHandTextView::getPageStartPos(int page)
{
    if (page <= 1)
        return 0;
    int col = 0;
    int num = 1;
    int row = 0;
    int pos = -1;
    for (m_pWord = m_wordList.first(); m_pWord; m_pWord = m_wordList.next()) {
        if (row >= HAND_ROWS) {
            num++;
            row = 0;
            if (num >= page) {
                pos = m_wordList.at();
                break;
            }
        }
        if (m_pWord->type == HAND_WORD || m_pWord->type == HAND_SPACE)
            col++;
        else if (m_pWord->type == HAND_ENTER) {
            row++;
            col = 0;
        }
        if (col >= HAND_COLS) {
            row++;
            col = 0;
        }
    }
    m_wordList.next();
    return pos;
}

void NK2ShortHandTextView::addOneWCurorPos(bool added)
{
    char col = m_curCol;
    char row = m_curRow;
    bool newPage = false;
    if (col >= HAND_COLS - 1) {
        if (!added && m_table[row][col] == HAND_NONE)
            return;
        row++;
        col = 0;
        if (row >= HAND_ROWS) {
            row = 0;
            newPage = true;
        }
    } else {
        if (m_table[row][col] == HAND_WORD || m_table[row][col] == HAND_SPACE)
            col++;
        else if (m_table[row][col] == HAND_ENTER) {
            row++;
            col = 0;
            if (row >= HAND_ROWS) {
                row = 0;
                newPage = true;
            }
        } else
            return;
    }
    eraseCuror();
    if (m_curCol != col || m_curRow != row)
        m_curPos++;
    m_curCol = col;
    m_curRow = row;
    emit sendRowColSignal(row, m_curCol);
    if (newPage)
        addOnePage();
    else if (m_pageNum != getAllPageNum()) {
        m_pageNum = getAllPageNum();
        emit sendPageInfoSignal(m_curPage, m_pageNum);
    }
}

NK2ShortHandTextView::NK2ShortHandTextView(QString &fileName, QWidget *parent, const char *name)
    : QWidget(parent, name, WRepaintNoErase), m_fileName(fileName)
{
    initializeDisplay();
    loadFile(m_fileName);
    m_pageNum = getAllPageNum();
}

void NK2ShortHandTextView::setReadOnly(bool readOnly)
{
    if (readOnly) {
        m_readOnly = true;
        m_pTimer->stop();
    }
}

void NK2ShortHandTextView::paintEvent(QPaintEvent *)
{
    drawBackLine();
    eraseCuror();
    drawPageWord();
}

void NK2ShortHandTextView::decOneLCurorPos()
{
    char col = m_curCol;
    char row = m_curRow;
    if (row <= 0) {
        decOneWCurorPos(false);
        return;
    }
    row--;
    char i = col;
    while (m_table[row][i] == HAND_NONE) {
        if (i <= 0)
            break;
        i--;
    }
    if (m_table[row][i] == HAND_NONE || m_table[row][i] == HAND_ENTER)
        col = i;
    else if (col != i)
        col = i + 1;
    eraseCuror();
    if (m_curCol != col || m_curRow != row) {
        char c = col;
        char r = row;
        int num = 0;
        while (c != m_curCol || r != m_curRow) {
            if (m_table[r][c] != HAND_NONE)
                num++;
            if (c < HAND_COLS - 1)
                c++;
            else if (r < m_curRow) {
                r++;
                c = 0;
            }
        }
        m_curPos -= num;
    }
    m_curCol = col;
    m_curRow = row;
    emit sendRowColSignal(row, m_curCol);
}

void NK2ShortHandTextView::addOneLCurorPos()
{
    char col = m_curCol;
    char row = m_curRow;
    if (row >= HAND_ROWS - 1) {
        addOneWCurorPos(false);
        return;
    }
    char newRow = row + 1;
    char i = col;
#ifdef NOAH_HOST_PORT
    // An empty line has no word to look for.  The vendor's search takes the end
    // of the line above for one, and with 回车 there never came back.
    while (i > 0 && m_table[newRow][i] == HAND_NONE)
        i--;
    if (m_table[newRow][i] == HAND_NONE) {
        bool ended = m_table[row][HAND_COLS - 1] != HAND_NONE;
        for (int k = 0; k < HAND_COLS; k++)
            if (m_table[row][k] == HAND_ENTER)
                ended = true;
        if (!ended)
            return;
        int num = 0;
        for (int k = m_curCol; k < HAND_COLS; k++)
            if (m_table[row][k] != HAND_NONE)
                num++;
        eraseCuror();
        m_curPos += num;
        m_curCol = 0;
        m_curRow = newRow;
        emit sendRowColSignal(newRow, m_curCol);
        return;
    }
#else
    while (m_table[newRow][i] == HAND_NONE) {
        if (i < 0)
            break;
        i--;
    }
#endif
    switch (m_table[newRow][i]) {
    case HAND_NONE:
        newRow = row;
        break;
    case HAND_ENTER:
        col = i;
        break;
    default:
        if (col != i)
            col = i + 1;
        break;
    }
    eraseCuror();
    if (m_curCol != col || m_curRow != newRow) {
        char c = m_curCol;
        char r = m_curRow;
        int num = 0;
        while (c != col || r != newRow) {
            if (m_table[r][c] != HAND_NONE)
                num++;
            if (c < HAND_COLS - 1)
                c++;
            else {
                c = 0;
                r++;
            }
        }
        m_curPos += num;
    }
    m_curCol = col;
    m_curRow = newRow;
    emit sendRowColSignal(newRow, m_curCol);
}

void NK2ShortHandTextView::DealUpkey()
{
    decOneLCurorPos();
}

void NK2ShortHandTextView::DealDownkey()
{
    addOneLCurorPos();
}

void NK2ShortHandTextView::DealDeletekey()
{
    emit fileChange();
    removeOneWord();
}

void NK2ShortHandTextView::DealSpacekey()
{
    m_pWord = new T_HandFont;
    initOneWord(m_pWord);
    m_pWord->type = HAND_SPACE;
    addOneWord(m_pWord);
}

void NK2ShortHandTextView::DealEnterkey()
{
    m_pWord = new T_HandFont;
    initOneWord(m_pWord);
    m_pWord->type = HAND_ENTER;
    addOneWord(m_pWord);
}

void NK2ShortHandTextView::keyPressEvent(QKeyEvent *e)
{
    int key = e->key();
    if (!m_readOnly) {
        switch (key) {
        case Key_Space:
            DealSpacekey();
            break;
        case Key_Return:
            DealEnterkey();
            break;
        case Key_Enter:
            DealEnterkey();
            break;
        case Key_Up:
            DealUpkey();
            break;
        case Key_Down:
            DealDownkey();
            break;
        case Key_Left:
            DealLeftkey();
            break;
        case Key_Right:
            DealRightkey();
            break;
        case Key_Prior:
            DealPageUpkey();
            break;
        case Key_Next:
            DealPageDownkey();
            break;
        case Key_Backspace:
        case Key_Delete:
            DealDeletekey();
            break;
        default:
            QWidget::keyPressEvent(e);
            break;
        }
    } else {
        switch (key) {
        case Key_Up:
            DealPageUpkey();
            break;
        case Key_Prior:
            DealPageUpkey();
            break;
        case Key_Down:
            DealPageDownkey();
            break;
        case Key_Next:
            DealPageDownkey();
            break;
        default:
            QWidget::keyPressEvent(e);
            break;
        }
    }
}

#ifdef NOAH_HOST_PORT
// Written beside the old file, which stays until the new one is complete: no
// commands with the name in them, no copy in /tmp.
bool NK2ShortHandTextView::saveFile(QString &fileName)
{
    if (diskIsFull())
        return false;
    QString dir = tr("/mnt/UsrDisk/工具/速记秘书/");
    QString path = dir + fileName;
    QString part = dir + ".saving";
    QFile file(part);
    if (!file.open(IO_WriteOnly))
        return false;
    char head[HEAD_SIZE + 1] = FILE_HEAD;
    int count = m_wordList.count();
    bool ok = file.writeBlock(head, HEAD_SIZE) == HEAD_SIZE
              && file.writeBlock((char *)&count, sizeof(count)) == (int)sizeof(count);
    for (T_HandFont *font = m_wordList.first(); ok && font; font = m_wordList.next())
        ok = file.writeBlock((char *)font, sizeof(T_HandFont)) == (int)sizeof(T_HandFont);
    file.close();
    if (ok)
        ok = file.size() == HEAD_SIZE + sizeof(count) + count * sizeof(T_HandFont)
             && noahRename(part, path) == 0;
    if (!ok)
        QFile::remove(part);
    return ok;
}
#else
bool NK2ShortHandTextView::saveFile(QString &fileName)
{
    if (GetDiskFreeSize("/mnt/UsrDisk") < 1024 * 1024)
        return false;
    char *tmpName = tmpnam(0);
    char *name = qstrdup(QTextCodec::codecForName("gb2312")->fromUnicode(fileName));
    bool exists;
    if (QFile::exists(fileName)) {
        char command[COMMAND_SIZE];
        sprintf(command, "cp %s %s", name, tmpName);
        system(command);
        exists = true;
    } else
        exists = false;
    QFile file(fileName);
    if (!file.open(IO_WriteOnly)) {
        char command[COMMAND_SIZE];
        printf("open file fail");
        sprintf(command, "rm -rf %s", tmpName);
        system(command);
        return false;
    }
    char cmd[COMMAND_SIZE];
    bool ok = false;
    char head[HEAD_SIZE + 1] = FILE_HEAD;
    int size = file.writeBlock(head, HEAD_SIZE);
    if (size != HEAD_SIZE)
        printf("write file head fail %d", size);
    else {
        printf("write file head success %d\n", size);
        int count = m_wordList.count();
        size = file.writeBlock((char *)&count, sizeof(count));
        if (size != sizeof(count))
            printf("write struct count fail %d\n", size);
        else {
            printf("write struct count success %d\n", size);
            T_HandFont *fonts = new T_HandFont[count];
            for (int i = 0; i < count; i++) {
                fonts[i].type = m_wordList.at(i)->type;
                fonts[i].red = m_wordList.at(i)->red;
                fonts[i].green = m_wordList.at(i)->green;
                fonts[i].blue = m_wordList.at(i)->blue;
                for (int j = 0; j < WORD_SIZE; j++)
                    fonts[i].data[j] = m_wordList.at(i)->data[j];
            }
            size = file.writeBlock((char *)fonts, count * sizeof(T_HandFont));
            delete [] fonts;
            if (size == -1 || size != (int)(count * sizeof(T_HandFont)))
                printf("write file body fail %d\n", size);
            else {
                printf("write file body success %d\n", size);
                ok = true;
            }
        }
    }
    file.close();
    if (ok && m_wordList.count() * sizeof(T_HandFont) + HEAD_SIZE + sizeof(int) == file.size()) {
        printf("save file size success %d\n", file.size());
        sprintf(cmd, "rm -rf %s", tmpName);
        system(cmd);
        sync();
        return true;
    }
    printf("save file size fail %d\n", file.size());
    file.remove();
    if (exists) {
        char command[COMMAND_SIZE];
        sprintf(command, "cp %s %s", tmpName, name);
        system(command);
        sprintf(command, "rm -rf %s", tmpName);
        system(command);
    }
    return false;
}
#endif

void NK2ShortHandTextView::loadFile(QString &fileName)
{
    if (!QFile::exists(fileName))
        return;
    QFile file(fileName);
    file.open(IO_ReadOnly);
    char head[HEAD_SIZE + 1] = FILE_HEAD;
    char fileHead[HEAD_SIZE + 1];
#ifndef __mips__
    memset(fileHead, 0, sizeof(fileHead));      // never set when the file is short
#endif
    file.readBlock(fileHead, HEAD_SIZE);
    fileHead[HEAD_SIZE] = 0;
    if (QString(head).compare(QString(fileHead)) == 0) {
        int count;
#ifndef __mips__
        count = 0;
#endif
        file.readBlock((char *)&count, sizeof(count));
#ifndef __mips__
        // A damaged count must not ask for more than the file has.
        if (count < 0 || count > (int)(file.size() / sizeof(T_HandFont)))
            count = file.size() / sizeof(T_HandFont);
#endif
        T_HandFont *fonts = new T_HandFont[count];
#ifndef __mips__
        memset(fonts, 0, count * sizeof(T_HandFont));
#endif
        file.readBlock((char *)fonts, count * sizeof(T_HandFont));
        for (int i = 0; i < count; i++)
            m_wordList.append(&fonts[i]);
    }
    file.close();
}

