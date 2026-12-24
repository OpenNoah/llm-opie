#ifndef MYCOMBOBOX_H
#define MYCOMBOBOX_H

// np1501: a combo box with a button, a frame and a text of its own

#include <qcombobox.h>

class MyButton;
class QLabel;

class MyComboBox : public QComboBox
{
    Q_OBJECT

public:
    MyComboBox(QWidget* parent);
    ~MyComboBox();

    void setCurrentItem(int index);
    bool eventFilter(QObject* o, QEvent* e);

protected slots:
    void openList();
    void dispText(int index);

protected:
    void resizeEvent(QResizeEvent* e);
    void focusInEvent(QFocusEvent* e);
    void focusOutEvent(QFocusEvent* e);
    void keyPressEvent(QKeyEvent* e);

private:
    MyButton* m_pButton;
    QLabel* m_pFrame;
    QLabel* m_pText;
};

#endif // MYCOMBOBOX_H
