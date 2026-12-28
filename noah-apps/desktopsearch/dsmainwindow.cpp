// desktopsearch (np1501): the main window. np1501/notes/60-system-programs.md
#include <stdio.h>
#include <stdlib.h>
#include <qapplication.h>
#include <qdatastream.h>
#include <qfile.h>
#include <qmessagebox.h>
#include <qstrlist.h>
#include <qtimer.h>
#include <SearchEngine.h>
#include <nsldsearch.h>
#include "dsmainwindow.h"
#include "dsinputcombo.h"
#include "dspicturebtn.h"
#include "dscharactorbtn.h"
#include "dstypeselector.h"
#include "dssearchresult.h"
#include "dscluedlg.h"
#ifdef NOAH_HOST_PORT
#include <qpe/noahfileops.h>
#include <qpe/noahrootfs.h>
#endif
#ifdef NOAH_HOST_RESIZE
#include <qpe/noahpage.h>
#include <qpe/noahresize.h>
#endif

extern QString g_PicPath;
#ifdef NOAH_HOST_RESIZE
// The background for a larger window, with the stripes of HandBookcase's empty page, the same ones
static QPixmap hbLoadPixmap(const QString &name)
{
    if (name == "background")
        return QPixmap(QString(getenv("OPIEDIR")) + "/pics/np1000/HandBookcase/background.png");
    return QPixmap(g_PicPath + name + ".png");
}
#include "../WikiHandPublic/src/hbbackground.h"
#endif

QString HISTORYKEYS = "historykeysname.ini";
QString SETTINGPATH = "/Settings/desktopsearch/";
int FULLPERCENT = 100;

#define DS_MAX_KEYS 20

// The callback of the type list: puts the opened files in front of the list of the last files.
void saveHistoryRecord(const QStringList &files)
{
    puts("ggt----access saveHistoryRecord");
    QStrList records;
    QFile file(SETTINGPATH + VIEWRECORD);
    if (file.open(IO_ReadOnly)) {
        QDataStream ds(&file);
        QString s;
        while (!ds.atEnd()) {
            ds >> s;
            s = s.stripWhiteSpace();
            if (s.isEmpty())
                break;
            records.append(s.local8Bit());
        }
        file.close();
    }
    for (int i = 0; i < files.count() && i < VIEWMAXCOUNT; i++) {
        int n = records.find(files[i].local8Bit());
        if (n < 0)
            records.insert(0, files[i].local8Bit());
        else {
            records.remove(n);
            records.insert(0, files[i].local8Bit());
        }
    }
    // vendor: each removal moves the rest up, so every second one stays
#ifdef NOAH_HOST_PORT
    while (records.count() > (uint)VIEWMAXCOUNT)
        records.removeLast();
#else
    for (int i = VIEWMAXCOUNT; i < records.count(); i++)
        records.remove(i);
#endif
#ifdef NOAH_HOST_PORT
    noahMakeDirs(SETTINGPATH);
#else
    char cmd[128];
    sprintf(cmd, "mkdir -p %s", SETTINGPATH.latin1());
    system(cmd);
#endif
    if (file.open(IO_WriteOnly)) {
        QDataStream ds(&file);
        for (int i = 0; i < (int)records.count() && i < VIEWMAXCOUNT; i++)
            ds << QString::fromLocal8Bit(records.at(i));
        file.close();
    } else
        puts("open io_writeonly fail");
    puts("ggt--exit saveHistoryRecord");
}

