#ifndef REMOVEFILEDLG_H
#define REMOVEFILEDLG_H

#include <nmqdialog.h>
#include <qlistbox.h>
#include "ideproj.h"

class RemoveFileDlg : public NMQDialog
{
    Q_OBJECT
public:
    RemoveFileDlg( QWidget *parent, IdeProj *proj, const char *name = 0 );

public slots:
    int exec();
    void verify();

public:
    IdeProj *m_proj;
    QListBox *m_list;
};

#endif
