#ifndef CAS_H
#define CAS_H

#include <stdio.h>

#include <qwidget.h>

class CCMainWindow;
class QHBox;
class QPushButton;

// The algebra program as a widget: the table and below it a bar with two buttons
class CAS : public QWidget
{
    Q_OBJECT
public:
    CAS(QWidget *parent = 0, const char *name = 0, WFlags f = 0);
    ~CAS();

    // Shows the questions of a saved file: file itself for *.cas, else length bytes of it from offset on, which
    // read() turns into plain text
    int Play(char type, int x, int y, int w, int h, const char *file, unsigned int offset, unsigned int length,
             int (*read)(FILE *, unsigned char *, int));
    void initUI();
    void setType(bool showBar);

private slots:
    void clickedSaveBt();
    void clickedCalcBt();

protected:
    void customEvent(QCustomEvent *);

private:
    QHBox        *m_bar;        // +156
    CCMainWindow *m_window;     // +160
    bool          m_unused;     // +164
    QPushButton  *m_calcBt;     // +168
    QPushButton  *m_saveBt;     // +172
};

#endif // CAS_H
