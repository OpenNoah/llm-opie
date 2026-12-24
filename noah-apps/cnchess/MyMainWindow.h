#ifndef MYMAINWINDOW_H
#define MYMAINWINDOW_H

#include <qfont.h>
#include <qmainwindow.h>

class QLabel;
class QTimer;

class MyMainWindow : public QMainWindow
{
    Q_OBJECT
public:
    MyMainWindow();
    ~MyMainWindow();

    void init();

protected:
    void keyPressEvent(QKeyEvent *e);
    void closeEvent(QCloseEvent *e);

private slots:
    void fileNew();
    void fileOpen();
    void fileSave();
    void filePrint();
    void fileQuit();
    void editUndo();
    void editRedo();
    void helpAbout();
    void helpAboutQt();
    void helpManual();
    void showRedTime();
    void showBlackTime();
    void stopRedTime();
    void stopBlackTime();
    void stopTime();

private:
    QFont font;                 // not used
    bool flag;                  // not used
    QLabel *redLabel;
    QLabel *blackLabel;
    QTimer *timer;
    int redTime;                // seconds
    int blackTime;
};

#endif
