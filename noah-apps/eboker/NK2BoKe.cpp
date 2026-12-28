#include <qpe/noahrootfs.h>      // NOAH_PATH_C: host builds
#include <qpushbutton.h>
#include <stdlib.h>
#include <qdir.h>
#include <qfile.h>
#include <qimage.h>
#include <qlabel.h>
#include <qmessagebox.h>
#include <qpainter.h>
#include <qtimer.h>
#include <qcopchannel_qws.h>
#include <qpe/qcopenvelope_qws.h>
#include <nk2pimdo.h>
#include "NK2BKAboutMe.h"
#include "NK2BKDiary.h"
#include "NK2BKFirstPg.h"
#include "NK2BoKe.h"
#include "nkbbutton.h"
#ifdef NOAH_HOST_RESIZE
#include <qpe/noahresize.h>
#endif

int BKDirayField[5] = { PimDate, PimCombo, PimName, PimText, PimRec };
sqlite3 *ptDBHandle;
QImage m_ImageFP = 0;
QImage m_ImageAM = 0;

NK2BoKe::NK2BoKe(QWidget *parent, const char *name, bool hasTaskBar)
    : QTabWidget(parent, name)
{
    setWFlags(WStyle_ContextHelp);
    clearWFlags(WStyle_Minimize);
    m_hasTaskBar = hasTaskBar;
    setName("NK2BoKe");
    b_DataBase = InitDataBase();
#ifdef __mips__
#line 101 "NK2BoKe.cpp"         // the vendor's line number goes into the binary
#endif
    ASSERT(b_DataBase);
    if (!b_DataBase)
        return;
    QValueList<PimRecordCell> record = NK2BKAboutMe::ReadRecordData();
    QString file = record[0].getValue();
    if (!(BOKE_PIC + "back03.png" == file))
        file = tr(BOKE_HEAD);
    QImage image(file);
    if (image.isNull())
        image = QImage(BOKE_PIC + "back03.png");
    m_ImageFP = image.smoothScale(82, 88);
    m_ImageAM = m_ImageFP;
    m_blank = new QWidget(this);
    m_firstPg = new NK2BKFirstPg(this);
    m_diary = new NK2BKDiary(this);
    m_aboutMe = new NK2BKAboutMe(this);
    addTab(m_blank, tr("blog.noah.com"));
    setTabEnabled(m_blank, FALSE);
    addTab(m_firstPg, tr("首页"));
    addTab(m_diary, tr("日志"));
    addTab(m_aboutMe, tr("关于我"));
    setMargin(0);
    setCurrentPage(1);
    setFont(QFont("times", 12));
    changeTabBarToMyPic();
    creat_Connect();
#ifdef NOAH_HOST_RESIZE
    noahOwnLayout(this);
#endif
}

#ifdef NOAH_HOST_RESIZE
void NK2BoKe::resizeEvent(QResizeEvent *e)
{
    QTabWidget::resizeEvent(e);
    if (!b_DataBase)
        return;
    m_tabBack->resize(width(), 25);
    const QImage from = QImage(BOKE_PIC2 + "bg_1.png").convertDepth(32);
    if (from.isNull())
        return;
    QImage to(QMAX(width(), 1), from.height(), 32);     // the name in it only once
    for (int y = 0; y < to.height(); y++)
        for (int x = 0; x < to.width(); x++)
            to.setPixel(x, y, from.pixel(QMIN(x, from.width() - 1), y));
    QPixmap back;
    back.convertFromImage(to);
    m_tabBack->setBackgroundPixmap(back);
}
#endif

// Draws a tab: the left end, count times the middle, the right end.
QPixmap NK2BoKe::combPixmap(const QString &first, const QString &body, const QString &end, long count)
{
    QPixmap firstPix(first);
    QPixmap bodyPix(body);
    QPixmap endPix(end);
    int x = firstPix.width();
    int w = bodyPix.width();
    QPixmap pixmap(w * count + x + endPix.width(), 25);
    QPainter p(&pixmap);
    p.drawPixmap(0, 0, firstPix);
    int pos = x;
    for (int i = 0; i < count; i++) {
        p.drawPixmap(pos, 0, bodyPix);
        pos += w;
    }
    p.drawPixmap(pos, 0, endPix);
    p.end();
    return pixmap;
}

