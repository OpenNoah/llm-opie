// GDKFavorites (see gdkfavorites.h).

#include "gdkfavorites.h"
#include <qlistbox.h>
#include <qtimer.h>
#include <qpe/qpeapplication.h>
#include <qtextcodec.h>
#include "nk2skinbutton.h"
#include "nk2messagebox.h"
#include "nk2inputdialog.h"
#include "nk2waitdialog.h"
#include <qapplication.h>
#include "gdkfavcontent.h"
#ifdef NOAH_HOST_RESIZE
#include <qpe/noahpage.h>
#endif

#define MAX_FAVORITES 12
#define MAX_LEMMAS 50
#define TITLE_BUTTONS 5

static QString s_defaultName("我的收藏夹");
static QString s_keyFavorite("FAVORITE");
static QColor s_white(Qt::white);       // unused

static const char *const s_icons[TITLE_BUTTONS] = { "add", "delete", "rename", "clear", "up" };
static const char *const s_iconsClk[TITLE_BUTTONS] = { "add_clk", "delete_clk", "rename_clk", "clear_clk", "up_clk" };
static const char *const s_iconsGry[TITLE_BUTTONS] = { "add_gry", "delete_gry", "rename_gry", "clear_gry", "up_gry" };
static const char *const s_tips[TITLE_BUTTONS] = { "新建", "删除", "重命名", "清空", "返回" };

GDKFavorites *GDKFavorites::s_pWindow = 0;

QString GDKFavorites::getSelectName()
{
    return m_selectName;
}

void GDKFavorites::procSelectionChanged()
{
    int index = m_list->currentItem();
    bool selected = index >= 0;
    if (selected)
        m_list->text(index);
    m_titleButtons[1]->setDisabled(!selected);
    if (m_selectMode)
        m_titleButtons[2]->setDisabled(true);
    else
        m_titleButtons[2]->setDisabled(!selected);
    m_titleButtons[3]->setDisabled(!selected);
}

void GDKFavorites::procRename()
{
    int index = m_list->currentItem();
    if (index < 0)
        return;
    QString old = m_list->text(index);
    bool ok = false;
    NK2InputDialog::setPixmap(gdkLoadPixmap(QString("bg_rename")));
    QString name = NK2InputDialog::getText(tr("重命名"), tr("重命名为："), old,
                                           &ok, this);
    if (ok && !name.isEmpty())
        m_list->changeItem(name, index);
    QTimer::singleShot(200, this, SLOT(updateListBox(int)));
    saveFavorites();
}

void GDKFavorites::updateListBox(int)
{
    int index = m_list->currentItem();
    QString text = m_list->text(index);
    m_list->changeItem(text, index);
    m_list->update();
}

void GDKFavorites::saveFavorites()
{
    QString value;
    QString key;
    uint count = m_list->count();
    uint i;
    for (i = 0; i < count; i++) {
        key = QString("%1%2").arg(s_keyFavorite).arg(i);
        value = m_list->text(i);
        value.append(QString("\t")).append(m_lemmas[i]);
        m_config.writeEntry(key, value);
    }
    for (; i < MAX_FAVORITES; i++) {
        key = QString("%1%2").arg(s_keyFavorite).arg(i);
        m_config.removeEntry(key);
    }
    m_config.write(QString::null);
}

void GDKFavorites::closeEvent(QCloseEvent *e)
{
    saveFavorites();
    NK2Window::closeEvent(e);
}

GDKFavorites::~GDKFavorites()
{
    if (m_content)
        m_content->close(false);
    saveFavorites();
    for (int i = 0; i < TITLE_BUTTONS; i++) {
        if (m_titleButtons[i]) {
            delete m_titleButtons[i];
            m_titleButtons[i] = 0;
        }
    }
    if (m_list) {
        delete m_list;
        m_list = 0;
    }
}

void GDKFavorites::procClear()
{
    int index = m_list->currentItem();
    if (index < 0)
        return;
    if ( !NK2MessageBox::query(QString(""), tr("是否要全部删除？"), tr("是"), tr("否"), this, 0) )
        return;
    m_list->clear();
    m_lemmas.clear();
    m_titleButtons[0]->setDisabled(false);
    m_titleButtons[1]->setDisabled(true);
    m_titleButtons[2]->setDisabled(true);
    m_titleButtons[3]->setDisabled(true);
    saveFavorites();
}

