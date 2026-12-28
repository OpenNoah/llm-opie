// The table of prg: input of the questions, calculation with Giac, output of the answers.

#include <qpainter.h>
#include "cctableview.h"
#ifdef NOAH_HOST_PORT
#include <qregexp.h>
#endif
#include "ngiac.h"
#include <qapplication.h>
#include "ccpicture.h"
#include <qscrollbar.h>
#include <qmultilineedit.h>
#include <qevent.h>
#include <qfontmetrics.h>
#include "nk2waitdialog.h"

extern int columnwidth;

giac::context giac_context;
const giac::context *contextptr = &giac_context;

#define NO_ANSWER "./tmp/popupbg.png"
#define ROW_HEIGHT 22

CCTableView::CCTableView(QWidget *parent, const char *name)
    : CCQTable(parent, name)
{
    initUI();
}

CCTableView::~CCTableView()
{
}

void CCTableView::paintCell(QPainter *p, int row, int col, const QRect &cr, bool selected)
{
    if (!p) return;
    CCQTable::paintCell(p, row, col, cr, selected);
    QRect r(QPoint(0, 0), cr.size());
    if (col == 0) {
        if (row % 2 != 0)
            p->drawPixmap(r.topLeft(), m_answerPic);
        else if (m_pressed && row == m_pressedRow && col == m_pressedCol)
            p->drawPixmap(r.topLeft(), m_pressedPic);
        else
            p->drawPixmap(r.topLeft(), m_questionPic);

    } else if (col == 1) {
        if (row % 2 == 0) {
            QPen pen(p->pen());
            p->setPen(red);
            p->drawText(r, AlignLeft | AlignVCenter, procQAText(text(row, 1)));
            p->setPen(pen);
        } else {
            p->fillRect(r.x(), r.y(), r.width(), r.height(), p->backgroundColor());
            p->drawText(r, AlignLeft | AlignVCenter, procQAText(text(row, 1)));
        }
    }
    m_lastBottom = m_bottom;
    m_bottom = cr.bottom();
}

void CCTableView::appendQA(const QString &question, const QString &answer, int row)
{
    setCurrentCell(row, 1);
    setCurrentText(question, false);
    resetRowHeight(row);
    if (answer != NO_ANSWER) {
        setText(row + 1, 1, answer);
        resetRowHeight(row + 1);
    }
    if (row == numRows() - 2)
        addBlankRows();
    horizontalScrollBar()->setValue(0);
}

void CCTableView::setExam(const QStringList &list)
{
    QString none(NO_ANSWER);
    int row = 3;
    for (int i = 0; i < (int)list.count(); i++) {
        if (!list[i].isEmpty()) {
            appendQA(list[i], none, row);
            row += 2;
        }
    }
}

void CCTableView::editorTextChanged()
{
    int row = editRow;
    int col = editCol;
    qDebug("editorTextChanged, row: %d, col: %d", row, col);
    QMultiLineEdit *edit = (QMultiLineEdit *)cellWidget(row, col);
    if (edit) {
        QString s = edit->text();
#ifdef __mips__
        qDebug(s.latin1());                 // vendor: the text is the format
#else
        qDebug("%s", s.latin1());
#endif
        QFontMetrics fm(edit->font());
        int lines = procQAText(s).contains("\n");
        int h = (lines + 1) * fm.height() + 5;
        setRowHeight(row, QMAX(h, ROW_HEIGHT));
    }
}

void CCTableView::setQuestionList(const QStringList &list)
{
    clear();
    QString none(NO_ANSWER);
    int row = 0;
    for (int i = 0; i < (int)list.count(); i++) {
        if (!list[i].isEmpty()) {
            appendQA(list[i], none, row);
            row += 2;
        }
    }
}

void CCTableView::contentsMouseReleaseEvent(QMouseEvent *)
{
    if (m_pressed) {
        m_pressed = false;
        updateCell(m_pressedRow, m_pressedCol);
        saveEditText();
        setCurrentCell(m_pressedRow, 1);
        emit signalInput(text(m_pressedRow, 1));
    }
}

