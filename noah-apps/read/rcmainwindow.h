// RCMainWindow: the first window of a package: how to solve, exercises, mock exam.

#ifndef RCMAINWINDOW_H
#define RCMAINWINDOW_H

#include <iostream>
#include <qmainwindow.h>
#include <qpixmap.h>
#include <qstring.h>
#ifdef NOAH_HOST_RESIZE
#include <qpe/noahresize.h>
#endif

class yccButton;

class RCMainWindow : public QMainWindow
{
    Q_OBJECT
public:
    RCMainWindow(QString file, QString title, QWidget *parent = 0, const char *name = 0);
    ~RCMainWindow();

signals:
    void timeOutSignals();
    void clickTijiaoSignals();

public slots:
    void clickJieTiJiQiao();
    void clickZongHeXunLian();
    void clickMoNiKaoShi();
    void clickTijiao();
    void putinButClkPro();
    void keyPressEvent(QKeyEvent *e);
    void toDrawXiahHua(int button, bool normal);

protected:
    bool event(QEvent *e);
#ifdef NOAH_HOST_RESIZE
    void resizeEvent(QResizeEvent *e);
#endif

private:
#ifdef NOAH_HOST_RESIZE
    NoahStretch m_stretch;
#endif
    int m_current;                  // +160 the button with the highlighted picture, 1 to 3
    yccButton *m_jtjq;              // +164
    yccButton *m_zhxl;              // +168
    yccButton *m_mnks;              // +172
    QPixmap m_normal;               // +176
    QPixmap m_pressed;              // +192
    QPixmap m_back;                 // +208
};

#endif
