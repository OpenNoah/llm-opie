// KPSMainWindow (see kpsmainwindow.h).

#include <qimage.h>
#include <qmessagebox.h>        // not needed; with it the compiler makes the same code as the vendor's
#include <qdatetime.h>
#include "kpsmainwindow.h"
#include "nk2chelpwindow.h"
#include "libs.h"
#include <qlistbox.h>
#include <qtextcodec.h>
#include <qpe/global.h>
#include "nk2skinbutton.h"
#include "myqiconviewitem.h"    // not needed; with it the compiler makes the same code as the vendor's
#include <unistd.h>
#include "nk2config.h"
#include <stdio.h>
#include "kpspublic.h"
#include "nk2lineedit.h"
#include <dlfcn.h>
#include <qlistview.h>          // not needed; with it the compiler makes the same code as the vendor's
#include "nk2messagebox.h"

void KPSMainWindow::resizeEvent(QResizeEvent *e)
{
    m_btnMenu->update();
    QDialog::resizeEvent(e);
#ifdef NOAH_HOST_RESIZE
    placeAll();
#endif
}

void KPSMainWindow::procViewByMenu()
{
    Global::hideInputMethod();
    waitThread();
    if (openTutorship()) {
        typedef void (*Tutorship)(const char *path, QWidget *parent);
        Tutorship f = (Tutorship)dlsym(tutorship_handle, "NK2_Tutorship");
        if (f)
            f(m_path.local8Bit(), this);
        else
            qDebug("load NK2_Tutorship from libtutorship.so failed: %s", dlerror());
    } else
        qDebug("load libtutorship.so failed: %s", dlerror());
}

void KPSMainWindow::hideLemmaList()
{
    if (m_list->isVisible()) {
        m_list->hide();
        m_input->setFocus();
        Global::showInputMethod();
    }
}

#define BTN_ERRVIEW  WindowDecorationInterface::ExtraA      // wrong answers
#define BTN_FAVORITE WindowDecorationInterface::ExtraB

static QRect s_inputRect(41, 52, 155, 20);
static QRect s_btnDownRect(196, 52, 20, 20);
static QRect s_listRect(40, 73, 177, 80);
static QPoint s_btnSearchPos(103, 76);
static QPoint s_btnMenuPos(220, 48);
static QPoint s_unusedPos(103, 115);
static QColor s_linkColor(Qt::blue);
static QString s_inputHint("Please Input KeyWord");
static QString s_keyKeywordList("KeywordList");

KPSMainWindow::KPSMainWindow(const QString &path, const QString &title, QWidget *parent, const char *name)
    : NMQDialog(parent, "kpsmainwindow", FALSE, WType_TopLevel | WStyle_Dialog, true), m_path(path)
{
    setCaption(title);
    initUI();
}

void KPSMainWindow::ButtonClicked(WindowDecorationInterface::Button button)
{
    switch (button) {
    case BTN_ERRVIEW:
        procErrViewClicked();
        break;
    case BTN_FAVORITE:
        procFavoriteClicked();
        break;
    default:
        break;
    }
}

QImage KPSMainWindow::GetButtonImage(WindowDecorationInterface::Button button, int state) const
{
    switch (button) {
    case BTN_ERRVIEW:
        if (state & 1 && state & 2)
            return QImage(kpsLoadPixmap(QString("ERRVIEW_CLK.png")));
        return QImage(kpsLoadPixmap(QString("ERRVIEW_NOR.png")));
    case BTN_FAVORITE:
        if (state & 1 && state & 2)
            return QImage(kpsLoadPixmap(QString("FAVORITE_CLK.png")));
        return QImage(kpsLoadPixmap(QString("FAVORITE_NOR.png")));
    default:
        return NMTitleButtonsInterface::GetButtonImage(button, state);
    }
}

void KPSMainWindow::lineEditKeyPressed(QKeyEvent *e)
{
    if (!e)
        return;
    if (e->key() == Key_Up || e->key() == Key_Down) {
        showLemmaList();
        m_list->setFocus();
    }
}

void KPSMainWindow::procListClicked()
{
    if (!m_list->text(m_list->currentItem()).isEmpty())
        m_input->setText(m_list->text(m_list->currentItem()));
    m_list->hide();
    m_input->setFocus();
}

void KPSMainWindow::slotInputBoxFocusIn()
{
    if (m_list->isVisible())
        Global::hideInputMethod();
}

