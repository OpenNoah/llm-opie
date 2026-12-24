#ifndef NK2UNITWIDGET_H
#define NK2UNITWIDGET_H

#include <qbuttongroup.h>
#include <qlabel.h>
#include <qlineedit.h>
#include <qlist.h>
#include <qwidget.h>

class MySkinButton;
class QScrollView;

extern int m_itemno;

// The name of a unit.
class NK2Label : public QLabel
{
    Q_OBJECT
public:
    NK2Label(QWidget *parent, const char *name = 0, WFlags f = 0);
    NK2Label(const QString &text, QWidget *parent, const char *name = 0, WFlags f = 0);
    ~NK2Label();

signals:
    void focusInSign();

protected:
    void mousePressEvent(QMouseEvent *e);
};

// The number of a unit.
class NK2LineEdit : public QLineEdit
{
    Q_OBJECT
public:
    NK2LineEdit(QWidget *parent, const char *name = 0);
    NK2LineEdit(const QString &text, QWidget *parent, const char *name = 0);
    ~NK2LineEdit();

signals:
    void focusInSign();
    void focusOutSign();
    void setLabelDifferentSign();       // not used

protected:
    void keyPressEvent(QKeyEvent *e);
    void focusInEvent(QFocusEvent *e);
    void focusOutEvent(QFocusEvent *e);
};

// A unit: name and number.
class NK2unitLine : public QWidget
{
    Q_OBJECT
    friend class NK2unitDisplay;
public:
    NK2unitLine(QString text, int unit, int index, QWidget *parent = 0, const char *name = 0);
    ~NK2unitLine();

    void setFocus(bool focus);
    void NK2unitLineSetFocus();
    void setInputText(QString &text);
    double tempConResult(double value, int from, int to);

public slots:
    void setLineEditText(int index, const QString &text);
    void watchLineEditText(const QString &text);
    void cleanInputText();
    void setLabelFocusInBackgroundColor();
    void setLabelFocusOutBackgroundColor();

signals:
    void cleanZeroButtonSignal(int id);
    void setLabelDifferentSign();       // not used
    void lineEditTextChanged(int &index, const QString &text);

private:
    NK2LineEdit *m_punitLineEdit;
    NK2Label *m_label;
    QWidget *m_editLine;                // the lines below the number and the name
    QWidget *m_labelLine;
    int m_unit;                         // the kind
    int m_index;                        // the unit in it
};

// All units of a kind.
class NK2unitDisplay : public QWidget
{
    Q_OBJECT
public:
    NK2unitDisplay(int unit, QWidget *parent = 0, const char *name = 0);
    ~NK2unitDisplay();

public slots:
    void setAllLineEditText(int &index, const QString &text);
    void getInputText(QString &text);

signals:
    void setLabelDifferentSign();       // not used
    void singal_ProgressPos(NK2unitLine *line);     // not used
    void throwSignalCleanZeroButtonSignal(int id);
    void signalScrollMax();
    void signalScrollMin();

protected:
    void keyPressEvent(QKeyEvent *e);

private:
    int m_unit;
    NK2unitLine *m_line;
    int m_unused[2];
    QList<NK2unitLine> m_lines;
};

// The units of a kind with the scroll bar and the digits below.
class NK2unitWidget : public QWidget
{
    Q_OBJECT
public:
    NK2unitWidget(int unit, QWidget *parent = 0, const char *name = 0);
    ~NK2unitWidget();

public slots:
    void dealDigitBtnGrp(int id);
    void setProgressPos(NK2unitLine *line);
    void pressPageDown();
    void pressPageUp();
    void pressKeyDown();
    void pressKeyUp();

signals:
    void sendButtonText(QString &text); // not used

protected:
    void keyPressEvent(QKeyEvent *e);

private:
    NK2unitDisplay *m_display;
    MySkinButton *m_button0;
    MySkinButton *m_button1;
    MySkinButton *m_button2;
    MySkinButton *m_button3;
    MySkinButton *m_button4;
    MySkinButton *m_button5;
    MySkinButton *m_button6;
    MySkinButton *m_button7;
    MySkinButton *m_button8;
    MySkinButton *m_button9;
    MySkinButton *m_buttonDot;
    MySkinButton *m_buttonMinus;
    MySkinButton *m_buttonDel;
    QButtonGroup m_group;
    QScrollView *m_scroll;
    QLabel *m_label;
};

#endif
