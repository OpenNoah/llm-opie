// TextEdit, TextEditor, AssitantEdit (see texteditor.h). The #line numbers are the vendor's, they show in his ASSERTs.

#include "texteditor.h"
#include <qapplication.h>
#include <qcursor.h>
#include <qpainter.h>
#include <qpixmap.h>
#include <qregexp.h>
#include <qtimer.h>
#include <qpe/global.h>
#include <stdio.h>
#include "askpublic.h"

TextEditor::TextEditor(QWidget *parent, const char *name)
    : QFrame(parent, name, 0, TRUE), cursor(0, 0, 0), markStart(0, 0, 0), markEnd(0, 0, 0)
{
    setMargin(0);
    setCursor(QCursor(IbeamCursor));
    setFrameStyle(0);
    contentRows = new QList<TextEditorRow>;
    contentRows->setAutoDelete(true);
    rowCount = contentRows->count();
    TextEditorRow *row = new TextEditorRow(0);
    row->height = fontMetrics().height();
    AppendRow(row);
    cursorShown = true;
    // RE: vendor: BlinkSlot is not connected to it, the cursor does not blink
    blinkTimer = new QTimer(this);
    marking = false;
    hint = QString::null;
}

TextEditor::~TextEditor()
{
    blinkTimer->stop();
    if (contentRows) {
        delete contentRows;
        contentRows = 0;
    }
    if (blinkTimer) {
        delete blinkTimer;
        blinkTimer = 0;
    }
}

void TextEditor::drawContents(QPainter *p)
{
    QRect r = contentsRect();
    QPixmap buffer(r.size());
    buffer.fill(colorGroup().background());
    QPainter *painter = new QPainter(&buffer);
    painter->setPen(colorGroup().foreground());
    painter->setFont(p->font());
    int y = 0;
    for (int i = 0; i < rowCount; i++)
        y = drawOneLineText(painter, 2, y, i);
    painter->end();
    delete painter;
    p->drawPixmap(r.topLeft(), buffer);
    if (cursorPoint != lastPoint) {
        lastPoint = cursorPoint;
        emit cursorPosChanged(cursorPoint);
    }
    blinkTimer->start(QApplication::cursorFlashTime() / 2, true);
}

int TextEditor::drawOneLineText(QPainter *p, int x, int y, int n)
{
    CharPos pos(n, 0, 0);
    TextEditorRow *row = contentRows->at(n);
    int cols = row->cols->count();
    if (row->height < p->fontMetrics().height())
        row->height = p->fontMetrics().height();
    int bottom = y + row->height;
    int cx = x;
    for (; pos.col < cols; pos.col++)
        cx += drawOneColumn(p, cx, bottom, pos);
    if (n == cursor.row && cursorShown) {
        TextEditorCol *col = row->cols->first();
        cx = x;
        for (int i = 0; i < cursor.col && col; i++) {
            cx += col->width;
            col = row->cols->next();
        }
        if (cursor.pos > 0)
            cx += p->fontMetrics().width(col->text, cursor.pos);
        bottom -= (row->height - fontMetrics().height()) / 2;
        p->drawLine(cx, bottom + (p->fontMetrics().height() - p->fontMetrics().ascent()), cx,
                    bottom - p->fontMetrics().ascent());
        cursorPoint.setX(cx);
        cursorPoint.setY(y);
        bottom += (row->height - fontMetrics().height()) / 2;
    }
    return bottom;
}

