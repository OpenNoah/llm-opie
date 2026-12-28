// GDKSameTypeHtml (see gdksametypehtml.h).

#include <iostream>
#include "gdksametypehtml.h"
#include <qlistbox.h>
#include <qstringlist.h>
#include <qtextcodec.h>
#include <stdlib.h>
#include <string.h>
#include "nk2skinbutton.h"
#ifdef NOAH_HOST_RESIZE
#include <qpe/noahpage.h>
#endif
#include "nk2messagebox.h"
#include "hbresult.h"

static const QString s_types[6] = {
    "题干知识点同类型题", "问题知识点同类型题", "解题知识点同类型题",
    "解题方法同类型题", "作图知识点同类型题", "作图理由同类型题"
};

GDKSameTypeHtml *GDKSameTypeHtml::s_pWindow = 0;
int GDKSameTypeHtml::s_bSelfIsTopWindow = 0;

static int compareItems(const void *a, const void *b)
{
    const tagFileItemStruct *x = (const tagFileItemStruct *)a;
    const tagFileItemStruct *y = (const tagFileItemStruct *)b;
    if (x->offset > y->offset)
        return 1;
    if (x->offset != y->offset)
        return -1;
    return 0;
}

// Drops the theme SELF from the sorted list, and every other one but once; the count left.
static inline size_t dropSame(tagFileItemStruct *all, size_t total, ulong self)
{
    if (all) {
        size_t dropped = 0;
        nk2_ulong32 last = (nk2_ulong32)-1;
        for (size_t i = 0; i < total; i++) {
            if (all[i].offset != last && all[i].offset != self) {
                if (dropped)
                    all[i - dropped] = all[i];
                last = all[i].offset;
            } else {
                dropped++;
                last = all[i].offset;
            }
        }
        total -= dropped;
    }
    return total;
}

void GDKSameTypeHtml::ComputeSameType(T_NOH_KP kp)
{
    bool ok = false;
    ulong no = m_no.toULong(&ok);
    QString msg("");
    tagGdkAttrStruct attr;
    memset(&attr, 0, sizeof(attr));
    if (!NK2_GDK_GetThemeAttr(no, &attr)) {
        msg = QTextCodec::codecForName("GBK")->toUnicode(NK2_NOH_GetLastErrorString());
        NK2MessageBox::setCloseTime(2000);
        NK2MessageBox::information(this, QString::null, msg);
        return;
    }
    ulong count = attr.count[kp];
    QString names = QTextCodec::codecForName("GBK")->toUnicode(attr.names[kp]);
    QStringList list = QStringList::split(QChar('\t'), names);
    tagFileItemStruct *items = 0;
    if (count == 0) {
        msg = tr("没有本题的此类型知识点");
        NK2MessageBox::setCloseTime(2000);
        NK2MessageBox::information(this, QString::null, msg);
    } else {
        // all themes with one of the points of knowledge
        tagFileItemStruct *all = 0;
        size_t total = 0;
        for (ulong i = 0; i < count; i++) {
            size_t n = NK2_GDK_FindKpName(kp, QTextCodec::codecForName("GBK")->fromUnicode(list[i]), &items);
            if (n == (size_t)-1) {
                msg = QTextCodec::codecForName("GBK")->toUnicode(NK2_NOH_GetLastErrorString());
                NK2MessageBox::setCloseTime(2000);
                NK2MessageBox::information(this, QString::null, msg);
                goto done;
            }
            if (!all) {
                all = items;
                total = n;
            } else {
                tagFileItemStruct *p = (tagFileItemStruct *)malloc((n + total) * sizeof(tagFileItemStruct));
                if (p) {        // RE: vendor: items leaks here
                    memcpy(p, all, total * sizeof(tagFileItemStruct));
                    memcpy(p + total, items, n * sizeof(tagFileItemStruct));
                    free(all);
                    all = p;
                    total += n;
                }
            }
        }
        qsort(all, total, sizeof(tagFileItemStruct), compareItems);
        total = dropSame(all, total, m_item.offset);
        if (total == 0) {
            msg = tr("没有同类型题!");
            NK2MessageBox::setCloseTime(2000);
            NK2MessageBox::information(this, QString::null, msg);
        } else {
            s_bSelfIsTopWindow = 0;
            HBResult::showWindow(all, total, 0, 0);
        }
done:
        if (all)
            free(all);
    }
    for (int i = 0; i < 6; i++) {
        if (attr.names[i]) {
            free(attr.names[i]);
            attr.names[i] = 0;
        }
    }
}

