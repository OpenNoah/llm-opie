#ifndef KEYTSTDLG_H
#define KEYTSTDLG_H
#include "nmqdialog.h"

class QLabel;
class QHBoxLayout;
class QVBoxLayout;
class MyButton;

class KeyTstDlg : public NMQDialog
{
    Q_OBJECT
public:
    KeyTstDlg(QWidget *parent = 0, const char *name = 0, bool modal = FALSE, WFlags f = 0);
    ~KeyTstDlg();

protected:
    void keyPressEvent(QKeyEvent *e);
    void mousePressEvent(QMouseEvent *e);
    bool eventFilter(QObject *o, QEvent *e);

private:
    MyButton *m_keyUp;
    MyButton *m_keyDown;
    MyButton *m_keyLeft;
    MyButton *m_keyRight;
    MyButton *m_keyEscape;
    MyButton *m_keyEnter;
    MyButton *m_keyGameA;
    MyButton *m_keyGameB;
    MyButton *m_keyQ;
    MyButton *m_keyW;
    MyButton *m_keyE;
    MyButton *m_keyR;
    MyButton *m_keyT;
    MyButton *m_keyY;
    MyButton *m_keyU;
    MyButton *m_keyI;
    MyButton *m_keyO;
    MyButton *m_keyP;
    MyButton *m_keyA;
    MyButton *m_keyS;
    MyButton *m_keyD;
    MyButton *m_keyF;
    MyButton *m_keyG;
    MyButton *m_keyH;
    MyButton *m_keyJ;
    MyButton *m_keyK;
    MyButton *m_keyL;
    MyButton *m_keyZ;
    MyButton *m_keyX;
    MyButton *m_keyC;
    MyButton *m_keyV;
    MyButton *m_keyB;
    MyButton *m_keyN;
    MyButton *m_keyM;
    MyButton *m_keyDot;
    MyButton *m_keyShift;
    MyButton *m_keyMenu;
    MyButton *m_keyIME;
    MyButton *m_keySpace;
    MyButton *m_keyCaps;
    MyButton *m_keyDel;
    MyButton *m_keySound;
    MyButton *m_keyReturn;
    MyButton *m_keyOK;
    QHBoxLayout *m_row1;
    QHBoxLayout *m_row2;
    QHBoxLayout *m_row3;
    QHBoxLayout *m_row4;
    QHBoxLayout *m_row34;
    QVBoxLayout *m_column34;
    QVBoxLayout *m_letters;
    QLabel *m_quit;
    QHBoxLayout *m_leftRight;
    QVBoxLayout *m_arrows;
    QVBoxLayout *m_game;
    QHBoxLayout *m_top;
    QVBoxLayout *m_layout;
};

#endif
