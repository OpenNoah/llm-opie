// The lists of the favourite and of the wrongly answered questions (libqview.so).
#ifndef CRUBRICLISTWINDOW_H
#define CRUBRICLISTWINDOW_H

#include <iostream>

#include "vmqdialog.h"

class CListView;
struct sqlite3;

class CRubricListWindow : public VMQDialog
{
    Q_OBJECT
public:
    // table: "favorite" or "review"
    CRubricListWindow(QString table, QWidget *parent = 0, const char *name = 0);

    virtual int loadData(const char *sql);

    static void createDataBase();
    static void execSQL(sqlite3 *db, const char *sql);

protected:
    QImage GetButtonImage(WindowDecorationInterface::Button b, int state) const;
    void ButtonClicked(WindowDecorationInterface::Button b);
    int GetButtonWidth(WindowDecorationInterface::Button b);
    int GetButtonIntervalWidth(WindowDecorationInterface::Button b);
    QString GetButtonTip(WindowDecorationInterface::Button b);
    void timerEvent(QTimerEvent *e);
    void showEvent(QShowEvent *e);

public slots:
    void slot_delete();
    void slot_view();
    void slot_deleteall();

private:
    void initUI();

    CListView *list;            // 200
    QString table;              // 204
};

class CFavoriteWindow : public CRubricListWindow
{
    Q_OBJECT
public:
    CFavoriteWindow(QWidget *parent = 0, const char *name = 0) : CRubricListWindow("favorite", parent, name) {}
};

class CReviewWindow : public CRubricListWindow
{
    Q_OBJECT
public:
    CReviewWindow(QWidget *parent = 0, const char *name = 0) : CRubricListWindow("review", parent, name) {}
};

void divideDate(QString &date, int &year, int &month, int &day);
QString qv_formatDate(int year, int month, int day);
QString qv_formatDate(QString &date);

#endif
