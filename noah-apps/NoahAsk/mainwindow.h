// MainWindow: the question is typed here; libqview shows what is found in the packages.

#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <iostream>

#include <qcstring.h>
#include <qimage.h>
#include <qstringlist.h>
#include "ekqdialog.h"

class ArbitraryAsk;
class BooknameAsk;
class EKQSkinButton;
class KPointAsk;
class QCopChannel;
class QLabel;
class QVBoxLayout;

class MainWindow : public EKQDialog
{
    Q_OBJECT
public:
    MainWindow(QWidget *parent = 0, char *name = 0);
    ~MainWindow();

    virtual QImage GetButtonImage(WindowDecorationInterface::Button button, int state) const;
    virtual void ButtonClicked(WindowDecorationInterface::Button button);
    virtual int GetButtonWidth(WindowDecorationInterface::Button button);
    virtual int GetButtonIntervalWidth(WindowDecorationInterface::Button button);
    virtual QString GetButtonTip(WindowDecorationInterface::Button button);
    virtual bool event(QEvent *e);

public slots:
    void AdvancedSet();
    void ChangeUI(int mode);
    void DisplayHelpText(int);
    void help();
    void receive(const QCString &message, const QByteArray &data);

private slots:
    void SavePkg();
    void ErrView();
    void KpStudy();
    void Exam();
    void StartSearch(bool ok, QString &text);
    void backspace_clk();

protected:
    void keyPressEvent(QKeyEvent *e);
    void resizeEvent(QResizeEvent *e);
    void closeEvent(QCloseEvent *e);
    void showEvent(QShowEvent *e);

private:
    int GetSearchPkgList(QStringList *packages);

    enum Mode { Vague = 1, Precise = 2, Book = 3, KPoint = 4 };

    ArbitraryAsk *m_arbitrary;
    BooknameAsk *m_book;
    KPointAsk *m_kpoint;
    QVBoxLayout *m_layout;
    QLabel *m_label;                // empty place above the text
    int m_mode;
    EKQSkinButton *m_help;
    int m_ime;                      // the input method is shown
    QCopChannel *m_channel;
};

#endif
