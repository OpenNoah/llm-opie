/*
 * studydisplaytext.h: StudyDisplayText, the window with the analysis of an
 * exam question (220 bytes).
 */
#ifndef STUDYDISPLAYTEXT_H
#define STUDYDISPLAYTEXT_H

#include <nmqdialog.h>

class MyNMQTextView;

class StudyDisplayText : public NMQDialog
{
    Q_OBJECT
public:
    StudyDisplayText(QString text, QWidget *parent = 0, const char *name = 0,
                     bool modal = FALSE, WFlags f = 0, bool hasTaskBar = FALSE);
    ~StudyDisplayText();

protected:
    /* Left/F9 and Right/F10 page the text, Escape closes. */
    virtual bool event(QEvent *e);

private:
    void createWidget();

    QString m_text;                 /* +0xd4 */
    MyNMQTextView *m_view;          /* +0xd8 */
};

#endif