#line 198 "texteditor.cpp"
int TextEditor::drawOneColumn(QPainter *p, int x, int y, const CharPos &pos)
{
    TextEditorRow *row = contentRows->at(pos.row);
    ASSERT(row != NULL);
    TextEditorCol *col = row->cols->at(pos.col);
    ASSERT(col != NULL);
    CharPos start(markStart), end(markEnd);
    bool marked;
    if (markStart == markEnd)
        marked = false;
    else {
        if (markStart > markEnd) {
            start = markEnd;
            end = markStart;
        }
        if (pos >= start && pos <= end)
            marked = true;
        else if (pos.row == start.row && pos.col == start.col)
            marked = true;
        else
            marked = false;
    }
    int ty = y;
    if (col->height < row->height)
        ty = y - (row->height - col->height) / 2;
    if (col->isPicture) {
        QPixmap picture;
        picture.load(col->path);
        if (!picture.isNull()) {
            if (marked)
                p->fillRect(x, y, col->width, -row->height, colorGroup().highlight());
            p->drawPixmap(x, ty - col->height, picture);
        } else
            p->fillRect(x, ty - col->height, col->width, col->height, colorGroup().background());
    } else if (!marked)
        p->drawText(x, ty, col->text);
    else {
        int from = 0, to = col->length;
        int tx = x;
        if (pos.row == start.row && pos.col == start.col) {
            from = start.pos;
            if (from > 0) {
                p->setPen(colorGroup().text());
                p->drawText(x, ty, col->text.left(from));
                tx = x + p->fontMetrics().width(col->text.left(from));
            }
        }
        if (pos.row == end.row && pos.col == end.col)
            to = end.pos;
        if (from < to) {
            int w = p->fontMetrics().width(col->text.mid(from, to - from));
            p->fillRect(tx, y, w, -row->height, colorGroup().highlight());
            p->setPen(colorGroup().brightText());
            p->drawText(tx, ty, col->text.mid(from, to - from));
            tx += w;
            p->setPen(colorGroup().text());
        }
        if (to < col->length)
            p->drawText(tx, ty, col->text.mid(to, col->length - to));
    }
    return col->width;
}

bool TextEditor::event(QEvent *e)
{
    if (!e)
        return false;
    if (e->type() == QEvent::IMEnd) {
        QString t = ((QIMEvent *)e)->text();
        if (!t.isNull() && !t.isEmpty()) {
            QKeyEvent key(QEvent::KeyPress, -1, 0, 0, t);
            keyPressEvent(&key);
        }
    }
    return QWidget::event(e);
}

CharPos TextEditor::pointToChar(const QPoint &p)
{
    int x = p.x(), y = p.y();
    CharPos pos(0, 0, 0);
    TextEditorRow *row = contentRows->first();
    while (row) {
        y -= row->height;
        row = contentRows->next();
        if (y <= 0 || !row)
            break;
        pos.row++;
    }
    row = contentRows->at(pos.row);
    TextEditorCol *col = row->cols->first();
    while (col) {
        if (!row->cols->next())
            break;
        if (x < col->width)
            break;
        pos.col++;
        x -= col->width;
        col = row->cols->current();
    }
    col = row->cols->at(pos.col);
    if (col->isPicture) {
        if (x < col->width / 2) {
            pos.col--;
            pos.pos = row->cols->at(pos.col)->length;
        } else {
            pos.pos = 0;
            pos.col++;
        }
        return pos;
    }
    while (fontMetrics().width(col->text, pos.pos) < x && pos.pos < col->length)
        pos.pos++;
    if (pos.pos > 1) {
        int w = fontMetrics().width(col->text, pos.pos);
        int last = w - fontMetrics().width(col->text, pos.pos - 1);
        if (w - x > last / 2)
            pos.pos--;
    }
    return pos;
}

void TextEditor::mousePressEvent(QMouseEvent *e)
{
    Global::showInputMethod();
    if (hint == text())
        clear();
    marking = true;
    markStart = pointToChar(e->pos());
    markEnd = markStart;
    cursor = markStart;
    updateContents();
}

void TextEditor::mouseReleaseEvent(QMouseEvent *e)
{
    marking = false;
    markEnd = pointToChar(e->pos());
    cursor = markEnd;
    updateContents();
}

void TextEditor::mouseMoveEvent(QMouseEvent *e)
{
    if (marking) {
        markEnd = pointToChar(e->pos());
        cursor = markEnd;
        updateContents();
    }
}

