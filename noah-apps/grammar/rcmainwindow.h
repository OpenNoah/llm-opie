// RCMainWindow: the first window of a package: points of grammar, mock exam, search; the wrong answers.

#ifndef RCMAINWINDOW_H
#define RCMAINWINDOW_H

#include <iostream>
#include <qstring.h>
#include <nmqdialog.h>

class yccButton;
class MYLineEdit;

class RCMainWindow : public NMQDialog
{
    Q_OBJECT
public:
    RCMainWindow(QString file, QWidget *parent = 0, const char *title = 0, bool modal = FALSE, WFlags f = 0, bool hasTaskBar = FALSE);
    ~RCMainWindow();

    virtual QImage GetButtonImage(WindowDecorationInterface::Button b, int state) const;
    virtual int GetButtonWidth(WindowDecorationInterface::Button b);
    virtual void ButtonClicked(WindowDecorationInterface::Button b);

public slots:
    void clickJieTiJiQiao();
    void clickMoNiKaoShi();
    void clickSearch();

protected:
    void closeEvent(QCloseEvent *e);
    void keyPressEvent(QKeyEvent *e);

private:
    int m_unused;                   // +212
    MYLineEdit *m_edit;             // +216 the words to search
    yccButton *m_zsd;               // +220
    yccButton *m_mnks;              // +224
    yccButton *m_search;            // +228
    QString m_file;                 // +232 the package
};

#endif
