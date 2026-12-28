// SelectPkg (see selectpkg.h). The packages found are kept in a table of qpkg.db.

#include "selectpkg.h"
#include <qaccel.h>
#include <qdatetime.h>
#include <qdir.h>
#include <qfile.h>
#include <qimage.h>
#include <qlabel.h>
#include <qlayout.h>
#include <qmessagebox.h>
#include <qtextcodec.h>
#include <qpe/qpeapplication.h>
#include <pthread.h>
#include <stdio.h>
#include <string.h>
#include "advanced.h"
#include "ekqmsgwindow.h"
#include "libs.h"
#include "mainwindow.h"
#include "myqiconviewitem.h"
#include "nk2qinfowindow.h"
#include "nk2qtestwindow.h"
#include "progressdialog.h"
#include "readzip.h"
#include "sqlitedecl.h"

#define BTN_FRESH  WindowDecorationInterface::ExtraA

#define KEYS 8

void *qview_handle;
void *tutorship_handle;
void *askedit_handle;
pthread_mutex_t g_thread_mutex;
SO_THREAD_STATE gs_load_so_state;

static int s_keys[KEYS];            // the last keys

SO_THREAD_STATE getThreadState()
{
    if (pthread_mutex_lock(&g_thread_mutex))
        return SO_RUN;
    SO_THREAD_STATE state = gs_load_so_state;
    pthread_mutex_unlock(&g_thread_mutex);
    return state;
}

void setThreadState(SO_THREAD_STATE state)
{
    if (pthread_mutex_lock(&g_thread_mutex))
        return;
    gs_load_so_state = state;
    pthread_mutex_unlock(&g_thread_mutex);
}

void *loadso(void *)
{
    if (getThreadState() != SO_IDLE) {
        setThreadState(SO_END);
        pthread_exit(0);
    }
    setThreadState(SO_RUN);
    if (!askedit_handle)
        askedit_handle = dlopen("libAskEdit.so", RTLD_LAZY);
    if (getThreadState() == SO_STOP) {
        setThreadState(SO_END);
        pthread_exit(0);
    }
    openQview();
    if (getThreadState() == SO_STOP) {
        setThreadState(SO_END);
        pthread_exit(0);
    }
    openTutorship();
    setThreadState(SO_END);
    pthread_exit(0);
}

/* Waits for the thread, the libraries are closed */
void unloadso()
{
    if (getThreadState() == SO_RUN)
        setThreadState(SO_STOP);
    while (getThreadState() != SO_END && getThreadState() != SO_IDLE)
        ;
#ifndef NOAH_HOST_PORT           // windows of theirs may still be there
    if (qview_handle) {
        dlclose(qview_handle);
        qview_handle = 0;
    }
    if (tutorship_handle) {
        dlclose(tutorship_handle);
        tutorship_handle = 0;
    }
    if (askedit_handle) {
        dlclose(askedit_handle);
        askedit_handle = 0;
    }
#endif
}

void clearTempDir(QString path)
{
    QDir dir(path);
    if (dir.exists()) {
        QStringList files = dir.entryList(QDir::Files);
        for (QStringList::Iterator it = files.begin(); it != files.end(); ++it)
            QFile::remove(path + *it);
    }
}

SelectPkg::SelectPkg(QWidget *parent, const char *name)
    : NMQDialog(parent, name, FALSE, WType_TopLevel | WStyle_Dialog, true)
{
    m_window = 0;
    QPEApplication::setInputMethodHint(this, QPEApplication::AlwaysOff);
    clearWFlags(WStyle_Minimize);
    QFont f(font());
    f.setPointSize(12);
    setFont(f);
    setGeometry(0, 0, 320, 240);
    QPalette pal(palette());
    pal.setColor(QColorGroup::Background, colorGroup().background());
    setCaption(tr("数理化搜学"));
    QVBoxLayout *layout = new QVBoxLayout(this);
    m_view = new QIconView(this);
    m_view->installEventFilter(this);
    layout->addWidget(m_view);
    m_label = new QLabel(tr("no package, clicked [refresh] to search package please"), this);
    m_label->setAlignment(AlignCenter);
    m_label->installEventFilter(this);
    f.setPointSize(16);
    m_label->setFont(f);
    layout->addWidget(m_label);
    m_label->hide();
    m_view->show();
    m_view->setGeometry(0, 0, 320, 240);
    connect(m_view, SIGNAL(clicked(QIconViewItem *)), this, SLOT(itemSelect(QIconViewItem *)));
    ListAllPackage(false);
    if (m_view->count() == 1)
        setItemSelect((MyQIconViewItem *)m_view->firstItem());
    SetCustomButtons(1);
    QAccel *accel = new QAccel(this);
    accel->connectItem(accel->insertItem(Key_Enter), this, SLOT(select()));
    accel = new QAccel(this);
    accel->connectItem(accel->insertItem(Key_Escape), this, SLOT(close()));
}