#line 385 "texteditor.cpp"
void TextEditor::deleteMarkText()
{
    if (markStart == markEnd)
        return;
    CharPos start(markStart), end(markEnd);
    if (markStart > markEnd) {
        start = markEnd;
        end = markStart;
    }
    while (end.row - start.row > 1) {
        contentRows->remove(start.row + 1);
        rowCount--;
        end.row--;
    }

    TextEditorRow *sr;
    sr = contentRows->at(start.row);
#line 403 "texteditor.cpp"
    ASSERT(sr != NULL);
    if (start.row == end.row - 1) {
        TextEditorRow *er = contentRows->at(end.row);
#line 407 "texteditor.cpp"
        ASSERT(er != NULL);
        CharPos last(start.row, start.col, 0);
        TextEditorCol *col = er->cols->take(0);
        while (col) {
            sr->appendCol(col);
            col = er->cols->take();
        }
        contentRows->remove(end.row);
        end.row = start.row;
        if (end.col == 0)
            end.pos += sr->cols->at(last.col)->length;
        end.col += last.col;
        CombineCursorText(last);
        rowCount = contentRows->count();
    }
    while (end.col - start.col > 1) {
        sr->RemoveCol(start.col + 1);
        end.col--;
    }
    if (end.col - start.col == 1) {
        CharPos last(start.row, start.col, 0);
        last.pos = sr->cols->at(last.col)->length;
        CombineCursorText(last);
        end.row = start.row;
        end.pos += last.pos;
        end.col = start.col;
    }
    if (start.col == end.col) {
        TextEditorCol *col = sr->cols->at(start.col);
        col->text = col->text.remove(start.pos, end.pos - start.pos);
        col->length = col->text.length();
        col->width = fontMetrics().width(col->text);
    }
    cursor = start;
    markStart = start;
    markEnd = start;
}

#line 553 "texteditor.cpp"
void TextEditor::CombineCursorText(const CharPos &pos)
{
    TextEditorRow *r;
    r = contentRows->at(pos.row);
    ASSERT(r != NULL);
    TextEditorCol *c = r->cols->at(pos.col);
    ASSERT(c != NULL);
    if (pos.col == r->count - 1)
        return;
    TextEditorCol *n = r->cols->at(pos.col + 1);
#line 567 "texteditor.cpp"
    ASSERT(n != NULL);
    c->text += n->text;
    c->length += n->length;
    c->width = fontMetrics().width(c->text);
    r->RemoveCol(pos.col + 1);
}

void TextEditor::keyPressEvent(QKeyEvent *e)
{
    printf("TextEditor::keyPressEvent %d, %s\n", e->key(), e->text().latin1());
    int key = e->key();
    QString t = e->text();
    switch (key) {
    case Key_Left:
        CursorLeft();
        break;
    case Key_Right:
        CursorRight();
        break;
    case Key_Up:
        CursorUp();
        break;
    case Key_Down:
        CursorDown();
        break;
    case Key_Home:
        CursorHome();
        break;
    case Key_End:
        CursorEnd();
        break;
    case Key_Return:
    case Key_Enter:
        EnterKeyProcess();
        break;
    case Key_Backspace:
        if (markStart == markEnd)
            DeleteTextForward();
        else {
            deleteMarkText();
            updateContents();
        }
        break;
    case Key_Delete:
        if (markStart == markEnd)
            DeleteTextBackward();
        else {
            deleteMarkText();
            updateContents();
        }
        break;
    default:
        if (!t.isEmpty())
            insertText(t);
        else
            QWidget::keyPressEvent(e);
        break;
    }
}