void CCTableView::initUI()
{
    m_questionPic = casPixmap("question");
    m_pressedPic = casPixmap("answer_clk");
    m_answerPic = casPixmap("answer_clk");
    m_pressed = false;
    m_pressedRow = 0;
    m_pressedCol = 0;
    horizontalHeader()->hide();
    verticalHeader()->hide();
    setTopMargin(0);
    setLeftMargin(0);
    setShowGrid(FALSE);
    setSelectionMode(NoSelection);
    setVScrollBarMode(AlwaysOn);
    setHScrollBarMode(AlwaysOff);
    setNumCols(2);
    setColumnWidth(0, 22);
    setNumRows(0);
    addBlankRows();
    horizontalScrollBar()->setValue(0);
}

void CCTableView::resetRowHeight(int row)
{
    if (row % 2 == 0) {
        QFontMetrics fm(font());
        int lines = procQAText(text(row, 1)).contains("\n");
        int h = (lines + 1) * fm.height() + 5;
        setRowHeight(row, QMAX(h, ROW_HEIGHT));
    } else {
        QFontMetrics fm(font());
        int lines = procQAText(text(row, 1)).contains("\n");
        int h = (lines + 1) * fm.height();
        setRowHeight(row, QMAX(h, ROW_HEIGHT));
    }
}

// s with line ends where a line gets as wide as column 1
QString CCTableView::procQAText(const QString &s)
{
    QString str(s);
    QFontMetrics fm(font());
    int width = columnWidth(1);
    int n = str.length();
    QString result("");
    QString line("");
    QString c("");
    for (int i = 0; i < n; i++) {
        c = str.mid(i, 1);
        if ("\n" == c) {
            result += line + "\n";
            line = "";
        } else if (fm.width(line + c) >= width) {
            result += line + "\n";
            line = c;
        } else {
            line += c;
        }
    }
    result += line;
    return result;
}

// Two more rows; from 4000 on the oldest two go instead
void CCTableView::addBlankRows()
{
    int rows = numRows();
    if (rows < 4000) {
        setNumRows(rows + 2);
    } else {
        QMultiLineEdit *edit = (QMultiLineEdit *)cellWidget(editRow, editCol);
        if (edit)
            edit->clear();
        for (int i = 0; i < rows - 2; i++) {
            if (i % 2 == 0)
                setText(i, 1, text(i + 2, 1));
            else
                setPixmap(i, 1, pixmap(i + 2, 1));
            setRowHeight(i, rowHeight(i + 2));
        }
    }
    rows = numRows();
    setText(rows - 2, 1, "");
    resetRowHeight(rows - 2);
    hideRow(rows - 1);
    setCurrentCell(rows - 2, 1);
    horizontalScrollBar()->setValue(0);
}

void CCTableView::copyEx1()
{
    m_example1 = "";
    m_example1 += QString("factC(n):={\n  if(type(n)!=2){\n    return(\"Wrong Argument!\");\n  }\n  if(n<0 or n>50){\n"
                          "    return(\"Wrong Argument!\");\n  }\n  if(n==0){\n    return(1);\n  }\n  else{\n"
                          "    return(factC(n-1)*n);\n  }\n}:;");
    m_example = &m_example1;
#ifdef NOAH_HOST_PORT           // vendor: nothing gets the signal, its slot takes another type
    m_example->replace(QRegExp("\t"), "  ");
    setCurrentText(*m_example, true);
    editorTextChanged();        // to its height
#else
    emit signalInputExam(m_example);
#endif
}

void CCTableView::copyEx2()
{
    m_example2 = "";
    m_example2 += QString("factB(n):=\nbegin\n  if(type(n)!=2)\n  begin\n    return(\"Wrong Argument!\");\n  end\n"
                          "  if(n<0 or n>50)\n  begin\n    return(\"Wrong Argument!\");\n  end\n  if(n==0)\n  begin\n"
                          "    return(1);\n  end\n  else\n  begin\n    return(factB(n-1)*n);\n  end\nend:;");
    m_example = &m_example2;
#ifdef NOAH_HOST_PORT           // vendor: nothing gets the signal, its slot takes another type
    m_example->replace(QRegExp("\t"), "  ");
    setCurrentText(*m_example, true);
    editorTextChanged();        // to its height
#else
    emit signalInputExam(m_example);
#endif
}