SelectPkg::~SelectPkg()
{
    if (m_view) {
        delete m_view;
        m_view = 0;
    }
    if (m_window) {
        delete m_window;
        m_window = 0;
    }
}

int SelectPkg::pkgCount()
{
    return m_view->count();
}

void SelectPkg::ListAllPackage(bool search)
{
    m_view->clear();
    if (search) {
        m_label->hide();
        FreshPackageRecord();
    } else {
        sqlite3 *db;
        if (sqlite3_open(PACKAGE_DB, &db) == 0) {
            char **table;
            int rows = 0, columns = 0;
            if (sqlite3_get_table(db, "select * from package;", &table, &rows, &columns, 0) == 0) {
                QString path;
                for (int i = 0; i < rows; i++) {
                    if (*table[columns + columns * i + 1] != '0') {
                        char *sql = sqlite3_mprintf("update package set state=0 where name='%q';",
                                                    table[columns + columns * i]);
                        sqlite3_exec(db, sql, 0, 0, 0);
                        sqlite3_free(sql);
                    }
                    path = QString::fromUtf8(table[(uint)i * columns + columns]);
                    AddOnePackageItem(path);
                }
            }
            sqlite3_free_table(table);
            sqlite3_close(db);
        }
    }
    if (pkgCount() == 0) {
        m_label->show();
        m_view->hide();
        m_label->setFocus();
    } else {
        m_label->hide();
        m_view->show();
    }
}

void SelectPkg::freshPkg()
{
    ListAllPackage(true);
}

static inline void clearRecord()
{
    sqlite3 *db;
    if (sqlite3_open(PACKAGE_DB, &db) == 0) {
        if (sqlite3_exec(db, "create table if not exists package(name text, state integer);", 0, 0, 0) == 0)
            sqlite3_exec(db, "delete from package;", 0, 0, 0);
        sqlite3_close(db);
    }
}

void SelectPkg::FreshPackageRecord()
{
    m_view->clear();
    clearRecord();
    m_progress = new ProgressDialog(this, 0, true);
    connect(m_progress, SIGNAL(OneFileHaveFound(QString)), this, SLOT(AddOnePackage(QString)));
    m_progress->SearchFilesStart();
    m_progress->exec(false);
    if (m_progress)
        delete m_progress;
    m_progress = 0;
}

QString SelectPkg::GetOneColumn(const char *text, const char *key)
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

int SelectPkg::AddOnePackageItem(const QString &path)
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
    QString name = GetOneColumn(info, "name=");
    if (info)
        delete[] info;
    offset = zip.titleOffset;
    size = zip.titleSize;
    if (offset > 0 && size > 0) {
        fseek(f, offset, SEEK_SET);
        char *data = new char[size + 1];
        fread(data, 1, size, f);
        data[size] = 0;
        QPixmap picture;
        picture.loadFromData((const uchar *)data, size);
        MyQIconViewItem *item = new MyQIconViewItem(m_view, name, picture);
        item->setKey(path);
        if (data)
            delete[] data;
    } else {
        MyQIconViewItem *item = new MyQIconViewItem(m_view, name);
        item->setKey(path);
    }
    fclose(f);
    return 0;
}

void SelectPkg::AddOnePackage(QString path)
{
    if (AddOnePackageItem(path) == 0) {
        sqlite3 *db;
        if (sqlite3_open(PACKAGE_DB, &db) == 0) {
            char *sql = sqlite3_mprintf("insert into package values('%q', 0);", (const char *)path.utf8());
            sqlite3_exec(db, sql, 0, 0, 0);
            sqlite3_free(sql);
            sqlite3_close(db);
        }
    }
}