void TextEditor::CursorLeft()
{
    TextEditorRow *row = contentRows->at(cursor.row);
    TextEditorCol *col = row->cols->at(cursor.col);
    if (cursor.pos == 0) {
        if (cursor.col == 0) {
            if (cursor.row > 0) {
                cursor.row--;
                row = contentRows->at(cursor.row);
                cursor.col = row->count - 1;
                cursor.pos = row->cols->at(cursor.col)->length;
                updateContents();
            }
            return;
        }
        cursor.col -= 2;
        cursor.pos = contentRows->at(cursor.row)->cols->at(cursor.col)->length;
    } else
        cursor.pos--;
    markStart = cursor;
    markEnd = cursor;
    updateContents();
}

void TextEditor::CursorRight()
{
    TextEditorRow *row = contentRows->at(cursor.row);
    TextEditorCol *col = row->cols->at(cursor.col);
    if (cursor.pos == col->length) {
        if (cursor.col == row->count - 1) {
            if (cursor.row < rowCount - 1) {
                cursor.row++;
                cursor.col = 0;
                cursor.pos = 0;
                updateContents();
            }
            return;
        }
        cursor.col += 2;
        cursor.pos = 0;
    } else
        cursor.pos++;
    markStart = cursor;
    markEnd = cursor;
    updateContents();
}

void TextEditor::CursorUp()
{
    if (cursor.row == 0)
        return;
    cursor.row--;
    if (cursor.col != 0 || cursor.pos != 0) {
        TextEditorRow *row = contentRows->at(cursor.row);
        cursor.col = row->count - 1;
        cursor.pos = row->cols->at(cursor.col)->length;
    }
    markStart = cursor;
    markEnd = cursor;
    updateContents();
}

void TextEditor::CursorDown()
{
    if (cursor.row == rowCount - 1)
        return;
    cursor.row++;
    if (cursor.col != 0 || cursor.pos != 0) {
        TextEditorRow *row = contentRows->at(cursor.row);
        cursor.col = row->count - 1;
        cursor.pos = row->cols->at(cursor.col)->length;
    }
    markStart = cursor;
    markEnd = cursor;
    updateContents();
}

void TextEditor::CursorHome()
{
    cursor.col = 0;
    cursor.pos = 0;
    markStart = cursor;
    markEnd = cursor;
    updateContents();
}

void TextEditor::CursorEnd()
{
    TextEditorRow *row = contentRows->at(cursor.row);
    cursor.col = row->count - 1;
    cursor.pos = row->cols->at(cursor.col)->length;
    markStart = cursor;
    markEnd = cursor;
    updateContents();
}

/* RE: the names of the two are the wrong way round: this deletes the character behind the cursor */
void TextEditor::DeleteTextBackward()
{
    TextEditorRow *row = contentRows->at(cursor.row);
    if (!row)
        return;
    TextEditorCol *col = row->cols->at(cursor.col);
    if (cursor.pos == col->length) {
        if (cursor.col == row->count - 1) {
            if (cursor.row == rowCount - 1)
                return;
            TextEditorRow *next = contentRows->at(cursor.row + 1);
            TextEditorCol *c = next->cols->take(0);
            while (c) {
                row->appendCol(c);
                c = next->cols->take();
            }
            contentRows->remove(cursor.row + 1);
            CombineCursorText(cursor);
            rowCount = contentRows->count();
        } else {
            row->RemoveCol(cursor.col + 1);
            CombineCursorText(cursor);
        }
    } else {
        col->text.remove(cursor.pos, 1);
        col->length = col->text.length();
        col->width = fontMetrics().width(col->text);
    }
    updateContents();
}

/* and this the one before it */
void TextEditor::DeleteTextForward()
{
    if (cursor.pos == 0) {
        if (cursor.col == 0) {
            if (cursor.row == 0)
                return;
            cursor.row--;
            TextEditorRow *row = contentRows->at(cursor.row);
            cursor.col = row->count - 1;
            cursor.pos = row->cols->at(cursor.col)->length;
        } else {
            cursor.col -= 2;
            cursor.pos = contentRows->at(cursor.row)->cols->at(cursor.col)->length;
        }
    } else
        cursor.pos--;
    DeleteTextBackward();
}

