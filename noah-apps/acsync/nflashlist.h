// nflashlist.h: NFlashList, 情景会话: the languages; an entry opens the list of its dialogues
#ifndef NFLASHLIST_H
#define NFLASHLIST_H

#include <nmqwidget.h>

class NFlash;
class NMListBox;
class QListBoxItem;

class NFlashList : public NMQWidget
{
    Q_OBJECT
public:
    NFlashList( QWidget *parent = 0, const char *name = 0, WFlags f = WType_TopLevel, bool hasTaskBar = TRUE );
    ~NFlashList();

    void insertItem();

public slots:
    void setListTopItem( QListBoxItem * );
    void setListBottomItem( QListBoxItem * );
    void EnterLessonList( QListBoxItem * );

protected:
    void keyPressEvent( QKeyEvent * );

private:
    NMListBox *m_list;
    NFlash *m_lessons;
};

#endif
