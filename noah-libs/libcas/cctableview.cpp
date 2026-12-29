// The table: input of the questions, calculation with Giac, output of the answers as pictures by libAskEdit.

#include <qfile.h>
#include <qpainter.h>
#include "cctableview.h"
#include "giac063.h"
#include <qapplication.h>
#include "ccpicture.h"
#include <qscrollbar.h>
#include <qlineedit.h>
#include <qregexp.h>
#include <qevent.h>
#include <qfontmetrics.h>
#include <qtextcodec.h>
#include <dlfcn.h>
#include <stdio.h>
#include <string.h>
#include "nk2waitdialog.h"

extern int columnwidth;

#define GBK(s) QTextCodec::codecForName("GBK")->toUnicode(s)

#define NO_ANSWER "./tmp/popupbg.png"
#define ROW_HEIGHT 22

// libAskEdit.so: a picture of a MathML text, a new file in path
typedef QString (*GetImage)(const QString &mathml, const QString &path);

CCTableView::CCTableView(QWidget *parent, const char *name)
    : CCQTable(parent, name)
{
    initUI();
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
    setHScrollBarMode(Auto);
    setNumCols(2);
    setColumnWidth(0, 22);
    setNumRows(0);
    addBlankRows();
    horizontalScrollBar()->setValue(0);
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

void CCTableView::saveEditText()
{
    int row = editRow;
    int col = editCol;
    QLineEdit *edit = (QLineEdit *)cellWidget(row, col);
    if (edit) {
        QString s = edit->text();
        setText(row, col, s);
    }
}

void CCTableView::clear()
{
    m_pressed = false;
    m_pressedRow = 0;
    m_pressedCol = 0;
    setNumRows(0);
    addBlankRows();
    QLineEdit *edit = (QLineEdit *)cellWidget(0, 1);
    if (edit)
        edit->setText("");
    columnwidth = 280;
    setColumnWidth(1, columnwidth);
    horizontalScrollBar()->setValue(0);
}

void CCTableView::paintCell(QPainter *p, int row, int col, const QRect &cr, bool selected)
{
    if (!p)
        return;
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
            QPixmap pm(pixmap(row, 1));
            if (!pm.isNull())
                p->drawPixmap(r.topLeft(), pm);
        }
    }
    m_lastBottom = m_bottom;
    m_bottom = cr.bottom();
}

bool CCTableView::eventFilter(QObject *o, QEvent *e)
{
    if (!o || !e)
        return CCQTable::eventFilter(o, e);
    if (e->type() == QEvent::KeyPress) {
        switch (((QKeyEvent *)e)->key()) {
        case Key_Return:
            procEscapePressed();
            return TRUE;
        case Key_Enter:
            procEnterPressed();
            return TRUE;
        case Key_Up:
            procKeyUpPressed();
            return TRUE;
        case Key_Down:
            procKeyDownPressed();
            return TRUE;
        case Key_Escape:
        case Key_F1:
        case Key_F21:
        case Key_F22:
        case Key_F23:
        case Key_F24:
        case Key_F25:
        case Key_Menu:
            m_key = new QKeyEvent(*(QKeyEvent *)e);
            QApplication::postEvent(parent(), m_key);
            return TRUE;
        default:
            return FALSE;
        }
    }
    return CCQTable::eventFilter(o, e);
}

// The question of the current row to Giac, the picture of the result into the row below
void CCTableView::procEnterPressed()
{
    int row = editRow;
    int col = editCol;
    if (row % 2 != 0)
        return;
    QLineEdit *edit = (QLineEdit *)cellWidget(row, col);
    if (edit) {
        QString question = edit->text();
        setText(row, 1, question);
        if (question.isEmpty()) {
            addBlankRows();
        } else {
            giac::gen g(GEN_ARGUMENTS(std::string(question.latin1())));
            giac::gen result;
            int readingFile;
            std::string fileName;
            readingFile = 0;
            NK2WaitDialog *wait = new NK2WaitDialog(GBK("正在计算,请稍候..."), this, "WaitDlg");     // vendor: not deleted
            wait->start();
            qApp->processEvents();
            xcas::icas_eval(g, result, readingFile, fileName, DEVICE_CONTEXT);
            wait->stop();
            giac::history_in.push_back(g);
            giac::history_out.push_back(result);
            QString answer;
            void *lib = dlopen("libAskEdit.so", RTLD_LAZY);
            if (!lib) {
                answer = "";
                printf("Can not load libAskEdit.so\n");
            } else {
                GetImage getImage = (GetImage)dlsym(lib, "NK2_GetImage");
                answer = getImage(QString("<math><mrow>") + giac::gen2mathml(result).c_str()
                                  + QString("</mrow></math>"), "/tmp");
#ifndef NOAH_HOST_PORT
                dlclose(lib);
#endif
            }
            appendQA(question, answer, row);
#ifdef NOAH_HOST_PORT           // vendor: leaves the pictures in /tmp
            QFile::remove(answer);
#endif
            setCurrentCell(row + 2, 1);
        }
    }
    horizontalScrollBar()->setValue(0);
}

