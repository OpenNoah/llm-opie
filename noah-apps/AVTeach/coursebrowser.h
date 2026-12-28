#ifndef COURSEBROWSER_H
#define COURSEBROWSER_H

#include <qpixmap.h>
#include "avt.h"
#include "nk2dialog.h"

class PKGReader;
class XPList;
class XPListItem;

// The lessons of a package
class CourseBrowser : public NK2Dialog
{
    Q_OBJECT
public:
    CourseBrowser(PKGReader *reader, QWidget *parent = 0, const char *name = 0);
    ~CourseBrowser();

protected:
    void showEvent(QShowEvent *);

public slots:
    void procSelected(XPListItem *);
    void procLoadPackage();
    void CreateSubItemByDir(XPListItem *item, T_Dir *dir);

private:
    PKGReader *m_reader;
    XPList *m_list;
    bool m_first;
    QPixmap m_online;
};

#endif
