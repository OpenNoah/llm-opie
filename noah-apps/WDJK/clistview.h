// The list of the favourites: the packages in the database.

#ifndef CLISTVIEW_H
#define CLISTVIEW_H

#include <qlistview.h>
#include <qstring.h>

class CListView : public QListView
{
    Q_OBJECT
public:
    CListView(QWidget *parent = 0, char *name = 0);
    ~CListView();
    void listRecord(const char *field = 0, long value = 0);
    void setUnused(const char *text);
    QString unused() const;
    void deleteOneRecord(QListViewItem *item);
signals:
    void clickTwo();
public slots:
    void doubleClicked(int button, QListViewItem *item, const QPoint &pos, int column);
protected:
    void resizeEvent(QResizeEvent *e);
    void keyPressEvent(QKeyEvent *e);
private:
    int SelectFromDB(char *sql);
    void setRecordTitle(char **row);

    QString m_unused;                   // only cleared (vendor)
    int     m_reserved;
    int     m_clicks;                   // on the same row
    QString m_lastTitle;
};

#endif // CLISTVIEW_H