void NK2BoKe::changeTabBarToMyPic()
{
    m_firstPix = combPixmap(BOKE_PIC2 + "firstcap.png", BOKE_PIC2 + "body.png", BOKE_PIC2 + "endcap.png", 21);
    m_diaryPix = combPixmap(BOKE_PIC2 + "firstcap.png", BOKE_PIC2 + "body.png", BOKE_PIC2 + "endcap.png", 29);
    m_aboutPix = combPixmap(BOKE_PIC2 + "firstcap.png", BOKE_PIC2 + "body.png", BOKE_PIC2 + "endcap.png", 29);
    m_firstSelPix = combPixmap(BOKE_PIC2 + "firstcap_sel.png", BOKE_PIC2 + "body_sel.png", BOKE_PIC2 + "endcap_sel.png", 21);
    m_diarySelPix = combPixmap(BOKE_PIC2 + "firstcap_sel.png", BOKE_PIC2 + "body_sel.png", BOKE_PIC2 + "endcap_sel.png", 29);
    m_aboutSelPix = combPixmap(BOKE_PIC2 + "firstcap_sel.png", BOKE_PIC2 + "body_sel.png", BOKE_PIC2 + "endcap_sel.png", 29);
    m_tabBar = tabBar();
    m_tabBack = new QLabel(this);
    m_tabBack->setGeometry(0, 0, 320, 25);
    m_tabBack->setBackgroundPixmap(QPixmap(BOKE_PIC2 + "bg_1.png"));

    m_firstBtn = new NKBButton(m_firstSelPix, m_firstSelPix, m_firstSelPix, tr("首页"), m_tabBack);
    m_firstBtn->setFlat(TRUE);
    m_firstBtn->setFocusPolicy(NoFocus);
    m_firstBtn->setGeometry(116, 0, 52, 25);
    m_diaryBtn = new NKBButton(m_diaryPix, m_diaryPix, m_diaryPix, tr("日志"), m_tabBack);
    m_diaryBtn->setFlat(TRUE);
    m_diaryBtn->setFocusPolicy(NoFocus);
    m_diaryBtn->setGeometry(172, 0, 68, 25);
    m_aboutBtn = new NKBButton(m_aboutPix, m_aboutPix, m_aboutPix, tr("关于我"), m_tabBack);
    m_aboutBtn->setFlat(TRUE);
    m_aboutBtn->setFocusPolicy(NoFocus);
    m_aboutBtn->setGeometry(243, 0, 68, 25);
}

// Creates the missing directories of the path, opens the database and creates its tables.
bool NK2BoKe::InitDataBase()
{
    QDir dir;
    QString path = tr(BOKE_DIR);
    dir.setPath(path);
    if (!dir.exists()) {
        if (PimDiskIsFull()) {
            showDBErrorMessage(SQLITE_FULL);
            return FALSE;
        }
        QString sub;
        uint len = path.length();
        uint pos = 0;
        do {
            pos = path.find('/', pos) + 1;
            sub = path.left(pos);
            dir.setPath(sub);
            if (!dir.exists())
                dir.mkdir(sub);
        } while (pos < len);
    }
    int r = sqlite3_open(NOAH_PATH_C(BOKE_DB), &ptDBHandle);
    if (r == SQLITE_OK)
        r = createDataBase();
    if (r == SQLITE_OK)
        r = createAMDataBase();
    if (r == SQLITE_OK)
        return TRUE;
    showDBErrorMessage(r);
#ifndef NOAH_HOST_PORT          // deletes the whole diary after any error, as a locked file
    QFile::remove(tr(BOKE_DB));
#endif
    return FALSE;
}

void NK2BoKe::showDBErrorMessage(long error)
{
    QString text = getDBErrorMessage(error);
    if (!text.isEmpty()) {
        QMessageBox box(tr("提示"), text, QMessageBox::Information, QMessageBox::Default, 0, 0, this);
        box.move(60, 60);
        QTimer::singleShot(3000, &box, SLOT(close()));
        box.exec();
    }
}

QString NK2BoKe::getDBErrorMessage(long error)
{
    QString text("");
    switch (error) {
    case SQLITE_OK:
        break;
    case SQLITE_ERROR:
        text = tr("数据库文件丢失");
        break;
    case SQLITE_PERM:
        text = tr("访问数据库文件被拒绝");
        break;
    case SQLITE_BUSY:
        text = tr("数据库文件正在被使用");
        break;
    case SQLITE_LOCKED:
        text = tr("数据库文件被锁定");
        break;
    case SQLITE_NOMEM:
        text = tr("内存不足");
        break;
    case SQLITE_READONLY:
        text = tr("数据库文件为只读");
        break;
    case SQLITE_IOERR:
        text = tr("存储空间不足,\n或缓存不足！");
        break;
    case SQLITE_FULL:
        text = tr("存储空间不足！");
        break;
    case SQLITE_CANTOPEN:
        text = tr("数据库文件打开失败");
        break;
    case SQLITE_EMPTY:
        text = tr("数据库文件为空");
        break;
    case SQLITE_AUTH:
        text = tr("数据库文件授权失败，\n可能文件路径不对");
        break;
    default:
        text = tr("数据库出错！");
        break;
    }
    return text;
}

