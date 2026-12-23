#ifndef VLMAINWND_H
#define VLMAINWND_H

#include "nk2dialog.h"
#include "vldeps.h"
#include "nk2skinlabel.h"

#include <qstring.h>

class QListView;
class QListViewItem;
class VLPkgBrowser;

class VLMainWnd : public NK2Dialog
{
    Q_OBJECT
public:
    VLMainWnd(const char *path, QWidget *parent, const char *name);
    VLMainWnd(QWidget *parent = 0, const char *name = 0);
    ~VLMainWnd();

    void initUI();
    void loadRecent();

protected:
    virtual void closeEvent(QCloseEvent *);
#ifdef NOAH_HOST_RESIZE
    virtual void resizeEvent(QResizeEvent *);
#endif

private slots:
    void procOpenAllClick();
    void procNewClick();
    void procFlashHelpClick();
    void procRecentClicked(QListViewItem *);
    void procDirectLoadFile();

private:
    NK2SkinLabel *m_btn[3];
    QListView     *m_recentView;   /* +248 */
    VLPkgBrowser  *m_pkgBrowser;
    QString        m_path;         /* +256 */
};

#endif /* VLMAINWND_H */