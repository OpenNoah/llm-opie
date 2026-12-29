// The table of cas: input of the questions, calculation with Giac, output of the answers as pictures by mimeTeX.

#include <qpainter.h>
#include "cctableview.h"
#include "ngiac.h"
#include <qapplication.h>
#include "ccpicture.h"
#include <qscrollbar.h>
#include <qlineedit.h>
#include <qmessagebox.h>
#include <qregexp.h>
#include <qevent.h>
#include <qfile.h>
#include <qfontmetrics.h>
#include <pthread.h>
#include <string.h>
#include "casconfigdlg.h"
#include "nk2waitdialog.h"

extern "C" char *CreateGifFromEq(char *expression);     // libmimetex: the name of a new file in /tmp

extern int columnwidth;

#ifdef __mips__
giac::context giac_context;
const giac::context *contextptr = &giac_context;
#else                           // one context, which also has the settings
#define contextptr DEVICE_CONTEXT
#endif

#include "casfunctionnames.h"
#include <qfile.h>               // not needed; with it the compiler makes the same code as the vendor's

// The names that Giac has and those of this program for them
static const QString giacNames[] = {
    "a2q", "canonical_form", "comDenom", "cSolve", "fMax", "fMin", "pmin", "subMat",
};
static const QString casNames[] = {
    "quadratic", "canonical", "rational", "csolve", "fmax", "fmin", "minpoly", "submat",
};

#define NO_ANSWER "./tmp/popupbg.png"
#define ROW_HEIGHT 22

CCTableView::CCTableView(QWidget *parent, const char *name)
    : CCQTable(parent, name)
{
    QPEApplication::grabKeyboard();
    initUI();
}

void CCTableView::initUI()
{
    setBackgroundColor(white);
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
#ifdef NOAH_HOST_RESIZE
    columnwidth = QMAX(width() - 40, 100);
#else
    columnwidth = 280;
#endif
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
        int key = ((QKeyEvent *)e)->key();
        if (key == Key_F2)
            return TRUE;
        if (key == Key_F3)
            return TRUE;
        if (key == Key_F4)
            return TRUE;
        if (key == Key_F5)
            return TRUE;
        if (key == Key_F9)
            return TRUE;
        if (key == Key_F10)
            return TRUE;
        switch (key) {
        case Key_Escape:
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
        case Key_Menu:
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
        QString result1("");
        QString shown(question);
        setText(row, 1, question);
        if (question.isEmpty()) {
            addBlankRows();
        } else if (question.at(0) != '#') {
            if (question.utf8().length() != question.length()) {
                QString utf8(question.utf8());          // vendor: not used
                for (int i = 0; i < FUNCTION_NAMES; i++)
                    result1 = question.replace(QRegExp(chineseNames[i]), englishNames[i]);
                question = result1;
            }
            result1 = "";
            for (int i = 0; i < 8; i++)
                result1 = question.replace(QRegExp(casNames[i]), giacNames[i]);
            question = result1;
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
#ifndef __mips__
            // Vendor: gives the settings to Giac as questions, so that ans() is one of them.
            const std::string text = hostCalculate(question.latin1(), g, result);
            wait->stop();
            delete wait;
#else
            if (CASConfigDlg::configCheck) {
                QString s("");
                if (CASConfigDlg::radianMode)
                    s = "angle_radian := 1";
                else
                    s = "angle_radian := 0";
                procCalc(s);
                if (CASConfigDlg::complexMode)
                    s = "complex_mode := 1";
                else
                    s = "complex_mode := 0";
                procCalc(s);
                QString digits("Digits := ");
                s = CASConfigDlg::digitsGIAC;
                digits += s;
                procCalc(digits);
            }
            xcas::icas_eval(g, result, readingFile, fileName, (giac::context *)contextptr);
            wait->stop();
#endif
            giac::history_in(contextptr).push_back(g);
            giac::history_out(contextptr).push_back(result);
            QString answer("");
#ifndef __mips__
            if (text == "NULL") {
#else
            if (strcmp(result.print(contextptr).c_str(), "NULL") == 0) {
#endif
                QString s("Too \\quad few \\quad arguments");
                answer = CreateGifFromEq((char *)s.ascii());
            } else
#ifdef __mips__
                answer = CreateGifFromEq((char *)giac::gen2tex(result, contextptr).c_str());
#else
            {
                std::string tex;
                try {
                    tex = giac::gen2tex(result, contextptr);
                } catch (std::exception &e) {
                    tex = "\\text{" + std::string(e.what()) + "}";
                }
                for (size_t i = 0; (i = tex.find("\\texttt{", i)) != std::string::npos; )
                    tex.replace(i, 7, "\\text");       // nor this
                for (size_t i = 0; (i = tex.find("\\_", i)) != std::string::npos; )
                    tex.replace(i, 2, "\\underline{\\ }");     // mimeTeX has no \_
                answer = CreateGifFromEq((char *)tex.c_str());
            }
#endif
            appendQA(shown, answer, row);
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

// Nothing calls createThread(): the vendor's try to stop a calculation from a second thread
void *TTSThread(void *)
{
    qDebug("<<<<<<<<  tts thread begin!");
    CCTableView::stop();
    return 0;
}

int CCTableView::stop()
{
    if (QMessageBox::information(0, tr("正在计算"), tr("若要停止计算请"), tr("停止计算"), 0) == 0) {
        if (giac::is_context_busy(DEVICE_CONTEXT))
            giac::kill_thread(true, DEVICE_CONTEXT);
        return 1;
    }
    return 0;
}

void CCTableView::procEscapePressed()
{
    qDebug("CCTableView::procEscapePressed\n");
    QLineEdit *edit = (QLineEdit *)cellWidget(editRow, editCol);
    if (!edit) {
        qDebug("CCTableView::procEscapePressed1\n");
        emit keyEscapePressed();
        return;
    }
    QString s = edit->text();
    if (s.isEmpty()) {
        qDebug("CCTableView::procEscapePressed2\n");
        emit keyEscapePressed();
    } else {
        qDebug("CCTableView::procEscapePressed3\n");
        edit->clear();
    }
}

// A line of the program itself: the settings
void CCTableView::procCalc(QString s)
{
    giac::gen g(std::string(s.latin1()), contextptr);
    giac::gen result;
    int readingFile;
    std::string fileName;
    readingFile = 0;
    xcas::icas_eval(g, result, readingFile, fileName, (giac::context *)contextptr);
    giac::history_in(contextptr).push_back(g);
    giac::history_out(contextptr).push_back(result);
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
#ifdef NOAH_HOST_RESIZE
    int column = QMAX(e->size().width() - 40, 100);
    for (int row = 1; row < numRows(); row += 2)
        column = QMAX(column, pixmap(row, 1).width());
    if (column != columnwidth) {
        columnwidth = column;
        setColumnWidth(1, columnwidth);
        for (int row = 0; row < numRows(); row += 2)    // the line ends are others
            resetRowHeight(row);
    }
#endif
    setColumnWidth(1, columnwidth);
}

void CCTableView::endEdit(int row, int col, bool accept, bool replace)
{
    CCQTable::endEdit(row, col, accept, replace);
}

void CCTableView::createThread()
{
    pthread_t thread;
    pthread_attr_t attr;
    pthread_attr_init(&attr);
    pthread_attr_setscope(&attr, PTHREAD_SCOPE_SYSTEM);
    pthread_attr_setdetachstate(&attr, PTHREAD_CREATE_DETACHED);
    pthread_create(&thread, &attr, TTSThread, 0);
}

// Not used (vendor): what is in the editor of a cell, else its text
QString CCTableView::cellText(int row, int col)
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
