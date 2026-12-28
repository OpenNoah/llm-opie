#include <qpe/global.h>         // not needed; with it the compiler makes the same code as the vendor's
#include <qfile.h>
#include "psreader.h"
#include "nk2searchfiledialog.h"
#include <qfontmetrics.h>
#include "pstbrowser.h"
#include <qdir.h>               // not needed; with it the compiler makes the same code as the vendor's
#include <qstringlist.h>
#include <qtimer.h>
#include <qtextcodec.h>
#include "nk2skinbutton.h"
#include "programsalon.h"
#include "nk2messagebox.h"
#include "pstselector.h"
#include <qapplication.h>
#include <qregexp.h>
#include "nmqiconviewitem.h"

static QString s_configName = "pstdata.conf";

class PSTIconViewItem : public NMQIconViewItem
{
public:
    PSTIconViewItem(PSTReader *reader, QIconView *view)
        : NMQIconViewItem(view)
    {
        m_reader = reader;
        if (reader->isValid() == 0) {
            setText(m_reader->name());
            if (m_reader->m_icon.isNull())
                setPixmap(psLoadPixmap("folder"));
            else
                setPixmap(m_reader->m_icon);
            m_reader->umount();
            losetupLoop();
        }
    }
    ~PSTIconViewItem()
    {
        if (m_reader) {
            delete m_reader;
            m_reader = 0;
        }
    }

    PSTReader *reader() { return m_reader; }

private:
    PSTReader *m_reader;
};
void PSTSelector::procIconViewItemClicked(QIconViewItem *item)
{
    qDebug("procIconViewItemClicked()");
    if (!item)
        return;
    QString path = ((PSTIconViewItem *)item)->reader()->fileName();
    QFile f(path);
    if (!f.exists()) {
        path.replace(QRegExp("/mnt/UsrDisk"), tr("本地磁盘:"));
        path.replace(QRegExp("/mnt/mmc"), tr("存储卡:"));
        path.replace(QRegExp("/"), "\\");
        NK2MessageBox::setCloseTime(4000);
        NK2MessageBox::warning(this, "", tr("“") + path + tr("”文件不存在"));
        NK2MessageBox::setCloseTime(2000);
        m_flag = true;
        accept();
    } else {
        ((PSTIconViewItem *)item)->reader()->mount();
        if (!m_browser)
            m_browser = new PSTBrowser(((PSTIconViewItem *)item)->reader(), this, "vlfilebrowser");
        showFileBrowser();
    }
}

void PSTSelector::procLoadPkg()
{
    loadPkgFromConfig();
    if (m_view->count() == 0) {
        procSearchPkg();
    } else {
        m_view->setCurrentItem(m_view->firstItem());
        m_view->verticalScrollBar()->setValue(0);
    }
}

void PSTSelector::procSearchPkg()
{
    qDebug("[%s:%d]%s", "pstselector.cpp", 170, __FUNCTION__);
    m_view->clear();
    QString value = m_config.readEntry("PACK_NUM");
    bool ok = TRUE;
    uint num = value.toUInt(&ok);
    QString key("");
    if (ok) {
        for (uint i = 0; i < num; i++) {
            key = QString("PACK%1").arg((ulong)i);
            m_config.removeEntry(key);
        }
        m_config.removeEntry("PACK_NUM");
    }
    m_config.write(QString::null);

    NK2SearchFileDialog *dlg = new NK2SearchFileDialog(this);
    connect(dlg, SIGNAL(oneFileHaveFound(const QString &)), this, SLOT(addOnePackage(const QString &)));
    QStringList paths;
    static const char mmc[] = "/mnt/mmc";
    static const char usrDisk[] = "/mnt/UsrDisk";
    paths.append(mmc);
    paths.append(usrDisk);
    dlg->start(paths, gs_pstExt);
    dlg->exec();
    delete dlg;
    if (m_view->count() == 0) {
        QString text = tr("没有发现数据包,请登录以下网站下载\nwww.noahedu.com");
        NK2MessageBox::setCloseTime(5000);
        NK2MessageBox::information(this, QString::null, text);
        NK2MessageBox::setCloseTime(2000);
        close();
    } else {
        m_view->setCurrentItem(m_view->firstItem());
        m_view->verticalScrollBar()->setValue(0);
    }
}

