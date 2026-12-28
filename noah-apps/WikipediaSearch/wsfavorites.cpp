// WSFavorites (see wsfavorites.h).

#include "wsfavorites.h"
#include <qlistbox.h>
#include <qtimer.h>
#include <qpe/qpeapplication.h>
#include <unistd.h>
#include "nk2skinbutton.h"
#include "nk2messagebox.h"
#include "nk2inputdialog.h"
#include "wsfavcontent.h"
#include <qlistview.h>
#include <qiconview.h>

#define MAX_FAVORITES 12
#define MAX_LEMMAS 50

static QString s_defaultName("My Favorites");
static QString s_keyFavorite("FAVORITE");

WSFavorites *WSFavorites::s_pWindow = 0;

QString WSFavorites::getSelectName()
{
    return m_selectName;
}

void WSFavorites::procSelectionChanged()
{
    int index = m_list->currentItem();
    bool selected = index >= 0;
    if (selected)
        m_list->text(index);
    m_titleButtons[1]->setDisabled(!selected);
    m_titleButtons[2]->setDisabled(!selected);
}

void WSFavorites::procRename()
{
    int index = m_list->currentItem();
    if (index < 0)
        return;
    QString old = m_list->text(index);
    bool ok = false;
    NK2InputDialog::setPixmap(wsLoadPixmap(QString("bg_rename")));
    QString name = NK2InputDialog::getText(tr("Rename"), tr("Please enter favorite name:"), old,
                                           &ok, this);
    if (ok && !name.isEmpty())
        m_list->changeItem(name, index);
    QTimer::singleShot(200, this, SLOT(updateListBox(int)));
}

void WSFavorites::updateListBox(int)
{
    int index = m_list->currentItem();
    QString text = m_list->text(index);
    m_list->changeItem(text, index);
    m_list->update();
}

void WSFavorites::saveFavorites()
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
#ifndef NOAH_NO_SYNC     // host builds: no flush
    sync();
#endif
}

void WSFavorites::closeEvent(QCloseEvent *e)
{
    saveFavorites();
    NK2Window::closeEvent(e);
}

