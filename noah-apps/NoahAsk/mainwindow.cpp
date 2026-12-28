// MainWindow (see mainwindow.h).

#include "mainwindow.h"
#include <vector>
#include <qaccel.h>
#include <qcopchannel_qws.h>
#include <qdatastream.h>
#include <qlabel.h>
#include <qlayout.h>
#include <qmap.h>
#include <qpopupmenu.h>
#include <qregexp.h>
#include <qtextcodec.h>
#include <qpe/global.h>
#include <qpe/qpeapplication.h>
#include <stdio.h>
#include <string.h>
#include "advanced.h"
#include "arbitraryask.h"
#include "booknameask.h"
#include "ekqmsgwindow.h"
#include "ekqskinbutton.h"
#include "kpointask.h"
#include "libs.h"
#include "nk2chelpwindow.h"
#include "nk2examlistwindow.h"
#include "readzip.h"
#include "sqlitedecl.h"

/* Messages of the input method */
char COPCHANNELSTR[] = "QPE/IMEStatus";
char IMESHOWMSG[] = "imeShow(int)";
char IMEHIDEMSG[] = "imeHide()";

static QPoint s_helpPos(108, 140);

QString gs_eask_PackageSSL = QString::null;

#define BTN_TYPE     WindowDecorationInterface::ExtraA
#define BTN_PACKAGE  WindowDecorationInterface::ExtraB
#define BTN_FAVORITE WindowDecorationInterface::ExtraC
#define BTN_ERRVIEW  WindowDecorationInterface::ExtraD

MainWindow::MainWindow(QWidget *parent, char *name)
    : EKQDialog(parent, name, 0, true)
{
    m_ime = 0;
    m_mode = 0;
    m_channel = new QCopChannel(COPCHANNELSTR, this);
    if (QCopChannel::isRegistered(COPCHANNELSTR))
        printf("qcopchannel success\n");
    QPEApplication::setInputMethods(this, 1565);
    setFocusPolicy(StrongFocus);
    clearWFlags(WStyle_Minimize);
    QFont f(font());
    f.setPointSize(12);
    setFont(f);
    QPalette pal(palette());
    pal.setColor(QColorGroup::Background, colorGroup().background());
    setPalette(pal);
    setBackgroundPixmap(QPixmap(nk2_qembed_findData("easknew.png")));
    m_label = new QLabel(this);
    m_label->setFixedHeight(45);
    if (backgroundPixmap()) {
        m_label->setBackgroundOrigin(ParentOrigin);
        m_label->setBackgroundPixmap(*backgroundPixmap());
    }
    m_arbitrary = new ArbitraryAsk(this);
    m_arbitrary->setFixedHeight(85);
    setName("mainwindowarb");
    m_arbitrary->setHint(tr("please enter question key words !"));
    m_arbitrary->InitText(tr("please enter question key words !"));
    m_kpoint = 0;
    m_book = 0;
    m_layout = new QVBoxLayout(this);
    m_layout->addWidget(m_label);
#ifdef NOAH_HOST_RESIZE
    m_arbitrary->setFixedWidth(320);
    m_layout->addWidget(m_arbitrary, 0, AlignHCenter);
#else
    m_layout->addWidget(m_arbitrary);
#endif
    m_layout->addStretch(54);
    m_help = new EKQSkinButton(QTextCodec::codecForName("GBK")->toUnicode("--动画演示--"), this, QIconSet());
    f = m_help->font();
    f.setPointSize(16);
    m_help->setFont(f);
    m_help->setTextColor(red);
    m_help->setTextUnderLine(true);
    m_help->move(s_helpPos);
    connect(m_help, SIGNAL(clicked()), this, SLOT(help()));
    ChangeUI(Vague);
    connect(m_arbitrary, SIGNAL(StartAskSignal( bool, QString & )), this, SLOT(StartSearch( bool, QString & )));
    connect(m_arbitrary, SIGNAL(ErrViewClicked()), this, SLOT(ErrView()));
    connect(m_arbitrary, SIGNAL(SavePkgClicked()), this, SLOT(SavePkg()));
    connect(m_arbitrary, SIGNAL(PkgSelectClicked()), this, SLOT(KpStudy()));
    connect(m_arbitrary, SIGNAL(ExamClicked()), this, SLOT(Exam()));
    setFixedSize(320, 220);
    QAccel *accel = new QAccel(this);
    accel->connectItem(accel->insertItem(Key_Escape), this, SLOT(close()));
}

