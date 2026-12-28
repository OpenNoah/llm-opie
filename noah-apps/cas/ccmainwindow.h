#ifndef CCMAINWINDOW_H
#define CCMAINWINDOW_H

#include "nk2window.h"

#include <qstring.h>

class CCTableView;
class NK2SkinButton;
class QTimer;

// The window of cas (代数演算): a table of questions and answers with six buttons in the title bar.
class CCMainWindow : public NK2Window
{
    Q_OBJECT
public:
    CCMainWindow(QString &file, QWidget *parent = 0, const char *name = 0);
    ~CCMainWindow();

    static int GetDiskFreeSize(const char *path);
    bool IsCharAlpha(char c);
    bool IsCharDigit(char c);
    void initUI();
    void initTitleWidgets();
    void procSetting();
    void procOpen(bool direct, QString file);
    void procSave(QString name);
    void ReadConfigfile(int &digits, int &language, int &period, bool &radian, bool &complex);
    void WriteConfigfile(int digits, int language, int period, bool radian, bool complex);

private slots:
    void clear();
    void procInput(const QString &);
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
    QString        m_fileName;      // +252, without directory and ".cas"
    char           m_text[100];     // +256, the question while the help is looked for
    int            m_language;      // +356, 0..2: CASConfigDlg::GetApprox()
    int            m_period;        // +360, 0..3: CASConfigDlg::GetPeriod()
    bool           m_modified;      // +364, ask before it is lost
    QTimer        *m_saveTimer;     // +368
    bool           m_changed;       // +372, for autoSave()
};

#endif // CCMAINWINDOW_H