bool NK2BoKe::event(QEvent *e)
{
    if (e->type() == QEvent::WindowActivate) {
        if (m_hasTaskBar)
            QCopEnvelope("QPE/TaskBar", "showTaskBar()");
        else
            QCopEnvelope("QPE/TaskBar", "hideTaskBar()");
    }
    return QWidget::event(e);
}

NK2BoKe::~NK2BoKe()
{
    sqlite3_close(ptDBHandle);
}

int NK2BoKe::createDataBase()
{
    char *sql = sqlite3_mprintf("CREATE TABLE IF NOT EXISTS %q(%q,%q,%q,%q,%q);", BOKE_TABLE,
                                "RFD1", "RFD2", "RFD3", "RFD4", "RFD5");
    int r = sqlite3_exec(ptDBHandle, sql, 0, 0, 0);
    sqlite3_free(sql);
    return r;
}

int NK2BoKe::createAMDataBase()
{
    char *sql = sqlite3_mprintf("CREATE TABLE IF NOT EXISTS %q(%q,%q,%q,%q,%q,%q,%q);", BKAM_TABLE,
                                "AMFD1", "AMFD2", "AMFD3", "AMFD4", "AMFD5", "AMFD6", "AMFD7");
    int r = sqlite3_exec(ptDBHandle, sql, 0, 0, 0);
    sqlite3_free(sql);
    return r;
}

void NK2BoKe::toShowTabBar()
{
    switch (currentPageIndex()) {
    case 1:
        m_firstBtn->setPixmapData(m_firstSelPix, m_firstSelPix, m_firstSelPix);
        m_diaryBtn->setPixmapData(m_diaryPix, m_diaryPix, m_diaryPix);
        m_aboutBtn->setPixmapData(m_aboutPix, m_aboutPix, m_aboutPix);
        break;
    case 2:
        m_firstBtn->setPixmapData(m_firstPix, m_firstPix, m_firstPix);
        m_diaryBtn->setPixmapData(m_diarySelPix, m_diarySelPix, m_diarySelPix);
        m_aboutBtn->setPixmapData(m_aboutPix, m_aboutPix, m_aboutPix);
        break;
    case 3:
        m_firstBtn->setPixmapData(m_firstPix, m_firstPix, m_firstPix);
        m_diaryBtn->setPixmapData(m_diaryPix, m_diaryPix, m_diaryPix);
        m_aboutBtn->setPixmapData(m_aboutSelPix, m_aboutSelPix, m_aboutSelPix);
        break;
    }
}

void NK2BoKe::toFirstPg()
{
    if (currentPageIndex() == 3)
        m_aboutMe->toDealwithAboutMe();
    setCurrentPage(1);
}

void NK2BoKe::toDiaryPg()
{
    if (currentPageIndex() == 3)
        m_aboutMe->toDealwithAboutMe();
    setCurrentPage(2);
}

void NK2BoKe::toBoKeAboutMe()
{
    setCurrentPage(3);
}

void NK2BoKe::creat_Connect()
{
    connect(this, SIGNAL(currentChanged(QWidget * )), this, SLOT(toShowTabBar()));
    connect(m_firstBtn, SIGNAL(clicked()), this, SLOT(toFirstPg()));
    connect(m_diaryBtn, SIGNAL(clicked()), this, SLOT(toDiaryPg()));
    connect(m_aboutBtn, SIGNAL(clicked()), this, SLOT(toBoKeAboutMe()));
    connect(m_firstPg, SIGNAL(DataBaseChaged()), m_diary, SLOT(listAllRecord()));
    connect(m_diary, SIGNAL(DataBaseChaged()), m_firstPg, SLOT(listAllRecord()));
    connect(m_firstPg, SIGNAL(DataBaseChaged()), m_firstPg, SLOT(toShowFAMInfo()));
    connect(m_diary, SIGNAL(DataBaseChaged()), m_firstPg, SLOT(toShowFAMInfo()));
    connect(m_aboutMe, SIGNAL(aboutMeChanged()), m_firstPg, SLOT(toShowFAMInfo()));
    connect(m_firstPg, SIGNAL(toBoKeAboutMe()), this, SLOT(toBoKeAboutMe()));
}

void NK2BoKe::keyPressEvent(QKeyEvent *e)
{
    if (!e)
        return;
    if (e->key() == Key_Escape)
        close();
    else
        QWidget::keyPressEvent(e);
}

void NK2BoKe::closeEvent(QCloseEvent *e)
{
    m_aboutMe->toDealwithAboutMe();
    QWidget::closeEvent(e);
}

bool NK2BoKe::dataBaseisOK()
{
    return b_DataBase;
}
