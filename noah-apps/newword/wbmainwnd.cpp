/*
 * wbmainwnd.cpp: WBMainWnd (see wbmainwnd.h).
 *
 * Reconstructed from the vendor binary.
 */
#include <stdlib.h>
#include <string.h>
#include <qmessagebox.h>
#include <qtextcodec.h>
#include <qpixmap.h>
#include <qimage.h>
#include <qevent.h>
#include <qpe/qpeapplication.h>
#include "wbmainwnd.h"
#include "mylistbox.h"
#include "wbaddwnd.h"
#include "wbwordlistwnd.h"
#include "wbglobal.h"
#include "nmcommonwidget.h"
#ifdef NOAH_HOST_RESIZE
#include <qpe/noahpage.h>
#endif

int iMark;
int id;
char buffer[WB_NAME_LEN];
char nameBuffer[WB_NAME_LEN];

/* The selected group. */
static int s_current;

#ifdef NOAH_HOST_PORT
bool wbIsDefault(const char *def, const char *name)
{
    const uint n = strlen(def);
    if (n == 0 || strncmp(def, name, n) != 0)
        return FALSE;
    const QString mark = GBK_CODEC->toUnicode(name + n);
    return mark.isEmpty() || mark == WBMainWnd::tr("(Default)") || mark == WBAddWnd::tr("(默认)");
}
#endif

/* Draw the title bar again (its buttons depend on the selected group). */
#define REPAINT_TITLE() \
    QApplication::postEvent(topData()->qwsManager, new QPaintEvent(QRect(0, -24, width(), 24), FALSE))

QImage WBMainWnd::GetButtonImage(WindowDecorationInterface::Button button, int state) const
{
    QString s;
    bool pressed = (state & QWSButton::MouseOver) && (state & QWSButton::Clicked);
    char def[WB_NAME_LEN] = { 0 };
    char name[WB_NAME_LEN] = { 0 };
    strcpy(name, GBK_CODEC->fromUnicode(m_list->text(m_list->currentItem())));
    bool isDefault = FALSE;
    if (WBGetDefaultGroup(language, def, sizeof(def)) != WB_NODEFAULT)
        isDefault = wbIsDefault(def, name);
    s_current = m_list->currentItem();
    if (pressed) {
        switch (button) {
        case WindowDecorationInterface::ExtraA:
            if (isDefault)
                s += "/pics/np1000/dict/dui_wb_canceldefault_clk.png";
            else
                s += "/pics/np1000/dict/dui_wb_canceldefault_gry.png";
            break;
        case WindowDecorationInterface::ExtraB:
            if (isDefault)
                s += "/pics/np1000/dict/dui_wb_setdefault_gry.png";
            else
                s += "/pics/np1000/dict/dui_wb_setdefault_clk.png";
            break;
        case WindowDecorationInterface::ExtraC:
            if (s_current != 0)
                s += "/pics/np1000/dict/delete_clk.png";
            else
                s += "/pics/np1000/dict/delete_gry.png";
            break;
        case WindowDecorationInterface::ExtraD:
            if (s_current != 0)
                s += "/pics/np1000/dict/edit_clk.png";
            else
                s += "/pics/np1000/dict/edit_gry.png";
            break;
        case WindowDecorationInterface::ExtraE:
            s += "/pics/np1000/dict/add_clk.png";
            break;
        }
    } else {
        switch (button) {
        case WindowDecorationInterface::ExtraA:
            if (isDefault)
                s += "/pics/np1000/dict/dui_wb_canceldefault.png";
            else
                s += "/pics/np1000/dict/dui_wb_canceldefault_gry.png";
            break;
        case WindowDecorationInterface::ExtraB:
            if (isDefault)
                s += "/pics/np1000/dict/dui_wb_setdefault_gry.png";
            else
                s += "/pics/np1000/dict/dui_wb_setdefault.png";
            break;
        case WindowDecorationInterface::ExtraC:
            if (s_current != 0)
                s += "/pics/np1000/dict/delete.png";
            else
                s += "/pics/np1000/dict/delete_gry.png";
            break;
        case WindowDecorationInterface::ExtraD:
            if (s_current != 0)
                s += "/pics/np1000/dict/edit.png";
            else
                s += "/pics/np1000/dict/edit_gry.png";
            break;
        case WindowDecorationInterface::ExtraE:
            s += "/pics/np1000/dict/add.png";
            break;
        }
    }
    return QImage(Dict_qembed_findData(s.ascii()));
}

