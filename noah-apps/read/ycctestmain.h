// YccTestMain: the mock exam: year, paper, start.

#ifndef YCCTESTMAIN_H
#define YCCTESTMAIN_H

#include <iostream>
#include <qstring.h>
#include <nmqdialog.h>

class QComboBox;
class QLineEdit;
class yccButton;

class YccTestMain : public NMQDialog
{
    Q_OBJECT
public:
    /* offset: of the directory with the years */
    YccTestMain(unsigned int offset, QWidget *parent = 0, QString title = QString::null, bool modal = FALSE, WFlags f = 0,
                bool hasTaskBar = FALSE);
    ~YccTestMain();

public slots:
    void selecteNianJi(int index);
    void selecteTaoTi(int index);
    void startButPressed();
    void initListView();
    void testStart();
    void timeOutSlots();

signals:
    void timeOutSignals();              // every minute

protected:
    void paintEvent(QPaintEvent *e);
    void keyPressEvent(QKeyEvent *e);

private:
    int m_unused[4];                // +212
    yccButton *m_start;             // +228
    yccButton *m_exit;              // +232
    QComboBox *m_nianJi;            // +236
    QComboBox *m_taoTi;             // +240
    QLineEdit *m_time;              // +244
    bool m_started;                 // +248
};

#endif
