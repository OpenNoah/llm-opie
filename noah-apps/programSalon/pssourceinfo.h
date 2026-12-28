#ifndef PSSOURCEINFO_H
#define PSSOURCEINFO_H

#include "nk2dialog.h"

class CTextEdit;
class NK2TabBar;

// The texts of a sample program, from its folder
class tagRubric
{
public:
    QString title;          // the folder's name
    QString question;       // 题干.txt
    QString answer;         // 答案.txt
    QString analysis;       // 解析.txt
    QString path;
};

// Shows the texts of a sample program and opens it in NOAH-IDE
class PSSourceInfo : public NK2Dialog
{
    Q_OBJECT
public:
    PSSourceInfo(QString &path, bool ide, QWidget *parent = 0, const char *name = 0);
    ~PSSourceInfo();

private slots:
    void procEnterIDE();
    void procSelectTab(int index);

protected:
    void showEvent(QShowEvent *e);

private:
    void initUI();
    void initTabBar();

    QString m_path;
    bool m_ide;
    CTextEdit *m_text;
    tagRubric m_rubric;
    NK2TabBar *m_tabBar;
};

#endif