/* Accel events; Up and Down go to the list by hand, Enter opens the group. */
bool WBMainWnd::event(QEvent *e)
{
    if (e->type() == QEvent::Accel) {
                switch (((QKeyEvent *)e)->key()) {
        case Key_Escape:
            close();
            break;
        case Key_PageDown:
        case Key_F10:
        {
            QKeyEvent *ke = new QKeyEvent(QEvent::KeyPress, Key_PageDown, ((QKeyEvent *)e)->ascii(), ((QKeyEvent *)e)->state());
            QApplication::postEvent(m_list, ke);
            return TRUE;
        }
        case Key_PageUp:
        case Key_F9:
        {
            QKeyEvent *ke = new QKeyEvent(QEvent::KeyPress, Key_PageUp, ((QKeyEvent *)e)->ascii(), ((QKeyEvent *)e)->state());
            QApplication::postEvent(m_list, ke);
            return TRUE;
        }
        case Key_Down:
            s_current = m_list->currentItem();
            if (s_current < (int)m_list->count() - 1)
                m_list->setSelected(++s_current, TRUE);
            break;
        case Key_Up:
            s_current = m_list->currentItem();
            if (m_list->count() != 0 && s_current != 0)
                m_list->setSelected(--s_current, TRUE);
            break;
        case Key_Enter: {
            unsigned short total = 0;
            char def[WB_NAME_LEN] = { 0 };
            memset(nameBuffer, 0, sizeof(nameBuffer));
            strcpy(nameBuffer, GBK_CODEC->fromUnicode(m_list->text(m_list->currentItem())));
            if (WBGetDefaultGroup(language, def, sizeof(def)) != WB_NODEFAULT) {
                if (wbIsDefault(def, nameBuffer)) {
                    memset(nameBuffer, 0, sizeof(nameBuffer));
                    memcpy(nameBuffer, def, sizeof(def));
                }
            }
            WBGetTotalNumOfGroup(language, nameBuffer, &total);
            if (total != 0) {
                WBWordListWnd *w = new WBWordListWnd(this, "WordList");
                w->initWordList(nameBuffer);
                w->show();
            } else {
                QMessageBox::information(0, "", QObject::tr("请先添加生词"));
            }
            s_current = m_list->currentItem();
            break;
        }
        }
    }
    return NMQWidget::event(e);
}

QString WBMainWnd::GetButtonTip(WindowDecorationInterface::Button button)
{
    QString s = "";
    switch (button) {
    case WindowDecorationInterface::ExtraA:
        s = tr("取消默认");
        break;
    case WindowDecorationInterface::ExtraB:
        s = tr("设置默认");
        break;
    case WindowDecorationInterface::ExtraC:
        s = tr("删除");
        break;
    case WindowDecorationInterface::ExtraD:
        s = tr("修改");
        break;
    case WindowDecorationInterface::ExtraE:
        s = tr("添加");
        break;
    default:
        s = NMTitleButtonsInterface::GetButtonTip(button);
        break;
    }
    return s;
}

WBMainWnd::WBMainWnd(QWidget *parent, const char *name, WFlags f, bool hasTaskBar)
    : NMQWidget(parent, name, f, hasTaskBar), m_groups(0)
{
    setCaption(tr("wordbook"));
    clearWFlags(WStyle_Minimize);
    qt_vendor_reserved = TRUE;
    setBackgroundPixmap(QPixmap(Dict_qembed_findData(Dict_qembed_findData("/pics/np1000/dict/NP_WORDBOOK_BG.png").latin1())));
    m_list = new MyListBox(this);
    m_list->setFocus();
    m_list->setHScrollBarMode(QScrollView::Auto);
    m_list->setGeometry(0, 0, 320, 216);
    connect(m_list, SIGNAL(clicked(QListBoxItem *)), this, SLOT(procTitleListClicked(QListBoxItem *)));
    connect(m_list, SIGNAL(selectionChanged()), this, SLOT(procselectionChanged()));
    SetCustomButtons(5);
    initTitleList();
#ifdef NOAH_HOST_RESIZE
    NoahPage *p = new NoahPage(this);
    p->add(m_list, 0, 0, NoahPage::End, NoahPage::End + 2);
    noahShowPage(this);
#else
    showMaximized();
#endif
}

void WBMainWnd::ButtonClicked(WindowDecorationInterface::Button button)
{
    switch (button) {
    case WindowDecorationInterface::ExtraA:
        cancelButtonClicked();
        break;
    case WindowDecorationInterface::ExtraB:
        defaultButtonClicked();
        break;
    case WindowDecorationInterface::ExtraC:
        deleteButtonClicked();
        break;
    case WindowDecorationInterface::ExtraD:
        changeButtonClicked();
        break;
    case WindowDecorationInterface::ExtraE:
        addButtonClicked();
        break;
    }
    REPAINT_TITLE();
}

/* The first group cannot be deleted. */
void WBMainWnd::deleteButtonClicked()
{
    char name[WB_NAME_LEN] = { 0 };
    char def[WB_NAME_LEN] = { 0 };
    strcpy(name, GBK_CODEC->fromUnicode(m_list->text(m_list->currentItem())));
    if (m_list->currentItem() != 0) {
        if (QMessageBox::information(this, tr("删除"), tr("删除此生词组?"), 3, 4) == 3) {
            if (WBGetDefaultGroup(language, def, sizeof(def)) != WB_NODEFAULT) {
                if (wbIsDefault(def, name)) {
                    WBDefaultGroupCacel(language);
                    memcpy(name, def, sizeof(def));
                }
            }
            if (WBDeleteAGroup(language, name) == WB_OK) {
                m_list->clear();
                initTitleList();
            }
        }
    }
}