MainWindow::~MainWindow()
{
    if (m_channel) {
        delete m_channel;
        m_channel = 0;
    }
    if (m_book) {
        delete m_book;
        m_book = 0;
    }
    if (m_kpoint) {
        delete m_kpoint;
        m_kpoint = 0;
    }
    if (m_arbitrary) {
        delete m_arbitrary;
        m_arbitrary = 0;
    }
    if (m_layout) {
        delete m_layout;
        m_layout = 0;
    }
}

/* The window gets lower while the input method is shown */
void MainWindow::receive(const QCString &message, const QByteArray &data)
{
    QDataStream stream(data, IO_ReadOnly);
    printf(" MainWindow::receive const QCString is %s\n", message.data());
    if (strcmp(message.data(), IMESHOWMSG) == 0) {
        if (m_ime == 0) {
            int height;
            stream >> height;
            printf(" MainWindow::receive const QByteArray %d\n", height);
            resize(320, 214 - height);
            m_ime = 1;
        }
    } else if (strcmp(message.data(), IMEHIDEMSG) == 0) {
        m_ime = 1;
        resize(320, 214);
        m_ime = 0;
    }
}

bool MainWindow::event(QEvent *e)
{
    if (!e)
        return false;
    if (e->type() == QEvent::WindowDeactivate) {
        printf("MainWindow:: event is deactivate\n");
        m_ime = 0;
#ifndef NOAH_HOST_RESIZE         // no input method of the device's
        resize(320, 214);
#endif
        disconnect(m_channel, SIGNAL(received(const QCString &, const QByteArray &)), this,
                   SLOT(receive(const QCString &, const QByteArray &)));
    } else if (e->type() == QEvent::WindowActivate) {
        if (m_mode == Vague || m_mode == Precise)
            m_arbitrary->setFocus();
        else
#ifndef __mips__
            if (m_mode == KPoint)
#endif
            m_kpoint->setFocus();
        QByteArray data;
        QDataStream stream(data, IO_WriteOnly);
        stream << 20 << 20;
        QCopChannel::send("QPE/IME", "cursorPosChanged(int,int)", data);
        connect(m_channel, SIGNAL(received(const QCString &, const QByteArray &)), this,
                SLOT(receive(const QCString &, const QByteArray &)));
    } else if (e->type() == QEvent::FocusIn) {
        if (m_mode == Vague || m_mode == Precise)
            m_arbitrary->setFocus();
        else
#ifndef __mips__
            if (m_mode == KPoint)
#endif
            m_kpoint->setFocus();
    }
    return NMQWidget::event(e);
}

void MainWindow::resizeEvent(QResizeEvent *e)
{
    if (m_arbitrary->isVisible()) {
        if (e->size().height() <= m_label->height() + m_arbitrary->height())
            m_label->hide();
        else
            m_label->show();
    } else
        m_label->show();
    QWidget::resizeEvent(e);
#ifdef NOAH_HOST_RESIZE         // the page in the middle
    const QPixmap back = qvPageBackground(QPixmap(nk2_qembed_findData("easknew.png")), width(), height(), 20, 222);
    setBackgroundPixmap(back);
    m_label->setBackgroundPixmap(back);
    m_help->move(s_helpPos.x() + (width() - 320) / 2, s_helpPos.y());
#endif
}

void MainWindow::showEvent(QShowEvent *e)
{
    QWidget::showEvent(e);
}

void MainWindow::closeEvent(QCloseEvent *e)
{
    Global::hideInputMethod();
    EKQDialog::closeEvent(e);
}

void MainWindow::keyPressEvent(QKeyEvent *e)
{
    QWidget::keyPressEvent(e);
}