// The question of the current row to Giac, the result into the row below
void CCTableView::procEnterPressed()
{
    int row = editRow;
    int col = editCol;
    if (row % 2 != 0)
        return;
    QMultiLineEdit *edit = (QMultiLineEdit *)cellWidget(row, col);
    if (edit) {
        QString question = edit->text();
        setText(row, 1, question);
        if (question.isEmpty()) {
            addBlankRows();
        } else {
#ifdef __mips__
            giac::gen g(std::string(question.latin1()), contextptr);
            giac::gen result;
#else
            giac::gen g, result;        // read below, where errors are caught
#endif
            int readingFile;
            std::string fileName;
            readingFile = 0;
            NK2WaitDialog *wait = new NK2WaitDialog(tr("正在计算,请稍候..."), this, "WaitDlg");
            wait->start();
            qApp->processEvents();
#ifdef __mips__
            xcas::icas_eval(g, result, readingFile, fileName, DEVICE_CONTEXT);
#else
            const std::string shown = hostCalculate(question.latin1(), g, result);
#endif
            wait->stop();
#ifdef __mips__
            giac::history_in(contextptr).push_back(g);
            giac::history_out(contextptr).push_back(result);
#else                                   // ans() looks where the calculation is
            giac::history_in(DEVICE_CONTEXT).push_back(g);
            giac::history_out(DEVICE_CONTEXT).push_back(result);
#endif
            QString answer(giac::printforparse.c_str());
            answer += QString(giac::printforlog.c_str());
#ifdef __mips__
            answer += QString(result.print().c_str());
#else
            answer += QString(shown.c_str());
#endif
            appendQA(question, answer, row);
            setCurrentCell(row + 2, 1);
            giac::printforlog.clear();
            giac::printforparse.clear();
        }
    }
    horizontalScrollBar()->setValue(0);
}

void CCTableView::paintFocus(QPainter *, const QRect &)
{
}

void CCTableView::copyEx4()
{
    m_example4 = "";
    m_example4 += QString("sumB(n):=\nbegin\n\t local SUM,j;\n\t SUM:=0;\n\t if(n<=0)\n  begin\n"
                          "\t\t   return(\"Wrong Argument!\");\n\t end\n\t for j from 1 to n do\n  \t  SUM:=SUM+j^2;\n"
                          "\t end\n\t return(SUM);\nend:;");
    m_example = &m_example4;
#ifdef NOAH_HOST_PORT           // vendor: nothing gets the signal, its slot takes another type
    m_example->replace(QRegExp("\t"), "  ");
    setCurrentText(*m_example, true);
    editorTextChanged();        // to its height
#else
    emit signalInputExam(m_example);
#endif
}

void CCTableView::resizeEvent(QResizeEvent *e)
{
    CCQTable::resizeEvent(e);
#ifdef NOAH_HOST_RESIZE
    const int width = QMAX(e->size().width() - 40, 100);
    if (width != columnwidth) {
        columnwidth = width;
        for (int row = 0; row < numRows(); row++) {     // the line ends are others
            if (row % 2 == 0 || !text(row, 1).isEmpty())
                resetRowHeight(row);
        }
    }
#endif
    setColumnWidth(1, columnwidth);
}

void CCTableView::contentsMouseMoveEvent(QMouseEvent *)
{
}

void CCTableView::contentsMouseDoubleClickEvent(QMouseEvent *)
{
}

void CCTableView::contentsMousePressEvent(QMouseEvent *e)
{
    std::vector<int>::iterator it;
    for (it = m_bottoms.begin(); it != m_bottoms.end(); ++it) {
        if (*it == m_lastBottom)
            break;
    }
    if (it == m_bottoms.end())
        m_bottoms.push_back(m_lastBottom);
    if (!e)
        return;
    for (it = m_bottoms.begin(); it != m_bottoms.end(); it++) {
        if (*it == e->y())
            return;
    }

    int row = rowAt(e->y());
    int col = columnAt(e->x());
    if (e->button() == LeftButton) {
        if (row % 2 == 0) {
            if (col == 0) {
                m_pressed = true;
                m_pressedRow = row;
                m_pressedCol = 0;
                updateCell(row, 0);
            } else if (col == 1) {
                CCQTable::contentsMousePressEvent(e);
            }
        }
        horizontalScrollBar()->setValue(0);
    }
}