void CCTableView::appendQA(const QString &question, const QString &answer, int row)
{
    setCurrentCell(row, 1);
    setCurrentText(question);
    resetRowHeight(row);
    QPixmap pm(answer);
    if (pm.width() > columnwidth) {
        columnwidth = pm.width();
        setColumnWidth(1, columnwidth);
    }
    setPixmap(row + 1, 1, pm);
    resetRowHeight(row + 1);
    if (row == numRows() - 2)
        addBlankRows();
    horizontalScrollBar()->setValue(0);
}

// Two more rows; from 4000 on the oldest two go instead
void CCTableView::addBlankRows()
{
    int rows = numRows();
    if (rows < 4000) {
        setNumRows(rows + 2);
    } else {
        QLineEdit *edit = (QLineEdit *)cellWidget(editRow, editCol);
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

void CCTableView::resetRowHeight(int row)
{
    if (row % 2 == 0) {
        QFontMetrics fm(font());
        int lines = procQAText(text(row, 1)).contains("\n");
        int h = (lines + 1) * fm.height();
        setRowHeight(row, QMAX(h, ROW_HEIGHT));
    } else {
        QPixmap pm(pixmap(row, 1));
        if (pm.isNull()) {
            hideRow(row);
        } else {
            showRow(row);
            setRowHeight(row, QMAX(pm.height(), ROW_HEIGHT));
        }
    }
}

// s with line ends where a line gets as wide as column 1
QString CCTableView::procQAText(const QString &s)
{
    QString str(s);
    str.replace(QRegExp("\n"), " ");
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

void CCTableView::procEscapePressed()
{
    QLineEdit *edit = (QLineEdit *)cellWidget(editRow, editCol);
    if (!edit) {
        emit keyEscapePressed();
        return;
    }
    QString s = edit->text();
    if (s.isEmpty()) {
        emit keyEscapePressed();
    } else {
        edit->clear();
    }
}

CCTableView::~CCTableView()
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

void CCTableView::setCurrentCell(int row, int col)
{
    if (col == 1 && row < numRows() && row >= 0 && row % 2 == 0)
        CCQTable::setCurrentCell(row, 1);
}

void CCTableView::resizeEvent(QResizeEvent *e)
{
    CCQTable::resizeEvent(e);
    setColumnWidth(1, columnwidth);
}

void CCTableView::endEdit(int row, int col, bool accept, bool replace)
{
    CCQTable::endEdit(row, col, accept, replace);
}

// The text of the editor, if there is one there, else that of the cell
QString CCTableView::editText(int row, int col)
{
    QLineEdit *edit = (QLineEdit *)cellWidget(row, col);
    if (edit)
        return edit->text();
    return text(row, col);
}

void CCTableView::procKeyUpPressed()
{
    if (editRow != 0)
        setCurrentCell(editRow - 2, 1);
    horizontalScrollBar()->setValue(0);
}

void CCTableView::procKeyDownPressed()
{
    if (editRow != numRows() - 2)
        setCurrentCell(editRow + 2, 1);
    horizontalScrollBar()->setValue(0);
}

// The editor of the current cell
QLineEdit *CCTableView::getCurrentLineCursor()
{
    QLineEdit *edit = (QLineEdit *)cellWidget(editRow, editCol);
    if (!edit)
        return 0;
    return edit;
}

void CCTableView::contentsMouseDoubleClickEvent(QMouseEvent *)
{
}

void CCTableView::contentsMouseMoveEvent(QMouseEvent *)
{
}

void CCTableView::paintFocus(QPainter *, const QRect &)
{
}

void CCTableView::setCurrentText(const QString &s)
{
    int row = editRow;
    int col = editCol;
    QLineEdit *edit = (QLineEdit *)cellWidget(row, col);
    if (edit)
        edit->setText(s);
    setText(row, col, s);
}
