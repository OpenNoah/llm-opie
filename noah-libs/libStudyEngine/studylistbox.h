/*
 * studylistbox.h: StudyListBox, the list of an entry's attributes in the word
 * list window (196 bytes; no members of its own).
 */
#ifndef STUDYLISTBOX_H
#define STUDYLISTBOX_H

#include <qlistbox.h>

class StudyListBox : public QListBox
{
    Q_OBJECT
public:
    StudyListBox(QWidget *parent = 0, const char *name = 0);
    ~StudyListBox();
protected:
    /* Up, Down and Enter go to the parent. */
    virtual void keyPressEvent(QKeyEvent *e);
};

#endif
