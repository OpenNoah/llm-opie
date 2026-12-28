#ifndef CCMAINWINDOW_H
#define CCMAINWINDOW_H

#include "nk2window.h"

#include <qstring.h>

class CCTableView;
class NK2SkinButton;
class QTimer;

// The window of prg (函数编程): a table of questions and answers with six buttons in the title bar.
class CCMainWindow : public NK2Window
{
    Q_OBJECT
public:
    CCMainWindow(QString &file, QWidget *parent = 0, const char *name = 0);
    ~CCMainWindow();

    static int GetDiskFreeSize(const char *path);
    bool IsCharAlpha(char c);               // the vendor calls neither of the two
    bool IsCharDigit(char c);
    void initUI();
    void initTitleWidgets();
    void procSetting();
    void procOpen(bool direct, QString file);
    void procSave(QString name);

private slots:
    void clear();
    void procInput(const QString &);
    void procInputExam(const QString &);
    void procTitleButtonClicked();
    void closeEvent1();
    void autoSave();

protected:
    bool eventFilter(QObject *, QEvent *);
    void keyPressEvent(QKeyEvent *);
    void closeEvent(QCloseEvent *);

private:
    NK2SkinButton *m_buttons[6];    // +224: calculate, open, save, clear, setting, ask
    CCTableView   *m_table;         // +248
    QString        m_fileName;      // +252, without directory and ".prg"
    int            m_unused[25];    // +256
    bool           m_chinese;       // +356, the names of the functions in Chinese
    bool           m_modified;      // +357, ask before it is lost
    QTimer        *m_saveTimer;     // +360
    bool           m_changed;       // +364, for autoSave()
};

#endif // CCMAINWINDOW_H
