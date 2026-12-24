/* vlcvariantwnd.cpp: VLCVariantWnd and VLCVariantItem, the list of the variables. See vlcvariantwnd.h. */

#include <qdir.h>
#include "vldeps.h"           /* vlcLoadPixmap */
#include "nk2skinbutton.h"
#include "vlcvariantwnd.h"
#include <qmultilineedit.h>
#include <qpushbutton.h>
#include <qlineedit.h>
#include <qpe/config.h>
#include <qheader.h>
#include <qiconview.h>
#include <stdlib.h>           /* getenv */
#include "vlcvarianteditwnd.h" /* VLCVariantEditWnd::add/edit */
#include <qpopupmenu.h>
#include <qmap.h>
#include "nk2window.h"
#include "nk2messagebox.h"
#include <qpainter.h>
#include <qaccel.h>
#include "nk2pub.h"
#include <qtimer.h>
#include "vlpainter.h"
#include <qcursor.h>

/* The NK2 picture directory every unit with NK2 headers gets (unused here). */

/* The texts, in GBK. */
static const char* const s_btnIcons[] = { "add", "edit", "delete" };
static const char* const s_btnTips[] = {
    "\xcc\xed\xbc\xd3",                             /* 添加 */
    "\xb1\xe0\xbc\xad",                             /* 编辑 */
    "\xc9\xbe\xb3\xfd",                             /* 删除 */
};
static const char* const s_captions[] = {
    "\xb1\xe4\xc1\xbf\xb1\xe0\xbc\xad\xc6\xf7",     /* 变量编辑器 */
    "\xb1\xe4\xc1\xbf\xd1\xa1\xd4\xf1\xc6\xf7",     /* 变量选择器 */
};
static const char* const s_columns[] = {
    "\xc3\xfb\xb3\xc6",                             /* 名称 */
    "\xb3\xf5\xca\xbc\xd6\xb5",                     /* 初始值 */
    "\xcb\xb5\xc3\xf7",                             /* 说明 */
};
static const int s_widths[] = { 105, 56, 155 };

void VLCVariantWnd::closeEvent(QCloseEvent* e)
{
    NK2Dialog::closeEvent(e);
}

void VLCVariantWnd::procTitleButtonClicked()
{
    qDebug("%s", "procTitleButtonClicked");
    /* The vendor calls through a constant pointer-to-member table in
     * the table New, Edit, Del, as VLFileBrowser and
     * VLCProgramWnd do. */
    static void (VLCVariantWnd::* const fn[3])() = {
        &VLCVariantWnd::procNewClicked,
        &VLCVariantWnd::procEditClicked,
        &VLCVariantWnd::procDelClicked,
    };
    for (int i = 0; i < 3; i++) {
        if (sender() == (QObject*)m_buttons[i]) {
            (this->*fn[i])();
            return;
        }
    }
}

void VLCVariantWnd::procCancelClicked()
{
    qDebug("%s", "procCancelClicked");
    reject();
}

void VLCVariantItem::setVarNote(QString& s)
{
    m_bl->text = s;
    setText(2, m_bl->text);
}

void VLCVariantItem::setVarInitValue(QString& s)
{
    m_bl->s64 = s;
    m_bl->value = m_bl->s64;
    setText(1, m_bl->value);
}

void VLCVariantItem::setVarName(QString& s)
{
    m_bl->name = s;
    setText(0, m_bl->name);
}

void VLCVariantItem::setVariant(bl* b)
{
    m_bl = b;
    setText(0, b->name);
    setText(1, m_bl->value);
    setText(2, m_bl->text);
}

VLCVariantWnd::~VLCVariantWnd()
{
    for (int i = 0; i < 3; i++) {
        if (m_buttons[i]) {
            delete m_buttons[i];
            m_buttons[i] = 0;
        }
    }
}

VLCVariantItem::~VLCVariantItem()
{
}

