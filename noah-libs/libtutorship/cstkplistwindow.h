// The knowledge points of a pack as a tree (libtutorship.so).
#ifndef CSTKPLISTWINDOW_H
#define CSTKPLISTWINDOW_H

#include <qlistview.h>

#include "stkp.h"
#include "stqdialog.h"

class CSTListView;

class CSTListViewItem : public QListViewItem
{
public:
    CSTListViewItem(QListView *parent, QListViewItem *after, const char *t) : QListViewItem(parent, after), className(t) {}
    CSTListViewItem(QListViewItem *parent, QListViewItem *after, const char *t) : QListViewItem(parent, after), className(t) {}

    QString type() { return className; }

private:
    QString className;          // 36
};

class CSTSubjectItem : public CSTListViewItem
{
public:
    CSTSubjectItem(QListView *parent, QListViewItem *after, CSTSubject &s);
    CSTSubjectItem(QListViewItem *parent, QListViewItem *after, CSTSubject &s);

    CSTSubject subject;         // 40
};

class CSTGradeItem : public CSTListViewItem
{
public:
    CSTGradeItem(QListView *parent, QListViewItem *after, CSTGrade &g);
    CSTGradeItem(QListViewItem *parent, QListViewItem *after, CSTGrade &g);

    CSTGrade grade;             // 40
};

class CSTKpItem : public CSTListViewItem
{
public:
    CSTKpItem(QListView *parent, QListViewItem *after, tagKp &k);
    CSTKpItem(QListViewItem *parent, QListViewItem *after, tagKp &k);

    tagKp kp;                   // 40
};

class CSTKpListWindow : public STQDialog
{
    Q_OBJECT
public:
    CSTKpListWindow(const char *file, QWidget *parent = 0, const char *name = 0);

public slots:
    void slot_selected(QListViewItem *item);
    void slot_search();

protected:
    virtual QImage GetButtonImage(WindowDecorationInterface::Button b, int state) const;
    virtual void ButtonClicked(WindowDecorationInterface::Button b);
    virtual int GetButtonWidth(WindowDecorationInterface::Button b);
    virtual int GetButtonIntervalWidth(WindowDecorationInterface::Button b);
    virtual QString GetButtonTip(WindowDecorationInterface::Button b);

    void showEvent(QShowEvent *e);
    void timerEvent(QTimerEvent *e);

private:
    void initUI();
    void loadKpCfg();
    void buildTree(const char *text, int size);

    QString zip;                // 200
    CSTListView *list;          // 204
};

#endif