void GDKFavorites::procDelete()
{
    int index = m_list->currentItem();
    if (index < 0)
        return;
    QString name = m_list->text(index);
    if (NK2MessageBox::query(QString(""), tr("是否要删除当前收藏夹？"), tr("是"),
                             tr("否"), this, 0)) {
        m_lemmas.remove(m_lemmas.at(index));
        m_list->removeItem(index);
        int sel = index ? index - 1 : 0;
        m_list->setSelected(sel, true);
        m_titleButtons[0]->setDisabled(false);
        saveFavorites();
    }
}

void GDKFavorites::initTitleWidgets()
{
    for (int i = 0; i < TITLE_BUTTONS; i++) {
        m_titleButtons[i] = new NK2SkinButton(customBar(),
                gdkLoadPixmap(QString(s_icons[i])),
                gdkLoadPixmap(QString(s_iconsClk[i])),
                gdkLoadPixmap(QString(s_iconsGry[i])),
                tr(s_tips[i]));
        connect(m_titleButtons[i], SIGNAL(clicked()), this, SLOT(procTitleButtonClicked()));
    }
    m_titleButtons[4]->setEnabled(false);
    if (m_selectMode)
        m_titleButtons[2]->setEnabled(false);
    else
        m_titleButtons[2]->setEnabled(true);
}

void GDKFavorites::procNew()
{
    if (m_list->count() >= MAX_FAVORITES)
        return;
    bool ok = false;
    NK2InputDialog::setPixmap(gdkLoadPixmap(QString("bg_new")));
    QString name = NK2InputDialog::getText(tr("新建"), tr("请输入收藏夹名："),
                                           QString::null, &ok, this);
    m_list->currentItem();
    if (ok && !name.isEmpty()) {
        ok = false;
        for (uint i = 0; i < m_list->count(); i++) {
            if (name == m_list->text(i)) {
                m_list->setSelected(i, true);
                ok = true;
                break;
            }
        }
        if (!ok) {
            m_list->insertItem(name, -1);
            int count = m_list->count();
            m_list->setSelected(count - 1, true);
            m_lemmas.append(QString(""));
            if (m_list->count() >= MAX_FAVORITES)
                m_titleButtons[0]->setDisabled(true);
        }
    }
    QTimer::singleShot(200, this, SLOT(updateListBox(int)));
}

void GDKFavorites::procTitleButtonClicked()
{
    int i;
    for (i = 0; i < TITLE_BUTTONS; i++) {
        if (sender() == m_titleButtons[i])
            break;
    }
    switch (i) {
    case 0:
        procNew();
        break;
    case 1:
        procDelete();
        break;
    case 2:
        procRename();
        break;
    case 3:
        procClear();
        break;
    }
}

// The selected favorite's entries.
void GDKFavorites::setLemmaList(const QStringList &list)
{
    int index = m_list->currentItem();
    if (index < 0)
        return;
    uint count = list.count();
    QString value("");
    for (uint i = 0; i < count; i++)
        value.append(list[i]).append(QString("\t"));
    m_lemmas[index] = value;
}

void GDKFavorites::loadFavorites()
{
    QString name;
    QString value;
    QString key;
    QStringList parts;
    m_list->clear();
    m_lemmas.clear();
    for (uint i = 0; i < MAX_FAVORITES; i++) {
        key = QString("%1%2").arg(s_keyFavorite).arg(i);
        name = m_config.readEntry(key);
        value = name;
        parts = QStringList::split(QChar('\t'), name);
        name = parts.first();
        value.remove(0, name.length() + 1);
        if ( name.isEmpty() )
            continue;
        m_list->insertItem(QString("%1").arg(name), -1);
        m_lemmas.append(value);
    }
    if (m_list->count() == 0) {
        QString text = tr(s_defaultName.latin1());
        m_list->insertItem(text, -1);
        m_lemmas.append(QString(""));
    }
    if (m_list->count() >= MAX_FAVORITES)
        m_titleButtons[0]->setDisabled(true);
    procSelectionChanged();
}

void GDKFavorites::initUI()
{
    m_selectName = "";
    m_content = 0;
    if (m_selectMode)
        setCaption(tr("请选择收藏夹"));
    else
        setCaption(tr("收藏夹"));
    setFixedSize(320, 214);
    QPEApplication::setInputMethodHint(this, QPEApplication::AlwaysOff);
    initTitleWidgets();
    m_list = new QListBox(this, 0, 0);
    m_list->setFixedSize(320, 214);
#ifdef NOAH_HOST_RESIZE
    m_page->add(m_list, 0, 0, NoahPage::End, NoahPage::End);
#endif
    connect(m_list, SIGNAL(selectionChanged()), this, SLOT(procSelectionChanged()));
    connect(m_list, SIGNAL(doubleClicked(QListBoxItem *)), this, SLOT(procListBoxClicked()));
    connect(m_list, SIGNAL(returnPressed(QListBoxItem *)), this, SLOT(procListBoxClicked()));
    connect(m_list, SIGNAL(clicked(QListBoxItem *)), this, SLOT(procListBoxClicked()));
    m_list->setSelectionMode(QListBox::Single);
    QFont font(m_list->font());
    font.setPointSize(16);
    m_list->setFont(font);
    m_config.load(GDK_SETTINGS_PATH + GDK_FAVORITE_FILE);
    loadFavorites();
}

