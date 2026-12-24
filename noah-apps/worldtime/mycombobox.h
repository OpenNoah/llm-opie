#ifndef MYCOMBOBOX_H
#define MYCOMBOBOX_H

#include <qlabel.h>

class MyButton;
class QHBoxLayout;

// Looks like a combo box; the list belongs to the user of the class (sigDispList).
class MyComboBox : public QLabel
{
    Q_OBJECT
public:
    MyComboBox(QWidget *parent = 0, const char *name = 0);
    ~MyComboBox();

    void setText(const QString &text);

public slots:
    void setBackgroundPixmap(const QPixmap &pixmap);

signals:
    void sigDispList();

protected:
    void keyPressEvent(QKeyEvent *e);
    void mouseReleaseEvent(QMouseEvent *e);
    bool eventFilter(QObject *o, QEvent *e);
    void focusInEvent(QFocusEvent *e);
    void focusOutEvent(QFocusEvent *e);

protected slots:
    void carryOutBut();

private:
    MyButton *m_button;
    QLabel *m_text;
    QHBoxLayout *m_layout;
};

#endif