/* A card was put in or taken out */
void SelectPkg::cardMessage(const QCString &message, const QByteArray &)
{
    if (message == "mtabChanged()") {
        m_view->clear();
        sqlite3 *db;
        if (sqlite3_open(PACKAGE_DB, &db) == 0) {
            if (sqlite3_exec(db, "create table if not exists package(name text, state integer);", 0, 0, 0) == 0)
                sqlite3_exec(db, "delete from package;", 0, 0, 0);
            sqlite3_close(db);
        }
        QStringList disks = QStringList() << "/mnt/mmc" << "/mnt/UsrDisk";
        QStringList files;
        for (QStringList::Iterator it = disks.begin(); it != disks.end(); ++it) {
            if (ProgressDialog::SearchSpecifPath((*it).local8Bit(), &files)) {
                for (QStringList::Iterator file = files.begin(); file != files.end(); ++file)
                    AddOnePackage(*file);
            }
        }
        if (pkgCount() == 0) {
            m_label->show();
            m_label->setFocus();
            m_view->hide();
        } else {
            m_label->hide();
            m_view->show();
        }
        if (QString(qApp->activeWindow()->className()).compare("Advanced") == 0)
            ((Advanced *)qApp->activeWindow())->ListAllPackage(false);
    }
}

/* The package that will be searched */
void SelectPkg::setItemSelect(MyQIconViewItem *item)
{
    if (!item)
        return;
    sqlite3 *db;
    if (sqlite3_open(PACKAGE_DB, &db) == 0) {
        char *sql = sqlite3_mprintf("update package set state=0;");
        sqlite3_exec(db, sql, 0, 0, 0);
        sqlite3_free(sql);
        sql = sqlite3_mprintf("update package set state=1 where name='%q';", (const char *)item->key().utf8());
        sqlite3_exec(db, sql, 0, 0, 0);
        sqlite3_free(sql);
    }
    sqlite3_close(db);
}

void SelectPkg::select()
{
    itemSelect(m_view->currentItem());
}

static inline void clearKeys()
{
    s_keys[0] = 0;
    s_keys[1] = 0;
}

/* Opens a package. Three sequences of keys before it: all registrations deleted (and written to a
   file; the first two), and the vendor's test window. */
void SelectPkg::itemSelect(QIconViewItem *item)
{
    if ((s_keys[0] == Key_Up && s_keys[1] == Key_Down && s_keys[2] == Key_Left && s_keys[3] == Key_Right
         && s_keys[4] == Key_Up && s_keys[5] == Key_Down && s_keys[6] == Key_Left && s_keys[7] == Key_Right)
        || (s_keys[0] == Key_Prior && s_keys[1] == Key_Prior && s_keys[2] == Key_Up && s_keys[3] == Key_Down
        && s_keys[4] == Key_Left && s_keys[5] == Key_Right && s_keys[6] == Key_Next && s_keys[7] == Key_Next)) {
        clearKeys();
        if (QMessageBox::warning(this, tr("警告"),
                                 tr("<table border=\"0\" cellspacing=\"0\" cellpadding=\"0\"><tr><td valign=\"top\" "
                                    "align=\"left\" width=\"180\">该操作将删除机器中已注册信息， "
                                    "确定继续吗？</td></tr></table>"),
                                 tr("确定"), tr("取消"), QString::null, 0, 1) != 0)
            return;
        waitThread();
        if (openQview()) {
            typedef int (*GetInfo)(char *text);
            GetInfo f = (GetInfo)dlsym(qview_handle, "NK2_Get_Registered_Info");
            if (f) {
                char text[1024];
                memset(text, 0, sizeof(text));
                int ok = f(text);
                QString unused = QString::null;
                if (!ok) {
                    EKQMsgWindow w(tr("删除注册信息失败"), 3000, this);
                    w.exec();
                } else if (text[0] == 0) {
                    EKQMsgWindow w(tr("机器中无任何已注册信息"), 3000, this);
                    w.exec();
                } else {
                    QString file = tr("/mnt/UsrDisk/注册信息.txt");
                    FILE *f = fopen(file.local8Bit(), "ab");
                    if (f) {
                        QDateTime now = QDateTime::currentDateTime();
                        char line[1125];
                        memset(line, 0, sizeof(line));
                        sprintf(line, "[%d-%d-%d %d:%d:%d:%d]\r\n%s\r\n\r\n", now.date().year(), now.date().month(),
                                now.date().day(), now.time().hour(), now.time().minute(), now.time().second(),
                                now.time().msec(), text);
                        fwrite(line, 1, strlen(line), f);
                        fclose(f);
                    }
                    NK2QInfoWindow w(text, this);
                    w.exec(false);
                }
            } else {
                EKQMsgWindow w(tr("加载函数失败"), 2000, this);
                w.exec();
            }
        } else {
            EKQMsgWindow w(tr("加载引擎失败"), 2000, this);
            w.exec();
        }
        return;
    }
    if (!item)
        return;
    int error = checkout(((MyQIconViewItem *)item)->key());
    if (error) {
        EKQMsgWindow w(tr("打开试题包文件失败:%1").arg(error), 2000, this);
        w.exec();
        return;
    }
    if (s_keys[0] == Key_Up && s_keys[1] == Key_Up && s_keys[2] == Key_Down && s_keys[3] == Key_Down
        && s_keys[4] == Key_Left && s_keys[5] == Key_Left && s_keys[6] == Key_Right && s_keys[7] == Key_Right) {
        clearKeys();
        QString path = ((MyQIconViewItem *)item)->key();
        NK2QTestWindow w(path, this);
        w.exec(true);
        return;
    }
    clearKeys();
    setItemSelect((MyQIconViewItem *)item);
    if (!m_window)
        m_window = new MainWindow(this, "mainwindow");
    m_window->showMaximized();
    m_window->exec();
}