#ifdef NOAH_HOST_RESIZE
// The page in the middle of a wider window; its stripes go on to the edges
static QPixmap pageBackground(int w, int h)
{
    QPixmap pix(kpsLoadPixmap(QString("background")));
    if (pix.isNull() || (w == pix.width() && h == pix.height()))
        return pix;
    const QImage from = pix.convertToImage().convertDepth(32);
    const int left = (w - from.width()) / 2;
    const int free[2] = { 36, from.width() - 222 };     // columns without the title and the input, left and right
    QImage to(w, h, 32);
    for (int y = 0; y < h; y++) {
        const QRgb *f = (const QRgb *)from.scanLine(QMIN(y, from.height() - 1));
        QRgb *t = (QRgb *)to.scanLine(y);
        for (int x = 0; x < w; x++) {
            const int i = x - left;
            const bool right = i >= from.width();
            if (i >= 0 && !right) {
                t[x] = f[i];
                continue;
            }
            const int n = free[right];
            int d = (right ? i - from.width() : -1 - i) % (2 * n);      // from the edge, there and back
            if (d >= n)
                d = 2 * n - 1 - d;
            t[x] = f[right ? from.width() - 1 - d : d];
        }
    }
    pix.convertFromImage(to);
    return pix;
}

void KPSMainWindow::placeAll()
{
    const int d = (width() - 320) / 2;
    setBackgroundPixmap(pageBackground(width(), height()));
    m_input->move(s_inputRect.x() + d, s_inputRect.y());
    m_btnDown->move(s_btnDownRect.x() + d, s_btnDownRect.y());
    m_list->move(s_listRect.x() + d, s_listRect.y());
    m_btnSearch->move(s_btnSearchPos.x() + d, s_btnSearchPos.y());
    m_btnMenu->move(s_btnMenuPos.x() + d, s_btnMenuPos.y());
}
#endif

void KPSMainWindow::initUI()
{
    readConfig();
    setBackgroundPixmap(kpsLoadPixmap(QString("background")));
    m_btnSearch = new NK2SkinButton(this, kpsLoadPixmap(QString("search_button")),
                                    kpsLoadPixmap(QString("search_button_clk")),
                                    kpsLoadPixmap(QString("search_button_gry")), QString(""));
    m_btnSearch->move(s_btnSearchPos);
    m_btnSearch->setDefault(true);
    connect(m_btnSearch, SIGNAL(clicked()), this, SLOT(procBtnSearchClicked()));
    m_btnMenu = new NK2SkinButton(this, QIconSet(), QTextCodec::codecForName("GBK")->toUnicode("按目录浏览"));
    m_btnMenu->setTextColor(s_linkColor);
    m_btnMenu->setTextUnderLine(true);
    m_btnMenu->move(s_btnMenuPos);
    connect(m_btnMenu, SIGNAL(clicked()), this, SLOT(procViewByMenu()));
    QFont f(font());
    f.setPointSize(16);
    m_unused2 = 0;
    m_input = new NK2LineEdit(this, 0);
    m_input->setFrame(false);
    m_input->setGeometry(s_inputRect);
    m_input->setMaxLength(128);
    f = m_input->font();
    f.setPointSize(16);
    m_input->setFont(f);
    m_input->setDefInputMethods(1567, 8);
    connect(m_input, SIGNAL(focusIn()), this, SLOT(slotInputBoxFocusIn()));
    connect(m_input, SIGNAL(doubleClicked()), this, SLOT(showLemmaList()));
    connect(m_input, SIGNAL(clicked()), this, SLOT(hideLemmaList()));
    connect(m_input, SIGNAL(keyPressed(QKeyEvent *)), this, SLOT(lineEditKeyPressed(QKeyEvent *)));
    m_btnDown = new NK2SkinButton(this, kpsLoadPixmap(QString("pulldown")),
                                  kpsLoadPixmap(QString("pulldown_clk")),
                                  kpsLoadPixmap(QString("pulldown_gry")), QString(""));
    m_btnDown->setGeometry(s_btnDownRect);
    connect(m_btnDown, SIGNAL(clicked()), this, SLOT(procBtnDownClicked()));
    m_list = new QListBox(this, 0, 0);
    m_list->setGeometry(s_listRect);
    m_list->hide();
    connect(m_list, SIGNAL(clicked(QListBoxItem *)), this, SLOT(procListClicked(void)));
    connect(m_list, SIGNAL(doubleClicked(QListBoxItem *)), this, SLOT(procListClicked(void)));
    connect(m_list, SIGNAL(returnPressed(QListBoxItem *)), this, SLOT(procListClicked(void)));
    for (uint i = 0; i < m_history.count(); i++)
        m_list->insertItem(m_history[i], -1);
    if (m_list->numRows() <= 0)
        m_btnDown->setEnabled(false);
    setFocusProxy(m_input);
    setFixedSize(320, 214);
#ifdef NOAH_HOST_RESIZE
    qvPage(this);
#endif
    SetCustomButtons(2);
}

bool KPSMainWindow::checkInput()
{
    QString text = m_input->text();
    text = text.stripWhiteSpace();
    if (text != m_input->text())
        m_input->setText(text);
    if (text.isEmpty()) {
        NK2MessageBox::setCloseTime(2000);
        NK2MessageBox::information(this, QString::null, tr("请输入关键词"));
        return false;
    }
    m_history.remove(text);
    uint count = m_history.count();
    if (count >= 10 && count--)
        m_history.remove(m_history[count]);
    m_history.prepend(text);
    m_list->clear();
    for (uint i = 0; i < count + 1; i++)
        m_list->insertItem(m_history[i], -1);
    m_btnDown->setEnabled(true);
    return true;
}