WSFavorites::~WSFavorites()
{
    if (m_content)
        m_content->close(false);
    saveFavorites();
    for (int i = 0; i < 3; i++) {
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

void WSFavorites::procDelete()
{
    int index = m_list->currentItem();
    if (index < 0)
        return;
    QString name = m_list->text(index);
    if (NK2MessageBox::query(QString(""), tr("Do you want to delete\nthis favorites?"), tr("Yes"),
                             tr("No"), this, 0)) {
        m_lemmas.remove(m_lemmas.at(index));
        m_list->removeItem(index);
        int sel = index ? index - 1 : 0;
        m_list->setSelected(sel, true);
        m_titleButtons[0]->setDisabled(false);
        saveFavorites();
    }
}

void WSFavorites::initTitleWidgets()
{
    static const char *tips[3] = { "new", "delete", "rename" };
    static const char *icons[3] = { "add", "delete", "rename" };
    for (int i = 0; i < 3; i++) {
        m_titleButtons[i] = new NK2SkinButton(customBar(),
                wsLoadPixmap(QString(icons[i])),
                wsLoadPixmap(QString(icons[i]) + "_clk"),
                wsLoadPixmap(QString(icons[i]) + "_gry"),
                tr(tips[i]));
        connect(m_titleButtons[i], SIGNAL(clicked()), this, SLOT(procTitleButtonClicked()));
    }
}

void WSFavorites::procNew()
{
    if (m_list->count() >= MAX_FAVORITES)
        return;
    bool ok = false;
    NK2InputDialog::setPixmap(wsLoadPixmap(QString("bg_new")));
    QString name = NK2InputDialog::getText(tr("New"), tr("Please enter favorite name:"),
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

void WSFavorites::procTitleButtonClicked()
{
    int i;
    for (i = 0; i < 3; i++) {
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
    }
}

// The selected favorite's entries.
void WSFavorites::setLemmaList(const QStringList &list)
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

void WSFavorites::loadFavorites()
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
        if (!name.isEmpty()) {
            m_list->insertItem(QString("%1").arg(name), -1);
            m_lemmas.append(value);
        }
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

void WSFavorites::initUI()
{
    m_selectName = "";
    m_content = 0;
    if (m_selectMode)
        setCaption(tr("Select Favorite Please"));
    else
        setCaption(tr("Favorites"));
    QPEApplication::setInputMethodHint(this, QPEApplication::AlwaysOff);
    initTitleWidgets();
    m_list = new QListBox(this, 0, 0);
#ifdef NOAH_HOST_RESIZE
    setCentralWidget(m_list);
#else
    m_list->setFixedSize(320, 214);
#endif
    connect(m_list, SIGNAL(selectionChanged()), this, SLOT(procSelectionChanged()));
    connect(m_list, SIGNAL(doubleClicked(QListBoxItem *)), this, SLOT(procListBoxClicked()));
    connect(m_list, SIGNAL(returnPressed(QListBoxItem *)), this, SLOT(procListBoxClicked()));
    connect(m_list, SIGNAL(clicked(QListBoxItem *)), this, SLOT(procListBoxClicked()));
    m_list->setSelectionMode(QListBox::Single);
    QFont font(m_list->font());
    font.setPointSize(16);
    m_list->setFont(font);
    m_config.load(WS_SETTINGS_PATH + WS_BOOKMARK_FILE);
    loadFavorites();
    showMaximized();
#ifndef NOAH_HOST_RESIZE
    setFixedSize(320, 214);
    setSizePolicy(QSizePolicy(QSizePolicy::Fixed, QSizePolicy::Fixed));
#endif
}

WSFavorites::WSFavorites(bool selectMode, QWidget *parent, const char *name)
    : NK2Window(parent, "favorite", 1, 0), m_selectMode(selectMode)
{
    initUI();
}

WSFavorites::WSFavorites(QWidget *parent, const char *name)
    : NK2Window(parent, "favorite", 1, 0), m_selectMode(false)
{
    initUI();
}

void WSFavorites::showWindow(QWidget *parent)
{
    if (s_pWindow) {
        delete s_pWindow;
        s_pWindow = 0;
    }
    s_pWindow = new WSFavorites(parent, 0);
    s_pWindow->exec(true);
    if (s_pWindow) {
        delete s_pWindow;
        s_pWindow = 0;
    }
}

void WSFavorites::procListBoxClicked()
{
    int index = m_list->currentItem();
    if (index < 0)
        return;
    QString name = m_list->text(index);
    if (m_selectMode) {
        m_selectName = name;
        close();
    } else {
        QStringList list = QStringList::split(QChar('\t'), m_lemmas[index]);
        m_content = new WSFavContent(list, this, 0);
        m_content->setCaption(name);
        m_content->exec(true);
        setLemmaList(m_content->getLemmaList());
        if (m_content) {
            delete m_content;
            m_content = 0;
        }
    }
}

void WSFavorites::refresh()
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

bool WSFavorites::addLemma(const QString &name, ulong offset)
{
    QString id = QString::number(offset);
    QString value;
    QString key;
    QStringList list;
    NK2Config *cfg;
    if (s_pWindow)
        cfg = &s_pWindow->m_config;
    else
        cfg = new NK2Config(WS_SETTINGS_PATH + WS_BOOKMARK_FILE);
    bool ok = true;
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
#ifndef NOAH_NO_SYNC     // host builds: no flush
            sync();
#endif
            if (s_pWindow)
                s_pWindow->refresh();
            break;
        }
    }
    if (!s_pWindow && cfg)
        delete cfg;
    return ok;
}

QString WSFavorites::selectName(QWidget *parent)
{
    if (s_pWindow) {
        if (s_pWindow->m_content)
            s_pWindow->setLemmaList(s_pWindow->m_content->getLemmaList());
        s_pWindow->saveFavorites();
    }
    WSFavorites *w = new WSFavorites(true, parent, 0);
    QString name("");
    w->exec(true);
    name = w->getSelectName();
    delete w;
    if (s_pWindow)
        s_pWindow->refresh();
    return name;
}