VLCVariantItem::VLCVariantItem(bl* b, int index, QListView* parent, QListViewItem* after)
    : QListViewItem(parent, after)
{
    setVariant(b);
    m_index = index;
}

void VLCVariantWnd::loadData()
{
    /* The vendor calls m_list->setCurrentItem even when m_list is 0. */
    if (m_list) {
        m_list->clear();
        VLCVariantItem* prev = 0;
        for (int i = 0; i < myallbl.num; i++)
            prev = new VLCVariantItem(&myallbl.b[i], i, m_list, prev);
    }
    m_list->setCurrentItem(m_list->firstChild());
}

VLCVariantItem::VLCVariantItem(bl* b, int index, QListView* parent)
    : QListViewItem(parent)
{
    setVariant(b);
    m_index = index;
}

void VLCVariantWnd::procOkClicked()
{
    qDebug("%s", "procOkClicked");
    if (m_list->currentItem())
        m_selected = ((VLCVariantItem*)m_list->currentItem())->m_bl;
    else
        m_selected = 0;
    accept();
}

void VLCVariantWnd::initTitleWidgets()
{
    QString normal;
    QString clicked;
    QString gray;
    for (int i = 0; i < 3; i++) {
        normal = clicked = gray = s_btnIcons[i];
        if (!normal.isEmpty()) {
            clicked += QString("_clk");
            gray += QString("_gry");
        }
        m_buttons[i] = new NK2SkinButton(customBar(),
                                         vlcLoadPixmap(normal),
                                         vlcLoadPixmap(clicked),
                                         vlcLoadPixmap(gray),
                                         tr(s_btnTips[i]));
        connect(m_buttons[i], SIGNAL(clicked()),
                this, SLOT(procTitleButtonClicked()));
    }
}

void VLCVariantWnd::initUI()
{
    setCaption(tr(s_captions[m_selectMode]));
    setFixedSize(320, 240);
    initTitleWidgets();
    m_list = new QListView(this);
    m_list->setGeometry(0, 0, 320, 214 - m_selectMode * 28);
    m_list->header()->setMovingEnabled(false);
    m_list->header()->setClickEnabled(false);
    m_list->setSorting(-1, false);
    m_list->setAllColumnsShowFocus(true);
    m_list->setHScrollBarMode(QScrollView::AlwaysOff);
    int w = m_list->width() / 3;
    for (int i = 0; i < 3; i++) {
        m_list->addColumn(tr(s_columns[i]), s_widths[i]);
        m_list->setColumnWidthMode(i, QListView::Manual);
        m_list->setColumnWidth(i, w);
    }
    if (m_selectMode) {
        QPushButton* ok = new QPushButton(tr("\xc8\xb7\xb6\xa8"), this);      /* 确定 */
        QPushButton* cancel = new QPushButton(tr("\xc8\xa1\xcf\xfb"), this);  /* 取消 */
        ok->setGeometry(90, 188, 60, 24);
        cancel->setGeometry(170, 188, 60, 24);
        connect(ok, SIGNAL(clicked()), this, SLOT(procOkClicked()));
        connect(cancel, SIGNAL(clicked()), this, SLOT(procCancelClicked()));
        QAccel* a = new QAccel(this);
        a->connectItem(a->insertItem(Key_Enter), this, SLOT(procOkClicked()));
        a->connectItem(a->insertItem(Key_Escape), this, SLOT(reject()));
    } else {
        QAccel* a = new QAccel(this);
        a->connectItem(a->insertItem(Key_Enter), this, SLOT(procEditClicked()));
        a->connectItem(a->insertItem(Key_Escape), this, SLOT(reject()));
    }
}

VLCVariantWnd::VLCVariantWnd(char selectMode, QWidget* parent, const char* name)
    : NK2Dialog(parent, name, 1, true, 0)
{
    if (selectMode == 0)
        m_selectMode = 0;
    else
        m_selectMode = 1;
    m_selected = 0;
    initUI();
    loadData();
}

