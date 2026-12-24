#ifndef FORMULA_H
#define FORMULA_H

#include <iostream>
#include <qbuttongroup.h>
#include <qpixmap.h>
#include <qwidget.h>

class QLabel;
class NK2Button;
class NK2Dir;
class NK2Driver;

// The window of 公式学习: eight subjects.
class NK2Formula : public QWidget
{
    Q_OBJECT
public:
    NK2Formula(QWidget *parent = 0, const char *name = 0);
    ~NK2Formula();

public slots:
    void dealFormula(int index);
    void showHand(int index);

protected:
    bool event(QEvent *e);
    void closeEvent(QCloseEvent *e);
    void keyPressEvent(QKeyEvent *e);

private:
    void initUI();
    void dealFormulaProg(int index);

    QPixmap m_handPixmap;
    QLabel *m_title;
    int m_x;
    int m_space;
    int m_index;
    NK2Button *m_hand;          // the hand that points to the subject
    NK2Button *m_buttons[8];
    QButtonGroup m_group;
    uint m_buttonWidth;
    uint m_buttonHeight;
    NK2Driver *m_driver;
    NK2Dir *m_dir;
};

#endif
