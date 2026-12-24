#ifndef SEARCHWND_H
#define SEARCHWND_H

#include <qlineedit.h>
#include <qpushbutton.h>
#include <qwidget.h>

/* Asks for a word to search for */
class searchWnd : public QWidget
{
    Q_OBJECT
public:
    searchWnd(QWidget *parent = 0, const char *name = 0, WFlags f = 0);
    ~searchWnd();

private slots:
    void searchFile();

protected:
    bool event(QEvent *);
    void closeEvent(QCloseEvent *);
    void keyReleaseEvent(QKeyEvent *);
    void paintEvent(QPaintEvent *);

private:
    QLineEdit edit;
    QPushButton okButton;
    QPushButton cancelButton;
};

#endif
