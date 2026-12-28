// Advanced: which packages are searched.

#ifndef ADVANCED_H
#define ADVANCED_H

#include <iostream>

#include <qlistview.h>
#include "ekqdialog.h"

class EKQSkinButton;
class ProgressDialog;
class QVBoxLayout;

/* A list in which one entry is on */
class CRadioListView : public QListView
{
    Q_OBJECT
public:
    CRadioListView(QWidget *parent = 0, const char *name = 0)
        : QListView(parent, name)
    {
        connect(this, SIGNAL(clicked(QListViewItem *)), this, SLOT(setOn(QListViewItem *)));
        connect(this, SIGNAL(pressed(QListViewItem *)), this, SLOT(setOn(QListViewItem *)));
        connect(this, SIGNAL(selectionChanged (QListViewItem *)), this, SLOT(setOn(QListViewItem *)));
    }

private slots:
    void setOn(QListViewItem *item);
};

class Advanced : public EKQDialog
{
    Q_OBJECT
public:
    Advanced(QWidget *parent = 0, char *name = 0);
    ~Advanced();

    void ListAllPackage(bool search);

protected slots:
    void FreshPackageSlot();
    void SaveSetting();
    int AddOnePackageItem(const QString &path, const char *state);
    void AddOnePackage(QString path);

protected:
    void keyPressEvent(QKeyEvent *e);
    void showEvent(QShowEvent *e);

private:
    void FreshPackageRecord();
    QString GetOneColumn(const char *text, const char *key);
    QString FormatByte(int size);

    CRadioListView *m_list;
    EKQSkinButton *m_ok;
    EKQSkinButton *m_cancel;
    EKQSkinButton *m_fresh;
    QVBoxLayout *m_layout;
    ProgressDialog *m_progress;     // while it searches
    QString m_unused;               // RE: never used
};

#endif
