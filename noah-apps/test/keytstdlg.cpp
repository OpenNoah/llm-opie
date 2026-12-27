// The keyboard. A key on the screen turns orange, or back, with each press of the real one.
#include "keytstdlg.h"
#include <stdio.h>
#include <qlabel.h>
#include <qlayout.h>
#include <qpixmap.h>
#include <qapplication.h>
#include "mybutton.h"
#include "deletepointer.h"

static const QString s_pictures("/pics/np1000/test/");

#define KEY(key, name, picture, w, h)                                   \
    key = new MyButton(tr(name), this);                                 \
    key->setFocusPolicy(NoFocus);                                       \
    key->setPixmap(QPixmap(g_pPath + s_pictures + picture));            \
    key->setFixedSize(w, h);                                            \
    key->installEventFilter(this);

KeyTstDlg::KeyTstDlg(QWidget *parent, const char *name, bool modal, WFlags f)
    : NMQDialog(parent, name, modal, f)
{
    setBackgroundMode(PaletteBase);

    KEY(m_keyEscape, "esckey", "escape.jpg", 23, 26)
    KEY(m_keyUp, "upkey", "up.jpg", 29, 21)
    KEY(m_keyDown, "downkey", "down.jpg", 29, 21)
    KEY(m_keyLeft, "leftkey", "left.jpg", 21, 29)
    KEY(m_keyRight, "rightkey", "right.jpg", 21, 29)
    KEY(m_keyEnter, "enterkey", "enter.jpg", 23, 26)
    KEY(m_keyGameA, "game_a", "game_a.jpg", 28, 19)
    KEY(m_keyGameB, "game_b", "game_b.jpg", 28, 19)

    m_quit = new QLabel(tr("点触其它位置退出按键测试"), this);
    m_quit->installEventFilter(this);
    m_quit->setFixedHeight(50);
    m_quit->setAlignment(AlignCenter);

    m_leftRight = new QHBoxLayout(30);
    m_leftRight->addWidget(m_keyLeft);
    m_leftRight->addWidget(m_keyRight);

    m_arrows = new QVBoxLayout(1);
    m_arrows->addWidget(m_keyUp);
    m_arrows->addLayout(m_leftRight);
    m_arrows->addWidget(m_keyDown);

    m_game = new QVBoxLayout(1);
    m_game->addWidget(m_keyEscape);
    m_game->addWidget(m_keyGameA);
    m_game->addWidget(m_keyGameB);
    m_game->addWidget(m_keyEnter);

    m_top = new QHBoxLayout(2);
    m_top->addLayout(m_arrows);
    m_top->addLayout(m_game);
    printf("===========pan 007ffffffff78   \n");

    KEY(m_keyQ, "Q_key", "key_Q.jpg", 30, 19)
    KEY(m_keyW, "W_key", "key_W.jpg", 30, 19)
    KEY(m_keyE, "E_key", "key_E.jpg", 30, 19)
    KEY(m_keyR, "R_key", "key_R.jpg", 30, 19)
    KEY(m_keyT, "T_key", "key_T.jpg", 30, 19)
    KEY(m_keyY, "Y_key", "key_Y.jpg", 30, 19)
    KEY(m_keyU, "U_key", "key_U.jpg", 30, 19)
    KEY(m_keyI, "I_key", "key_I.jpg", 30, 19)
    KEY(m_keyO, "O_key", "key_O.jpg", 30, 19)
    KEY(m_keyP, "P_key", "key_P.jpg", 30, 19)
    KEY(m_keyA, "A_key", "key_A.jpg", 30, 19)
    KEY(m_keyS, "S_key", "key_S.jpg", 30, 19)
    KEY(m_keyD, "D_key", "key_D.jpg", 30, 19)
    KEY(m_keyF, "F_key", "key_F.jpg", 30, 19)
    KEY(m_keyG, "G_key", "key_G.jpg", 30, 19)
    KEY(m_keyH, "H_key", "key_H.jpg", 30, 19)
    KEY(m_keyJ, "J_key", "key_J.jpg", 30, 19)
    KEY(m_keyK, "K_key", "key_K.jpg", 30, 19)
    KEY(m_keyL, "L_key", "key_L.jpg", 30, 19)
    KEY(m_keyZ, "Z_key", "key_Z.jpg", 30, 19)
    KEY(m_keyX, "X_key", "key_X.jpg", 30, 19)
    KEY(m_keyC, "C_key", "key_C.jpg", 30, 19)
    KEY(m_keyV, "V_key", "key_V.jpg", 30, 19)
    KEY(m_keyB, "B_key", "key_B.jpg", 30, 19)
    KEY(m_keyN, "N_key", "key_N.jpg", 30, 19)
    KEY(m_keyM, "M_key", "key_M.jpg", 30, 19)
    KEY(m_keyDot, "Dot_key", "key_dot.jpg", 30, 19)
    KEY(m_keyShift, "Shift_key", "key_shift.jpg", 33, 20)
    KEY(m_keyMenu, "Menu_key", "key_menu.jpg", 33, 20)
    KEY(m_keyIME, "IME_key", "key_shurufa.jpg", 33, 20)
    KEY(m_keyCaps, "Caps_key", "key_caps.jpg", 33, 20)
    KEY(m_keyDel, "Del_key", "key_del.jpg", 33, 20)
    KEY(m_keySound, "Sound_key", "key_sound.jpg", 33, 20)
    KEY(m_keySpace, "Space_key", "key_space.jpg", 44, 20)
    KEY(m_keyReturn, "Return_key", "key_return.jpg", 24, 39)
    KEY(m_keyOK, "OK_key", "key_enter.jpg", 24, 39)

    m_row1 = new QHBoxLayout(1);
    m_row1->addWidget(m_keyQ);
    m_row1->addWidget(m_keyW);
    m_row1->addWidget(m_keyE);
    m_row1->addWidget(m_keyR);
    m_row1->addWidget(m_keyT);
    m_row1->addWidget(m_keyY);
    m_row1->addWidget(m_keyU);
    m_row1->addWidget(m_keyI);
    m_row1->addWidget(m_keyO);
    m_row1->addWidget(m_keyP);

    m_row2 = new QHBoxLayout(1);
    m_row2->addWidget(m_keyA);
    m_row2->addWidget(m_keyS);
    m_row2->addWidget(m_keyD);
    m_row2->addWidget(m_keyF);
    m_row2->addWidget(m_keyG);
    m_row2->addWidget(m_keyH);
    m_row2->addWidget(m_keyJ);
    m_row2->addWidget(m_keyK);
    m_row2->addWidget(m_keyL);

    m_row3 = new QHBoxLayout(1);
    m_row3->addWidget(m_keyZ);
    m_row3->addWidget(m_keyX);
    m_row3->addWidget(m_keyC);
    m_row3->addWidget(m_keyV);
    m_row3->addWidget(m_keyB);
    m_row3->addWidget(m_keyN);
    m_row3->addWidget(m_keyM);
    m_row3->addWidget(m_keyDot);

    m_row4 = new QHBoxLayout(1);
    m_row4->addWidget(m_keyShift);
    m_row4->addWidget(m_keyMenu);
    m_row4->addWidget(m_keyIME);
    m_row4->addWidget(m_keySpace);
    m_row4->addWidget(m_keyCaps);
    m_row4->addWidget(m_keyDel);
    m_row4->addWidget(m_keySound);

    m_column34 = new QVBoxLayout(1);
    m_column34->addLayout(m_row3);
    m_column34->addLayout(m_row4);

    m_row34 = new QHBoxLayout(1);
    m_row34->addWidget(m_keyReturn);
    m_row34->addLayout(m_column34);
    m_row34->addWidget(m_keyOK);

    m_letters = new QVBoxLayout(1);
    m_letters->addLayout(m_row1);
    m_letters->addLayout(m_row2);
    m_letters->addLayout(m_row34);

    m_layout = new QVBoxLayout(this, 1, 10);
    m_layout->addLayout(m_top);
    m_layout->addLayout(m_letters);
    m_layout->addWidget(m_quit);

    showMaximized();
#ifdef NOAH_HOST_PORT                   // all of the menu's window, which may be larger
    if (parent)
        setGeometry(parent->topLevelWidget()->frameGeometry());
    m_letters->setAlignment(AlignCenter);
#endif
}