void TextEditor::EnterKeyProcess()
{
    if (!(markStart == markEnd))
        deleteMarkText();
    QString unused = QString::null;
    TextEditorRow *row = contentRows->at(cursor.row);
    TextEditorCol *col = row->cols->at(cursor.col);
    QString rest = col->text.right(col->length - cursor.pos);
    TextEditorCol *newCol = new TextEditorCol(rest, "", false);
    newCol->width = fontMetrics().width(newCol->text);
    newCol->height = fontMetrics().height();
    col->text.truncate(cursor.pos);
    col->length -= newCol->length;
    col->width = fontMetrics().width(col->text);
    TextEditorRow *newRow = new TextEditorRow(newCol);
    TextEditorCol *c = row->cols->take(cursor.col + 1);
    while (c) {
        newRow->appendCol(c);
        row->count--;
        if (cursor.col + 1 >= row->count)
            break;
        c = row->cols->take();
    }
    row->height = col->height;
    for (c = row->cols->first(); c; c = row->cols->next())
        if (row->height < c->height)
            row->height = c->height;
    cursor.row++;
    contentRows->insert(cursor.row, newRow);
    rowCount++;
    cursor.pos = 0;
    cursor.col = 0;
    updateContents();
}

void TextEditor::updateContents()
{
    blinkTimer->stop();
    cursorShown = true;
    int width = 0, height = 0;
    for (TextEditorRow *row = contentRows->first(); row; row = contentRows->next()) {
        int w = 0;
        for (TextEditorCol *col = row->cols->first(); col; col = row->cols->next())
            w += col->width;
        if (width < w)
            width = w;
        height += row->height;
    }
    resize(width + 4, height + 4);
    update();
}

void TextEditor::BlinkSlot()
{
    cursorShown = !cursorShown;
    update();
}

int TextEditor::lineHeight()
{
    return contentRows->at(cursor.row)->height;
}

void TextEditor::insertPixmap(const QString &t, const QString &path)
{
    if (!(markStart == markEnd))
        deleteMarkText();
    TextEditorRow *row = contentRows->at(cursor.row);
    TextEditorCol *col = row->cols->at(cursor.col);
    TextEditorCol *picture = new TextEditorCol(t, path, true);
    QString rest = col->text.right(col->length - cursor.pos);
    TextEditorCol *newCol = new TextEditorCol(rest, "", false);
    newCol->width = fontMetrics().width(newCol->text);
    newCol->height = fontMetrics().height();
    col->text.truncate(cursor.pos);
    col->length -= newCol->length;
    col->width = fontMetrics().width(col->text);
    row->insertCol(picture, cursor.col + 1);
    row->insertCol(newCol, cursor.col + 2);
    cursor.col += 2;
    cursor.pos = 0;
    updateContents();
}

void TextEditor::insertText(const QString &t)
{
    if (!(markStart == markEnd))
        deleteMarkText();
    TextEditorRow *row = contentRows->at(cursor.row);
    TextEditorCol *col = row->cols->at(cursor.col);
    col->text.insert(cursor.pos, t);
    col->length = col->text.length();
    col->width = fontMetrics().width(col->text);
    col->height = fontMetrics().height();
    cursor.pos += t.length();
    updateContents();
}

void TextEditor::setText(const QString &t)
{
    if (contentRows)
        delete contentRows;
    contentRows = new QList<TextEditorRow>;
    contentRows->setAutoDelete(true);
    rowCount = contentRows->count();
    TextEditorRow *row = new TextEditorRow(0);
    row->height = fontMetrics().height();
    AppendRow(row);
    row = contentRows->first();
    TextEditorCol *col = row->cols->first();
    col->text = t;
    col->length = t.length();
    col->height = fontMetrics().height();
    col->width = fontMetrics().width(t);
    col->isPicture = false;
    cursor.set(0, 0, col->length);
    updateContents();
}