void WBMainWnd::defaultButtonClicked()
{
    char name[WB_NAME_LEN] = { 0 };
    strcpy(name, GBK_CODEC->fromUnicode(m_list->text(m_list->currentItem())));
    int cur = m_list->currentItem();
    if (WBSetDefaultGroup(language, name) == WB_OK) {
        m_list->clear();
        initTitleList();
        m_list->setSelected(cur, TRUE);
    }
}

void WBMainWnd::cancelButtonClicked()
{
    int cur = m_list->currentItem();
    char def[WB_NAME_LEN] = { 0 };
    WBGetDefaultGroup(language, def, sizeof(def));
    if (wbIsDefault(def, GBK_CODEC->fromUnicode(m_list->text(m_list->currentItem())))) {
        if (WBDefaultGroupCacel(language) == WB_OK) {
            m_list->clear();
            initTitleList();
            m_list->setSelected(cur, TRUE);
        }
    }
}

/* Fill the list; a word book without groups gets one first. */
void WBMainWnd::initTitleList()
{
    char name[WB_NAME_LEN] = { 0 };
    char def[WB_NAME_LEN] = { 0 };
    WBGetGroupNum(language, &m_groups);
    if (m_groups == 0) {
        if (WBCreateNewGroup(language, "我的生词本") == WB_OK)
            WBGetGroupNum(language, &m_groups);
    }
    unsigned short size = m_groups * WB_NAME_LEN;
    unsigned short count = 0;
    char *names = (char *)malloc(size);
    memset(names, 0, size);
    WBGetDefaultGroup(language, def, sizeof(def));
    WBReadGroupList(language, m_groups, &count, names, size);
    for (int i = 0; i < count; i++) {
        memcpy(name, names + i * WB_NAME_LEN, WB_NAME_LEN);
        if (strcmp(name, def) == 0)
            m_list->insertItem(GBK_CODEC->toUnicode(name) + QString("%1").arg(tr("(Default)")));
        else
            m_list->insertItem(GBK_CODEC->toUnicode(name));
    }
    m_list->setSelected(0, TRUE);
    free(names);
    REPAINT_TITLE();
}

/* The first group cannot be renamed. */
void WBMainWnd::changeButtonClicked()
{
    memset(buffer, 0, sizeof(buffer));
    strcpy(buffer, GBK_CODEC->fromUnicode(m_list->text(m_list->currentItem())));
    char def[WB_NAME_LEN] = { 0 };
    iMark = m_list->currentItem();
    id = 0;
    if (m_list->currentItem() == 0)
        return;
    if (WBGetDefaultGroup(language, def, sizeof(def)) != WB_NODEFAULT) {
        if (wbIsDefault(def, buffer)) {
            memset(buffer, 0, sizeof(buffer));
            memcpy(buffer, def, sizeof(def));
            id = m_list->currentItem();
        }
    }
    WBAddWnd *w = new WBAddWnd(this, "newword-wbeditwnd", WType_TopLevel | WStyle_Dialog, TRUE);
    w->initLineEdit(buffer, id);
    w->show();
}

void WBMainWnd::procTitleListClicked(QListBoxItem *item)
{
    if (item == 0)
        return;
    if (m_list->index(item) == -1)
        return;
    unsigned short total = 0;
    char def[WB_NAME_LEN] = { 0 };
    memset(nameBuffer, 0, sizeof(nameBuffer));
    strcpy(nameBuffer, GBK_CODEC->fromUnicode(m_list->text(m_list->currentItem())));
    if (WBGetDefaultGroup(language, def, sizeof(def)) != WB_NODEFAULT) {
        if (wbIsDefault(def, nameBuffer)) {
            memset(nameBuffer, 0, sizeof(nameBuffer));
            memcpy(nameBuffer, def, sizeof(def));
        }
    }
    WBGetTotalNumOfGroup(language, nameBuffer, &total);
    if (total != 0) {
        WBWordListWnd *w = new WBWordListWnd(this, "WordList");
        w->initWordList(nameBuffer);
        w->show();
    } else {
        QMessageBox::information(0, "", QObject::tr("请先添加生词"));
    }
    s_current = m_list->currentItem();
}

void WBMainWnd::procselectionChanged()
{
    s_current = m_list->currentItem();
    REPAINT_TITLE();
}

WBMainWnd::~WBMainWnd()
{
}

void WBMainWnd::addButtonClicked()
{
    iMark = 0;
    WBAddWnd *w = new WBAddWnd(this, "newword-wbaddwnd", WType_TopLevel | WStyle_Dialog, TRUE);
    w->show();
}

int WBMainWnd::GetButtonWidth(WindowDecorationInterface::Button button)
{
    static const int width[5] = { 63, 63, 20, 20, 20 };
    return width[(button - WindowDecorationInterface::ExtraA) % (sizeof(width) / sizeof(width[0]))];
}
