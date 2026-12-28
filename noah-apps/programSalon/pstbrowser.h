#ifndef PSTBROWSER_H
#define PSTBROWSER_H

#include <qlistview.h>

#include "nk2dialog.h"

class PSTReader;

// The files of a package with lessons (Flash films)
class PSTBrowser : public NK2Dialog
{
    Q_OBJECT
public:
    PSTBrowser(PSTReader *reader, QWidget *parent = 0, const char *name = 0);
    ~PSTBrowser();

public slots:
    void procIconViewItemClicked(QListViewItem *item);
    void procEnter();
    void procUp();
    void procTitleButtonClicked();

protected:
    void keyPressEvent(QKeyEvent *e);

private:
    void initUI();
    void initIconView();
    void initTitleWidgets();
    void loadItem(QString &dir, QString current);

    NK2SkinButton *m_button[1];
    QListView *m_view;
    PSTReader *m_reader;
    QString m_dir;
};

#endif
