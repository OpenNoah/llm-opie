#ifndef PKGSELECTOR_H
#define PKGSELECTOR_H

#include <qlist.h>
#include <qlistview.h>
#include "nk2config.h"
#include "nk2dialog.h"
#include "pkgreader.h"

// A film package and its number, that the lessons refer to
struct tagAvxInfo {
    QString fileName;
    QString id;
};

extern QList<tagAvxInfo> gs_allAvxPackageList;
extern QString gs_strDirectOpenFileURL;

class PKGIconViewItem : public QListViewItem
{
public:
    PKGIconViewItem(QListView *parent, PKGReader *reader);
    ~PKGIconViewItem()
    {
        if (m_reader) {
            delete m_reader;
            m_reader = 0;
        }
    }

    PKGReader *m_reader;
};

// The packages of a subject
class PKGSelector : public NK2Dialog
{
    Q_OBJECT
public:
    PKGSelector(int subject, QWidget *parent = 0, const char *name = 0);
    ~PKGSelector();

protected:
    void showEvent(QShowEvent *);
#ifdef NOAH_HOST_RESIZE
    void resizeEvent(QResizeEvent *);
#endif

public slots:
    void procTitleButtonClicked();
    void procSearchPkg();
    void procChangeSubject(int subject);

private slots:
    void procDirectOpenFile();
    void procFirstLoad();
    void procLoadPkg();
    void procIconViewItemClicked(QListViewItem *);
    void addOnePackage(const QString &fileName);
    void procFirstRun();
    void procOneAvxPackage(const QString &fileName);

private:
    void initUI();
    void initTitleWidgets();
    void initIconView();
    void loadPkgFromConfig();
    void loadAvxPkgFromConfig();
    int addPackageToView(const QString &fileName);
    int addPackageToList(const QString &fileName);

    NK2SkinButton *m_button[1];
    QListView *m_iconView;
    NK2Config m_config;
    NK2Config m_avxConfig;
    bool m_first;
};

#endif
