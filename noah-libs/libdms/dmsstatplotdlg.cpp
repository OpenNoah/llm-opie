// Dialog: a picture that can be zoomed.

#include "dmsnames.h"

#include <math.h>

#include <qcanvas.h>
#include <qlayout.h>
#include <qtextbrowser.h>

#include "dmathview.h"
#include "dms.h"
#include "dmsaxesandgriditem.h"
#include "dmsfunction.h"
#include "dmspoint.h"
#include "dmsstatplotdlg.h"
#include "dmstext.h"
#include "nmqdialog.h"
#include "dmshostinit.h"

DMSStatPlotdlg::~DMSStatPlotdlg()
{
    if (m_216) {
        if (m_224)
            delete m_224;
        if (m_228)
            delete m_228;
        if (m_216)
            delete m_216;
    }
    if (m_232)
        delete m_232;
    if (m_212)
        delete m_212;
}

DMSStatPlotdlg::DMSStatPlotdlg(QWidget *parent, const char *name)
    : NMQDialog(parent, name, true)
{
    initUI();
}

void DMSStatPlotdlg::initUI()
{
    clearWFlags(WStyle_ContextHelp);
    setCaption(tr("统计作图"));
    setFont(QFont("times", 14, 50));
    m_212 = new QGridLayout(this, 1, 2, 0, 0, "MainLayout");
    m_216 = new DMS(this);
    m_216->setType(false);
    m_220 = m_216->m_160;
    m_212->addWidget(m_216, 0, 0);
    m_228 = new DMSFunction(m_220->canvas());
    m_228->setVisible(false);
    m_232 = new QTextBrowser(this);
    m_212->addWidget(m_232, 0, 1);
    m_232->setFixedWidth(150);
    m_224 = new DMSAxesAndGridItem(m_220->canvas());
    m_224->setVisible(true);
}

void DMSStatPlotdlg::statConstruct(QString str, QString str2, int type, double d)
{
    if (str != "") {
        m_236.m_36 = type;
        m_236.m_40 = str2;
        m_236.m_44 = str;
        m_228->setDmsLineWidth(2);
        m_228->m_456 = 0;
        m_228->setExpress(str);
        m_228->setVisible(true);
        m_228->drawfunction();
        ((DMSText *)m_228->m_448)->setDmsHide(false);
        if (type == 13) {
            setCaption(tr("统计作图-线形回归"));
            m_228->setDmsColor(QColor(0, 128, 0));
        } else if (type == 15) {
            setCaption(tr("统计作图-正态分布"));
            m_228->setDmsColor(QColor(255, 0, 0));
        } else if (type == 17) {
            setCaption(tr("统计作图-对数回归"));
            m_228->setDmsColor(QColor(0, 0, 255));
        } else if (type == 18) {
            setCaption(tr("统计作图-指数回归"));
            m_228->setDmsColor(QColor(255, 128, 0));
        } else if (type == 19) {
            setCaption(tr("统计作图-二次回归"));
            m_228->setDmsColor(QColor(0, 255, 255));
        } else if (type == 20) {
            setCaption(tr("统计作图-幂回归"));
            m_228->setDmsColor(QColor(128, 0, 255));
        } else if (type == 21) {
            setCaption(tr("统计作图-三次回归"));
            m_228->setDmsColor(QColor(128, 0, 0));
        } else if (type == 22) {
            setCaption(tr("统计作图-四次回归"));
            m_228->setDmsColor(QColor(255, 255, 0));
        }
        int n = 1;
        while (zoomTime(d) >= n) {
            zoomDms();
            n++;
        }
        m_232->setText(tr(str2.latin1()), QString::null);
    }
}

void DMSStatPlotdlg::zoomDms()
{
    m_220->ZoomDms(160, 170);
    m_224->m_169 = true;
    m_224->m_168 = false;
    m_224->m_170 = false;
    m_224->Zoomout();
    QCanvasItemList list = m_220->canvas()->allItems();
    for (QCanvasItemList::Iterator it = list.begin(); it != list.end(); ++it) {
        if (((*it)->rtti() & 0xff00) == 0x300)
            ((DMSPoint *)*it)->RectifyXY();
    }
    if (m_220->canvas())
        m_220->canvas()->update();
}

int DMSStatPlotdlg::zoomTime(double d)
{
    d = fabs(d);
    int ret = 0;
    int i = 0;
    bool ok = d >= 0;
    while (1) {
        if (ok && d <= 1) {
            return 1;
        } else {
            if (d > pow(10.0, i) && d <= 2 * pow(10.0, i)) {
                ret = i * 6 + 2;
                break;
            }
            if (d > 2 * pow(10.0, i) && d <= 5 * pow(10.0, i)) {
                ret = i * 6 + 4;
                break;
            }
            if (d > 5 * pow(10.0, i) && d <= pow(10.0, i + 1)) {
                ret = i * 6 + 6;
                break;
            }
            if (HOST_NOT_FINITE(d))
                return 11;
            i++;
        }
    }
    if (ret > 11)
        ret = 11;
    return ret;
}
