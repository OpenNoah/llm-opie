// The user's pictures or music; one can be checked.
#ifndef MYLISTBOX_H
#define MYLISTBOX_H

#include <qlist.h>
#include <qlistbox.h>
#include <qstring.h>
#include "settingtype.h"

class MyListBox : public QListBox
{
    Q_OBJECT
public:
    MyListBox( SettingType type, QWidget *parent = 0, const char *name = 0, WFlags f = 0 );
    ~MyListBox();
    QString currentPath();
    void selectNone();
    void reloadList();

public slots:
    void setCheckItem( QListBoxItem *item );
    void setUnCheckItem( QListBoxItem *item );

private:
    void loadList( QString dir, QString filter );

    SettingType m_type;
    QList<QString> m_paths;
    QListBoxItem *m_checked;
    QString m_current;
    QString m_dir;
    QString m_filter;
};

#endif
