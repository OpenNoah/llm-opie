// YccTestMain: the mock exam: which paper, start; the wrong answers go into the list.

#ifndef YCCTESTMAIN_H
#define YCCTESTMAIN_H

#include <qstring.h>
#include <nmqdialog.h>

class QLineEdit;
class MYComBox;
class yccButton;

class YccTestMain : public NMQDialog
{
    Q_OBJECT
public:
    YccTestMain(QWidget *parent = 0, QString title = QString::null, bool modal = FALSE, WFlags f = 0, bool hasTaskBar = FALSE);
    ~YccTestMain();

public slots:
    void selecte(int index);
    void startButPressed();
    void initListView(int num);

protected:
    void paintEvent(QPaintEvent *e);
    void keyPressEvent(QKeyEvent *e);

private:
    int m_unused[3];                // +212
    yccButton *m_start;             // +224
    yccButton *m_exit;              // +228
    MYComBox *m_combo;              // +232
    QLineEdit *m_time;              // +236
    int m_test;                     // +240 the paper that was started last
    int m_index;                    // +244 the chosen one
};

#endif
