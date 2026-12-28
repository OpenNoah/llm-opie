#ifndef CCMAINWINDOW_H
#define CCMAINWINDOW_H

#include <qstring.h>
#include <qwidget.h>

class CCTableView;

// The table of questions and answers, and the file for it
class CCMainWindow : public QWidget
{
    Q_OBJECT
public:
    CCMainWindow(QWidget *parent = 0, const char *name = 0);
    ~CCMainWindow();

    void Calc();
    void initUI();
    void procOpen(QString file);
    void procSave();
    bool IsCharAlpha(char c);
    bool IsCharDigit(char c);
    void setss(int x, int y, int w, int h);

private slots:
    void clear();
    void procInput(const QString &);

protected:
    void keyPressEvent(QKeyEvent *);

private:
    CCTableView *m_table;       // +156
    QString      m_fileName;    // +160, the name given last
    char         m_text[100];   // +164, the question while the help is looked for
    bool         m_chinese;     // +264, for CASFunctionDlg: false
    QKeyEvent   *m_key;         // +268, the last one that went to the parent
};

#endif // CCMAINWINDOW_H
