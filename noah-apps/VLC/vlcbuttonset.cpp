/* vlcbuttonset.cpp: vlcButtonSet. See vlcbuttonset.h. */

#include "vlcbuttonset.h"
#include "mytoolbar.h"     /* YI_FONT_HEIGHT */
#include "nk2messagebox.h"
#include "vlallbl.h"
#include "vlcdata.h"
#include "vlcdefs.h"
#include "vlcguifun.h"
#include "vlcolorlabel.h"
#include "vlcprogramwnd.h"
#include <qcombobox.h>
#include <qlabel.h>
#include <qlineedit.h>
#include <qpainter.h>
#include <qpushbutton.h>
#include <stdlib.h>

/* The unit's static initialiser: the NK2 picture directory every unit gets, unused here. */
static QString s_nk2PicDir = QString(getenv("OPIEDIR")) + "/pics/np1000/nk2pub/";

/* A button's program is the one after its number; 0 is the experiment's. */
void vlcButtonSet::clieckProgramEdit()
{
    VLCProgramWnd::edit(adjust_no + 1, this);
}

vlcButtonSet::~vlcButtonSet()
{
}

void vlcButtonSet::clieckOk()
{
    QString text = m_text->text();
    if (text.isNull() || text.isEmpty()) {
        NK2MessageBox::warning(0, "", tr("\xc7\xeb\xca\xe4\xc8\xeb\xb0\xb4\xc5\xa5\xce\xc4\xd7\xd6."), QString::null, QString::null, QString::null);   /* 请输入按钮文字. */
        setFocusProxy(m_text);
        return;
    }
    QPainter p(this);
    mybutton[adjust_no].text = text;
    mybutton[adjust_no].w60 = m_style->currentItem();
    mybutton[adjust_no].w72 = qcolorToInt(m_color->getColor());
    mybutton[adjust_no].w64 = qcolorToInt(m_pressedColor->getColor());
    mybutton[adjust_no].w12 = p.fontMetrics().width(mybutton[adjust_no].text);
    mybutton[adjust_no].w16 = YI_FONT_HEIGHT;
    mybutton[adjust_no].color = qcolorToInt(m_textColor->getColor());
    if (mybutton[adjust_no].type == 0) {
        mybutton[adjust_no].w = p.fontMetrics().width(mybutton[adjust_no].text) * 2;
        mybutton[adjust_no].h = YI_FONT_HEIGHT * 2;
        myallcx.num = adjust_no + 2;
    }
    mybutton[adjust_no].type = 1;
    accept();
}

vlcButtonSet::vlcButtonSet(QWidget* parent, const char* name)
    : NK2Dialog(parent, name, 0, true, 0)
{
    setCaption(tr("\xb0\xb4\xc5\xa5\xb6\xd4\xcf\xf3\xc9\xe8\xd6\xc3"));   /* 按钮对象设置 */
    setFixedSize(290, 190);
    int y = 20;
    int space = 5;
    QLabel* l = new QLabel(tr("\xb0\xb4\xc5\xa5\xce\xc4\xd7\xd6:"), this);   /* 按钮文字: */
    l->setGeometry(10, y, 60, 22);
    m_text = new QLineEdit(mybutton[adjust_no].text, this);
    m_text->setGeometry(70, y + 3, 120, 22);
    m_text->setDefInputMethods(31, 8);
    m_text->setMaxLength(32);
    y += m_text->height() + space;
    QLabel* l2 = new QLabel(tr("\xb0\xb4\xc5\xa5\xd1\xf9\xca\xbd:"), this);   /* 按钮样式: */
    l2->setGeometry(10, y, 60, 22);
    m_style = new QComboBox(this);
    m_style->insertItem(tr("\xce\xde\xb1\xdf\xbf\xf2\xb0\xb4\xc5\xa5"));   /* 无边框按钮 */
    m_style->insertItem(tr("\xbe\xd8\xd0\xce\xb0\xb4\xc5\xa5"));   /* 矩形按钮 */
    m_style->setGeometry(70, y + 3, 120, 22);
    m_style->setCurrentItem(mybutton[adjust_no].w60);
    y += m_text->height() + space;
    QLabel* l3 = new QLabel(tr("\xb0\xb4\xc5\xa5\xd1\xd5\xc9\xab:"), this);   /* 按钮颜色: */
    l3->setGeometry(10, y, 60, 22);
    m_color = new vlColorLabel(QColor((QRgb)mybutton[adjust_no].w72), this);
    m_color->setGeometry(70, y + 3, 30, 22);
    QLabel* l4 = new QLabel(tr("\xb0\xb4\xc5\xa5\xb5\xe3\xbb\xf7\xca\xb1\xb5\xc4\xd1\xd5\xc9\xab:"), this);   /* 按钮点击时的颜色: */
    l4->setGeometry(m_color->x() + m_color->width() + 20, y, 120, 22);
    m_pressedColor = new vlColorLabel(QColor((QRgb)mybutton[adjust_no].w64), this);
    m_pressedColor->setGeometry(l4->x() + l4->width() + 10, y + 3, 30, 22);
    y += l4->height() + space;
    QLabel* l5 = new QLabel(tr("\xb0\xb4\xc5\xa5\xc9\xcf\xce\xc4\xd7\xd6\xb5\xc4\xd1\xd5\xc9\xab:"), this);   /* 按钮上文字的颜色: */
    l5->setGeometry(10, y, 120, 22);
    m_textColor = new vlColorLabel(QColor((QRgb)mybutton[adjust_no].color), this);
    m_textColor->setGeometry(l5->x() + l5->width() + 10, y + 3, 30, 22);
    y += m_text->height() + space;
    m_program = new QPushButton(tr("\xb1\xe0\xbc\xad\xb0\xb4\xc5\xa5\xb3\xcc\xd0\xf2"), this);   /* 编辑按钮程序 */
    qDebug("pButEdit->height() == %d", m_program->height());
    m_program->setGeometry(10, y, m_program->width(), m_program->height());
    connect(m_program, SIGNAL(clicked ()), this, SLOT(clieckProgramEdit()));
    y += m_program->height();
    m_ok = new QPushButton(tr("\xc8\xb7\xb6\xa8"), this);   /* 确定 */
    m_ok->setGeometry(width() / 2, y, width() / 7, m_ok->height());
    m_cancel = new QPushButton(tr("\xc8\xa1\xcf\xfb"), this);   /* 取消 */
    m_cancel->setGeometry(width() / 4 * 3, y, width() / 7, m_ok->height());
    connect(m_ok, SIGNAL(clicked ()), this, SLOT(clieckOk()));
    connect(m_cancel, SIGNAL(clicked ()), this, SLOT(close ()));
}
