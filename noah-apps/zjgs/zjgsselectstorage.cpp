/*
 * zjgsselectstorage.cpp: ZJGSSelectStorage (see zjgsselectstorage.h).
 *
 * Reconstructed from the vendor binary.
 */
#include <qpe/noahstage.h>       // NOAH_STAGE: host builds
#include <qpe/noahrootfs.h>      // NOAH_PATH_C: host builds
#include <stdio.h>
#include <qfile.h>
#include <qlabel.h>
#include <qpixmap.h>
#include <qcombobox.h>
#include <qdatetime.h>      // not needed; with it the compiler numbers its registers like the vendor's
#include <qpushbutton.h>
#include <qtextcodec.h>
#include <qmessagebox.h>
#include "tts.h"
#include "zjgsglobal.h"
#include "zjgsselect.h"
#include "zjgsselectjzsx.h"
#include "zjgsselectstorage.h"

#define JZSX_DB "/mnt/UsrDisk/搜学/英语搜学/句子搜学/句子搜学.db"

const char *arStorage[] = { "内置句库", "收藏句库" };
const char *arBackground[] = { "背景图片1", "背景图片2", "背景图片3", "背景图片4", "背景图片5" };

std::vector<QString> strTSentence;

#define GBK(s) QTextCodec::codecForName("GBK")->toUnicode(s)

ZJGSSelectStorage::ZJGSSelectStorage(QWidget *parent, const char *name)
    : NMQWidget(parent, name)
{
    NOAH_VIEW_SCALED(this)
    setCaption(QTextCodec::codecForName("gb2312")->toUnicode("造句高手"));
    clearWFlags(WStyle_Minimize);
    setSizePolicy(QSizePolicy(QSizePolicy::Fixed, QSizePolicy::Fixed));
    m_pBackground = 0;
    m_pStorage = 0;
    m_pLabelStorage = 0;
    m_pLabelBackground = 0;
    m_pOk = 0;
    m_pCancel = 0;
    m_pSelect = 0;
    m_pSelectJzsx = 0;
    m_groups = 0;
    m_count = 0;
    m_ok = TRUE;
    QPixmap pixmap(so_qembed_findData("gr_view_bk.png"));
    setBackgroundPixmap(pixmap);
    createWidget();
    SetCustomButtons(1);
    initTTSEngine();
}

ZJGSSelectStorage::~ZJGSSelectStorage()
{
    FinalTTSEngine();
    DELETE_PTR(m_pBackground)
    DELETE_PTR(m_pStorage)
    DELETE_PTR(m_pLabelStorage)
    DELETE_PTR(m_pLabelBackground)
    DELETE_PTR(m_pOk)
    DELETE_PTR(m_pCancel)
    DELETE_PTR(m_pSelect)
    DELETE_PTR(m_pSelectJzsx)
}

void ZJGSSelectStorage::initTTSEngine()
{
    QString path = g_ZJGS_Opie + QString("/data/tts/") + QString("Resource.dat");
    if (TTS_Init(path.ascii()) != 0)
        g_bCanTTSSpeak = FALSE;
    else
        g_bCanTTSSpeak = TRUE;
}

void ZJGSSelectStorage::FinalTTSEngine()
{
    TTS_Uninit();
}

void ZJGSSelectStorage::createWidget()
{
    int i;
    m_pLabelStorage = new QLabel(tr("句库选择"), this);
    m_pLabelStorage->setGeometry(40, 40, 70, 20);
    m_pLabelStorage->setBackgroundOrigin(ParentOrigin);
    m_pLabelStorage->setBackgroundPixmap(*backgroundPixmap());

    m_pLabelBackground = new QLabel(tr("背景图片"), this);
    m_pLabelBackground->setGeometry(40, 88, 70, 20);
    m_pLabelBackground->setBackgroundOrigin(ParentOrigin);
    m_pLabelBackground->setBackgroundPixmap(*backgroundPixmap());

    m_pStorage = new QComboBox(FALSE, this);
    m_pStorage->setGeometry(120, 40, 150, 24);
    for (i = 0; i < 2; i++)
        m_pStorage->insertItem(tr(arStorage[i]));
    m_pStorage->setFocusPolicy(StrongFocus);
    m_pStorage->setSizeLimit(2);
    m_pStorage->setInsertionPolicy(QComboBox::AtCurrent);

    m_pBackground = new QComboBox(FALSE, this);
    m_pBackground->setGeometry(120, 88, 150, 24);
    for (i = 0; i < 5; i++)
        m_pBackground->insertItem(tr(arBackground[i]));
    m_pBackground->setFocusPolicy(StrongFocus);
    m_pBackground->setSizeLimit(5);
    m_pBackground->setInsertionPolicy(QComboBox::AtCurrent);

    m_pOk = new QPushButton(tr("确定"), this);
    connect(m_pOk, SIGNAL(clicked()), this, SLOT(OkClick()));
    m_pOk->setGeometry(104, 150, 48, 24);
    m_pOk->setBackgroundOrigin(ParentOrigin);
    m_pOk->setBackgroundPixmap(*backgroundPixmap());

    m_pCancel = new QPushButton(tr("返回"), this);
    connect(m_pCancel, SIGNAL(clicked()), this, SLOT(close()));
    m_pCancel->setGeometry(180, 150, 48, 24);
    m_pCancel->setBackgroundOrigin(ParentOrigin);
    m_pCancel->setBackgroundPixmap(*backgroundPixmap());
}