static const char HTML_AMP[] = "&amp;";
static const char HTML_LT[] = "&lt;";
static const char HTML_GT[] = "&gt;";
static const char HTML_NBSP[] = "&nbsp;";
static const char HTML_QUOT[] = "&quot;";

/* The text with the expressions, as libqview wants it */
QString TextEditor::text()
{
    QString result;
    QString t;
    for (TextEditorRow *row = contentRows->first(); row; row = contentRows->next()) {
        for (TextEditorCol *col = row->cols->first(); col; col = row->cols->next()) {
            t = col->text;
            if (!col->isPicture) {
                t.replace(QRegExp("&"), HTML_AMP);
                t.replace(QRegExp("<"), HTML_LT);
                t.replace(QRegExp(">"), HTML_GT);
                t.replace(QRegExp(" "), HTML_NBSP);
                t.replace(QRegExp("\""), HTML_QUOT);
            }
            result += t;
        }
    }
    return result;
}

void TextEditor::clear()
{
    setText("");
}

void TextEditor::selectAll()
{
    markStart = CharPos(0, 0, 0);
    markEnd.row = rowCount - 1;
    TextEditorRow *row = contentRows->at(markEnd.row);
    markEnd.col = row->count - 1;
    markEnd.pos = row->cols->at(markEnd.col)->length;
    cursor = markEnd;
}

TextEditorCol::TextEditorCol()
{
    text = QString::null;
    path = QString::null;
    isPicture = false;
    height = 0;
    width = 0;
    length = 0;
}

TextEditorCol::TextEditorCol(const QString &t, const QString &p, bool picture)
{
    text = t;
    path = p;
    height = 0;
    width = 0;
    isPicture = picture;
    length = text.length();
    if (picture) {
        QPixmap pixmap;
        pixmap.load(p);
        if (!pixmap.isNull()) {
            height = pixmap.height();
            width = pixmap.width();
        }
    }
}

TextEditorRow::TextEditorRow(TextEditorCol *col)
{
    cols = new QList<TextEditorCol>;
    cols->setAutoDelete(true);
    count = 0;
    height = 0;
    if (col)
        appendCol(col);
    else
        appendCol(new TextEditorCol());
}

TextEditorRow::~TextEditorRow()
{
    if (cols) {
        delete cols;
        cols = 0;
    }
}

#line 1099 "texteditor.cpp"
void TextEditorRow::appendCol(const TextEditorCol *col)
{
    ASSERT(col != NULL);
    cols->append(col);
    count++;
    if (height < col->height)
        height = col->height;
}

#line 1112 "texteditor.cpp"
void TextEditorRow::insertCol(const TextEditorCol *col, int index)
{
    ASSERT(col != NULL);
    cols->insert(index, col);
    count++;
    if (height < col->height)
        height = col->height;
}

#line 1125 "texteditor.cpp"
void TextEditor::AppendRow(TextEditorRow *row)
{
    ASSERT(contentRows != NULL);
    ASSERT(row != NULL);
    contentRows->append(row);
    rowCount++;
}

// RE: vendor: the height of the texts is not counted
void TextEditorRow::RemoveCol(int index)
{
    cols->remove(index);
    count = cols->count();
    height = 0;
    for (TextEditorCol *col = cols->first(); col; col = cols->next())
        if (col->isPicture && height < col->height)
            height = col->height;
}

AssitantEdit::AssitantEdit(QWidget *parent, const char *name)
    : QLineEdit(parent, name)
{
    setFixedSize(1, 1);
    connect(this, SIGNAL(textChanged(const QString & )), this, SLOT(slotStringChange( const QString & )));
}

AssitantEdit::~AssitantEdit()
{
}

void AssitantEdit::setReceiver(QWidget *receiver)
{
    m_receiver = receiver;
}

