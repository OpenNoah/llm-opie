// The 24 solar terms of a year.
#ifndef JIEQIDIALOG_H
#define JIEQIDIALOG_H

#include <qdatetime.h>
#include <nmqdialog.h>

class QTextView;
class QVBoxLayout;

class JieQiDialog : public NMQDialog
{
public:
    JieQiDialog( const QDate &date, QWidget *parent = 0, const char *name = 0, bool modal = FALSE, WFlags f = 0, bool hasTaskBar = TRUE );
    ~JieQiDialog();

private:
    void displayItems();

    QDate m_date;
    QTextView *m_text;
    QVBoxLayout *m_layout;
};

#endif