DSMainWindow::DSMainWindow(QWidget *parent, const char *name, WFlags f, bool hasTaskBar)
    : NMQWidget(parent, name, f, hasTaskBar)
{
    setCaption(tr("desktop search"));
    setBackgroundPixmap(QPixmap(g_PicPath + "dsmwbak.png"));
    setName("mwfhelp");
    m_indexState = NSLD_THREAD_NONE;
    m_small = false;

    m_input = new DSInputCombo(this);
    m_input->setMaxCount(DS_MAX_KEYS);
    m_input->setGeometry(61, 62, 179, 26);
    m_search = new DSPictureBtn("dssearchbt.png", "dssearchbt_clk.png", QString::null, this);
    m_search->setFocusPolicy(NoFocus);
    m_search->setBackgroundOrigin(ParentOrigin);
    m_search->setBackgroundPixmap(QPixmap(g_PicPath + "dsmwbak.png"));
    m_search->setGeometry(250, 65, 34, 20);
    initHistoryKeys();
    m_input->setClueText();

    m_types = new DSTypeSelector(this);
    m_types->setGeometry(61, 92, 179, 20);
    QPixmap pix(179, 20);
    pix.fill(this, 61, 92);
    m_types->setPixmap(pix);
    m_clear = new DSPictureBtn("dsclearbt.png", "dsclearbt_clk.png", QString::null, this);
    m_clear->setBackgroundOrigin(ParentOrigin);
    m_clear->setBackgroundPixmap(QPixmap(g_PicPath + "dsmwbak.png"));
    m_clear->setGeometry(250, 92, 34, 20);

    m_typeManage = new DSCharactorBtn(DS_BTN_LINK, tr("typemanage"), this);
    m_typeManage->setFont(QFont("noah", 12));
    m_typeManage->setGeometry(50, 120, 60, 24);
    m_typeView = new DSCharactorBtn(DS_BTN_LINK, tr("typeview"), this);
    m_typeView->setFont(QFont("noah", 12));
    m_typeView->setGeometry(135, 120, 60, 24);
    m_lately = new DSCharactorBtn(DS_BTN_LINK, tr("latelyview"), this);
    m_lately->setFont(QFont("noah", 12));
    m_lately->setGeometry(220, 120, 60, 24);

    connect(m_clear, SIGNAL(clicked()), m_input, SLOT(clearEdit()));
    connect(m_typeManage, SIGNAL(clicked()), this, SLOT(manageType()));
    connect(m_typeView, SIGNAL(clicked()), this, SLOT(viewType()));
    connect(m_lately, SIGNAL(clicked()), this, SLOT(viewHistoryRecord()));
    connect(m_search, SIGNAL(clicked()), this, SLOT(startSearch()));
    connect(m_input, SIGNAL(sigReceiveEnter()), this, SLOT(startSearch()));
    QTimer::singleShot(0, this, SLOT(openEngine()));
    showMaximized();
    setSizePolicy(QSizePolicy(QSizePolicy::Fixed, QSizePolicy::Fixed));
}

// Cuts the spaces at both ends. FALSE: nothing is left.
bool DSMainWindow::judgeStringValid(QString &s)
{
    int len = s.length();
    int left, right;
    for (left = 0; left < len; left++) {
        if (s[left] != ' ')
            break;
    }
    for (right = len - 1; right >= 0; right--) {
        if (s[right] != ' ')
            break;
    }
    printf("iLeft is %d, iRight %d\n", left, right);
    if (left >= len || right < 0 || right < left) {
        s = "";
        return FALSE;
    }
    s = s.mid(left, right - left + 1);
    return TRUE;
}

QImage DSMainWindow::GetButtonImage(WindowDecorationInterface::Button b, int state) const
{
    if (!m_small) {
        QImage image;
        return image;
    }
    QString file = g_PicPath;
    switch (b) {
    case WindowDecorationInterface::ExtraA:
        file += (state & 1) && (state & 2) ? "dsfull_clk.png" : "dsfull.png";
        break;
    case WindowDecorationInterface::ExtraB:
        file += (state & 1) && (state & 2) ? "dshistory_clk.png" : "dshistory.png";
        break;
    default:
        qDebug("error button b %d", b);
        break;
    }
    QImage image(file);
    return image;
}

void DSMainWindow::initHistoryKeys()
{
    QFile file(SETTINGPATH + HISTORYKEYS);
    if (file.open(IO_ReadOnly)) {
        QDataStream ds(&file);
        QString s;
        while (!ds.atEnd()) {
            ds >> s;
            s = s.stripWhiteSpace();
            if (s.isEmpty())
                break;
            m_input->insertItem(s);
        }
        file.close();
    }
}

void DSMainWindow::saveHistoryKeys()
{
#ifdef NOAH_HOST_PORT
    noahMakeDirs(SETTINGPATH);
#else
    char cmd[128];
    sprintf(cmd, "mkdir -p %s", SETTINGPATH.latin1());
    system(cmd);
#endif
    QFile file(SETTINGPATH + HISTORYKEYS);
    if (file.open(IO_WriteOnly)) {
        QDataStream ds(&file);
        for (int i = 0; i < m_input->count() && i != DS_MAX_KEYS; i++)
            ds << m_input->text(i);
        file.close();
    }
}

void DSMainWindow::ButtonClicked(WindowDecorationInterface::Button b)
{
    if (!m_small)
        return;
    switch (b) {
    case WindowDecorationInterface::ExtraA:
        changeWindowType();
        break;
    case WindowDecorationInterface::ExtraB:
        viewHistoryRecord();
        break;
    default:
        qDebug("error button b %d", b);
        break;
    }
}