GDKFavorites::GDKFavorites(bool selectMode, QWidget *parent, const char *name)
    : NK2Window(parent, "favorite", 1, 0), m_selectMode(selectMode)
{
    initUI();
}

GDKFavorites::GDKFavorites(QWidget *parent, const char *name)
    : NK2Window(parent, "favorite", 1, 0), m_selectMode(false)
{
    initUI();
}

void GDKFavorites::showWindow(QWidget *parent)
{
    if (s_pWindow) {
        delete s_pWindow;
        s_pWindow = 0;
    }
    s_pWindow = new GDKFavorites(parent, 0);
    s_pWindow->exec(true);
    if (s_pWindow) {
        delete s_pWindow;
        s_pWindow = 0;
    }
}

void GDKFavorites::procListBoxClicked()
{
    int index = m_list->currentItem();
    if (index < 0)
        return;
    QString name = m_list->text(index);
    if (m_selectMode) {
        m_selectName = name;
        close();
    } else {
        NK2WaitDialog *wait = new NK2WaitDialog(QString(""), this, "WaitDlg");
        wait->start();
        qApp->processEvents();
        QStringList list = QStringList::split(QChar('\t'), m_lemmas[index]);
        m_content = new GDKFavContent(list, this, 0);
        wait->stop();
        delete wait;
        m_content->setCaption(name);
        m_content->exec(true);
        setLemmaList(m_content->getLemmaList());
        if (m_content) {
            delete m_content;
            m_content = 0;
        }
    }
}

void GDKFavorites::refresh()
{
    m_config.reload();
    QString name = m_list->text(m_list->currentItem());
    loadFavorites();
    uint index = 0;
    bool found = false;
    for (uint i = 0; i < m_list->count(); i++) {
        if (name == m_list->text(i)) {
            m_list->setSelected(i, true);
            index = i;
            found = true;
            break;
        }
    }
    if (m_content) {
        if (found) {
            QStringList list = QStringList::split(QChar('\t'), m_lemmas[index]);
            m_content->refresh(list);
        } else
            m_content->close();
    }
}

bool GDKFavorites::addLemma(const QString &name, ulong offset, const tagDataPackInfo &info)
{
    QString id("");
    QString value;
    QString key;
    QStringList list;
    NK2Config *cfg;
    if (s_pWindow)
        cfg = &s_pWindow->m_config;
    else
        cfg = new NK2Config(GDK_SETTINGS_PATH + GDK_FAVORITE_FILE);
    bool ok = true;
    id = QTextCodec::codecForName("GBK")->toUnicode(info.name);
    id.append(QString("/")).append(QString::number(offset));
    for (uint i = 0; i < MAX_FAVORITES; i++) {
        key = QString("%1%2").arg(s_keyFavorite).arg(i);
        value = cfg->readEntry(key);
        list = QStringList::split(QChar('\t'), value);
        if (list.first() == name) {
            list.remove(list.begin());
            if (list.contains(id))
                break;
            if (list.count() >= MAX_LEMMAS) {
                ok = false;
                break;
            }
            if (value.right(1) != "\t")
                value += QString("\t");
            value += id;
            cfg->writeEntry(key, value);
            cfg->write(QString::null);
                    if (s_pWindow)
                s_pWindow->refresh();
            break;
        }
    }
    if (!s_pWindow && cfg)
        delete cfg;
    return ok;
}

QString GDKFavorites::selectName(QWidget *parent)
{
    if (s_pWindow) {
        if (s_pWindow->m_content)
            s_pWindow->setLemmaList(s_pWindow->m_content->getLemmaList());
        s_pWindow->saveFavorites();
    }
    GDKFavorites *w = new GDKFavorites(true, parent, 0);
    QString name("");
    w->exec(true);
    name = w->getSelectName();
    delete w;
    if (s_pWindow)
        s_pWindow->refresh();
    return name;
}
