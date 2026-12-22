/*
 * gradeentrywnd.cpp: GRADEEntryWnd (see gradeentrywnd.h), the start window:
 * a 4x4 grid of level buttons; the cursor keys move the highlight, Enter
 * (or a tap) opens the input window for that level.
 *
 * Reconstructed from the vendor binary. The definition order is not the
 * address order: gcc 4.1 emits callees before their callers and places the
 * static initialiser (gradefont.h's QString) after the first emitted
 * function. This order (one of 189 found by trying all 5040) puts the
 * initialiser first, then the functions, at the vendor's addresses.
 */
#include <stdio.h>
#include <qfont.h>
#include <qlayout.h>
#include <qtextcodec.h>
#include "gradeentrywnd.h"
#include "gradeitembtn.h"
#include "gradeinputwnd.h"
#include "nmcommonwidget.h"

/* The level names (GBK), button i is level i + 1. */
static const char *const s_levelNames[] = {
    "小学", "初中", "高中", "新课标", "星火四级", "星火六级", "成考", "自考专科",
    "自考本科", "专四", "专八", "雅思", "研究生", "托福", "GRE", "GMAT"
};

GRADEEntryWnd::GRADEEntryWnd(QWidget *parent, const char *name, WFlags f, bool hasTaskBar)
    : NMQWidget(parent, name, f, hasTaskBar), m_level(0), m_prev(0), m_col(0), m_row(0)
{
    setFont(QFont(QString("noah"), 12, 50, FALSE));
    m_cur = 0;
    m_picDir = QString::fromLocal8Bit("/opt/QtPalmtop/pics/np1000/");
    m_items.clear();
    setFixedSize(320, 214);
    setCaption(tr("Select Grade"));
    initIconView();
    m_pFooter = new NMWndFooter(this, 0, 0);
    m_pFooter->setGeometry(0, 194, 320, 20);
    m_pFooter->setAlignment(Qt::AlignLeft);
    m_pFooter->setCaption(tr("Press a direction key to choose a Level."));
}

#ifdef NOAH_HOST_RESIZE
/* Larger than the device: the hint stays at the bottom, below the grid. */
void GRADEEntryWnd::resizeEvent(QResizeEvent *e)
{
    NMQWidget::resizeEvent(e);
    if (size() == QSize(320, 214))
        return;
    m_pFooter->setMaximumSize(QWIDGETSIZE_MAX, QWIDGETSIZE_MAX);
    m_pFooter->setGeometry(0, height() - 20, width(), 20);
    m_pLayout->setGeometry(QRect(0, 0, width(), height() - 20));
}
#endif

void GRADEEntryWnd::procIconViewItemClicked(int index)
{
    setCurrentItem(index);
    selectLevel(index);
}

/* Left/Right step through the 16 buttons, Up/Down move in the 4x4 grid
   (wrapping into the next column). Vendor quirk, kept: Left/Right do not
   update m_row/m_col, so Up/Down after them start from the old position. */
void GRADEEntryWnd::keyPressEvent(QKeyEvent *e)
{
    switch (e->key()) {
    case Key_Escape:
        close();
        break;
    case Key_Enter:
        selectLevel(m_cur);
        break;
    case Key_Left:
        m_cur = (m_cur + 15) % 16;
        setCurrentItem(m_cur);
        break;
    case Key_Up:
        if (m_row == 0) {
            m_col = (m_col + 3) % 4;
            m_row = 3;
        } else {
            m_row--;
        }
        m_cur = m_row * 4 + m_col;
        setCurrentItem(m_cur);
        break;
    case Key_Right:
        m_cur = (m_cur + 1) % 16;
        setCurrentItem(m_cur);
        break;
    case Key_Down:
        if (m_row == 3) {
            m_col = (m_col + 1) % 4;
            m_row = 0;
        } else {
            m_row++;
        }
        m_cur = m_row * 4 + m_col;
        setCurrentItem(m_cur);
        break;
    default:
        QWidget::keyPressEvent(e);
        break;
    }
}

void GRADEEntryWnd::initIconView()
{
    QRect rect(0, 0, 320, 194);
    m_pLayout = new QGridLayout(this, 4, 4, 2, 2);
    m_pLayout->setGeometry(rect);
    for (int i = 0; i < 16; i++) {
        QString name = QTextCodec::codecForName("GBK")->toUnicode(s_levelNames[i]);
        GRADEItembtn *btn = new GRADEItembtn(name, i, m_picDir,
                                             QString("MultiLearning/button_1.png"),
                                             QString("MultiLearning/button_3.png"), this);
        m_items[i] = btn;
        /* the vendor shifts the row (i / 4 gives the signed-division fix-up
           the vendor lacks); the column is a signed % */
        m_pLayout->addWidget(btn, i >> 2, i % 4);
        connect(btn, SIGNAL(clicked(int)), this, SLOT(procIconViewItemClicked(int)));
    }
    m_items[0]->setActive(TRUE);
}

void GRADEEntryWnd::setCurrentItem(int index)
{
    m_cur = index;
    if (index != m_prev) {
        m_items[index]->setActive(TRUE);
        m_items[m_prev]->setActive(FALSE);
        m_prev = m_cur;
    }
}

GRADEEntryWnd::~GRADEEntryWnd()
{
    if (m_pFooter) {
        delete m_pFooter;
        m_pFooter = 0;
    }
}

void GRADEEntryWnd::selectLevel(int index)
{
    if (index != -1) {
        m_level = index + 1;
        printf("m_iCurrentIndex =%d\n", index + 1);
    }
    g_tGrade.caption = QTextCodec::codecForName("gbk")->toUnicode(s_levelNames[index]);
    g_tGrade.grade = m_level;
    GRADEInputWnd *w = new GRADEInputWnd(this, "gradedic-Initial",
                                         Qt::WType_TopLevel | Qt::WStyle_Dialog, TRUE);
    w->show();
}
