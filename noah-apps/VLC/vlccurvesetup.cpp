/* vlccurvesetup.cpp: VLCCurveSetup, the 变量曲线设置 dialog. See vlccurvesetup.h. */

#include "vlccurvesetup.h"
#include "vlcbaseattr.h"
#include "vlcrelatedvarb.h"
#include <qtabwidget.h>
#include <qpushbutton.h>
#include <stdlib.h>        /* getenv */

#include "vlcdata.h"

/* The unit's static initialiser: the NK2 picture directory every unit
 * gets, unused here. */
static QString s_nk2PicDir = QString(getenv("OPIEDIR")) + "/pics/np1000/nk2pub/";

void VLCCurveSetup::saveData()
{
    if (m_baseAttr->saveData() && m_relVarb->saveData()) {
        fun_graph[0].type = 1;
        accept();
    }
}

VLCCurveSetup::~VLCCurveSetup()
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

void VLCCurveSetup::initUI()
{
    QFont f(font());
    f.setPointSize(12);
    setFont(f);
    setCaption(tr("\xb1\xe4\xc1\xbf\xc7\xfa\xcf\xdf\xc9\xe8\xd6\xc3"));   /* 变量曲线设置 */
    setFixedSize(320, 220);
    m_baseAttr = new VLCBaseAttr(this);
    m_relVarb = new VLCRelatedVarb(this);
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

VLCCurveSetup::VLCCurveSetup(QWidget* parent)
    : NK2Dialog(parent, "VLCCurveSetup", 1, true, 0)
{
    initUI();
}