void GDKSameTypeHtml::procListBoxClicked()
{
    QString text = m_list->item(m_list->currentItem())->text();
    for (int i = 0; i < 6; i++) {
        if (text == tr(s_types[i].latin1())) {
            ComputeSameType((T_NOH_KP)i);
            break;
        }
    }
}

GDKSameTypeHtml::~GDKSameTypeHtml()
{
    if (m_list) {
        delete m_list;
        m_list = 0;
    }
    if (m_button) {
        delete m_button;
        m_button = 0;
    }
}

int GDKSameTypeHtml::hasSameTypeTheme(ulong no, T_NOH_KP kp)
{
    if ((int)kp >= 6)
        return 0;
    tagGdkAttrStruct attr;
    memset(&attr, 0, sizeof(attr));
    if (!NK2_GDK_GetThemeAttr(no, &attr))
        return 0;
    int found = 0;
    if (attr.count[kp]) {
        QString names = QTextCodec::codecForName("GBK")->toUnicode(attr.names[kp]);
        QStringList list = QStringList::split(QChar('\t'), names);
        for (uint i = 0; i < list.count(); i++) {
            tagFileItemStruct *items = 0;
            ulong n = NK2_GDK_FindKpName(kp, QTextCodec::codecForName("GBK")->fromUnicode(list[i]), &items);
            if (items) {
                free(items);
                items = 0;
            }
            if (n != (ulong)-1 && n > 1) {
                found = 1;
                break;
            }
        }
    }
    for (int i = 0; i < 6; i++) {
        if (attr.names[i]) {
            free(attr.names[i]);
            attr.names[i] = 0;
        }
    }
    return found;
}

void GDKSameTypeHtml::initUI()
{
    clearWFlags(WStyle_ContextHelp);
    setCaption(QTextCodec::codecForName("GBK")->toUnicode(("第" + m_no + "题的同类型题").latin1()));
    m_button = new NK2SkinButton(customBar(), gdkLoadPixmap(QString("")), gdkLoadPixmap(QString("")),
                                 gdkLoadPixmap(QString("")), QString(""));
    bool ok = false;
    ulong no = m_no.toULong(&ok);
    if (!ok) {
        m_list = 0;
        return;
    }
    m_list = new QListBox(this, 0, 0);
    m_list->setVScrollBarMode(QScrollView::AlwaysOff);
    m_list->setHScrollBarMode(QScrollView::AlwaysOff);
    m_list->setGeometry(0, 0, 320, 214);
#ifdef NOAH_HOST_RESIZE
    m_page->add(m_list, 0, 0, NoahPage::End, NoahPage::End);
#endif
    m_list->setSelectionMode(QListBox::Single);
    connect(m_list, SIGNAL(clicked(QListBoxItem *)), this, SLOT(procListBoxClicked()));
    connect(m_list, SIGNAL(doubleClicked(QListBoxItem *)), this, SLOT(procListBoxClicked()));
    connect(m_list, SIGNAL(returnPressed(QListBoxItem *)), this, SLOT(procListBoxClicked()));
    QFont font(m_list->font());
    font.setPointSize(16);
    m_list->setFont(font);
    bool any = false;
    for (int i = 0; i < 6; i++) {
        if (hasSameTypeTheme(no, (T_NOH_KP)i)) {
            m_list->insertItem(tr(s_types[i].latin1()), -1);
            any = true;
        }
    }
    if (!any)
        m_list->insertItem(tr("没有同类型题！"), -1);
}

GDKSameTypeHtml::GDKSameTypeHtml(tagFileItemStruct item, const QString &no, QWidget *parent, const char *name)
    : NK2Window(parent, "same", 1, 0)
{
    m_no = no;
    m_item = item;
    initUI();
}

void GDKSameTypeHtml::showTypeWindow(tagFileItemStruct item, QString no, QWidget *parent)
{
    if (s_pWindow) {
        if (s_bSelfIsTopWindow)
            return;
        delete s_pWindow;
        s_pWindow = 0;
    }
    s_pWindow = new GDKSameTypeHtml(item, no, parent, 0);
    s_bSelfIsTopWindow = 1;
    s_pWindow->exec(true);
    if (s_pWindow) {
        delete s_pWindow;
        s_pWindow = 0;
    }
}