/* The windows opened before are not freed (vendor). */
void ZJGSSelectStorage::OkClick()
{
    int background = m_pBackground->currentItem();
    int storage = m_pStorage->currentItem();
#ifdef NOAH_HOST_PORT
    m_ok = TRUE;                // one failure blocked it until the next start
#endif
    if (storage == 0) {
        m_pSelect = new ZJGSSelect(background, this, "select2");
        if (!m_pSelect) {
            printf("ZJGSSelect construct Failed!!~~~\n");
            return;
        }
        m_pSelect->showMaximized();
    } else if (storage == 1) {
        openDB();
        if (!m_ok)
            return;
        m_pSelectJzsx = new ZJGSSelectJzsx(background, m_count, m_groups, this, "select3");
        if (!m_pSelectJzsx) {
            printf("ZJGSSelectJzsx construct Failed!!~~~\n");
            return;
        }
        m_pSelectJzsx->showMaximized();
    }
}

void ZJGSSelectStorage::openDB()
{
    QFile *file = new QFile;
    if (!file) {
        printf("file constuct Failed!~~~");
        return;
    }
    file->setName(QTextCodec::codecForName("gb2312")->toUnicode(JZSX_DB));
    if (file->exists()) {
        QString s = readDataFromDB();
        m_count = s.contains("<br>");
        m_groups = m_count / 10;
        if (m_count % 10 != 0)
            m_groups++;
        splitGroup(s);
    } else {
        QMessageBox::warning(0, GBK("警告"), GBK("没有任何收藏句库!"), GBK("确定"));
        m_ok = FALSE;
        return;
    }
    delete file;
}

QString ZJGSSelectStorage::readDataFromDB()
{
    int r = sqlite3_open(NOAH_PATH_C(JZSX_DB), &m_db);
    if (r != SQLITE_OK) {
        QMessageBox::warning(0, GBK("警告"), GBK("不能打开数据文件!"), GBK("确定"));
        m_ok = FALSE;
        return QString();
    }
    QString all = "";
    int rows;
    int columns;
    char **table;
    char *sql = sqlite3_mprintf("select rowid, * from %q;", "Jzsx");
    r = sqlite3_get_table(m_db, sql, &table, &rows, &columns, 0);
    if (r == SQLITE_OK) {
        for (int i = 0; i < rows; i++) {
            QString s = "";
            s = QString::fromUtf8(table[(i + 1) * columns + 2]);
            s = s.stripWhiteSpace();
            compareSentence(all, s);
        }
        if (all.length() == 0) {
            QMessageBox::warning(0, GBK("提示"), GBK("没有收藏任何句子!"), GBK("确定"));
            m_ok = FALSE;
            return QString();
        }
    } else {
        QMessageBox::warning(0, GBK("警告"), GBK("不能从收藏句库里读取!"), GBK("确定"));
        m_ok = FALSE;
        return QString();
    }
    sqlite3_free_table(table);
    sqlite3_free(sql);
    sqlite3_close(m_db);
    return all;
}

/* Appends the sentences of s that are not in all yet. */
QString &ZJGSSelectStorage::compareSentence(QString &all, const QString &s)
{
    if (all.length() == 0) {
        all += s;
        return all;
    }
    QString one = "";
    int len = s.length();
    int pos = 0;
    int last = 0;
    do {
        pos = s.find("<br>", pos) + 4;
#ifdef NOAH_HOST_PORT
        if (pos == 3)           // no <br>: went round for ever
            break;
#endif
        if (pos != 1) {                     // sic (vendor): no <br> gives 3
            if (last == 0)
                one = s.mid(0, pos);
            else
                one = s.mid(last, pos - last);
            last = pos;
        }
        if (all.find(one) == -1)
            all += one;
    } while (pos < len);
    return all;
}

/* Groups of ten sentences; the groups of the last time stay (vendor). */
void ZJGSSelectStorage::splitGroup(QString all)
{
    QString group = "";
    int n = 0;
#ifdef NOAH_HOST_PORT
    strTSentence.clear();       // the groups of the last time stayed
#endif
    while (all.length() != 0) {
        n++;
        int pos = all.find("<br>");
        group += all.mid(0, pos + 4);
        all = all.replace(0, pos + 4, QString(""));
        if (n % 10 == 0) {
            strTSentence.push_back(group);
            group = "";
        }
    }
    if (group.length() != 0) {
        strTSentence.push_back(group);
        group = "";
    }
}

void ZJGSSelectStorage::paintEvent(QPaintEvent *e)
{
    setFixedSize(320, 222);
    QWidget::paintEvent(e);
}

void ZJGSSelectStorage::keyPressEvent(QKeyEvent *e)
{
    if (e->key() == Key_Return || e->key() == Key_Enter)
        OkClick();
    else if (e->key() == Key_Escape)
        close();
    else
        QWidget::keyPressEvent(e);
}