void CCTableView::procKeyUpPressed()
{
    if (editRow != 0)
        setCurrentCell(editRow - 2, 1);
    horizontalScrollBar()->setValue(0);
}

// The text of the editor, if there is one there, else that of the cell
QString CCTableView::editText(int row, int col)
{
    QMultiLineEdit *edit = (QMultiLineEdit *)cellWidget(row, col);
    if (edit)
        return edit->text();
    return text(row, col);
}

void CCTableView::clear()
{
    m_pressed = false;
    m_pressedRow = 0;
    m_pressedCol = 0;
    setNumRows(0);
    addBlankRows();
    QMultiLineEdit *edit = (QMultiLineEdit *)cellWidget(0, 1);
    if (edit)
        edit->setText("");
#ifndef NOAH_HOST_RESIZE
    columnwidth = 280;
#endif
    setColumnWidth(1, columnwidth);
    horizontalScrollBar()->setValue(0);
}

void CCTableView::copyEx3()
{
    m_example3 = "";
    m_example3 += QString("sumC(n):={\n\t local SUM,j;\n\t SUM:=0;\n\t if(n<=0){\n\t\t return(\"Wrong Argument!\");\n"
                          "\t }\n\t for(j:=1;j<=n;j++){\n\t\t SUM:=SUM+j^2;\n\t }\n\t return(SUM);\n}:;");
    m_example = &m_example3;
#ifdef NOAH_HOST_PORT           // vendor: nothing gets the signal, its slot takes another type
    m_example->replace(QRegExp("\t"), "  ");
    setCurrentText(*m_example, true);
    editorTextChanged();        // to its height
#else
    emit signalInputExam(m_example);
#endif
}

bool CCTableView::getQuestionList(QStringList &list)
{
    QString s;
    list.clear();
    for (int i = 0; i < numRows(); i += 2) {
        s = text(i, 1);
        if (!s.isEmpty())
            list.append(s);
    }
    return TRUE;
}

void CCTableView::saveEditText()
{
    int row = editRow;
    int col = editCol;
    QMultiLineEdit *edit = (QMultiLineEdit *)cellWidget(row, col);
    if (edit) {
        QString s = edit->text();
        setText(row, col, s);
    }
}

bool CCTableView::eventFilter(QObject *o, QEvent *e)
{
    if (o && e && e->type() == QEvent::KeyPress) {
        switch (((QKeyEvent *)e)->key()) {
            case Key_Escape: case Key_Return: procEscapePressed(); return TRUE;
            case Key_Menu: return TRUE;
            default: return FALSE;
        }

    }
    return CCQTable::eventFilter(o, e);
}

void CCTableView::procEscapePressed()
{
    QMultiLineEdit *edit = (QMultiLineEdit *)cellWidget(editRow, editCol);
    if (!edit) {
        emit keyEscapePressed(); return; }
        QString s = edit->text();
        if (s.isEmpty()) emit keyEscapePressed(); else edit->clear();

    }

void CCTableView::setCurrentCell(int row, int col)
{
    if (col == 1 && row < numRows() && row >= 0 && row % 2 == 0)
        CCQTable::setCurrentCell(row, 1);
}

void CCTableView::setCurrentText(const QString &s, bool insert)
{
    int row = editRow;
    int col = editCol;
    QMultiLineEdit *edit = (QMultiLineEdit *)cellWidget(row, col);
    if (edit) {
        if (insert) {
            int line, column;
            edit->getCursorPosition(&line, &column);
            edit->insertAt(s, line, column);
        } else {
            edit->setText(s);
        }
    }
    setText(row, col, s);
}

void CCTableView::endEdit(int row, int col, bool accept, bool replace)
{
    CCQTable::endEdit(row, col, accept, replace);
}

// Not called
QMultiLineEdit *CCTableView::getCurrentLineCursor()
{
    QMultiLineEdit *edit = (QMultiLineEdit *)cellWidget(editRow, editCol);
    if (!edit)
        return 0;
    return edit;
}

void CCTableView::procKeyDownPressed()
{
    if (editRow != numRows() - 2)
        setCurrentCell(editRow + 2, 1);
    horizontalScrollBar()->setValue(0);
}
