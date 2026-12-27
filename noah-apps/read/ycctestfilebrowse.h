// YccTestFileBrowse: the texts of the mock exam, with the remaining time in the title.

#ifndef YCCTESTFILEBROWSE_H
#define YCCTESTFILEBROWSE_H

#include <iostream>
#include <qstring.h>
#include <nmqdialog.h>

class QVBoxLayout;
class QLabel;
class QTextView;
class yccButton;

class YccTestFileBrowse : public NMQDialog
{
    Q_OBJECT
public:
    YccTestFileBrowse(QWidget *parent = 0, QString title = QString::null, bool modal = FALSE, WFlags f = 0, bool hasTaskBar = FALSE);
    ~YccTestFileBrowse();

    bool getReturn();                   // the user handed the exam in

public slots:
    virtual QImage GetButtonImage(WindowDecorationInterface::Button b, int state) const;
    virtual void ButtonClicked(WindowDecorationInterface::Button b);
    virtual int GetButtonWidth(WindowDecorationInterface::Button b);
    virtual int GetButtonIntervalWidth(WindowDecorationInterface::Button b);
    int readAndShow(int file);
    void lastButClk();
    void nextButClk();
    void answerButClk();
    void putinButClk();
    void refurbishTitle();
    void changeFontSize();

signals:
    void timeOutSignals();

private:
    QVBoxLayout *m_layout;          // +212
    QTextView *m_view;              // +216
    QLabel *m_bar;                  // +220
    yccButton *m_last;              // +224
    yccButton *m_next;              // +228
    yccButton *m_answer;            // +232
    bool m_return;                  // +236
    bool m_keep;                    // +237 the answer window was left to see the text
};

#endif
