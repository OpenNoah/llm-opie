// The result of an exercise.

#ifndef WDJKFILLGRADE_H
#define WDJKFILLGRADE_H

#include <nmqdialog.h>
#include <qlabel.h>
#include <qstring.h>

class WDJKFillGrade : public NMQDialog
{
    Q_OBJECT
public:
    WDJKFillGrade(QWidget *parent = 0, const char *name = 0);
    ~WDJKFillGrade();
    void initParams(int all, int right);
signals:
    void closeGrade();
protected:
    void paintEvent(QPaintEvent *e);
    void keyPressEvent(QKeyEvent *e);
    void closeEvent(QCloseEvent *e);
private:
    void createWidget();
    void displayContext();
    QString getComment(int percent);

    QLabel *m_pText;
    QLabel *m_pTitle;
    int     m_all;
    int     m_right;
    int     m_wrong;
    int     m_percent;
    QString m_unused;
};

#endif // WDJKFILLGRADE_H
