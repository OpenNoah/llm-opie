/* vleNoteEdit. Reconstructed from the vendor VLE (TU
 * 0x49D980..0x4A05E0); see vlenoteedit.h and np1501 notes 16 §66.
 * Checked against the disassembly only. */

#include "vlenoteedit.h"
#include "vlcolorlabel.h"
#include "vlallbl.h"       /* myallbl */
#include "nk2messagebox.h"
#include "mytoolbar.h"     /* YI_FONT_HEIGHT */
#include <qgroupbox.h>
#include <qmultilineedit.h>
#include <qcombobox.h>
#include <qlabel.h>
#include <qpushbutton.h>
#include <qpainter.h>
#include <qstringlist.h>
#include <qpe/qpeapplication.h>
#include <stdlib.h>        /* getenv */

/* vlecanvasview.cpp: 100 notes of 14 words. Word 0 is the in-use flag,
 * 3/4 the width/height, 6 the colour, 7 the line height and 12 the
 * QStringList of lines. */
#include "vlrecoff.h"     /* VL_DIM32, VL_OFF, ... */
extern int zhu_shi_s[VL_DIM32(1400)];
extern int just_obj_no;
#define ZS(i)       (zhu_shi_s + (i) * VL_WSIZE32(ZHU_SHI_S, 14))
#define ZS_LINES(i) (*(QStringList*)(void*)(ZS(i) + VL_WOFF32(ZHU_SHI_S, lines, 12)))

/* The TU's static initialiser: the nk2public picture directory, unused
 * here. */
static QString s_nk2PicDir = QString(getenv("OPIEDIR")) + "/pics/np1000/nk2pub/";

vleNoteEdit::~vleNoteEdit()
{
}

void vleNoteEdit::createData()
{
    for (uint i = 0; i < ZS_LINES(just_obj_no).count(); i++)
        m_edit->insertLine(ZS_LINES(just_obj_no)[i]);
}

/* Vendor quirk: the stored width (word 3) is that of the last line, not
 * the widest one. */
void vleNoteEdit::saveData()
{
    int n = m_edit->numLines();
    if (n == 0) {
        NK2MessageBox::warning(0, QString(""),
            tr("\xc7\xeb\xcc\xee\xc8\xeb\xd7\xa2\xca\xcd\xa1\xa3"),   /* 请填入注释。 */
            QString::null, QString::null, QString::null, 0, -1);
        m_edit->setFocus();
        return;
    }
    int i;
    for (i = 0; i < n; i++)
        if (!m_edit->textLine(i).isEmpty())
            break;
    if (i == n) {
        NK2MessageBox::warning(0, QString(""),
            tr("\xc7\xeb\xcc\xee\xc8\xeb\xd7\xa2\xca\xcd\xa1\xa3"),   /* 请填入注释。 */
            QString::null, QString::null, QString::null, 0, -1);
        m_edit->setFocus();
        return;
    }
    QPainter p(this);
    ZS_LINES(just_obj_no).clear();
    int w;
    for (i = 0; i < n; i++) {
        w = p.fontMetrics().width(m_edit->textLine(i));
        ZS_LINES(just_obj_no).append(m_edit->textLine(i));
    }
    int* rec = ZS(just_obj_no);
    rec[VL_WOFF32(ZHU_SHI_S, w28, 7)] = YI_FONT_HEIGHT;
    rec[VL_WOFF32(ZHU_SHI_S, w12, 3)] = w;
    rec[VL_WOFF32(ZHU_SHI_S, w16, 4)] = (int)(YI_FONT_HEIGHT * 1.1 * n);
    rec[VL_WOFF32(ZHU_SHI_S, flag, 0)] = 1;
    rec[VL_WOFF32(ZHU_SHI_S, w24, 6)] = m_color->getColor().red() * 65536
             + m_color->getColor().green() * 256
             + m_color->getColor().blue();
    accept();
}

void vleNoteEdit::procVariantSelected(int i)
{
    if (i > 0) {
        QString s = "{" + myallbl.b[i - 1].name + "}";
        m_edit->insert(s);
        m_combo->setCurrentItem(0);
    }
}

vleNoteEdit::vleNoteEdit(QWidget* parent, const char* name)
    : NK2Dialog(parent, name, 0, true, 0)
{
    setCaption(tr("\xd7\xa2\xca\xcd\xb1\xe0\xbc\xad"));                /* 注释编辑 */
    setFixedSize(320, 214);
    move(0, 0);
    QPEApplication::setInputMethodHint(this, QPEApplication::AlwaysOn);
    m_group = new QGroupBox(this);
    m_group->setGeometry(10, 5, 300, 88);
    m_edit = new QMultiLineEdit(m_group);
    m_edit->setGeometry(2, 2, m_group->width() - 4, m_group->height() - 4);
    m_edit->setWordWrap(QMultiLineEdit::WidgetWidth);
    m_edit->setFrameStyle(QFrame::NoFrame);
    m_edit->setWrapPolicy(QMultiLineEdit::Anywhere);
    m_edit->setDefInputMethods(0x1d, 0x10);
    int y = m_group->y() + m_group->height() + 15;
    QLabel* l = new QLabel(tr("\xd7\xd6\xcc\xe5\xd1\xd5\xc9\xab"), this);   /* 字体颜色 */
    l->setGeometry(10, y, 60, 22);
    m_color = new vlColorLabel(QColor((QRgb)zhu_shi_s[just_obj_no * VL_WSIZE32(ZHU_SHI_S, 14) + VL_WOFF32(ZHU_SHI_S, w24, 6)]), this);
    m_color->setGeometry(l->x() + l->width(), l->y(), 50, 20);
    m_combo = new QComboBox(this);
    m_combo->setGeometry(l->x() + l->width() + 60, y, 180, 22);
    m_combo->clear();
    m_combo->insertItem(tr("\xd1\xa1\xd4\xf1\xb1\xe4\xc1\xbf\xb2\xe5\xc8\xeb\xb5\xb1\xc7\xb0\xce\xbb\xd6\xc3"));
                                                          /* 选择变量插入当前位置 */
    for (int i = 0; i < myallbl.num; i++)
        m_combo->insertItem(myallbl.b[i].name);
    connect(m_combo, SIGNAL(activated(int)), this, SLOT(procVariantSelected(int)));
    m_combo->setCurrentItem(0);
    int by = height() - 30;
    m_ok = new QPushButton(tr("\xc8\xb7\xb6\xa8"), this);              /* 确定 */
    m_ok->setGeometry(80, by, 50, 24);
    connect(m_ok, SIGNAL(clicked ()), this, SLOT(saveData()));
    m_cancel = new QPushButton(tr("\xc8\xa1\xcf\xfb"), this);          /* 取消 */
    m_cancel->setGeometry(160, m_ok->y(), 50, 24);
    connect(m_cancel, SIGNAL(clicked ()), this, SLOT(reject ()));
    m_edit->setFocus();
    createData();
}

#include "vlenoteedit.moc"
