// The name of a favourite: a new one or another one.

#ifndef CRENAME_H
#define CRENAME_H

#include <nmqdialog.h>
#include <qlineedit.h>
#include <qpushbutton.h>
#include <qstring.h>
#include "clistview.h"

struct sqlite3;

class CReName : public NMQDialog
{
    Q_OBJECT
public:
    CReName(QString title, CListView *listView, int kind, QWidget *parent = 0, const char *name = 0);
    ~CReName();
    unsigned long GetDiskFreeSize(const char *path);
    int getNumber();
protected:
    void keyPressEvent(QKeyEvent *e);
private slots:
    void clickMakeSure();
    void clickMakeSurenew();
private:
    QLineEdit   *m_pLineEdit;
    QPushButton *m_pButton;
    QString      m_title;
    CListView   *m_pListView;
    sqlite3     *m_db;
    int          m_kind;                // 0: a new favourite, else another name for the current one
};

#endif // CRENAME_H
