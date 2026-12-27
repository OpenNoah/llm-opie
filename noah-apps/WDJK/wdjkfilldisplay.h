// The solution: the sentence, its translation or both.

#ifndef WDJKFILLDISPLAY_H
#define WDJKFILLDISPLAY_H

#include <nmqdialog.h>
#include <qlabel.h>
#include <qstring.h>

enum DY_TYPE { DY_CHINESE, DY_ENGLISH, DY_BOTH };

class WDJKFillDisplay : public NMQDialog
{
    Q_OBJECT
public:
    WDJKFillDisplay(const QString &english, const QString &chinese, DY_TYPE type, QWidget *parent = 0,
                    const char *name = 0);
    ~WDJKFillDisplay();
    void setAllAndRight(int all, int right);
signals:
    void gradeClose();
    void displayClose();
protected:
    void paintEvent(QPaintEvent *e);
    void keyPressEvent(QKeyEvent *e);
    void closeEvent(QCloseEvent *e);
private:
    void createItemWidget();
    void setDisplay();

    QLabel *m_pFirst;
    QLabel *m_pSecond;
    int     m_type;
    QString m_chinese;
    QString m_english;
    int     m_all;                      // the last three: set, never used (vendor)
    int     m_right;
    int     m_unused;
};

#endif // WDJKFILLDISPLAY_H
