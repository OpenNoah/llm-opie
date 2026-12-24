// All festivals, from a text file.
#ifndef FESTIVALALLDISPLAY_H
#define FESTIVALALLDISPLAY_H

#include <nmqdialog.h>
#include "chinesecalendar.h"

class QTextView;
class QVBoxLayout;

class FestivalAllDisplay : public NMQDialog
{
    Q_OBJECT
public:
    FestivalAllDisplay( QWidget *parent = 0, const char *name = 0, bool modal = FALSE, WFlags f = 0, bool hasTaskBar = TRUE );
    ~FestivalAllDisplay();

private:
    void displayFestivals();

    QTextView *m_text;
    QVBoxLayout *m_layout;
};

#endif
