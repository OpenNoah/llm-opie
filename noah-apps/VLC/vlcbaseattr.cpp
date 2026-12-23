/* vlcbaseattr.cpp: VLCBaseAttr, the 基本属性 page of VLCCurveSetup. See vlcbaseattr.h. */

#include "vlcbaseattr.h"
#include "vllineedit.h"
#include "vlcolorlabel.h"
#include "vlcvarbcurve.h"
#include <qlabel.h>
#include <qcheckbox.h>
#include <qfontmetrics.h>
#include <stdlib.h>        /* getenv */

#include "vlcdata.h"

/* The unit's static initialiser: the NK2 picture directory every unit
 * gets, unused here. */
static QString s_nk2PicDir = QString(getenv("OPIEDIR")) + "/pics/np1000/nk2pub/";

VLCBaseAttr::~VLCBaseAttr()
{
    if (m_curve) {
        delete m_curve;
        m_curve = 0;
    }
    if (m_xScaleLabel) {
        delete m_xScaleLabel;
        m_xScaleLabel = 0;
    }
    if (m_yScaleLabel) {
        delete m_yScaleLabel;
        m_yScaleLabel = 0;
    }
    if (m_bgLabel) {
        delete m_bgLabel;
        m_bgLabel = 0;
    }
    if (m_lineLabel) {
        delete m_lineLabel;
        m_lineLabel = 0;
    }
    if (m_bgNullLabel) {
        delete m_bgNullLabel;
        m_bgNullLabel = 0;
    }
    if (m_xScale) {
        delete m_xScale;
        m_xScale = 0;
    }
    if (m_yScale) {
        delete m_yScale;
        m_yScale = 0;
    }
    if (m_bgColor) {
        delete m_bgColor;
        m_bgColor = 0;
    }
    if (m_lineColor) {
        delete m_lineColor;
        m_lineColor = 0;
    }
    if (m_bgNull) {
        delete m_bgNull;
        m_bgNull = 0;
    }
}

void VLCBaseAttr::procChkBgClicked()
{
    m_curve->setBgIsNull(m_bgNull->isChecked());
}

void VLCBaseAttr::yScaleChanged()
{
    QString s = m_yScale->text();
    bool ok;
    double f = s.toDouble(&ok);
    if (ok)
        m_curve->setYScale(f);
}

void VLCBaseAttr::xScaleChanged()
{
    QString s = m_xScale->text();
    bool ok;
    double f = s.toDouble(&ok);
    if (ok)
        m_curve->setXScale(f);
}

bool VLCBaseAttr::saveData()
{
    fun_graph[0].type = 1;
    fun_graph[0].d16 = m_xScale->text().toDouble();
    fun_graph[0].d24 = m_yScale->text().toDouble();
    fun_graph[0].bk_color = m_bgColor->getColor().rgb();
    fun_graph[0].w52 = m_lineColor->getColor().rgb();
    fun_graph[0].w56 = m_bgNull->isChecked();
    fun_graph[0].origin_x = m_curve->originX();
    fun_graph[0].origin_y = m_curve->height() - m_curve->originY();
    return true;
}

void VLCBaseAttr::initUI()
{
    QFont f(font());
    f.setPointSize(12);
    setFont(f);
    m_xScaleLabel = new QLabel(tr("\xba\xe1\xd7\xf8\xb1\xea\xb1\xc8\xc0\xfd(\xd6\xb5/\xb8\xf1):"), this);   /* 横坐标比例(值/格): */
    m_yScaleLabel = new QLabel(tr("\xd7\xdd\xd7\xf8\xb1\xea\xb1\xc8\xc0\xfd(\xd6\xb5/\xb8\xf1):"), this);   /* 纵坐标比例(值/格): */
    m_bgLabel = new QLabel(tr("\xd7\xf8\xb1\xea\xb5\xd7\xc9\xab:"), this);                                  /* 坐标底色: */
    m_lineLabel = new QLabel(tr("\xd7\xf8\xb1\xea\xd6\xe1\xd1\xd5\xc9\xab:"), this);                        /* 坐标轴颜色: */
    m_bgNullLabel = new QLabel(tr("\xd7\xf8\xb1\xea\xb5\xd7\xc9\xab\xcd\xb8\xc3\xf7:"), this);              /* 坐标底色透明: */
    m_xScale = new VLLineEdit(QString::number(fun_graph[0].d16), this);
    m_yScale = new VLLineEdit(QString::number(fun_graph[0].d24), this);
    m_bgColor = new vlColorLabel(QColor(fun_graph[0].bk_color), this);
    m_lineColor = new vlColorLabel(QColor(fun_graph[0].w52), this);
    m_bgNull = new QCheckBox(this);
    m_bgNull->setChecked(fun_graph[0].w56);
    m_bgNullLabel->hide();
    m_bgNull->hide();
    QFontMetrics fm(font());
    int h = fm.height();
    int step = h + fm.height() / 2;
    int eh = fm.height();
    int y = 10;
    m_xScaleLabel->move(10, y);
    m_xScale->setGeometry(113, y + 8, 36, eh);
    y += step;
    m_yScaleLabel->move(10, y);
    m_yScale->setGeometry(113, y + 8, 36, eh);
    y += step;
    m_bgLabel->move(10, y);
    m_bgColor->setGeometry(113, y + 8, 36, eh);
    y += step;
    m_lineLabel->move(10, y);
    m_lineColor->setGeometry(113, y + 8, 36, eh);
    y += step;
    m_bgNullLabel->move(10, y);
    m_bgNull->move(113, y);
    m_curve = new VLCVarbCurve(this);
    m_curve->setGeometry(151, 8, 160, 130);
    connect(m_xScale, SIGNAL(textChanged(const QString &)), this, SLOT(xScaleChanged()));
    connect(m_yScale, SIGNAL(textChanged(const QString &)), this, SLOT(yScaleChanged()));
    connect(m_bgColor, SIGNAL(retrnColor(QColor)), m_curve, SLOT(setBackgroundColor(QColor)));
    connect(m_lineColor, SIGNAL(retrnColor(QColor)), m_curve, SLOT(setLineColor(QColor)));
    connect(m_bgNull, SIGNAL(clicked()), this, SLOT(procChkBgClicked()));
}

VLCBaseAttr::VLCBaseAttr(QWidget* parent)
    : QWidget(parent)
{
    initUI();
}
