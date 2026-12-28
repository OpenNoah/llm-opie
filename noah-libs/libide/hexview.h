#ifndef HEXVIEW_H
#define HEXVIEW_H

#include <nmqdialog.h>
#include <qlistview.h>

class HexView : public NMQDialog
{
    Q_OBJECT
public:
    HexView( QWidget *parent, const char *name, const char *file, const char *data );
    void display( const char *file, const char *data );
    int exec();

    QListView *m_list;
};

#endif
