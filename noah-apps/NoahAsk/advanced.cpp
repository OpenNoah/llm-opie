// Advanced (see advanced.h).

#include "advanced.h"
#include <qaccel.h>
#include <qhbox.h>
#include <qlayout.h>
#include <qpixmap.h>
#include <qtextcodec.h>
#include <qpe/global.h>
#include <qpe/qpeapplication.h>
#include <stdio.h>
#include <string.h>
#include "askpublic.h"
#include "ekqmsgwindow.h"
#include "ekqskinbutton.h"
#include "progressdialog.h"
#include "readzip.h"
#include "sqlitedecl.h"

static const char *s_keys[] = { "name=", "id=", "version=" };

#define COL_SIZE 3
#define COL_PATH 4

void CRadioListView::setOn(QListViewItem *item)
{
    if (!item)
        return;
    for (QListViewItem *i = firstChild(); i; i = i->nextSibling()) {
        if (item != i)
            ((QCheckListItem *)i)->setOn(false);
        else
            ((QCheckListItem *)i)->setOn(true);
    }
}

Advanced::Advanced(QWidget *parent, char *name)
    : EKQDialog(parent, name)
{
    clearWFlags(WStyle_Minimize);
    QPEApplication::setInputMethodHint(this, QPEApplication::AlwaysOff);
    Global::hideInputMethod();
    QFont f(font());
    f.setPointSize(12);
    setFont(f);
    setFixedSize(320, 214);
    QString unused = QPEApplication::qpeDir() + "pics/np1000/noahask";
    m_list = new CRadioListView(this);
    m_list->addColumn(tr("pack name"));
    m_list->addColumn(tr("ID"));
    m_list->addColumn(tr("version"));
    m_list->addColumn(tr("size"));
    m_list->setAllColumnsShowFocus(true);
    ListAllPackage(false);
    QHBox *buttons = new QHBox(this);
    buttons->setBackgroundPixmap(QPixmap(nk2_qembed_findData("widget_bg.png")));
    buttons->setFixedHeight(26);
    QPixmap normal(nk2_qembed_findData("OK_BTN_NOR.png"));
    QPixmap pressed(nk2_qembed_findData("OK_BTN_CLK.png"));
    QPixmap disabled(nk2_qembed_findData("OK_BTN_GRY.png"));
    m_ok = new EKQSkinButton(tr("OK"), buttons, normal, pressed, disabled);
    m_ok->setFixedSize(46, 25);
    m_ok->setBackgroundOrigin(ParentOrigin);
    m_ok->setBackgroundPixmap(QPixmap(nk2_qembed_findData("widget_bg.png")));
    normal = QPixmap(nk2_qembed_findData("CANCEL_BTN_NOR.png"));
    pressed = QPixmap(nk2_qembed_findData("CANCEL_BTN_CLK.png"));
    disabled = QPixmap(nk2_qembed_findData("CANCEL_BTN_GRY.png"));
    m_cancel = new EKQSkinButton(tr("Cancel"), buttons, normal, pressed, disabled);
    m_cancel->setFixedSize(46, 25);
    normal = QPixmap(nk2_qembed_findData("FRESHPKG_BTN_NOR.png"));
    pressed = QPixmap(nk2_qembed_findData("FRESHPKG_BTN_CLK.png"));
    disabled = QPixmap(nk2_qembed_findData("FRESHPKG_BTN_GRY.png"));
    m_fresh = new EKQSkinButton(tr("Fresh List"), buttons, normal, pressed, disabled);
    m_fresh->setFixedSize(117, 25);
    m_layout = new QVBoxLayout(this);
    m_layout->addWidget(m_list);
    m_layout->addWidget(buttons);
    connect(m_ok, SIGNAL(clicked()), this, SLOT(SaveSetting()));
    connect(m_cancel, SIGNAL(clicked()), this, SLOT(close()));
    connect(m_fresh, SIGNAL(clicked()), this, SLOT(FreshPackageSlot()));
    m_progress = 0;
    QAccel *accel = new QAccel(this);
    accel->connectItem(accel->insertItem(Key_Escape), this, SLOT(close()));
}

Advanced::~Advanced()
{
    if (m_list) {
        delete m_list;
        m_list = 0;
    }
    if (m_ok) {
        delete m_ok;
        m_ok = 0;
    }
    if (m_cancel) {
        delete m_cancel;
        m_cancel = 0;
    }
    if (m_fresh) {
        delete m_fresh;
        m_fresh = 0;
    }
    if (m_layout) {
        delete m_layout;
        m_layout = 0;
    }
    if (m_progress) {
        delete m_progress;
        m_progress = 0;
    }
}

void Advanced::ListAllPackage(bool search)
{
    m_list->clear();
    if (search) {
        FreshPackageRecord();
        return;
    }
    sqlite3 *db;
    if (sqlite3_open(PACKAGE_DB, &db) == 0) {
        char **table;
        int rows = 0, columns = 0;
        if (sqlite3_get_table(db, "select * from package;", &table, &rows, &columns, 0) == 0) {
            QString path;
            for (int i = 0; i < rows; i++) {
                path = QString::fromUtf8(table[(uint)i * columns + columns]);
                AddOnePackageItem(path, table[(uint)i * columns + columns + 1]);
            }
        }
        sqlite3_free_table(table);
        sqlite3_close(db);
    }
}