void KPSMainWindow::procErrViewClicked()
{
    waitThread();
    if (openQview()) {
        typedef void (*Review)(QWidget *parent);
        Review f = (Review)dlsym(qview_handle, "NK2_Review");
        if (f)
            f(this);
        else
            qDebug("load NK2_Review from libqview.so failed: %s", dlerror());
    } else
        qDebug("load libqview.so failed: %s", dlerror());
}

void KPSMainWindow::showLemmaList()
{
    if (m_list->count()) {
        if (m_list->isVisible()) {
            m_list->setFocus();
            return;
        }
        m_list->show();
        int index = 0;
        for (int i = 0; i < m_list->numRows(); i++) {
            if (m_list->text(i) == m_input->text()) {
                index = i;
                break;
            }
        }
        m_list->setCurrentItem(index);
        Global::hideInputMethod();
    }
}

void KPSMainWindow::readConfig()
{
    NK2Config cfg(KPS_SETTINGS_PATH + "sdzsdata.conf");
    QString value("");
    value = cfg.readEntry(s_keyKeywordList);
    m_history = QStringList::split(QChar('\t'), value);
}

void KPSMainWindow::procBtnSearchClicked()
{
    Global::hideInputMethod();
    hideLemmaList();
    if (!checkInput())
        return;
    waitThread();
    if (openTutorship()) {
        typedef void (*Search)(QString text, const char *path, QWidget *parent);
        Search f = (Search)dlsym(tutorship_handle, "NK2_KPSearch");
        if (f)
            f(m_input->text(), m_path.local8Bit(), this);
        else
            qDebug("load NK2_KPSearch from libtutorship.so failed: %s", dlerror());
    } else
        qDebug("load libtutorship.so failed: %s", dlerror());
}

void KPSMainWindow::procBtnDownClicked()
{
    showLemmaList();
}

void KPSMainWindow::procFavoriteClicked()
{
    waitThread();
    if (openQview()) {
        typedef void (*Favorite)(QWidget *parent);
        Favorite f = (Favorite)dlsym(qview_handle, "NK2_Favorite");
        if (f)
            f(this);
        else
            qDebug("load nk2_favorite from libqview.so failed: %s", dlerror());
    } else
        qDebug("load libqview.so failed: %s", dlerror());
}

int KPSMainWindow::GetButtonWidth(WindowDecorationInterface::Button button)
{
    switch (button) {
    case BTN_ERRVIEW:
    case BTN_FAVORITE:
        return NMTitleButtonsInterface::GetButtonWidth(button);
    default:
        return NMTitleButtonsInterface::GetButtonWidth(button);
    }
}

int KPSMainWindow::GetButtonIntervalWidth(WindowDecorationInterface::Button button)
{
    switch (button) {
    case BTN_ERRVIEW:
    case BTN_FAVORITE:
        return 2;
    default:
        return NMTitleButtonsInterface::GetButtonIntervalWidth(button);
    }
}

void KPSMainWindow::mousePressEvent(QMouseEvent *e)
{
    QWidget::mousePressEvent(e);
    hideLemmaList();
}

KPSMainWindow::~KPSMainWindow()
{
    saveConfig();
}

void KPSMainWindow::saveConfig()
{
    NK2Config cfg(KPS_SETTINGS_PATH + "sdzsdata.conf");
    QString list("");
    for (uint i = 0; i < m_history.count(); i++)
        list += m_history[i] + "\t";
    printf("config.writeEntry time is %s\n", QTime::currentTime().toString().latin1());
    cfg.writeEntry(s_keyKeywordList, list);
    cfg.write(QString::null);
    printf("config.writeEntry time is %s\n", QTime::currentTime().toString().latin1());
#ifndef NOAH_NO_SYNC
    sync();
#endif
}

QString KPSMainWindow::GetButtonTip(WindowDecorationInterface::Button button)
{
    switch (button) {
    case BTN_ERRVIEW:
        return tr("错题回顾");
    case BTN_FAVORITE:
        return tr("我的收藏夹");
    default:
        return NMTitleButtonsInterface::GetButtonTip(button);
    }
}

void KPSMainWindow::keyPressEvent(QKeyEvent *e)
{
    if (!e)
        return;
    switch (e->key()) {
    case Key_Escape:
        if (m_list->isVisible()) {
            hideLemmaList();
            return;
        }
        if (m_input->text() != "") {
            m_input->setText("");
            m_input->setFocus();
            return;
        }
        break;
    case Key_Return:
    case Key_Enter:
        if (!m_list->isVisible()) {
            procBtnSearchClicked();
            return;
        }
        break;
    }
    QDialog::keyPressEvent(e);
}

void KPSMainWindow::procHelp()
{
    NK2CHelpWindow::help(m_path.local8Bit(), this, "helpwindow");
}