void PSTSelector::loadPkgFromConfig()
{
    m_view->clear();
    QString value = m_config.readEntry("PACK_NUM");
    bool ok = TRUE;
    int num = value.toInt(&ok);
    QString key("");
    if (ok && num > 0) {
        for (int i = 0; i < num; i++) {
            key = QString("PACK%1").arg((long)i);
            value = m_config.readEntry(key);
            if (!value.isEmpty())
                addPackageToView(value);
        }
    }
}

void PSTSelector::addOnePackage(const QString &path)
{
    if (!addPackageToView(path))
        return;
    int count = m_view->count();
    QString key = QString("PACK%1").arg((ulong)(count - 1));
    m_config.writeEntry(key, path);
    m_config.writeEntry("PACK_NUM", QString("%1").arg((ulong)count));
    m_config.write(QString::null);
}

int PSTSelector::addPackageToView(const QString &path)
{
    PSTReader *reader = new PSTReader(path);
    if (reader->isValid() != 0) {
        delete reader;
        return 0;
    }
    PSTIconViewItem *item = new PSTIconViewItem(reader, m_view);
    m_view->ensureItemVisible(item);
    return 1;
}

PSTSelector::PSTSelector(QWidget *parent, const char *name)
    : NK2Dialog(parent, name, 1, true, 0)
{
    initUI();
}

void PSTSelector::initUI()
{
    m_browser = 0;
    m_flag = false;
    setCaption(tr("语言教室"));
#ifdef NOAH_HOST_RESIZE
    resize(320, 214);
#else
    setFixedSize(320, 240);
#endif
    initTitleWidgets();
    m_config.load(CONFIG_PATH + s_configName);
    m_view = new QIconView(this);
    m_view->move(0, 0);
#ifdef NOAH_HOST_RESIZE
    m_view->resize(320, 214);
#else
    m_view->setFixedSize(320, 214);
#endif
    initIconView();
}

void PSTSelector::initTitleWidgets()
{
    static const char *names[] = { "fresh" };
    static const char *texts[] = { "刷新" };
    QString normal, clicked, gray;
    for (int i = 0; i < 1; i++) {
        normal = clicked = gray = names[i];
        if (!normal.isEmpty()) {
            clicked += QString("_clk");
            gray += QString("_gry");
        }
        m_button[i] = new NK2SkinButton(customBar(), psLoadPixmap(normal), psLoadPixmap(clicked),
                                        psLoadPixmap(gray), tr(texts[i]));
        connect(m_button[i], SIGNAL(clicked()), this, SLOT(procTitleButtonClicked()));
    }
}

void PSTSelector::initIconView()
{
    setFocusProxy(m_view);
    m_view->setFrameStyle(QFrame::NoFrame);
    m_view->setShowToolTips(FALSE);
    m_view->setUpdatesEnabled(TRUE);
    m_view->setItemsMovable(FALSE);
    m_view->setAutoArrange(TRUE);
    m_view->setSelectionMode(QIconView::NoSelection);
    m_view->setMargin(0);
    m_view->setSpacing(8);
    m_view->setSorting(TRUE, TRUE);
    m_view->setWordWrapIconText(TRUE);
    QFontMetrics fm(m_view->font());
    int w = fm.width(QTextCodec::codecForName("GBK")->toUnicode("国"));
    m_view->setMaxItemWidth(w * 5);
    connect(m_view, SIGNAL(clicked(QIconViewItem *)), this, SLOT(procIconViewItemClicked(QIconViewItem *)));
    connect(m_view, SIGNAL(returnPressed(QIconViewItem *)), this, SLOT(procIconViewItemClicked(QIconViewItem *)));
}

PSTSelector::~PSTSelector()
{
    losetupLoop();
}

void PSTSelector::procTitleButtonClicked()
{
    qDebug("%s", __FUNCTION__);
    typedef void (PSTSelector::*FUNC)();
    static FUNC funcs[] = { &PSTSelector::procSearchPkg };
    for (int i = 0; i < 1; i++) {
        if (sender() == m_button[i]) {
            (this->*funcs[i])();
            break;
        }
    }
}

void PSTSelector::nothing()
{
}

void PSTSelector::showFileBrowser()
{
    if (m_browser->exec(true) != 1) {
        accept();
        if (m_browser) {
            delete m_browser;
            m_browser = 0;
        }
    } else {
        if (m_browser) {
            delete m_browser;
            m_browser = 0;
        }
    }
    losetupLoop();
}

void PSTSelector::showEvent(QShowEvent *e)
{
    if (m_view->count() == 0)
        QTimer::singleShot(50, this, SLOT(procLoadPkg()));
    QWidget::showEvent(e);
}
