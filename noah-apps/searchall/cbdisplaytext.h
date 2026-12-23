/*
 * cbdisplaytext.h: CBDisplayText, the window with the analysis of an
 * exam question (220 bytes). As libStudyEngine's StudyDisplayText.
 */
#ifndef CBDISPLAYTEXT_H
#define CBDISPLAYTEXT_H

#include <nmqdialog.h>

class MyNMQTextView;

class CBDisplayText : public NMQDialog
{
    Q_OBJECT
public:
    CBDisplayText(QString text, QWidget *parent = 0, const char *name = 0,
                     bool modal = FALSE, WFlags f = 0, bool hasTaskBar = FALSE);
    ~CBDisplayText();

protected:
    /* Left/F9 and Right/F10 page the text, Escape closes. */
    virtual bool event(QEvent *e);

private:
    void createWidget();

    QString m_text;                 /* +0xd4 */
    MyNMQTextView *m_view;          /* +0xd8 */
};

#endif
