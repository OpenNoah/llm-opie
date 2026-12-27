// The favourites: create, rename, delete, open them and put sentences into them.

#ifndef CLISTMAINVIEW_H
#define CLISTMAINVIEW_H

#include <nmqdialog.h>
#include <qframe.h>
#include "clistview.h"

struct sqlite3;
class CListViewOpen;
class CReName;

class CListMainView : public NMQDialog
{
    Q_OBJECT
public:
    CListMainView(QString sentences, QWidget *parent = 0, const char *name = 0);
    ~CListMainView();
    QImage GetButtonImage(WindowDecorationInterface::Button button, int state) const;
    void ButtonClicked(WindowDecorationInterface::Button button);
    QString GetButtonTip(WindowDecorationInterface::Button button);
public slots:
    void clickOpen();
public:
    CListViewOpen *m_listViewOpen;
protected:
    void keyPressEvent(QKeyEvent *e);
private:
    void initialRecord();
    int createDataBase();
    bool compareSentence(QString &news, QString &old);

    CListView     *m_listView;
    QFrame        *m_statusBar;
    QString        m_sentences;         // what "save" adds
    sqlite3       *m_db;
    bool           m_exists;            // the database was there
    CReName       *m_rename;
};

#endif // CLISTMAINVIEW_H
