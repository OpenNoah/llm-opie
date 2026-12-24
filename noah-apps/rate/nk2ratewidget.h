#ifndef NK2RATEWIDGET_H
#define NK2RATEWIDGET_H

#include <qbuttongroup.h>
#include <qlabel.h>
#include <qlineedit.h>
#include <qlist.h>
#include <qwidget.h>

class MySkinButton;
class QScrollView;

// The name of a currency.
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

// The number of a currency.
class NK2LineEdit : public QLineEdit
{
    Q_OBJECT
public:
    NK2LineEdit(const QString &text, QWidget *parent, const char *name = 0);
    ~NK2LineEdit();

signals:
    void focusInSign();
    void focusOutSign();

protected:
    void keyPressEvent(QKeyEvent *e);
    void focusInEvent(QFocusEvent *e);
    void focusOutEvent(QFocusEvent *e);

private:
    int m_unused;
};

// A currency: name and number.
class NK2RateLine : public QWidget
{
    Q_OBJECT
    friend class NK2RateDisplay;
public:
    NK2RateLine(QString text, int index, QWidget *parent = 0, const char *name = 0);
    ~NK2RateLine();

    void setFocus(bool focus);
    void NK2rateLineSetFocus();
    QString getLineeditText();
    void setInputText(QString &text);

public slots:
    void setLineEditText(int index, const QString &text);
    void setLineEditText(const QString &text);
    void watchLineEditText(const QString &text);
    void setLabelFocusInBackgroundColor();
    void setLabelFocusOutBackgroundColor();

signals:
    void lineEditTextChanged(int &index, const QString &text);
    void selectionChanged();            // not used
    void cleanZeroButtonSignal(int id);

private:
    NK2Label *m_label;
    NK2LineEdit *m_edit;
    QWidget *m_labelLine;               // the lines below the name and the number
    QWidget *m_editLine;
    int m_index;
};

// All currencies.
class NK2RateDisplay : public QWidget
{
    Q_OBJECT
public:
    NK2RateDisplay(QWidget *parent = 0, const char *name = 0);
    ~NK2RateDisplay();

    void loadExchangeRate();
    bool saveExchangeRate();
    void loadDefaultExchangeRate();
    bool saveDefaultExchangeRateFile();
    void setCurExchangeRate();
    void disconnectSignalSlot();

public slots:
    void clearZeroExchangeRate();
    void setAllLineEditText(int &index, const QString &text);

signals:
    void throwSignalCleanZeroButtonSignal(int id);
    void signalScrollMax();
    void signalScrollMin();

protected:
    void keyPressEvent(QKeyEvent *e);

private:
    int m_unused;
    bool m_saved;
    NK2RateLine *m_line;
    int m_unused2[2];
    QList<NK2RateLine> m_lines;
};

// The currencies with the scroll bar and the digits below.
class NK2RateWidget : public QWidget
{
    Q_OBJECT
public:
    NK2RateWidget(QWidget *parent = 0, const char *name = 0);
    ~NK2RateWidget();

    void clearZeroExchangeRate();

public slots:
    void dealDigitBtnGrp(int id);
    void pressPageDown();
    void pressPageUp();
    void pressKeyDown();
    void pressKeyUp();

signals:
    void sendButtonText(QString &text); // not used
    void sendCloseWindowSign();

protected:
    void keyPressEvent(QKeyEvent *e);

private:
    NK2RateDisplay *m_display;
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
    int m_unused;
};

// The same with the rates themselves, in 汇率设置.
class NK2RateSetWidget : public QWidget
{
    Q_OBJECT
public:
    NK2RateSetWidget(int unused, QWidget *parent = 0, const char *name = 0);
    ~NK2RateSetWidget();

public slots:
    void dealDigitBtnGrp(int id);
    void pressPageDown();
    void pressPageUp();
    void pressKeyDown();
    void pressKeyUp();
    bool saveNewExchangeRate();
    void loadDefaultExchangeRate();

signals:
    void sendButtonText(QString &text); // not used
    void sendCloseWindowSign();

protected:
    void keyPressEvent(QKeyEvent *e);

private:
    NK2RateDisplay *m_display;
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