KeyTstDlg::~KeyTstDlg()
{
    DELETE(m_row1);
    DELETE(m_row2);
    DELETE(m_row3);
    DELETE(m_row4);
    DELETE(m_column34);
    DELETE(m_row34);
    DELETE(m_leftRight);
    DELETE(m_arrows);
    DELETE(m_game);
    DELETE(m_top);
    DELETE(m_letters);
    DELETE(m_layout);
    DELETE(m_keyQ);
    DELETE(m_keyW);
    DELETE(m_keyE);
    DELETE(m_keyR);
    DELETE(m_keyT);
    DELETE(m_keyY);
    DELETE(m_keyU);
    DELETE(m_keyI);
    DELETE(m_keyO);
    DELETE(m_keyP);
    DELETE(m_keyA);
    DELETE(m_keyS);
    DELETE(m_keyD);
    DELETE(m_keyF);
    DELETE(m_keyG);
    DELETE(m_keyH);
    DELETE(m_keyJ);
    DELETE(m_keyK);
    DELETE(m_keyL);
    DELETE(m_keyZ);
    DELETE(m_keyX);
    DELETE(m_keyC);
    DELETE(m_keyV);
    DELETE(m_keyB);
    DELETE(m_keyN);
    DELETE(m_keyM);
    DELETE(m_keyDot);
    DELETE(m_keyShift);
    DELETE(m_keyMenu);
    DELETE(m_keyIME);
    DELETE(m_keySpace);
    DELETE(m_keyCaps);
    DELETE(m_keyDel);
    DELETE(m_keySound);
    DELETE(m_keyReturn);
    DELETE(m_keyOK);
    DELETE(m_keyUp);
    DELETE(m_keyDown);
    DELETE(m_keyLeft);
    DELETE(m_keyRight);
    DELETE(m_keyEscape);
    DELETE(m_keyGameA);
    DELETE(m_keyGameB);
    DELETE(m_keyEnter);
    DELETE(m_quit);
}

