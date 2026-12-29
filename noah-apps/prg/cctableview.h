#ifndef CCTABLEVIEW_H
#define CCTABLEVIEW_H

#include "ccqtable.h"

#include <iostream>

#include <qpixmap.h>
#include <qstring.h>
#include <qstringlist.h>
#include <vector>

// The table of prg: two rows for each question (even row: the question, editable; odd row: the answer), a picture in
// column 0 and the text in column 1.
class QMultiLineEdit;
class CCTableView : public CCQTable
{
    Q_OBJECT
public:
    CCTableView(QWidget *parent = 0, const char *name = 0);
    ~CCTableView();

    void initUI();
    void setQuestionList(const QStringList &list);
    void setExam(const QStringList &list);
    bool getQuestionList(QStringList &list);
    void appendQA(const QString &question, const QString &answer, int row);
    void addBlankRows();
    void resetRowHeight(int row);
    QString procQAText(const QString &s);
    void saveEditText();
    QString editText(int row, int col);     // the vendor calls neither of the two
    QMultiLineEdit *getCurrentLineCursor();

public slots:
    void setCurrentCell(int row, int col);
    void setCurrentText(const QString &s, bool insert);
    void clear();
    void procEnterPressed();
    void editorTextChanged();
    void copyEx1();
    void copyEx2();
    void copyEx3();
    void copyEx4();

signals:
    void keyEscapePressed();
    void signalInput(const QString &);
    void signalInputExam(QString *);

private slots:
    void procEscapePressed();
    void procKeyUpPressed();
    void procKeyDownPressed();

protected:
    bool eventFilter(QObject *, QEvent *);
    void resizeEvent(QResizeEvent *);
    void contentsMousePressEvent(QMouseEvent *);
    void contentsMouseReleaseEvent(QMouseEvent *);
    void contentsMouseDoubleClickEvent(QMouseEvent *);
    void contentsMouseMoveEvent(QMouseEvent *);
    void paintCell(QPainter *p, int row, int col, const QRect &cr, bool selected);
    void paintFocus(QPainter *p, const QRect &r);
    void endEdit(int row, int col, bool accept, bool replace);

private:
    QPixmap m_questionPic;          // +328
    QPixmap m_answerPic;            // +344
    QPixmap m_pressedPic;           // +360
    bool    m_pressed;              // +376, the picture of a question is held down
    int     m_pressedRow;           // +380
    int     m_pressedCol;           // +384
    int     m_bottom;               // +388, of the cell painted last
    int     m_lastBottom;           // +392, of the one before
    std::vector<int> m_bottoms;     // +396
    QString  m_example1;            // +408
    QString  m_example2;            // +412
    QString  m_example3;            // +416
    QString  m_example4;            // +420
    QString *m_example;             // +424, the one copied last
};

#endif // CCTABLEVIEW_H
