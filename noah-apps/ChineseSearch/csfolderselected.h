// CSFolderSelected: picks one folder from a folder search's results.
//
// Reconstructed from the ChineseSearch binary. Function names are the vendor's (dynamic
// symbols); member and parameter names ours.

#ifndef CSFOLDERSELECTED_H
#define CSFOLDERSELECTED_H

#include <qpixmap.h>
#include <qstringlist.h>
#include "nk2window.h"
#include "cspublic.h"

class QListView;
class QListViewItem;
class QPushButton;

class CSFolderSelected : public NK2Window
{
    Q_OBJECT
public:
    // The list is shown once the window is up (a 50 ms timer).
    CSFolderSelected(const QStringList &list, QWidget *parent = 0, const char *name = 0);
    ~CSFolderSelected();

    // Shows the window (modal); returns the chosen folder, null if none.
    static QString selected(const QStringList &list, QWidget *parent);

private slots:
    void procItemClicked(QListViewItem *item);
    void procOkClicked();

protected:
    virtual void timerEvent(QTimerEvent *e);
    virtual void keyPressEvent(QKeyEvent *e);

private:
    void initUI();
    QString selectedFolder() const { return m_selected; }

    QPushButton *m_btnOk;
    QPushButton *m_btnCancel;
    QListView *m_listView;
    QPixmap m_folderPix;
    QString m_selected;
    const QStringList *m_list;
};

#endif