// From the small window to the full one.
void DSMainWindow::changeWindowType()
{
    m_small = false;
    setName("mwfhelp");
    setBackgroundPixmap(QPixmap(g_PicPath + "dsmwbak.png"));
    m_input->setGeometry(50, 64, 175, 24);
    m_search->setGeometry(230, 65, 34, 20);
    m_types = new DSTypeSelector(this);
    m_types->setGeometry(50, 92, 175, 20);
    m_types->show();
    m_clear = new DSPictureBtn("dsclearbt.png", "dsclearbt_clk.png", QString::null, this);
    m_clear->setGeometry(230, 92, 34, 20);
    m_clear->show();

    m_typeManage = new DSCharactorBtn(DS_BTN_LINK, tr("typemanage"), this);
    m_typeManage->setFont(QFont("noah", 12));
    m_typeManage->setGeometry(40, 120, 60, 24);
    m_typeManage->show();
    m_typeView = new DSCharactorBtn(DS_BTN_LINK, tr("typeview"), this);
    m_typeView->setFont(QFont("noah", 12));
    m_typeView->setGeometry(130, 120, 60, 24);
    m_typeView->show();
    m_lately = new DSCharactorBtn(DS_BTN_LINK, tr("latelyview"), this);
    m_lately->setFont(QFont("noah", 12));
    m_lately->setGeometry(220, 120, 60, 24);
    m_lately->show();

    connect(m_clear, SIGNAL(clicked()), m_input, SLOT(clearEdit()));
    connect(m_typeManage, SIGNAL(clicked()), this, SLOT(manageType()));
    connect(m_typeView, SIGNAL(clicked()), this, SLOT(viewType()));
    connect(m_lately, SIGNAL(clicked()), this, SLOT(viewHistoryRecord()));
    showMaximized();
    setFixedSize(320, 194);
    setSizePolicy(QSizePolicy(QSizePolicy::Fixed, QSizePolicy::Fixed));
}

#ifdef NOAH_HOST_RESIZE
void DSMainWindow::resizeEvent(QResizeEvent *e)
{
    NMQWidget::resizeEvent(e);
    noahOwnLayout(this);
    const int d = (width() - 320) / 2;
    const QPixmap back = hbBackground("dsmwbak", width(), height());
    setBackgroundPixmap(back);
    m_search->setBackgroundPixmap(back);
    m_clear->setBackgroundPixmap(back);
    m_input->move(61 + d, 62);
    m_search->move(250 + d, 65);
    m_types->move(61 + d, 92);
    m_clear->move(250 + d, 92);
    m_typeManage->move(50 + d, 120);
    m_typeView->move(135 + d, 120);
    m_lately->move(220 + d, 120);
    QPixmap pix(179, 20);
    pix.fill(this, 61 + d, 92);
    m_types->setPixmap(pix);
    QResizeEvent types(m_types->size(), m_types->size());       // it takes a new picture then
    QApplication::sendEvent(m_types, &types);
}
#endif

DSMainWindow::~DSMainWindow()
{
}

void DSMainWindow::openEngine()
{
    if (NSLD_Search_NewIndex())
        puts("NSLD_Search_NewIndex() fail");
    else
        puts("NSLD_Search_NewIndex() success");
}

#ifdef NOAH_HOST_RESIZE         // over the window
#define DS_POPUP(x, y, w, h) noahPopupRect(this, QRect(x, y, w, h))
#else
#define DS_POPUP(x, y, w, h) x, y, w, h
#endif

// Asks before the index is stopped for a search (or a list). A macro for the two functions that need it.
#define DS_HOLD_INDEX(question, top)                                                    \
    int state = getIndexThreadState();                                                  \
    switch (m_indexState) {                                                             \
    case NSLD_THREAD_NONE: {                                                            \
        NSLD_IndexStatus status;                                                        \
        if (NSLD_Search_IndexStatus(&status))                                           \
            puts("NSLD_Search_IndexStatus error state");                                \
        if (state == NSLD_THREAD_RUN) {                                                 \
            QString text = tr("index is creating") + "\n" + tr(question);               \
            QMessageBox box(tr("remind"), text, QMessageBox::Information, QMessageBox::Yes, QMessageBox::No, 0, this); \
            box.setButtonText(QMessageBox::Yes, tr("yes"));                             \
            box.setButtonText(QMessageBox::No, tr("no"));                               \
            if (box.exec() == QMessageBox::Yes) {                                       \
                DSCreatIndex dlg(status.percent, this, 0, TRUE, WStyle_Customize, true);    \
                if (m_small)                                                            \
                    dlg.setGeometry(x(), frameGeometry().height() + y(), 320, 70);      \
                else                                                                    \
                    dlg.setGeometry(DS_POPUP(0, top, 320, 70));                         \
                dlg.show();                                                             \
                if (dlg.exec(false) == QDialog::Accepted) {                             \
                    m_indexState = NSLD_THREAD_PAUSE;                                   \
                    if (NSLD_Search_StopIndex())                                        \
                        puts("complete index stop index fail");                         \
                    else                                                                \
                        puts("complete index stop index success");                      \
                } else                                                                  \
                    m_indexState = NSLD_THREAD_RUN;                                     \
                return;                                                                 \
            }                                                                           \
            int now = getIndexThreadState();                                            \
            if (now == NSLD_THREAD_RUN) {                                               \
                m_indexState = NSLD_THREAD_RUN;                                         \
                if (NSLD_Search_PauseIndex())                                           \
                    puts("not complete index pauseindex fail2");                        \
                else                                                                    \
                    puts("not complete index pauseindex success2");                     \
            } else if (now == NSLD_THREAD_NONE)                                         \
                m_indexState = NSLD_THREAD_PAUSE;                                       \
            else {                                                                      \
                m_indexState = NSLD_THREAD_RUN;                                         \
                puts("error index status");                                             \
            }                                                                           \
        } else {                                                                        \
            m_indexState = NSLD_THREAD_PAUSE;                                           \
            NSLD_Search_StopIndex();                                                    \
        }                                                                               \
        break;                                                                          \
    }                                                                                   \
    case NSLD_THREAD_RUN:                                                               \
        if (state == NSLD_THREAD_NONE)                                                  \
            m_indexState = NSLD_THREAD_PAUSE;                                           \
        else if (state == NSLD_THREAD_RUN) {                                            \
            if (NSLD_Search_PauseIndex())                                               \
                puts("not complete index pauseindex fail2");                            \
            else                                                                        \
                puts("not complete index pauseindex success2");                         \
        } else                                                                          \
            puts("not normal index status");                                            \
        break;                                                                          \
    case NSLD_THREAD_PAUSE:                                                             \
        if (state != NSLD_THREAD_NONE)                                                  \
            NSLD_Search_StopIndex();                                                    \
        break;                                                                          \
    default:                                                                            \
        printf("have no this state %d\n", m_indexState);                                \
        break;                                                                          \
    }