void MainWindow::ChangeUI(int mode)
{
    if (m_mode == mode)
        return;
    Global::hideInputMethod();
    m_mode = mode;
    if (m_book)
        m_book->hide();
    m_arbitrary->hide();
    if (m_kpoint)
        m_kpoint->hide();
    if (m_mode == Vague || m_mode == Precise) {
        SetCustomButtons(3);
        setName("mainwindowarb");
        QPEApplication::setInputMethods(this, 1565);
        if (m_mode == Vague) {
            setCaption(tr("vague ask"));
            if (m_arbitrary->getText() == tr("please enter question !") || m_arbitrary->getText() == "")
                m_arbitrary->InitText(tr("please enter question key words !"));
            m_arbitrary->setHint(tr("please enter question key words !"));
        } else {
            setCaption(tr("precise ask"));
            if (m_arbitrary->getText() == tr("please enter question key words !") || m_arbitrary->getText() == "")
                m_arbitrary->InitText(tr("please enter question !"));
            m_arbitrary->setHint(tr("please enter question !"));
        }
        m_arbitrary->selectAll();
        m_arbitrary->show();
        m_arbitrary->setFocus();
    } else if (m_mode == Book) {
        setName("mainwindowbook");
        m_label->show();
        SetCustomButtons(4);
        setCaption(tr("bookname ask"));
        if (!m_book) {
            m_book = new BooknameAsk(this);
            m_book->setFixedHeight(55);
#ifdef NOAH_HOST_RESIZE
            m_book->setFixedWidth(320);
            m_layout->insertWidget(1, m_book, 0, AlignHCenter);
#else
            m_layout->insertWidget(1, m_book);
#endif
            connect(m_book, SIGNAL(StartAskSignal( bool, QString & )), this, SLOT(StartSearch( bool, QString & )));
        }
        m_book->show();
        m_book->setFocus();
    } else if (m_mode == KPoint) {
        setName("mainwindowkp");
        m_label->show();
        SetCustomButtons(4);
        setCaption(tr("knowledge point ask"));
        if (!m_kpoint) {
            m_kpoint = new KPointAsk(this);
            m_kpoint->setFixedHeight(55);
#ifdef NOAH_HOST_RESIZE
            m_kpoint->setFixedWidth(320);
            m_layout->insertWidget(1, m_kpoint, 0, AlignHCenter);
#else
            m_layout->insertWidget(1, m_kpoint);
#endif
            connect(m_kpoint, SIGNAL(StartAskSignal( bool, QString & )), this, SLOT(StartSearch( bool, QString & )));
        }
        m_kpoint->show();
        m_kpoint->setFocus();
    }
}

void MainWindow::DisplayHelpText(int)
{
}

void MainWindow::backspace_clk()
{
    QApplication::sendEvent(focusWidget(), new QKeyEvent(QEvent::KeyPress, Key_Backspace, 0, 0));
}

void MainWindow::AdvancedSet()
{
    Global::hideInputMethod();
    Advanced *w = new Advanced(this, "advanced");
    w->setCaption(tr("advanced"));
    w->showMaximized();
    w->setActiveWindow();
    w->exec();
    delete w;
}

/* The packages to search in: the one of the command line or those chosen in the settings */
int MainWindow::GetSearchPkgList(QStringList *packages)
{
    if (gs_eask_PackageSSL != QString::null) {
        qDebug(gs_eask_PackageSSL.latin1());
        packages->append(gs_eask_PackageSSL);
        return 1;
    }
    int rows = 0;
    sqlite3 *db;
    if (sqlite3_open(PACKAGE_DB, &db) == 0) {
        char **table;
        int columns;
        if (sqlite3_get_table(db, "select name from package where state=1;", &table, &rows, &columns, 0) == 0) {
            for (int i = 0; i < rows; i++)
                packages->append(QString::fromUtf8(table[columns + columns * i]));
        }
        sqlite3_free_table(table);
        sqlite3_close(db);
    }
    return rows;
}