bool VLCVariantWnd::select(bl** out, QWidget* parent)
{
    VLCVariantWnd w(1, parent, "VLCVariantWnd");
    if (w.exec(true) == 1) {
        *out = w.m_selected;
        if (w.m_selected)
            return true;
    }
    return false;
}

void VLCVariantWnd::show(QWidget* parent)
{
    VLCVariantWnd w(0, parent, "VLCVariantWnd");
    w.exec(true);
}

void VLCVariantWnd::procDelClicked()
{
    qDebug("%s", "procDelClicked");
    VLCVariantItem* it = (VLCVariantItem*)m_list->currentItem();
    if (!it)
        return;
    if (it->m_bl->name == "t") {
        NK2MessageBox::message("",
            tr("\xa1\xb0t\xa1\xb1\xb1\xe4\xc1\xbf\xb2\xbb\xc4\xdc\xc9\xbe\xb3\xfd"),  /* “t”变量不能删除 */
            QString::null, 0, 0);
    } else {
        if (!NK2MessageBox::query("",
                tr("\xc8\xb7\xb6\xa8\xd2\xaa\xc9\xbe\xb3\xfd\xcb\xf9\xd1\xa1\xb5\xc4\xb1\xe4\xc1\xbf\xc2\xf0\xa3\xbf"),
                                         /* 确定要删除所选的变量吗？ */
                tr("\xca\xc7"), tr("\xb7\xf1"), this, 0))   /* 是 否 */
            return;
        /* The vendor copies the name and never uses the copy. */
        QString name;
        name = it->m_bl->name;
        myallbl.deletebl(it->m_index);
        loadData();
    }
}

/* procNewClicked is defined before procEditClicked (the vendor emits
 * them the other way round). With procEditClicked first, its stores to
 * the int fields of a local bl change how GCC 4.1 compiles the inlined
 * bl() constructor in every later function of this file, so
 * procNewClicked no longer matched. In this order both are identical. */
void VLCVariantWnd::procNewClicked()
{
    qDebug("%s", "procNewClicked");
    bl b;
    if (VLCVariantEditWnd::add(-1, &b, this)) {
        myallbl.num++;
        myallbl.b[myallbl.num - 1].i4 = 0;
        myallbl.b[myallbl.num - 1].i8 = 0;
        myallbl.b[myallbl.num - 1].s64 = b.value;
        myallbl.b[myallbl.num - 1].value = b.value;
        myallbl.b[myallbl.num - 1].name = b.name;
        myallbl.b[myallbl.num - 1].text = b.text;
        loadData();
    }
}

void VLCVariantWnd::procEditClicked()
{
    qDebug("%s", "procEditClicked");
    VLCVariantItem* it = (VLCVariantItem*)m_list->currentItem();
    if (!it)
        return;
    if (it->m_bl->name == "t") {
        NK2MessageBox::message("",
            tr("\xa1\xb0t\xa1\xb1\xb1\xe4\xc1\xbf\xb2\xbb\xc4\xdc\xb1\xbb\xd0\xde\xb8\xc4"),  /* “t”变量不能被修改 */
            QString::null, 0, 0);
    } else {
        bl b;
        /* the vendor leaves i20, i32 and i44 out */
        b.i0 = it->m_bl->i0;
        b.i4 = it->m_bl->i4;
        b.i8 = it->m_bl->i8;
        b.i12 = it->m_bl->i12;
        b.i16 = it->m_bl->i16;
        b.i24 = it->m_bl->i24;
        b.i28 = it->m_bl->i28;
        b.i36 = it->m_bl->i36;
        b.i40 = it->m_bl->i40;
        b.i48 = it->m_bl->i48;
        b.name = it->m_bl->name;
        b.text = it->m_bl->text;
        b.value = it->m_bl->value;
        b.s64 = it->m_bl->s64;
        if (VLCVariantEditWnd::edit(it->m_index, &b, this)) {
            it->setVarName(b.name);
            it->setVarInitValue(b.value);
            it->setVarNote(b.text);
        }
    }
}

