/* vlcnoteedit.cpp: vlcNoteEdit, the editor of a note. See vlcnoteedit.h. */

#include "vlcnoteedit.h"
#include "vlcolorlabel.h"
#include "vlcdata.h"
#include "vlcdefs.h"
#include "vlcguifun.h"
#include "vldeps.h"
#include "nk2messagebox.h"
#include "nk2skinbutton.h"
#include "mytoolbar.h"     /* YI_FONT_HEIGHT */
#include <qgroupbox.h>
#include <qmultilineedit.h>
#include <qlabel.h>
#include <qpushbutton.h>
#include <qpainter.h>
#include <qstringlist.h>
#include <qpe/qpeapplication.h>
#include <stdlib.h>        /* getenv */

/* The NK2 picture directory every unit with NK2 headers gets (unused here). */
static QString s_nk2PicDir = QString(getenv("OPIEDIR")) + "/pics/np1000/nk2pub/";

static const char* s_label[12] = {
    "o",
    "\xa1\xfc",           /* ↑ */
    "\xa1\xfd",           /* ↓ */
    "=",
    "\xa1\xfa",           /* → */
    "\xa1\xf7",           /* △ */
    "\xa1\xc0",           /* ± */
    "\xa1\xe6",           /* ℃ */
    "\xa6\xc1",           /* α */
    "\xa6\xc2",           /* β */
    "\xa6\xc3",           /* γ */
    "\xb1\xe4\xc1\xbf"    /* 变量 */
};
static const char* s_icon[12] = { "bicon1", "bicon2", "bicon3", "bicon4", "bicon5", "bicon6",
                                  "bicon7", "bicon8", "bicon9", "bicon10", "bicon11", "bicon12" };

vlcNoteEdit::~vlcNoteEdit()
{
}

void vlcNoteEdit::createData()
{
    for (uint i = 0; i < zhu_shi_s[adjust_no].lines.count(); i++)
        m_edit->insertLine(zhu_shi_s[adjust_no].lines[i]);
}

/* Vendor quirk: the stored width (word 3) is that of the last line, not
 * the widest one. */
void vlcNoteEdit::saveData()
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
    zhu_shi_s[adjust_no].lines.clear();
    int w;
    for (i = 0; i < n; i++) {
        w = p.fontMetrics().width(m_edit->textLine(i));
        zhu_shi_s[adjust_no].lines.append(m_edit->textLine(i));
    }
    zhu_shi_s[adjust_no].flag = 1;
    zhu_shi_s[adjust_no].w28 = YI_FONT_HEIGHT;
    zhu_shi_s[adjust_no].w12 = w;
    zhu_shi_s[adjust_no].w16 = (int)(YI_FONT_HEIGHT * 1.1 * n);
    zhu_shi_s[adjust_no].color = qcolorToInt(m_color->getColor());
    accept();
}

/* The variable button only inserts the braces. */
void vlcNoteEdit::clickBut(int no)
{
    if (no <= 10)
        m_edit->insert(tr(s_label[no]));
    else
        m_edit->insert("{}");
}

vlcNoteEdit::vlcNoteEdit(QWidget* parent, const char* name)
    : NK2Dialog(parent, name, 0, true, 0)
{
    QString normal;
    QString clicked;
    QString gray;
    setCaption(tr("\xd7\xa2\xca\xcd\xb1\xe0\xbc\xad"));                /* 注释编辑 */
    setFixedSize(320, 214);
    move(0, 0);
    m_box = new QGroupBox(this);
    m_box->setGeometry(10, 2, 190, 110);
    m_edit = new QMultiLineEdit(m_box);
    m_edit->setGeometry(2, 2, m_box->width() - 4, m_box->height() - 4);
    m_edit->setWordWrap(QMultiLineEdit::WidgetWidth);
    m_edit->setFrameStyle(QFrame::NoFrame);
    m_edit->setWrapPolicy(QMultiLineEdit::Anywhere);
    m_edit->setDefInputMethods(0x1d, 0x10);
    QPEApplication::setInputMethodHint(this, QPEApplication::AlwaysOn);
    int x = m_box->x() + m_box->width() + 2;
    int y = 2;
    for (int i = 0; i < 12; i++) {
        normal = clicked = gray = s_icon[i];
        if (!normal.isEmpty()) {
            clicked += QString("_clk");
            gray += QString("_gry");
        }
        m_buttons[i] = new NK2SkinButton(this,
                                         vlcLoadPixmap(normal),
                                         vlcLoadPixmap(clicked),
                                         vlcLoadPixmap(gray),
                                         tr(s_label[i]));
        m_buttons[i]->setGeometry(x, y, 21, 21);
        m_group.insert(m_buttons[i]);
        if ((i + 1) % 3 == 0) {
            x = m_box->x() + m_box->width() + 2;
            y += 23;
        } else
            x += 23;
    }
    connect(&m_group, SIGNAL(clicked (int)), this, SLOT(clickBut (int)));
    y = m_box->y() + m_box->height() + 6;
    QLabel* l = new QLabel(tr("\xd7\xd6\xcc\xe5\xd1\xd5\xc9\xab"), this);   /* 字体颜色 */
    l->setGeometry(10, y, 60, 22);
    m_color = new vlColorLabel(QColor((QRgb)zhu_shi_s[adjust_no].color), this);
    m_color->setGeometry(l->x() + l->width(), l->y(), 50, 20);
    y = height() - 30;
    m_ok = new QPushButton(tr("\xc8\xb7\xb6\xa8"), this);              /* 确定 */
    m_ok->setGeometry(80, y, 50, 24);
    connect(m_ok, SIGNAL(clicked ()), this, SLOT(saveData()));
    m_cancel = new QPushButton(tr("\xc8\xa1\xcf\xfb"), this);          /* 取消 */
    m_cancel->setGeometry(160, m_ok->y(), 50, 24);
    connect(m_cancel, SIGNAL(clicked ()), this, SLOT(reject ()));
    setFocusProxy(m_edit);
    createData();
}
