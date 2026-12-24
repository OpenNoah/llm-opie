// The window of shudu (Sudoku). By the vendor; names of members are ours.
#ifndef SUDOKUWIDGET_H
#define SUDOKUWIDGET_H

#include <qmainwindow.h>
#include <qpoint.h>
#include <qstring.h>

class QTimer;
class QPainter;

class SudokuWidget : public QMainWindow
{
    Q_OBJECT
public:
    SudokuWidget(QWidget *parent = 0, const char *name = 0, WFlags f = 0);
    ~SudokuWidget();

    void newGame();
    bool generateMap();
    void drawNumber(QPainter *p, int col, int row);
    bool checkValue(int col, int row);
    bool IsFinished();
    int validRect(QMouseEvent *e);
    void PlayMusic(QString file);
    void StopMusic();

public slots:
    void onRightMenuClicked();      // not called
    void onLeftMenuClicked();       // not called
    void onOKPressed();             // not called
    void updatetime();
    void loopMusic();

protected:
    void paintEvent(QPaintEvent *);
    void keyPressEvent(QKeyEvent *e);
    void mouseReleaseEvent(QMouseEvent *e);
    void focusInEvent(QFocusEvent *e);
    void focusOutEvent(QFocusEvent *e);

private:
    char puzzle[9][9];      // [column][row], 0 = empty
    char input[9][9];       // what the user has filled in
    QPoint cur;
    bool wrong;             // set by checkValue()
    bool playing;
    QTimer *clock;
    QString minute;
    QString second;
    QTimer *musicTimer;
    int soundReady;         // result of InitMp3()
    int soundFree;          // no other program was playing at the start
};

#endif