void AssitantEdit::slotStringChange(const QString &text)
{
    printf("AssitantEdit text is :: %s\n", text.latin1());
    if (!text.isNull() && !text.isEmpty()) {
        QKeyEvent e(QEvent::KeyPress, -1, 0, 0, text);
        QApplication::sendEvent(m_receiver, &e);
        clear();
    }
}

void AssitantEdit::keyPressEvent(QKeyEvent *e)
{
    if (e) {
        printf("keynum is %d\n", e->key());
        QApplication::sendEvent(m_receiver, e);
    }
}

CharPos::CharPos(int r, int c, int p)
{
    row = r;
    col = c;
    pos = p;
}

CharPos::CharPos(const CharPos &o)
{
    row = o.row;
    col = o.col;
    pos = o.pos;
}

int CharPos::cmp(const CharPos &a, const CharPos &b)
{
    int d = a.row - b.row;
    if (d == 0) {
        d = a.col - b.col;
        if (d == 0)
            d = a.pos - b.pos;
    }
    return d;
}

CharPos &CharPos::operator=(const CharPos &o)
{
    row = o.row;
    col = o.col;
    pos = o.pos;
    return *this;
}

bool CharPos::operator==(const CharPos &o) const
{
    return row == o.row && col == o.col && pos == o.pos;
}

bool CharPos::operator>(const CharPos &o) const
{
    return cmp(*this, o) > 0;
}

bool CharPos::operator>=(const CharPos &o) const
{
    return cmp(*this, o) >= 0;
}

bool CharPos::operator<(const CharPos &o) const
{
    return cmp(*this, o) < 0;
}

bool CharPos::operator<=(const CharPos &o) const
{
    return cmp(*this, o) <= 0;
}

void CharPos::set(int r, int c, int p)
{
    row = r;
    col = c;
    pos = p;
}

TextEdit::TextEdit(QWidget *parent, const char *name)
    : QScrollView(parent, name, 0)
{
    setResizePolicy(AutoOne);
    setFrameStyle(Panel | Plain);
    setMargins(2, 0, 2, 0);
    editor = new TextEditor(this);
    addChild(editor);
    setHScrollBarMode(AlwaysOff);
    connect(editor, SIGNAL(cursorPosChanged( QPoint & )), this, SLOT(cursorSlot( QPoint & )));
}

TextEdit::~TextEdit()
{
    if (editor) {
        delete editor;
        editor = 0;
    }
}

void TextEdit::resizeEvent(QResizeEvent *e)
{
    editor->setMinimumSize(viewportSize(0, 0));
    QScrollView::resizeEvent(e);
}

/* Scrolls to the cursor */
void TextEdit::cursorSlot(QPoint &pos)
{
    const QPoint p = contentsToViewport(pos);
    if (p == lastPos)
        return;
    int w = viewportSize(0, 0).width();
    int h = viewportSize(0, 0).height();
    int dx, dy;
    if (p.x() < 0)
        dx = p.x() - 2;
    else if (p.x() > w)
        dx = p.x() - w + 2;
    else
        dx = 0;
    if (p.y() < 0)
        dy = -editor->lineHeight();
    else if (p.y() > h - editor->lineHeight())
        dy = editor->lineHeight();
    else
        dy = 0;
    scrollBy(dx, dy);
    lastPos = contentsToViewport(pos);
}

void TextEdit::drawFrame(QPainter *p)
{
    p->setPen(colorGroup().foreground());
    p->drawRect(0, 0, width(), height());
}

QString TextEdit::text()
{
    return editor->text();
}

void TextEdit::setText(const QString &t)
{
    editor->setText(t);
}

void TextEdit::insertText(const QString &t)
{
    editor->insertText(t);
}

void TextEdit::insertPixmap(const QString &t, const QString &path)
{
    editor->insertPixmap(t, path);
}

void TextEdit::clear()
{
    editor->clear();
}

void TextEdit::selectAll()
{
    editor->selectAll();
}

void TextEdit::setFocus()
{
    if (editor)
        editor->setFocus();
}