void SelectPkg::showEvent(QShowEvent *e)
{
    QWidget::showEvent(e);
    startTimer(100);
}

void SelectPkg::timerEvent(QTimerEvent *)
{
    killTimers();
#ifndef NOAH_HOST_PORT           // vendor: all files in /tmp
    clearTempDir("/tmp/");
#endif
    QDir settings("/Settings");
    settings.mkdir("eask");
    QDir tmp("/tmp");
#ifndef NOAH_HOST_PORT
    tmp.mkdir("qview");
#endif
    if (pkgCount() == 0)
        freshPkg();
#ifdef NOAH_HOST_PORT           // they make widgets, which belong to this thread
    openQview();
    openTutorship();
    setThreadState(SO_END);
#else
    pthread_t thread;
    if (pthread_create(&thread, 0, loadso, 0) != 0)
        qDebug(" start thread failed \n");
#endif
}

void SelectPkg::closeEvent(QCloseEvent *e)
{
    unloadso();
    QDialog::closeEvent(e);
}

bool SelectPkg::eventFilter(QObject *o, QEvent *e)
{
    if (e->type() == QEvent::KeyPress) {
        for (int i = 0; i < KEYS - 1; i++)
            s_keys[i] = s_keys[i + 1];
        s_keys[KEYS - 1] = ((QKeyEvent *)e)->key();
    }
    return QObject::eventFilter(o, e);
}

void SelectPkg::ButtonClicked(WindowDecorationInterface::Button button)
{
    if (button == BTN_FRESH)
        freshPkg();
}

QImage SelectPkg::GetButtonImage(WindowDecorationInterface::Button button, int state) const
{
    switch (button) {
    case BTN_FRESH:
        if (state & 1 && state & 2)
            return QImage(nk2_qembed_findData("fresh_clk.png"));
        return QImage(nk2_qembed_findData("fresh.png"));
    default:
        return NMTitleButtonsInterface::GetButtonImage(button, state);
    }
}

int SelectPkg::GetButtonWidth(WindowDecorationInterface::Button button)
{
    switch (button) {
    case BTN_FRESH:
        return NMTitleButtonsInterface::GetButtonWidth(button);
    default:
        return NMTitleButtonsInterface::GetButtonWidth(button);
    }
}

int SelectPkg::GetButtonIntervalWidth(WindowDecorationInterface::Button button)
{
    switch (button) {
    case BTN_FRESH:
        return 2;
    default:
        return NMTitleButtonsInterface::GetButtonIntervalWidth(button);
    }
}

QString SelectPkg::GetButtonTip(WindowDecorationInterface::Button button)
{
    switch (button) {
    case BTN_FRESH:
        return tr("fresh");
    default:
        return NMTitleButtonsInterface::GetButtonTip(button);
    }
}
