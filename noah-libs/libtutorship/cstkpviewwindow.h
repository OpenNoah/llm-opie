// A knowledge point: its text, and the buttons for the course, the exercises, the examples and the background (libtutorship.so).
#ifndef CSTKPVIEWWINDOW_H
#define CSTKPVIEWWINDOW_H

#include "stkp.h"
#include "stqdialog.h"

class CTextEdit;

class CSTKpViewWindow : public STQDialog
{
    Q_OBJECT
public:
    CSTKpViewWindow(QString &z, tagKp *k, QWidget *parent = 0, const char *name = 0, QString w = QString::null);

public slots:
    void slot_study();
    void slot_practise();
    void slot_background();
    void slot_sample();

protected:
    virtual QImage GetButtonImage(WindowDecorationInterface::Button b, int state) const;
    virtual void ButtonClicked(WindowDecorationInterface::Button b);
    virtual int GetButtonWidth(WindowDecorationInterface::Button b);
    virtual int GetButtonIntervalWidth(WindowDecorationInterface::Button b);
    virtual QString GetButtonTip(WindowDecorationInterface::Button b);

private:
    void initUI();
    void initTitle();

    QString zip;                // 200
    CTextEdit *view;            // 204
    tagKp *kp;                  // 208
    bool study;                 // 212: the pack has the course
    QString keyword;            // 216: marked in the text
};

#endif
