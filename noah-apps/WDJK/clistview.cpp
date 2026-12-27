#include <qpe/qpeapplication.h>
#include <qdir.h>
#include <qheader.h>
#include "nk2pimdo.h"
#include "sqlitedecl.h"
#include "jzsx.h"
#include "clistview.h"

CListView::CListView(QWidget *parent, char *name)
    : QListView(parent, name)
{
    setAllColumnsShowFocus(FALSE);
    addColumn(tr("目录"));
    addColumn(tr("句子"));
    header()->hide();
    setSorting(-1);
    setHScrollBarMode(AlwaysOff);
    QDir dir(QPEApplication::qpeDir() + "data");
    dir.mkdir("jzsx");
    m_unused = "";
    m_clicks = 0;
    m_lastTitle = "";
    connect(this, SIGNAL(mouseButtonClicked(int, QListViewItem *, const QPoint &, int)),
            this, SLOT(doubleClicked(int, QListViewItem *, const QPoint &, int)));
}

CListView::~CListView()
{
}

void CListView::resizeEvent(QResizeEvent *e)
{
    QListView::resizeEvent(e);
    setColumnWidth(0, width() - 20);
}

// field: 0 for all records
void CListView::listRecord(const char *field, long value)
{
    char *sql;
    if (field == 0)
        sql = sqlite3_mprintf("select rowid, * from %q;", JZSX_TABLE);
    else
        sql = sqlite3_mprintf("select rowid, * from %q where %q=%u;", JZSX_TABLE, field, value);
    SelectFromDB(sql);
}

// Not used (vendor)
void CListView::setUnused(const char *text)
{
    m_unused = QString(text);
}

// Frees sql. Returns the number of records, -1 without the database.
int CListView::SelectFromDB(char *sql)
{
    sqlite3 *db;
    int rows, columns;
    char **result;
    if (sqlite3_open(JZSX_DB, &db) != 0) {
        sqlite3_free(sql);
        return -1;
    }
    if (sqlite3_get_table(db, sql, &result, &rows, &columns, 0) == 0) {
        clear();
        for (int i = 0; i < rows; i++)
            setRecordTitle(&result[(i + 1) * columns]);
    }
    sqlite3_free_table(result);
    sqlite3_free(sql);
    sqlite3_close(db);
    return rows;
}

// row: rowid, title, sentences
void CListView::setRecordTitle(char **row)
{
    QString text;
    QListViewItem *item;
    int count = childCount();
    if (count) {
        QListViewItemIterator it(this);
        it += count - 1;
        item = new QListViewItem(this, it.current());
    } else {
        item = new QListViewItem(this);
    }
    item->setText(0, QString::fromUtf8(row[1]));
    item->setText(1, "  " + QString::fromUtf8(row[2]));
    item->setText(2, QString::fromUtf8(row[0]));
}

void CListView::deleteOneRecord(QListViewItem *item)
{
    sqlite3 *db;
    if (sqlite3_open(JZSX_DB, &db) != 0)
        return;
    char *sql = sqlite3_mprintf("delete from %q where rowid=%u;", JZSX_TABLE, item->text(2).toUInt());
    if (sqlite3_exec(db, sql, 0, 0, 0) == 0) {
#ifdef __mips__
        sql = sqlite3_mprintf("VACUUM %q;");                // vendor bug: no argument for %q
#else
        sql = sqlite3_mprintf("VACUUM %q;", JZSX_TABLE);
#endif
        sqlite3_exec(db, sql, 0, 0, 0);
        sqlite3_free(sql);
        sqlite3_close(db);
        takeItem(item);
    } else {
        sqlite3_free(sql);
        sqlite3_close(db);
        // the disk is full: delete in a copy in memory
        if (NK2PimDelRecInRam(JZSX_DB, JZSX_TABLE,
                              item->text(2).toUInt()) == 0)
            takeItem(item);
    }
}

void CListView::keyPressEvent(QKeyEvent *e)
{
    switch (e->key()) {
    case Key_Left:
    case Key_Right:
        break;
    case Key_Prior: {
        QListViewItemIterator it(currentItem());
        it -= 7;
        if (it.current())
            setCurrentItem(it.current());
        else
            setCurrentItem(firstChild());
        scrollBy(0, -160);
        break;
    }
    case Key_Next: {
        QListViewItemIterator it(currentItem());
        it += 7;
        if (it.current()) {
            setCurrentItem(it.current());
        } else {
            QListViewItemIterator last(this);
            last += childCount() - 1;
            setCurrentItem(last.current());
        }
        scrollBy(0, 160);
        break;
    }
    default:
        QListView::keyPressEvent(e);
        break;
    }
}

// The second click on the same row opens it.
void CListView::doubleClicked(int button, QListViewItem *item, const QPoint &, int)
{
    if (item == 0)
        return;
    if (item->text(0) == m_lastTitle) {
        m_clicks++;
    } else {
        m_lastTitle = item->text(0);
        m_clicks = 0;
    }
    if (button == LeftButton && m_clicks == 1) {
        emit clickTwo();
        m_clicks = 0;
        m_lastTitle = "";
    }
}