void MainWindow::StartSearch(bool ok, QString &text)
{
    static const char *const s_empty[] = {
        "key words is empty !", "question is empty !", "book name is empty !", "knowledge point is empty !"
    };
    text = text.stripWhiteSpace();
    if (ok) {
        QStringList *packages = new QStringList;
        if (GetSearchPkgList(packages) == 0) {
            EKQMsgWindow w(tr("no package"), 2000);
            w.exec();
            delete packages;
            return;
        }
        int option = m_mode;
        int level = 0;
        if (option == Vague) {
            text.replace(QRegExp("</*math>"), QString::null);
            text.replace(QRegExp("</*mrow>"), QString::null);
            text.replace(QRegExp("&nbsp;"), " ");
        } else if (option == KPoint) {
            level = m_kpoint->HardNum();
            if (level)
                level += '0';
            qDebug("level: %x", level);
            option = 0;
        }
        qDebug("option: %d", option);
        qDebug("keyStr: %s", text.local8Bit().data());
        for (QStringList::Iterator it = packages->begin(); it != packages->end(); ++it)
            qDebug("package: %s", (*it).local8Bit().data());
        waitThread();
        if (openQview()) {
            typedef void (*Search)(QStringList *packages, QString &text, int option, int level, QWidget *parent);
            Search f = (Search)dlsym(qview_handle, "NK2_Search");
            if (f)
                f(packages, text, option, level, this);
            else
                qDebug("load NK2_Search from libqview.so failed: %s", dlerror());
        } else
            qDebug("load libqview.so failed: %s", dlerror());
        delete packages;
    } else {
        EKQMsgWindow w(tr(s_empty[m_mode - 1]), 2000);
        w.exec();
    }
}

typedef void (*ShowList)(QWidget *parent);

void MainWindow::ErrView()
{
    waitThread();
    if (openQview()) {
        ShowList f = (ShowList)dlsym(qview_handle, "NK2_Review");
        if (f)
            f(this);
        else
            qDebug("load NK2_Review from libqview.so failed: %s", dlerror());
    } else
        qDebug("load libqview.so failed: %s", dlerror());
}

void MainWindow::SavePkg()
{
    waitThread();
    if (openQview()) {
        ShowList f = (ShowList)dlsym(qview_handle, "NK2_Favorite");
        if (f)
            f(this);
        else
            qDebug("load nk2_favorite from libqview.so failed: %s", dlerror());
    } else
        qDebug("load libqview.so failed: %s", dlerror());
}

void MainWindow::KpStudy()
{
    Global::hideInputMethod();
    QStringList packages;
    packages.clear();
    if (GetSearchPkgList(&packages) == 0) {
        EKQMsgWindow w(tr("no package"), 2000);
        w.exec();
        return;
    }
    waitThread();
    if (openTutorship()) {
        typedef void (*Tutorship)(const char *path, QWidget *parent);
        Tutorship f = (Tutorship)dlsym(tutorship_handle, "NK2_Tutorship");
        if (f)
            f(packages.first().local8Bit(), this);
        else
            qDebug("load NK2_Tutorship from libtutorship.so failed: %s", dlerror());
    } else
        qDebug("load libtutorship.so failed: %s", dlerror());
}

void MainWindow::Exam()
{
    Global::hideInputMethod();
    waitThread();
    if (!openQview()) {
        EKQMsgWindow w(tr("加载引擎失败"), 2000, this);
        w.exec();
        return;
    }
    QStringList packages;
    packages.clear();
    if (GetSearchPkgList(&packages)) {
        std::vector<tagFolderItem> folders;
        CReadZip zip(packages.first().local8Bit());
        if (zip.init()) {
            int error = zip.getFolderList("/exam/", &folders);
            if (error) {
                if (error == 4) {
                    EKQMsgWindow w(tr("no exam in this package"), 2000);
                    w.exec();
                    return;
                } else {
                    EKQMsgWindow w(tr("get list failed\n"), 2000);
                    w.exec();
                    return;
                }
            } else {
                NK2_ExamListWindow w(packages.first().local8Bit(), &folders, this, "examlistwindow");
                w.showMaximized();
                w.setActiveWindow();
                w.exec();
            }
        } else {
            EKQMsgWindow w(tr("open package failed"), 2000);
            w.exec();
            return;
        }
    } else {
        EKQMsgWindow w(tr("no package"), 2000);
        w.exec();
        return;
    }
}