void KeyTstDlg::keyPressEvent(QKeyEvent *e)
{
    if (!e)
        return;
    int key = e->key();
    printf("=======key num is:::::::::: %d\n", key);
    switch (key) {
    case Key_Escape:
        m_keyEscape->toggle();
        m_keyReturn->toggle();
        break;
    case Key_Up:
        m_keyUp->toggle();
        break;
    case Key_Down:
        m_keyDown->toggle();
        break;
    case Key_Left:
        m_keyLeft->toggle();
        break;
    case Key_Right:
        m_keyRight->toggle();
        break;
    case Key_Return:
    case Key_Enter:
        m_keyEnter->toggle();
        m_keyOK->toggle();
        break;
    case Key_F9:
        m_keyGameA->toggle();
        break;
    case Key_F10:
        m_keyGameB->toggle();
        break;
    case Key_Q:
        m_keyQ->toggle();
        break;
    case Key_W:
        m_keyW->toggle();
        break;
    case Key_E:
        m_keyE->toggle();
        break;
    case Key_R:
        m_keyR->toggle();
        break;
    case Key_T:
        m_keyT->toggle();
        break;
    case Key_Y:
        m_keyY->toggle();
        break;
    case Key_U:
        m_keyU->toggle();
        break;
    case Key_I:
        m_keyI->toggle();
        break;
    case Key_O:
        m_keyO->toggle();
        break;
    case Key_P:
        m_keyP->toggle();
        break;
    case Key_A:
        m_keyA->toggle();
        break;
    case Key_S:
        m_keyS->toggle();
        break;
    case Key_D:
        m_keyD->toggle();
        break;
    case Key_F:
        m_keyF->toggle();
        break;
    case Key_G:
        m_keyG->toggle();
        break;
    case Key_H:
        m_keyH->toggle();
        break;
    case Key_J:
        m_keyJ->toggle();
        break;
    case Key_K:
        m_keyK->toggle();
        break;
    case Key_L:
        m_keyL->toggle();
        break;
    case Key_Z:
        m_keyZ->toggle();
        break;
    case Key_X:
        m_keyX->toggle();
        break;
    case Key_C:
        m_keyC->toggle();
        break;
    case Key_V:
        m_keyV->toggle();
        break;
    case Key_B:
        m_keyB->toggle();
        break;
    case Key_N:
        m_keyN->toggle();
        break;
    case Key_M:
        m_keyM->toggle();
        break;
#ifdef NOAH_HOST_PORT                   // the PC keyboard's own
    case Key_Period:
#endif
    case Key_Apostrophe:
        m_keyDot->toggle();
        break;
    case Key_Shift:
        m_keyShift->toggle();
        break;
    case Key_Menu:
    case Key_F1:
        m_keyMenu->toggle();
        break;
    case Key_F2:
        m_keyIME->toggle();
        break;
    case Key_CapsLock:
        m_keyCaps->toggle();
        break;
    case Key_Backspace:
        m_keyDel->toggle();
        break;
    case Key_F5:
        m_keySound->toggle();
        break;
    case Key_Space:
        m_keySpace->toggle();
        break;
    case Key_F4:
        break;
    default:
        e->ignore();
        break;
    }
}

void KeyTstDlg::mousePressEvent(QMouseEvent *e)
{
    if (e)
        accept();
}

// The keys on the screen do not react to a touch. One on the text ends the test.
bool KeyTstDlg::eventFilter(QObject *o, QEvent *e)
{
    if (e->type() == QEvent::MouseButtonPress || e->type() == QEvent::MouseButtonDblClick) {
        if (o == m_quit)
            qApp->notify(this, e);
        return TRUE;
    }
    return QObject::eventFilter(o, e);
}
