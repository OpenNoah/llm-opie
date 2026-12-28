// The editor of the questions: text and pictures (expressions made in libAskEdit) in rows.
//   TextEdit      scrolls a TextEditor
//   TextEditor    draws and edits the rows; a row is a list of texts, with a picture between two of them
//   AssitantEdit  RE: sends its text on as key events; nothing creates it here

#ifndef TEXTEDITOR_H
#define TEXTEDITOR_H

#include <qframe.h>
#include <qlineedit.h>
#include <qlist.h>
#include <qpoint.h>
#include <qscrollview.h>
#include <qstring.h>

class QTimer;

class CharPos
{
public:
    CharPos(int r, int c, int p);
    CharPos(const CharPos &o);
    CharPos &operator=(const CharPos &o);
    void set(int r, int c, int p);
    static int cmp(const CharPos &a, const CharPos &b);
    bool operator==(const CharPos &o) const;
    bool operator>(const CharPos &o) const;
    bool operator>=(const CharPos &o) const;
    bool operator<(const CharPos &o) const;
    bool operator<=(const CharPos &o) const;

    int row;
    int col;
    int pos;                        // in the text of the column
};

class TextEditorCol
{
public:
    TextEditorCol();
    TextEditorCol(const QString &t, const QString &p, bool picture);

    QString text;                   // of a picture: the expression, MathML
    QString path;                   // of the picture
    int length;
    int width;
    int height;
    bool isPicture;
};

class TextEditorRow
{
public:
    TextEditorRow(TextEditorCol *col);
    ~TextEditorRow();
    void appendCol(const TextEditorCol *col);
    void insertCol(const TextEditorCol *col, int index);
    void RemoveCol(int index);

    QList<TextEditorCol> *cols;
    int count;
    int height;
};

class AssitantEdit : public QLineEdit
{
    Q_OBJECT
public:
    AssitantEdit(QWidget *parent = 0, const char *name = 0);
    ~AssitantEdit();
    void setReceiver(QWidget *receiver);    // RE: nothing calls it, name guessed

protected:
    void keyPressEvent(QKeyEvent *e);

protected slots:
    void slotStringChange(const QString &text);

private:
    QWidget *m_receiver;            // RE: vendor: only setReceiver() sets it
};

class TextEditor : public QFrame
{
    Q_OBJECT
public:
    TextEditor(QWidget *parent = 0, const char *name = 0);
    ~TextEditor();

    QString text();
    void setText(const QString &t);
    void setHint(QString text) { hint = text; }
    void insertText(const QString &t);
    void insertPixmap(const QString &t, const QString &path);
    void selectAll();
    int lineHeight();
    bool atStart() const { return !cursor.row && !cursor.col && !cursor.pos; }
    virtual bool event(QEvent *e);

public slots:
    void clear();

signals:
    void cursorPosChanged(QPoint &pos);

protected:
    void drawContents(QPainter *p);
    void mousePressEvent(QMouseEvent *e);
    void mouseReleaseEvent(QMouseEvent *e);
    void mouseMoveEvent(QMouseEvent *e);
    void keyPressEvent(QKeyEvent *e);

protected slots:
    void BlinkSlot();

private:
    int drawOneLineText(QPainter *p, int x, int y, int row);
    int drawOneColumn(QPainter *p, int x, int y, const CharPos &pos);
    CharPos pointToChar(const QPoint &p);
    void updateContents();
    void AppendRow(TextEditorRow *row);
    void deleteMarkText();
    void CombineCursorText(const CharPos &pos);
    void DeleteTextBackward();
    void DeleteTextForward();
    void EnterKeyProcess();
    void CursorHome();
    void CursorEnd();
    void CursorUp();
    void CursorDown();
    void CursorLeft();
    void CursorRight();

    QList<TextEditorRow> *contentRows;
    int rowCount;
    CharPos cursor;
    CharPos markStart;              // the marked text, empty if both are the same
    CharPos markEnd;
    QPoint lastPoint;
    QPoint cursorPoint;
    bool marking;                   // the pen is down
    bool cursorShown;
    QTimer *blinkTimer;
    QString hint;                   // deleted when the pen touches the editor
};

class TextEdit : public QScrollView
{
    Q_OBJECT
public:
    TextEdit(QWidget *parent = 0, const char *name = 0);
    ~TextEdit();

    QString text();
    void setText(const QString &t);
    void setHint(QString text) { editor->setHint(text); }
    void insertText(const QString &t);
    void insertPixmap(const QString &t, const QString &path);
    void selectAll();
    bool atStart() const { return editor->atStart(); }

public slots:
    void clear();
    void cursorSlot(QPoint &pos);
    void setFocus();

protected:
    void resizeEvent(QResizeEvent *e);
    void drawFrame(QPainter *p);

private:
    TextEditor *editor;
    QPoint lastPos;
};

#endif