void MainWindow::help()
{
    Global::hideInputMethod();
    QStringList packages;
    packages.clear();
    if (GetSearchPkgList(&packages) == 0) {
        EKQMsgWindow w(tr("no package"), 2000);
        w.exec();
        return;
    }
    NK2CHelpWindow::help(packages.first().local8Bit(), this, "helpwindow");
}

QImage MainWindow::GetButtonImage(WindowDecorationInterface::Button button, int state) const
{
    switch (button) {
    case BTN_TYPE:
        if (state & 1 && state & 2)
            return QImage(nk2_qembed_findData("search_clk.png"));
        return QImage(nk2_qembed_findData("search.png"));
    case BTN_PACKAGE:
        if (state & 1 && state & 2)
            return QImage(nk2_qembed_findData("pkgsel_clk_sml.png"));
        return QImage(nk2_qembed_findData("pkgsel.png"));
    case BTN_FAVORITE:
        if (m_mode == Vague || m_mode == Precise) {
            if (state & 1 && state & 2)
                return QImage(nk2_qembed_findData("DELETEALL_CLK.png"));
            return QImage(nk2_qembed_findData("DELETEALL_NOR.png"));
        }
        if (state & 1 && state & 2)
            return QImage(nk2_qembed_findData("favorite_clk_sml.png"));
        return QImage(nk2_qembed_findData("favorite.png"));
    case BTN_ERRVIEW:
        if (state & 1 && state & 2)
            return QImage(nk2_qembed_findData("errview_clk_sml.png"));
        return QImage(nk2_qembed_findData("errview.png"));
    default:
        return NMTitleButtonsInterface::GetButtonImage(button, state);
    }
}

void MainWindow::ButtonClicked(WindowDecorationInterface::Button button)
{
    switch (button) {
    case BTN_TYPE: {
        QPopupMenu *menu = new QPopupMenu(this);
        menu->insertItem(tr("vague ask"), Vague);
        menu->insertItem(tr("precise ask"), Precise);
        menu->insertItem(tr("knowledge point ask"), KPoint);
        menu->setCheckable(true);
        connect(menu, SIGNAL(activated( int )), this, SLOT(ChangeUI( int )));
        menu->setItemChecked(m_mode, true);
#ifdef NOAH_HOST_RESIZE
        menu->exec(mapToGlobal(QPoint(width(), 0)));        // Qt keeps it inside the window
#else
        menu->exec(QPoint(320 - menu->width(), 26));
#endif
        delete menu;
        break;
    }
    case BTN_PACKAGE:
        AdvancedSet();
        break;
    case BTN_FAVORITE:
        if (m_mode == Vague || m_mode == Precise) {
            if (m_arbitrary)
                m_arbitrary->clear();
        } else
            SavePkg();
        break;
    case BTN_ERRVIEW:
        ErrView();
        break;
    default:
        break;
    }
}

int MainWindow::GetButtonWidth(WindowDecorationInterface::Button button)
{
    switch (button) {
    case BTN_TYPE:
    case BTN_PACKAGE:
    case BTN_FAVORITE:
    case BTN_ERRVIEW:
        return NMTitleButtonsInterface::GetButtonWidth(button);
    default:
        return NMTitleButtonsInterface::GetButtonWidth(button);
    }
}

int MainWindow::GetButtonIntervalWidth(WindowDecorationInterface::Button button)
{
    switch (button) {
    case BTN_TYPE:
    case BTN_PACKAGE:
    case BTN_FAVORITE:
    case BTN_ERRVIEW:
        return 2;
    default:
        return NMTitleButtonsInterface::GetButtonIntervalWidth(button);
    }
}

QString MainWindow::GetButtonTip(WindowDecorationInterface::Button button)
{
    switch (button) {
    case BTN_TYPE:
        return tr("type");
    case BTN_PACKAGE:
        return tr("pkg select");
    case BTN_FAVORITE:
        if (m_mode == Vague || m_mode == Precise)
            return tr("clear");
        return tr("favorite");
    case BTN_ERRVIEW:
        return tr("err view");
    default:
        return NMTitleButtonsInterface::GetButtonTip(button);
    }
}
