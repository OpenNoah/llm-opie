#ifndef CCTABLEVIEW_H
#define CCTABLEVIEW_H

#include "ccqtable.h"

#include <iostream>

#include <qpixmap.h>
#include <qstring.h>
#include <qstringlist.h>
#include <vector>

class QLineEdit;

// The table of cas: two rows for each question (even row: the question, editable; odd row: the picture of the
// answer), a picture in column 0 and the text or the answer in column 1.
class CCTableView : public CCQTable
{
    Q_OBJECT
public:
    CCTableView(QWidget *parent = 0, const char *name = 0);
    ~CCTableView();

    void initUI();
    void setQuestionList(const QStringList &list);
    bool getQuestionList(QStringList &list);
    void appendQA(const QString &question, const QString &answer, int row);
    void addBlankRows();
    void resetRowHeight(int row);
    QString procQAText(const QString &s);
    void saveEditText();
    QLineEdit *getCurrentLineCursor();
    QString cellText(int row, int col);
    static int stop();

public slots:
    void setCurrentCell(int row, int col);
    void setCurrentText(const QString &s);
    void clear();
    void procEnterPressed();
    void procCalc(QString);
    void createThread();

signals:
    void keyEscapePressed();
    void signalInput(const QString &);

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
    int     m_unused;               // +396
    std::vector<int> m_bottoms;     // +400
};

#endif // CCTABLEVIEW_H
