/* vlmcurvesetup.cpp -- VLMCurveSetup, the 变量曲线设置 dialog (vendor unit
 * 0x4eddf0..0x4eeeb0); see vlmcurvesetup.h. */

#include "vlmcurvesetup.h"
#include "vlmbaseattr.h"
#include "vlmrelatedvarb.h"
#include <qtabwidget.h>
#include <qpushbutton.h>
#include <stdlib.h>        /* getenv */

#include "vlmkernel.h"

/* The unit's static initialiser: the NK2 picture directory every unit
 * gets, unused here. */
static QString s_nk2PicDir = QString(getenv("OPIEDIR")) + "/pics/np1000/nk2pub/";

void VLMCurveSetup::saveData()
{
    if (m_baseAttr->saveData() && m_relVarb->saveData()) {
        fun_graph[0].i0 = 1;
        accept();
    }
}

VLMCurveSetup::~VLMCurveSetup()
{
    if (m_baseAttr) {
        delete m_baseAttr;
        m_baseAttr = 0;
    }
    if (m_relVarb) {
        delete m_relVarb;
        m_relVarb = 0;
    }
    if (m_ok) {
        delete m_ok;
        m_ok = 0;
    }
    if (m_cancel) {
        delete m_cancel;
        m_cancel = 0;
    }
    if (m_tab) {
        delete m_tab;
        m_tab = 0;
    }
}

void VLMCurveSetup::initUI()
{
    QFont f(font());
    f.setPointSize(12);
    setFont(f);
    setFixedSize(320, 214);
    move(0, 0);
    setCaption(tr("\xb1\xe4\xc1\xbf\xc7\xfa\xcf\xdf\xc9\xe8\xd6\xc3"));   /* 变量曲线设置 */
    m_baseAttr = new VLMBaseAttr(this);
    m_relVarb = new VLMRelatedVarb(this);
    m_tab = new QTabWidget(this, 0);
    m_tab->setFixedSize(320, 190);
    m_tab->addTab(m_baseAttr, tr("\xbb\xf9\xb1\xbe\xca\xf4\xd0\xd4"));   /* 基本属性 */
    m_tab->addTab(m_relVarb, tr("\xb9\xd8\xc1\xaa\xb1\xe4\xc1\xbf"));    /* 关联变量 */
    m_ok = new QPushButton(tr("\xc8\xb7\xb6\xa8"), this, 0);             /* 确定 */
    m_ok->setGeometry(160, 188, 60, 24);
    connect(m_ok, SIGNAL(clicked ()), this, SLOT(saveData()));
    m_cancel = new QPushButton(tr("\xc8\xa1\xcf\xfb"), this, 0);         /* 取消 */
    m_cancel->setGeometry(240, 188, 60, 24);
    connect(m_cancel, SIGNAL(clicked ()), this, SLOT(reject ()));
}

VLMCurveSetup::VLMCurveSetup(QWidget* parent)
    : NK2Dialog(parent, "VLMCurveSetup", 1, true, 0)
{
    initUI();
}