#define DS_RESUME_INDEX()                                                               \
    if (getIndexThreadState() == NSLD_THREAD_PAUSE) {                                   \
        int ret = NSLD_Search_ContinueIndex();                                          \
        if (ret)                                                                        \
            printf("NSLD_Search_ContinueIndex() ret is %d\n", ret);                     \
    } else if (getIndexThreadState() == NSLD_THREAD_NONE)                               \
        m_indexState = NSLD_THREAD_PAUSE;                                               \
    else {                                                                              \
        puts("error index status ");                                                    \
        NSLD_Search_StopIndex();                                                        \
        m_indexState = NSLD_THREAD_PAUSE;                                               \
    }

void DSMainWindow::viewType()
{
    puts("view type ");
    DS_HOLD_INDEX("still continue view?", 170)
    NSLD_Search_showCatalog(saveHistoryRecord, this);
    DS_RESUME_INDEX()
}

void DSMainWindow::startSearch()
{
    DS_HOLD_INDEX("still continue search?", 150)

    QString key = m_input->searchKey();
    bool valid = judgeStringValid(key);
    if (key.isEmpty()) {
        m_input->clearEdit();
        DSClueDlg dlg(this, 0, TRUE, WStyle_Customize, true);
        dlg.setText(tr("please input key again search"));
        dlg.setGeometry(geometry().x() + 10 + m_input->x(), geometry().y() + m_input->y() - 15, 192, 56);
        QTimer::singleShot(1500, &dlg, SLOT(accept()));
        dlg.exec(false);
        return;
    }
    if (valid) {
        for (int i = 0; i < m_input->count() && i != DS_MAX_KEYS; i++) {
            if (key == m_input->text(i)) {
                m_input->removeItem(i);
                break;
            }
        }
        if (m_input->count() >= DS_MAX_KEYS) {
            for (int i = DS_MAX_KEYS - 1; i < m_input->count(); i++)
                m_input->removeItem(i);
        }
        m_input->insertItem(key, 0);
        m_input->setCurrentItem(0);
        m_input->setEditText(key);
        QString type = QString::null;
        if (!m_small)
            m_types->getType(type);
        DSSearchResult result(type, key, this, 0, TRUE);
        result.exec(false);
        result.saveViewRecord();
        DS_RESUME_INDEX()
    }
}

void DSMainWindow::viewHistoryRecord()
{
    puts("viewhistory Record ");
    DSSearchResult result(this, 0, TRUE);
    result.exec(false);
    result.saveViewRecord();
}

void DSMainWindow::manageType()
{
    puts("manage type");
    NSLD_Search_showInterface(this);
    if (!m_small)
        m_types->setList();
}

void DSMainWindow::closeEvent(QCloseEvent *)
{
    saveHistoryKeys();
    if (NSLD_Search_StopIndex())
        puts("nsld_search_stopIndex fail");
    qApp->quit();
}

void DSMainWindow::keyPressEvent(QKeyEvent *e)
{
    if (!e)
        return;
    if (e->key() == Key_Escape) {
        puts("DSMainWindow::keyPressEvent Key_Escape");
        close();
    } else
        QWidget::keyPressEvent(e);
}
