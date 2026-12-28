#ifndef PSCBROWSER_H
#define PSCBROWSER_H

#include <qlistview.h>

#include "nk2dialog.h"

class PSCReader;

// The files of a package with sample programs
class PSCBrowser : public NK2Dialog
{
    Q_OBJECT
public:
    PSCBrowser(PSCReader *reader, QWidget *parent = 0, const char *name = 0);
    ~PSCBrowser();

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
    PSCReader *m_reader;
    QString m_dir;
};

#endif