void Advanced::FreshPackageSlot()
{
    ListAllPackage(true);
}

void Advanced::FreshPackageRecord()
{
    m_list->clear();
    sqlite3 *db;
    if (sqlite3_open(PACKAGE_DB, &db) == 0) {
        if (sqlite3_exec(db, "create table if not exists package(name text, state integer);", 0, 0, 0) == 0)
            sqlite3_exec(db, "delete from package;", 0, 0, 0);
        sqlite3_close(db);
    }
    m_progress = new ProgressDialog(this);
    connect(m_progress, SIGNAL(OneFileHaveFound(QString)), this, SLOT(AddOnePackage(QString)));
    m_progress->SearchFilesStart();
    m_progress->exec(false);
    if (m_progress)
        delete m_progress;
    m_progress = 0;
}

QString Advanced::GetOneColumn(const char *text, const char *key)
{
    if (text) {
        const char *p = strstr(text, key);
        if (p) {
            p += strlen(key);
            int n = 0;
            char c = p[n++];
            while (c != '\r' && c != '\n' && c != ';' && c != 0)
                c = p[n++];
            return QTextCodec::codecForName("GBK")->toUnicode(p, n - 1);
        }
    }
    return QString("");
}

QString Advanced::FormatByte(int size)
{
    QString s;
    if (size < 1024)
        s = QString("%1 B").arg(size);
    else if (size < 1024 * 1024)
        s = QString("%1.%2 KB").arg(size >> 10).arg((size & 1023) * 100 / 1024);
    else
        s = QString("%1.%2 MB").arg(size >> 20).arg((size & 0xfffff) * 100 / (1024 * 1024));
    return s;
}

int Advanced::AddOnePackageItem(const QString &path, const char *state)
{
    CReadZip zip(path.local8Bit());
    if (!zip.isValid() || zip.subject)
        return -1;
    int offset = zip.infoOffset, size = zip.infoSize;
    FILE *f = fopen(path.local8Bit(), "rb");
    if (!f)
        return -1;
    fseek(f, offset, SEEK_SET);
    char *info = new char[size + 1];
    fread(info, 1, size, f);
    info[size] = 0;
    QCheckListItem *item = new QCheckListItem(m_list, QString::null, QCheckListItem::RadioButton);
    QString value;
    for (int i = 0; i < 3; i++) {
        value = GetOneColumn(info, *(s_keys + i));
        if (!value.isEmpty())
            item->setText(i, value);
    }
    fseek(f, 0, SEEK_END);
    size = ftell(f);
    item->setText(COL_SIZE, FormatByte(size));
    item->setText(COL_PATH, path);
    if (*state > '0')
        item->setOn(true);
    if (info)
        delete[] info;
    fclose(f);
    return 0;
}

void Advanced::AddOnePackage(QString path)
{
    if (AddOnePackageItem(path, "0") == 0) {
        sqlite3 *db;
        if (sqlite3_open(PACKAGE_DB, &db) == 0) {
            char *sql = sqlite3_mprintf("insert into package values('%q', 0);", (const char *)path.utf8());
            sqlite3_exec(db, sql, 0, 0, 0);
            sqlite3_free(sql);
            sqlite3_close(db);
        }
    }
}

void Advanced::SaveSetting()
{
    int n = 0;
    QListViewItemIterator it(m_list);
    QCheckListItem *item;
    while ((item = (QCheckListItem *)it.current()) != 0) {
        it++;
        if (item->isOn()) {
            int error = checkout(item->text(COL_PATH));
            n++;
            if (error) {
                EKQMsgWindow w(tr("打开试题包文件失败:%1").arg(error), 2000, this);
                w.exec();
                return;
            }
        }
    }
    if (n > 0) {
        sqlite3 *db;
        if (sqlite3_open(PACKAGE_DB, &db) == 0) {
            it = QListViewItemIterator(m_list->firstChild());
            while ((item = (QCheckListItem *)it.current()) != 0) {
                char *sql = sqlite3_mprintf("update package set state=%c where name='%q';", item->isOn() ? '1' : '0',
                                            (const char *)item->text(COL_PATH).utf8());
                int error = sqlite3_exec(db, sql, 0, 0, 0);
                sqlite3_free(sql);
                if (error)
                    break;
                it++;
            }
            sqlite3_close(db);
        }
        gs_eask_PackageSSL = QString::null;
        close();
    } else {
        EKQMsgWindow w(tr("one least"), 2000);
        w.exec();
    }
}

void Advanced::keyPressEvent(QKeyEvent *e)
{
    qDebug("void Advanced::keyPressEvent( QKeyEvent *e )");
    if (e->key() == Key_Escape)
        close();
    else if (e->key() == Key_Enter)
        SaveSetting();
    else
        QWidget::keyPressEvent(e);
}

void Advanced::showEvent(QShowEvent *e)
{
    QWidget::showEvent(e);
}
