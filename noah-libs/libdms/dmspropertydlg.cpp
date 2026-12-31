// The property dialog: a list of the chosen objects and one page for each kind of object.

#include "dmscolors.h"
#include "dmsnames.h"
#include "dmscolortable.h"

#include <stdio.h>

#include <qbutton.h>
#include <qcanvas.h>
#include <qcheckbox.h>
#include <qcombobox.h>
#include <qfile.h>
#include <qframe.h>
#include <qglist.h>
#include <qgroupbox.h>
#include <qimage.h>
#include <qlabel.h>
#include <qlayout.h>
#include <qlineedit.h>
#include <qlistbox.h>
#include <qmessagebox.h>
#include <qmultilineedit.h>
#include <qpalette.h>
#include <qpixmap.h>
#include <qpushbutton.h>
#include <qregexp.h>
#include <qtextcodec.h>
#include <qtextview.h>
#include <qvaluelist.h>
#include <qwidgetstack.h>

#include "cdinputdialog.h"
#include "dms4p.h"
#include "dmsarc.h"
#include "dmsbaseattribute.h"
#include "dmsbinarysolvefunctiondlg.h"
#include "dmscirclegugan.h"
#include "dmsconicbase.h"
#include "dmsconstrainpoint.h"
#include "dmsctrlbutton.h"
#include "dmsdialog.h"
#include "dmsexpressiontext.h"
#include "dmsfan.h"
#include "dmsformulaimage.h"
#include "dmsfunction.h"
#include "dmsfunctionconic.h"
#include "dmsfunctionconicdlg.h"
#include "dmsfunctionintegral.h"
#include "dmsgeometry.h"
#include "dmsglobals.h"
#include "dmsguganfrm.h"
#include "dmsimage.h"
#include "dmsintegraldlg.h"
#include "dmsline.h"
#include "dmslinelabelbase.h"
#include "dmslink.h"
#include "dmsmeasurementacuteangle.h"
#include "dmsnewtonsolvefunctiondlg.h"
#include "dmsnp.h"
#include "dmspanelpushbutton.h"
#include "dmsparameterpoint.h"
#include "dmspluralnroot.h"
#include "dmspntiterate.h"
#include "dmspoint.h"
#include "dmspolygon.h"
#include "dmspropertydlg.h"
#include "dmsregion.h"
#include "dmssetratiodlg.h"
#include "dmsskinbutton.h"
#include "dmssolvefunctionroot.h"
#include "dmstext.h"
#include "dmsthreepointangle.h"
#include "dmsthreepointsbow.h"
#include "dmsunmovepoint.h"
#include "dmsvariables.h"
#include "dmsvector.h"
#include "dmszline.h"
#include "nk2colordialog.h"
#include "nmqdialog.h"
#include "presslabel.h"
#include "qpeapplication.h"
#include "dmshostinit.h"
#include <qtextbrowser.h>  // not needed; with it the compiler makes the same code as the vendor's

static int fontSizes[9] = { 8, 10, 12, 14, 16, 18, 20, 22, 24 };
static int fillModes[2] = { 0, 2 };
static int fillStyles[10] = { 0, 1, 5, 8, 9, 10, 11, 12, 13, 14 };
static const QString lineStyles[5] = { "linefill", "linelong", "linedot", "linelongdot", "lineslong" };
static const QString fillStyleNames[10] = {
    QObject::tr("无填充"),
    QObject::tr("纯色"),
    QObject::tr("半透明"),
    QObject::tr("点模式"),
    QObject::tr("水平线"),
    QObject::tr("垂线"),
    QObject::tr("方网格"),
    QObject::tr("左斜线"),
    QObject::tr("右斜线"),
    QObject::tr("斜网格")
};
static const QString fillModeNames[2] = { QObject::tr("覆盖"), QObject::tr("异或") };
static const QString attrNames[32] = {
    " ", QObject::tr("点 "),
    QObject::tr("线 "),
    QObject::tr("圆 "),
    "", "", QObject::tr("曲线 "),
    QObject::tr("多边形 "),
    QObject::tr("角 "),
    QObject::tr("文本 "),
    QObject::tr("图片 "),
    QObject::tr("区域 "),
    QObject::tr("函数 y="),
    QObject::tr("角标注 "),
    QObject::tr("直线标注 "),
    QObject::tr("向量 "),
    QObject::tr("复数 "),
    QObject::tr("区间滑杆 "),
    QObject::tr("圆形滑杆 "),
    QObject::tr("参数 "),
    QObject::tr("测量 "),
    QObject::tr("计算 "),
    QObject::tr("开方复数 "),
    QObject::tr("旋转 "),
    QObject::tr("缩放 "),
    QObject::tr("平移 "),
    QObject::tr("解方程 "),
    QObject::tr("定积分 "),
    QObject::tr("点列 "),
    QObject::tr("弓形 "),
    QObject::tr("比例 "),
    QObject::tr("按钮 ")
};
static const QString lineNames[3] = { QObject::tr("直线 "), QObject::tr("射线 "), QObject::tr("线段 ") };
static const QString digits[10] = { "0", "1", "2", "3", "4", "5", "6", "7", "8", "9" };

bool DMSPropertyDlg::GuganChange()
{
    return m_376;
}

void DMSPropertyDlg::enterBtnClicked()
{
    accept();
}

bool DMSPropertyDlg::NameResult(int type)
{
    if (type == 9)
        return true;
    else if (type == 12)
        return true;
    else if (type == 10)
        return true;
    else if (type == 5)
        return true;
    else if (type == 4)
        return true;
    else if (type == 3)
        return true;
    else if (type == 20)
        return true;
    else if (type == 21)
        return true;
    else if (type == 30)
        return true;
    else if (type == 23)
        return true;
    else if (type == 24)
        return true;
    else if (type == 25)
        return true;
    else if (type == 16)
        return true;
    else if (type == 22)
        return true;
    else if (type == 7)
        return true;
    else if (type == 19)
        return true;
    else if (type == 26)
        return true;
    else if (type == 27)
        return true;
    else if (type == 28)
        return true;
    else if (type == 29)
        return true;
    return false;
}

void DMSPropertyDlg::SetShowCircleCentreClicked()
{
}

void DMSPropertyButtonDlg::setDirect(int n)
{
    if (!m_224)
        return;
    m_224->setDirecent(n);
}

void DMSPropertyButtonDlg::setSpeed(int n)
{
    if (!m_224)
        return;
    m_224->setSpeed(n);
}

void DMSPropertyDlg::SetObjectNameClicked()
{
    ((DMSFunction *)*m_216)->setFunctionShowNaneEnable(m_292->m_192->isChecked());
}

void DMSPropertyButtonDlg::setObjShowClicked()
{
    if (!m_224)
        return;
    m_224->setDmsHide(m_188->isChecked());
}

void DMSPropertyDlg::XietiBtnClicked()
{
    QFont font2(m_280->m_224->font());
    font2.setItalic(!font2.italic());
    m_280->m_224->setFont(font2);
    ((DMSText *)*m_216)->setFont(font2);
}

void DMSPropertyDlg::BoldBtnClicked()
{
    QFont font2(m_280->m_224->font());
    font2.setWeight(font2.weight() <= 50 ? 75 : 50);
    m_280->m_224->setFont(font2);
    ((DMSText *)*m_216)->setFont(font2);
}

void DMSPropertyLabelDlg::InitUI(QValueListIterator<QCanvasItem*> valueListIterator, QCanvasItemList items, int n)
{
    m_188->setGeometry(45, 21, 80, 21);
    m_188->setChecked(((DMSLine *)*valueListIterator)->m_164);
    m_192->setGeometry(45, 63, 80, 21);
    m_192->setChecked(((DMSLine *)*valueListIterator)->m_116);
}

void DMSPropertyVectorDlg::InitUI(QValueListIterator<QCanvasItem*> it, QCanvasItemList items, int index, int kind)
{
    QColor color;
    m_188->setGeometry(45, 0, 80, 21);
    bool shown HOST_ZERO;
    if (kind != 0)
        shown = ((DMSVector *)*it)->m_164;
    else
        shown = ((DMSPluralNRoot *)*it)->m_164;
    m_188->setChecked(shown);
    m_192->setGeometry(45, 31, 80, 21);
    if (kind != 0)
        shown = ((DMSVector *)*it)->m_116;
    else
        shown = ((DMSPluralNRoot *)*it)->m_116;
    m_192->setChecked(shown);
    m_196->setGeometry(45, 62, 100, 21);
    if (kind != 0)
        shown = ((DMSVector *)*it)->m_212;
    m_196->setChecked(shown);
    m_200->setGeometry(45, 93, 30, 21);
    m_204->setGeometry(75, 95, 40, 16);
    if (kind != 0)
        color = ((DMSVector *)*it)->dmsColor();
    else
        color = ((DMSPluralNRoot *)*it)->dmsColor();
    m_204->setBackgroundColor(color);
    if (kind == 2)
        m_196->show();
    else
        m_196->hide();
}

void DMSPropertyPolygonDlg::InitUI(QValueListIterator<QCanvasItem*> it, QCanvasItemList items, int index, int kind)
{
    QColor color;
    bool on HOST_ZERO;
    int width HOST_ZERO;
    m_188->setGeometry(0, 0, 80, 21);
    if (kind == 0)
        on = ((DMS4P *)*it)->m_164;
    else if (kind == 1)
        on = ((DMSPolygon *)*it)->m_164;
    else if (kind == 2)
        on = ((DMSNP *)*it)->m_164;
    m_188->setChecked(on);
    m_196->setGeometry(0, 47, 30, 21);
    m_200->setGeometry(30, 47, 40, 16);
    if (kind == 0)
        color = ((DMS4P *)*it)->dmsColor();
    else if (kind == 1)
        color = ((DMSPolygon *)*it)->dmsColor();
    else if (kind == 2)
        color = ((DMSNP *)*it)->dmsColor();
    m_200->setBackgroundColor(color);
    m_204->setGeometry(0, 73, 30, 21);
    m_208->setGeometry(30, 73, 56, 21);
    m_208->clear();
    for (int i = 1; i < 5; i++)
        m_208->insertItem(digits[i], i - 1);
    if (kind == 0)
        width = ((DMS4P *)*it)->m_84;
    else if (kind == 1)
        width = ((DMSPolygon *)*it)->m_84;
    else if (kind == 2)
        width = ((DMSNP *)*it)->m_84;
    width = width - 1;
    if (width < 0 || width > 9)
        width = 0;
    m_208->setCurrentItem(width);
}

DMSPropertyVectorDlg::~DMSPropertyVectorDlg()
{
}

DMSPropertyFuncDlg::~DMSPropertyFuncDlg()
{
}

DMSPropertyAreaDlg::~DMSPropertyAreaDlg()
{
}

DMSPropertyPicDlg::~DMSPropertyPicDlg()
{
}

DMSPropertyTextDlg::~DMSPropertyTextDlg()
{
}

DMSPropertyAngleDlg::~DMSPropertyAngleDlg()
{
}

DMSPropertyPolygonDlg::~DMSPropertyPolygonDlg()
{
}

DMSPropertyConicDlg::~DMSPropertyConicDlg()
{
}

DMSPropertySectorDlg::~DMSPropertySectorDlg()
{
}

DMSPropertyArcDlg::~DMSPropertyArcDlg()
{
}

DMSPropertyLabelDlg::~DMSPropertyLabelDlg()
{
}

DMSPropertyCircleDlg::~DMSPropertyCircleDlg()
{
}

DMSPropertyLineDlg::~DMSPropertyLineDlg()
{
}

DMSPropertyPointDlg::~DMSPropertyPointDlg()
{
}

DMSPropertyDlg::~DMSPropertyDlg()
{
}

QString DMSPropertyDlg::GetAttrName(QValueListIterator<QCanvasItem*> it, int type)
{
    if (type == 1) {
        return ((DMSPoint *)*it)->m_124;
    } else if (type == 2) {
        return ((DMSLine *)*it)->m_124;
    } else if (type == 15) {
        return ((DMSVector *)*it)->m_124;
    } else if (type == 16) {
        return ((DMSVector *)*it)->m_124;
    } else if (type == 3) {
        QString name = ((DMSCircle *)*it)->m_124;
        return ((DMSCircle *)*it)->m_124;
    } else if (type == 4) {
        return ((DMSArc *)*it)->m_124;
    } else if (type == 5) {
        return ((DMSFan *)*it)->m_124;
    } else if (type == 6) {
        return ((DMSConicBase *)*it)->m_124;
    } else if (type == 7) {
        return ((DMSPolygon *)*it)->m_124;
    } else if (type == 8) {
        return ((DMSAngle *)*it)->m_124;
    } else if (type == 9) {
        return ((DMSText *)*it)->m_124;
    } else if (type == 10) {
        return ((DMSImage *)*it)->m_124;
    } else if (type == 12) {
        return ((DMSFunction *)*it)->m_124;
    } else if (type == 11) {
        return ((DMSRegion *)*it)->m_124;
    } else if (type == 17) {
        return ((DMSIntervalStepGugan *)*it)->m_124;
    } else if (type == 18) {
        return ((DMSCircleGugan *)*it)->m_124;
    } else if (type == 13) {
        return ((DMSAngle *)*it)->m_124;
    } else if (type == 19) {
        return ((DMSVariables *)*it)->m_124;
    } else if (type == 21) {
        return ((DMSVariables *)*it)->m_124;
    } else if (type == 20) {
        return ((DMSVariables *)*it)->m_124;
    } else if (type == 30) {
        return ((DMSVariables *)*it)->m_124;
    } else if (type == 22) {
        return ((DMSPluralNRoot *)*it)->m_124;
    } else if (type == 23) {
        return "trans";
    } else if (type == 24) {
        return "zoom";
    } else if (type == 25) {
        return "move";
    } else if (type == 26) {
        return ((DMSSolveFunctionRoot *)*it)->m_124;
    } else if (type == 27) {
        return ((DMSFunctionIntegral *)*it)->m_124;
    } else if (type == 28) {
        return ((DMSPntIterate *)*it)->m_124;
    } else if (type == 29) {
        return ((DMSThreePointsBow *)*it)->m_124;
    } else if (type == 31) {
        return ((DMSCtrlButton *)*it)->m_124;
    }
    return "";
}

QString DMSPropertyDlg::GetPAttrValue(QValueListIterator<QCanvasItem*> it)
{
    QString str;
    int rtti = (*it)->rtti();
    if ((rtti & 0xff00) == 0x300) {
        if ((rtti & 0xff0f) == 0x303)
            m_377 = true;
        else
            m_377 = false;
        str = GetAttrName(it, 1);
        if (str.length() != 0)
            return str;
    }
    return (const char *)0;
}

int DMSPropertyDlg::GetAttrValue(QValueListIterator<QCanvasItem*> it)
{
    QString str;
    int type;
    int ret;
    int rtti = (*it)->rtti();
    if ((rtti & 0xff00) == 0x300) {
        if ((rtti & 0xff0f) == 0x303) {
            m_377 = true;
            ret = 1;
            type = 1;
        } else {
            m_377 = false;
            ret = 1;
            type = 1;
        }
    } else if ((rtti & 0xff00) == 0x500) {
        int k = rtti & 0xfff0;
        if (k == 0x570) {
            if ((rtti & 0xffff) == 0x574) {
                ret = 17;
                type = 17;
            } else if ((rtti & 0xffff) == 0x573) {
                ret = 18;
                type = 18;
            } else
                return 0;
        } else if (k == 0x520) {
            if ((rtti & 0x52f) == 0x523) {
                m_380 = 1;
                ret = 16;
                type = 16;
            } else if ((rtti & 0x52f) == 0x525) {
                m_380 = 0;
                ret = 22;
                type = 22;
            } else if (((DMSVector *)*it)->m_496 == 1) {
                m_380 = 1;
                ret = 16;
                type = 16;
            } else {
                m_380 = 2;
                ret = 15;
                type = 15;
            }
        } else if (k == 0x510) {
            m_368 = 0;
            ret = 2;
            type = 2;
        } else if (k == 0x550) {
            m_368 = 1;
            ret = 2;
            type = 2;
        } else if (k == 0x530 || k == 0x540) {
            m_368 = 2;
            ret = 2;
            type = 2;
        } else {
            return 0;
        }
    } else if ((rtti & 0xff00) == 0x400) {
        if ((rtti & 0xfff0) == 0x420) {
            ret = 4;
            type = 4;
        } else if ((rtti & 0xfff0) == 0x430) {
            ret = 5;
            type = 5;
        } else {
            ret = 3;
            type = 3;
        }
    } else if ((rtti & 0xff00) == 0x600) {
        ret = 6;
        type = 6;
    } else if ((rtti & 0xff00) == 0x700) {
        int k = rtti & 0xfff0;
        if (k == 0x740)
            ret = 11;
        else
            ret = 7;
        m_384 = k;
        if (k == 0x730) {
            m_384 = 0;
        } else if (k == 0x720) {
            m_384 = 1;
        } else if (k == 0x710) {
            m_384 = rtti & 0xffff;
            if (m_384 == 0x711)
                m_384 = 1;
            else if (m_384 == 0x712)
                m_384 = 2;
        } else {
            m_384 = 100;
        }
        type = ret;
    } else if ((rtti & 0xff00) == 0x800) {
        int k = rtti & 0xfff0;
        if (k == 0x830) {
            m_372 = 0;
        } else if (k == 0x810) {
            if ((rtti & 0xffff) == 0x813)
                m_372 = 10;
            else
                m_372 = 1;
        } else {
            m_372 = 1;
        }
        if (m_372 == 10) {
            ret = 13;
            type = 13;
        } else {
            ret = 8;
            type = 8;
        }
    } else if ((rtti & 0xff00) == 0xb00) {
        if (rtti == 0xb01) {
            ret = 9;
            type = 9;
        } else if (rtti == 0xb02) {
            ret = 10;
            type = 10;
        } else
            return 0;
    } else if ((rtti & 0xff00) == 0xc00) {
        ret = rtti & 0xcf0;
        type = ret;
        if (ret == 0xc50) {
            ret = 12;
            type = 12;
        } else if (ret == 0xc20) {
            int k = ((DMSLink *)*it)->m_368 % 10;
            if (k == 1) {
                ret = 23;
                type = 23;
            } else if (k == 2) {
                ret = 24;
                type = 24;
            } else if (k == 3) {
                ret = 25;
                type = 25;
            }
        } else if (rtti == 0xc92) {
            ret = 26;
            type = 26;
        } else if (rtti == 0xc93) {
            ret = 27;
            type = 27;
        } else if (rtti == 0xc91) {
            ret = 28;
            type = 28;
        } else if (rtti == 0xc95) {
            ret = 29;
            type = 29;
        } else if (rtti == 0xca0) {
            ret = 31;
            type = 31;
        } else {
            return 0;
        }
    } else if ((rtti & 0xff00) == 0x900) {
        if ((rtti & 0xfff0) == 0x910)
            return 0;
        else if ((rtti & 0xfff0) == 0x920) {
            ret = 13;
            type = 13;
        } else
            return 0;
    } else if ((rtti & 0xff00) == 0xa00) {
        int k = rtti & 0xa0f;
        if (k == 0xa01) {
            ret = 19;
            type = 19;
        } else if (k == 0xa02) {
            ret = 21;
            type = 21;
        } else if (k == 0xa03 || k == 0xa04) {
            ret = 20;
            type = 20;
        } else if (k == 0xa05) {
            ret = 30;
            type = 30;
        } else
            return 0;
    } else {
        return 0;
    }
    str = GetAttrName(it, type);
    if (str.length() == 0)
        return 0;
    return ret;
}

void DMSPropertyDlg::PlaceBtnClicked()
{
    if (!m_364 || m_377 || !((DMSPoint *)*m_216)->m_412)
        return;
    if (GetAttrValue(m_216) == 1) {
        DMSSetPiontDlg *dialog = new DMSSetPiontDlg(ScreenXtoX(((DMSPoint *)*m_216)->m_368), ScreenYtoY(((DMSPoint *)*m_216)->m_376));
        if (dialog->exec(false) == 1) {
            double x = dialog->m_248;
            double y = dialog->m_256;
            ((DMSPoint *)*m_216)->setXY(dmsInt(XtoScreenX(x)), dmsInt(YtoScreenY(y)), true);
        }
        delete dialog;
    }
}

void DMSPropertyDlg::SetDotSizeClicked(int n)
{
    int type = GetAttrValue(m_216);
    if (type == 1) {
        ((DMSPoint *)*m_216)->setDmsLineWidth(n + 3);
    } else if (type == 9) {
        int size = fontSizes[n];
        QFont font2(m_280->m_224->font());
        font2.setPointSize(size);
        m_280->m_224->setFont(font2);
        ((DMSText *)*m_216)->setFont(font2);
    }
}

void DMSPropertyDlg::SetAngleFuncClicked(int n)
{
    int type = GetAttrValue(m_216);
    int kind = ((DMSAngle *)*m_216)->m_396;
    if (type == 8) {
        if (kind == 1) {
            ((DMSAngle *)*m_216)->setShowAngleText(n != 0);
        } else if (kind == 2) {
            ((DMSMeasureMentAngle *)*m_216)->m_444 = n;
            ((DMSMeasureMentAngle *)*m_216)->ComputePoint();
        }
    }
}

void DMSPropertyDlg::LineAraeFill(int n)
{
    if (GetAttrValue(m_216) == 2) {
        if (m_368 == 0)
            ((DMSZLine *)*m_216)->setLineFillType(n);
    }
}

void DMSPropertyDlg::SetFunctionClicked(int n)
{
    int type = GetAttrValue(m_216);
    if (type == 1) {
        if (n != 0)
            ((DMSPoint *)*m_216)->setExpressForm(n - 1);
        ((DMSPoint *)*m_216)->setDmsHideExp(n != 0);
    } else if (type == 2) {
        if (n != 0)
            ((DMSLine *)*m_216)->setExpressForm(n);
        ((DMSLine *)*m_216)->setDmsHideExp(n != 0);
    } else if (type == 3) {
        if (n != 0)
            ((DMSCircle *)*m_216)->setExpressForm((unsigned char)n - 1);
        ((DMSCircle *)*m_216)->setDmsHideExp(n);
    } else if (type == 6) {
        if (n != 0)
            ((DMSConicBase *)*m_216)->setExpressForm(n - 1);
        ((DMSConicBase *)*m_216)->setDmsHideExp(n != 0);
    }
}

void DMSPropertyDlg::FillModeClicked(int n)
{
    int mode = fillModes[n];
    int type = GetAttrValue(m_216);
    if (type == 3)
        ((DMSCircle *)*m_216)->setDmsRasterOp(mode);
    else if (type == 5)
        ((DMSFan *)*m_216)->setDmsRasterOp(mode);
    else if (type == 11)
        ((DMSRegion *)*m_216)->setDmsRasterOp(mode);
    else if (type == 29)
        ((DMSThreePointsBow *)*m_216)->setDmsRasterOp(mode);
}

void DMSPropertyDlg::SetFillTypeClicked(int n)
{
    Qt::BrushStyle style = (Qt::BrushStyle)fillStyles[n];
    int type = GetAttrValue(m_216);
    if (type == 3) {
        ((DMSCircle *)*m_216)->setDmsFillStyle(style);
        if (n != 0) {
            m_256->m_240->setCurrentItem(0);
            ((DMSCircle *)*m_216)->setDmsLineWidth(1);
        }
    } else if (type == 5) {
        ((DMSFan *)*m_216)->setDmsFillStyle(style);
        if (n != 0) {
            m_264->m_224->setCurrentItem(0);
            ((DMSFan *)*m_216)->setDmsLineWidth(1);
        }
    } else if (type == 11) {
        ((DMSRegion *)*m_216)->setDmsFillStyle(style);
    } else if (type == 29) {
        ((DMSThreePointsBow *)*m_216)->setDmsFillStyle(style);
    }
}

void DMSPropertyDlg::SetLineTypeClicked(int n)
{
    int type = GetAttrValue(m_216);
    if (type == 2) {
        ((DMSLine *)*m_216)->setDmsLineStyle((Qt::PenStyle)n);
    } else if (type == 4) {
        ((DMSArc *)*m_216)->setDmsArcStyle(n);
    } else if (type == 7) {
        if (m_384 == 0)
            ((DMS4P *)*m_216)->setPolygonLineStyle((Qt::PenStyle)n);
        else if (m_384 == 1)
            ((DMSPolygon *)*m_216)->setPolygonLineStyle((Qt::PenStyle)n);
        else if (m_384 == 2)
            ((DMSNP *)*m_216)->setPolygonLineStyle((Qt::PenStyle)n);
    } else if (type == 12) {
        ((DMSFunction *)*m_216)->setDmsLineStyle((Qt::PenStyle)n);
    }
}

void DMSPropertyDlg::SetLineWideClicked(int n)
{
    int width = n + 1;
    int type = GetAttrValue(m_216);
    if (type == 2) {
        ((DMSLine *)*m_216)->setDmsLineWidth(width);
        if (width != 1) {
            m_252->m_224->hide();
            m_252->m_228->hide();
        } else {
            m_252->m_224->show();
            m_252->m_228->show();
        }
    } else if (type == 3) {
        ((DMSCircle *)*m_216)->setDmsLineWidth(width);
        if (n != 0) {
            m_256->m_248->setCurrentItem(0);
            ((DMSCircle *)*m_216)->setDmsFillStyle(Qt::NoBrush);
        }
    } else if (type == 4) {
        ((DMSArc *)*m_216)->setDmsLineWidth(width);
    } else if (type == 5) {
        ((DMSFan *)*m_216)->setDmsLineWidth(width);
        if (n != 0) {
            m_264->m_228->setCurrentItem(0);
            ((DMSFan *)*m_216)->setDmsFillStyle(Qt::NoBrush);
        }
    } else if (type == 6) {
        ((DMSConicBase *)*m_216)->setDmsLineWidth(width);
    } else if (type == 7) {
        if (m_384 == 0)
            ((DMS4P *)*m_216)->setPolygonLineWidth(width);
        else if (m_384 == 1)
            ((DMSPolygon *)*m_216)->setPolygonLineWidth(width);
        else if (m_384 == 2)
            ((DMSNP *)*m_216)->setPolygonLineWidth(width);
    } else if (type == 8) {
        ((DMSAngle *)*m_216)->setDmsLineWidth(width);
    } else if (type == 29) {
        ((DMSThreePointsBow *)*m_216)->setDmsLineWidth(width);
    } else if (type == 12) {
        ((DMSFunction *)*m_216)->setDmsLineWidth(width);
    }
}

void DMSPropertyDlg::SetHideCValueClicked()
{
    if (GetAttrValue(m_216) == 1)
        ((DMSParameterPoint *)*m_216)->setExpShow(!m_248->m_200->isChecked());
}

void DMSPropertyDlg::SetMoveClicked()
{
    int type = GetAttrValue(m_216);
    if (type == 1)
        ((DMSPoint *)*m_216)->m_412 = m_248->m_208->isChecked();
    else if (type == 9)
        ((DMSText *)*m_216)->m_380 = !m_280->m_192->isChecked();
    else if (type == 10)
        ((DMSImage *)*m_216)->m_376 = !m_284->m_192->isChecked();
}

void DMSPropertyDlg::SetTraceFillClicked()
{
    int type = GetAttrValue(m_216);
    if (type == 1) {
    } else if (type == 3) {
        if (!m_256->m_200->isChecked())
            ((DMSCircle *)*m_216)->setDmsFillMode(0);
        else
            ((DMSCircle *)*m_216)->setDmsFillMode(2);
    }
}

void DMSPropertyDlg::SetTracePointClicked(int n)
{
    if (GetAttrValue(m_216) == 1) {
        if (n == 0)
            ((DMSPoint *)*m_216)->setDmsFillMode(0);
        else if (n == 1)
            ((DMSPoint *)*m_216)->setDmsFillMode(1);
        else
            ((DMSPoint *)*m_216)->setDmsFillMode(2);
    }
}

void DMSPropertyDlg::SetLengthClicked()
{
    if (GetAttrValue(m_216) == 15)
        ((DMSVector *)*m_216)->setDmsHideExp(m_300->m_196->isChecked());
}

void DMSPropertyDlg::SetTraceClicked()
{
    int type = GetAttrValue(m_216);
    if (type == 1) {
        ((DMSPoint *)*m_216)->setDmsTrace(m_248->m_196->isChecked());
        if (m_248->m_196->isChecked())
            m_248->m_204->show();
        else
            m_248->m_204->hide();
    } else if (type == 2) {
        ((DMSLine *)*m_216)->setDmsTrace(m_252->m_196->isChecked());
    } else if (type == 3) {
        ((DMSCircle *)*m_216)->setDmsTrace(m_256->m_196->isChecked());
        if (m_256->m_196->isChecked())
            m_256->m_200->show();
        else
            m_256->m_200->hide();
    } else if (type == 4) {
        ((DMSArc *)*m_216)->setDmsTrace(m_260->m_196->isChecked());
    } else if (type == 5) {
        ((DMSFan *)*m_216)->setDmsTrace(m_264->m_196->isChecked());
    } else if (type == 6) {
        ((DMSConicBase *)*m_216)->setDmsTrace(m_268->m_196->isChecked());
    } else if (type == 12) {
        ((DMSFunction *)*m_216)->setDmsTrace(m_292->m_196->isChecked());
    }
}

void DMSPropertyDlg::SetRoomClicked(double min, double max, double step, double value, int move, int show)
{
    int type = GetAttrValue(m_216);
    if (type == 17) {
        ((DMSIntervalStepGugan *)*m_216)->setIntervalMinX(min);
        ((DMSIntervalStepGugan *)*m_216)->setIntervalMaxX(max);
        ((DMSIntervalStepGugan *)*m_216)->setIntervalStep(step);
        ((DMSIntervalStepGugan *)*m_216)->m_536 = move;
        ((DMSIntervalStepGugan *)*m_216)->setLength(value);
    } else if (type == 18) {
        ((DMSCircleGugan *)*m_216)->m_488 = AngleToArc(min);
        ((DMSCircleGugan *)*m_216)->m_496 = AngleToArc(max);
        ((DMSCircleGugan *)*m_216)->m_504 = AngleToArc(step);
        ((DMSCircleGugan *)*m_216)->m_480 = move;
        ((DMSCircleGugan *)*m_216)->setAngle(value);
        ((DMSCircleGugan *)*m_216)->m_476 = show;
    }
    m_376 = true;
}

void DMSPropertyDlg::SetTitleClicked(bool on)
{
    int type = GetAttrValue(m_216);
    if (type == 1) {
        ((DMSPoint *)*m_216)->setDmsHideName(on);
    } else if (type == 2) {
        ((DMSLine *)*m_216)->setDmsHideName(on);
    } else if (type == 15) {
        ((DMSVector *)*m_216)->setDmsHideName(on);
    } else if (type == 16) {
        ((DMSVector *)*m_216)->setDmsHideName(on);
    } else if (type == 3) {
        ((DMSCircle *)*m_216)->setDmsHideName(on);
    } else if (type == 4) {
        ((DMSArc *)*m_216)->setDmsHideName(on);
    } else if (type == 5) {
        ((DMSFan *)*m_216)->setDmsHideName(on);
    } else if (type == 6) {
        ((DMSConicBase *)*m_216)->setDmsHideName(on);
    } else if (type == 8) {
        ((DMSAngle *)*m_216)->setDmsHideName(on);
    } else if (type == 14) {
        return;
    } else if (type == 13) {
        ((DMSAngle *)*m_216)->setDmsHideName(on);
    } else if (type == 22) {
        ((DMSPluralNRoot *)*m_216)->setDmsHideName(on);
    } else if (type == 29) {
        ((DMSThreePointsBow *)*m_216)->setDmsHideName(on);
    }
}

void DMSPropertyDlg::SetObjchkClicked()
{
    bool on HOST_ZERO;
    int type = GetAttrValue(m_216);
    if (type == 1) {
        on = m_248->m_192->isChecked();
        if (!on)
            m_248->m_188->setChecked(false);
        ((DMSPoint *)*m_216)->setDmsHideAndEnable(on);
    } else if (type == 2) {
        on = m_252->m_188->isChecked();
        if (!on)
            m_252->m_192->setChecked(false);
        ((DMSLine *)*m_216)->setDmsHideAndEnable(on);
    } else if (type == 15) {
        on = m_300->m_188->isChecked();
        if (!on)
            m_300->m_192->setChecked(false);
        ((DMSVector *)*m_216)->setDmsHideAndEnable(on);
    } else if (type == 3) {
        on = m_256->m_188->isChecked();
        if (!on)
            m_256->m_192->setChecked(false);
        ((DMSCircle *)*m_216)->setDmsHideAndEnable(on);
    } else if (type == 4) {
        on = m_260->m_188->isChecked();
        if (!on)
            m_260->m_192->setChecked(false);
        ((DMSArc *)*m_216)->setDmsHideAndEnable(on);
    } else if (type == 5) {
        on = m_264->m_188->isChecked();
        if (!on)
            m_264->m_192->setChecked(false);
        ((DMSFan *)*m_216)->setDmsHideAndEnable(on);
    } else if (type == 6) {
        on = m_268->m_188->isChecked();
        if (!on)
            m_268->m_192->setChecked(false);
        ((DMSConicBase *)*m_216)->setDmsHideAndEnable(on);
    } else if (type == 7) {
        on = m_272->m_188->isChecked();
        if (m_384 == 0)
            ((DMS4P *)*m_216)->setDmsHideAndEnable(on);
        else if (m_384 == 1)
            ((DMSPolygon *)*m_216)->setDmsHideAndEnable(on);
        else if (m_384 == 2)
            ((DMSNP *)*m_216)->setDmsHideAndEnable(on);
    } else if (type == 8) {
        on = m_276->m_188->isChecked();
        if (!on)
            m_276->m_192->setChecked(false);
        ((DMSAngle *)*m_216)->setDmsHideAndEnable(on);
    } else if (type == 9) {
        on = m_280->m_188->isChecked();
        ((DMSText *)*m_216)->setDmsHideAndEnable(on);
    } else if (type == 10) {
        on = m_284->m_188->isChecked();
        ((DMSImage *)*m_216)->setDmsHideAndEnable(on);
    } else if (type == 11) {
        on = m_288->m_188->isChecked();
        ((DMSRegion *)*m_216)->setDmsHideAndEnable(on);
    } else if (type == 16) {
        on = m_304->m_188->isChecked();
        if (!on)
            m_304->m_192->setChecked(false);
        ((DMSVector *)*m_216)->setDmsHideAndEnable(on);
    } else if (type == 14) {
        return;
    } else if (type == 13) {
        on = m_312->m_188->isChecked();
        if (!on)
            m_312->m_192->setChecked(false);
        ((DMSAngle *)*m_216)->setDmsHideAndEnable(on);
    } else if (type == 12) {
        on = m_292->m_188->isChecked();
        ((DMSFunction *)*m_216)->setDmsHideAndEnable(on);
    } else if (type == 19) {
        on = m_320->m_188->isChecked();
        ((DMSVariables *)*m_216)->setDmsHideAndEnable(on);
    } else if (type == 20 || type == 30) {
        on = m_324->m_188->isChecked();
        ((DMSVariables *)*m_216)->setDmsHideAndEnable(on);
    } else if (type == 21) {
        on = m_328->m_188->isChecked();
        ((DMSVariables *)*m_216)->setDmsHideAndEnable(on);
    } else if (type == 22) {
        on = m_332->m_188->isChecked();
        if (!on)
            m_332->m_192->setChecked(false);
        ((DMSPluralNRoot *)*m_216)->setDmsHideAndEnable(on);
    } else if (type == 26) {
        on = m_348->m_188->isChecked();
        ((DMSSolveFunctionRoot *)*m_216)->setDmsHideAndEnable(on);
    } else if (type == 27) {
        on = m_352->m_188->isChecked();
        ((DMSFunctionIntegral *)*m_216)->setDmsHideAndEnable(on);
    } else if (type == 29) {
        on = m_264->m_188->isChecked();
        if (!on)
            m_264->m_192->setChecked(false);
        ((DMSThreePointsBow *)*m_216)->setDmsHideAndEnable(on);
    } else {
        return;
    }
    if (!on)
        SetTitleClicked(false);
}

void DMSPropertyDlg::SetFillColorClicked(QLabel *label)
{
    QColor color;
    color = label->backgroundColor();
    NK2ColorDialog *dialog = new NK2ColorDialog(color, (QWidget *)parent());
    if (dialog->exec() == 1) {
        color = dialog->selectedColor();
        label->setBackgroundColor(color);
        int type = GetAttrValue(m_216);
        if (type == 3) {
            ((DMSCircle *)*m_216)->setDmsFillColor(color);
        } else if (type == 5) {
            ((DMSFan *)*m_216)->setDmsFillColor(color);
        } else if (type == 11) {
            ((DMSRegion *)*m_216)->setDmsFillColor(color);
        } else if (type == 29) {
            ((DMSThreePointsBow *)*m_216)->setDmsFillColor(color);
        }
    }
    delete dialog;
}

void DMSPropertyDlg::SetColorClicked(QLabel *label)
{
    QColor color;
    color = label->backgroundColor();
    NK2ColorDialog *dialog = new NK2ColorDialog(color, (QWidget *)parent());
    if (dialog->exec() == 1) {
        color = dialog->selectedColor();
        label->setBackgroundColor(color);
        int type = GetAttrValue(m_216);
        if (type == 1) {
            ((DMSPoint *)*m_216)->setDmsColor(color);
            ((DMSPoint *)*m_216)->m_245 = false;
        } else if (type == 2) {
            ((DMSLine *)*m_216)->setDmsColor(color);
            ((DMSLine *)*m_216)->m_245 = false;
        } else if (type == 15) {
            ((DMSVector *)*m_216)->setDmsColor(color);
        } else if (type == 16) {
            ((DMSVector *)*m_216)->setDmsColor(color);
        } else if (type == 3) {
            ((DMSCircle *)*m_216)->setDmsColor(color);
            ((DMSCircle *)*m_216)->m_245 = false;
        } else if (type == 4) {
            ((DMSArc *)*m_216)->setDmsColor(color);
        } else if (type == 5) {
            ((DMSFan *)*m_216)->setDmsColor(color);
        } else if (type == 6) {
            ((DMSConicBase *)*m_216)->setDmsColor(color);
        } else if (type == 7) {
            if (m_384 == 1)
                ((DMSPolygon *)*m_216)->setPolygonColor(color);
            else if (m_384 == 0)
                ((DMS4P *)*m_216)->setPolygonColor(color);
            else if (m_384 == 2)
                ((DMSNP *)*m_216)->setPolygonColor(color);
        } else if (type == 8) {
            ((DMSAngle *)*m_216)->setDmsColor(color);
        } else if (type == 9) {
            ((DMSText *)*m_216)->setDmsColor(color);
            QPalette palette(m_280->m_224->palette());
            palette.setColor(QColorGroup::Background, QColor(color));
            m_280->m_224->setPalette(palette);
        } else if (type == 11) {
            ((DMSRegion *)*m_216)->setDmsColor(color);
        } else if (type == 12) {
            ((DMSFunction *)*m_216)->setDmsColor(color);
        } else if (type == 22) {
            ((DMSPluralNRoot *)*m_216)->setDmsColor(color);
        } else if (type == 29) {
            ((DMSThreePointsBow *)*m_216)->setDmsColor(color);
        }
    }
    delete dialog;
}

QValueListIterator<QCanvasItem*> DMSPropertyDlg::FindItemObj(int *count, int index, int type)
{
    for (QValueListIterator<QCanvasItem *> it = m_420.begin(); it != m_420.end(); ++it) {
        if (GetAttrValue(it) == type) {
            (*count)++;
            if (*count > index)
                return it;
        }
    }
    return 0;
}

QValueListIterator<QCanvasItem*> DMSPropertyDlg::GetListAttr(int index)
{
    QValueListIterator<QCanvasItem *> it;
    int count = 0;
    for (int i = 0; i < 31; i++) {
        it = FindItemObj(&count, index, i + 1);
        if (count > index)
            return it;
    }
    return 0;
}

int DMSPropertyDlg::InsertItemObj(int type, int index, bool init)
{
    QString prefix;
    QString name;
    int count = 0;
    for (QValueListIterator<QCanvasItem *> it = m_420.begin(); it != m_420.end(); ++it) {
        if (GetAttrValue(it) == type) {
            if (type == 2)
                prefix = lineNames[m_368];
            else
                prefix = attrNames[type];
            name = GetAttrName(it, type);
            if (init)
                m_228->insertItem(tr(prefix.latin1()) + QTextCodec::codecForName("GBK")->toUnicode(name.latin1()), index);
            else
                m_228->insertItem(tr(prefix.latin1()) + QTextCodec::codecForName("GBK")->toUnicode(name.latin1()), index);
            index++;
            count++;
        }
    }
    return count;
}

void DMSPropertyDlg::SetStartPlaceClicked(int n)
{
    QString str;
    QValueListIterator<QCanvasItem *> it;
    int type = GetAttrValue(m_216);
    if (n != 0) {
        int count = 0;
        for (it = m_420.begin(); it != m_420.end(); ++it) {
            if (GetAttrValue(it) == 1) {
                str = ((DMSPropertyDlg *)parent())->GetAttrName(it, 1);
                if (str.length() != 0) {
                    count++;
                    if (count == n)
                        break;
                }
            }
        }
    }
    switch (type) {
    case 9:
        if (n == 0)
            ((DMSText *)*m_216)->disableDMSPoint();
        else
            ((DMSText *)*m_216)->setDMSPoint((DMSPoint *)*it);
        break;
    case 10:
        if (n == 0)
            ((DMSImage *)*m_216)->disableDMSPoint();
        else
            ((DMSImage *)*m_216)->setDMSPoint((DMSPoint *)*it);
        break;
    }
}

void DMSPropertyDlg::SetConicExpClicked(QLabel *label)
{
    DMSFunctionConic *conic = (DMSFunctionConic *)*m_216;
    DMSFunctionConicDlg *dialog = new DMSFunctionConicDlg(0, 0, true);
    dialog->setInput(QTextCodec::codecForName("GBK")->toUnicode(QString(conic->m_1892).latin1()));
    if (dialog->exec(false) == 1) {
        conic->setFunctionConicStr(QString(dialog->m_212));
        conic->drawFunctionConic();
        ((DMSPropertyConicDlg *)label->parent())->m_232->setText(QTextCodec::codecForName("GBK")->toUnicode(QString(conic->m_1892).latin1()));
    }
    delete dialog;
    if (conic->canvas())
        conic->canvas()->update();
    qDebug("edit conic");
}

DMSPropertyLabelDlg::DMSPropertyLabelDlg(QValueListIterator<QCanvasItem*> valueListIterator, QCanvasItemList items, QWidget *parent2, const char *name)
    : QFrame(parent2, name)
{
    m_188 = new QCheckBox(tr("显示对象"), this);
    m_192 = new QCheckBox(tr("显示标题"), this);
    connect(m_188, SIGNAL(clicked()), parent(), SLOT(SetObjchkClicked()));
    connect(m_192, SIGNAL(toggled(bool)), parent(), SLOT(SetTitleClicked(bool)));
}

DMSPropertyVectorDlg::DMSPropertyVectorDlg(QValueListIterator<QCanvasItem*> valueListIterator, QCanvasItemList items, QWidget *parent2, const char *name)
    : QFrame(parent2, name)
{
    m_188 = new QCheckBox(tr("显示对象"), this);
    m_192 = new QCheckBox(tr("显示标题"), this);
    m_196 = new QCheckBox(tr("显示向量值"), this);
    m_200 = new QLabel(tr("颜色:"), this);
    m_204 = new PressLabel(QTextCodec::codecForName("GBK")->toUnicode("    "), this);
    connect(m_188, SIGNAL(clicked()), parent(), SLOT(SetObjchkClicked()));
    connect(m_192, SIGNAL(toggled(bool)), parent(), SLOT(SetTitleClicked(bool)));
    connect(m_204, SIGNAL(clicked(QLabel *)), parent(), SLOT(SetColorClicked(QLabel *)));
    connect(m_196, SIGNAL(clicked()), parent(), SLOT(SetLengthClicked( )));
}

void DMSPropertyButtonDlg::relabelClicked()
{
    if (m_224) {
        CDInputDialog *dialog = new CDInputDialog(m_224->getText(), 1, this, "", true);
        dialog->SetCaption(tr("修改标签"));
        dialog->SetLabel(tr("输入新标签:"));
        dialog->setIm(31, 1);
        dialog->showMaximized();
        if (gScreenFlag == 1)
            dialog->move(80, 16);
        if (dialog->exec(false) == 1) {
            QString str = dialog->m_220->text();
            m_224->setText(str);
            m_196->setText(m_224->getText());
        }
        delete dialog;
    }
}

void DMSPropertyButtonDlg::InitUI(QValueListIterator<QCanvasItem*> it, QCanvasItemList items, int index, int kind)
{
    DMSCtrlButton *button = (DMSCtrlButton *)*it;
    bool shown = button->m_117;
    m_224 = button;
    m_188->setChecked(shown);
    m_196->setText(m_224->getText());
    m_196->m_204 = true;
    if (m_224->m_356 == 1) {
        m_204->setText(tr("显示隐藏按钮"));
        m_196->m_204 = false;
        m_208->hide();
        m_212->hide();
        m_216->hide();
        m_220->hide();
    } else if (m_224->m_356 == 2) {
        m_204->setText(tr("动画按钮"));
        m_208->show();
        m_212->show();
        m_216->show();
        m_220->show();
        m_220->setCurrentItem(m_224->m_404);
        m_212->setCurrentItem(m_224->m_400);
    } else if (m_224->m_356 == 3) {
        m_204->setText(tr("移动按钮"));
        m_208->hide();
        m_212->hide();
        m_216->show();
        m_220->show();
        m_220->setCurrentItem(m_224->m_404);
    }
}

DMSPropertyButtonDlg::DMSPropertyButtonDlg(QValueListIterator<QCanvasItem*> valueListIterator, QCanvasItemList items, QWidget *parent, const char *name)
    : QFrame(parent, name)
{
    m_188 = new QCheckBox(tr("显示对象"), this);
    m_192 = new QLabel(tr("标签:"), this);
    m_196 = new PressLineEdit(this);
    m_196->setReadOnly(true);
    m_200 = new QLabel(tr("类型:"), this);
    m_204 = new QLabel(this);
    m_216 = new QLabel(tr("速度:"), this);
    m_220 = new QComboBox(false, this);
    m_220->insertItem(QTextCodec::codecForName("GBK")->toUnicode("慢速"), 0);
    m_220->insertItem(QTextCodec::codecForName("GBK")->toUnicode("中速"), 1);
    m_220->insertItem(QTextCodec::codecForName("GBK")->toUnicode("快速"), 2);
    m_208 = new QLabel(tr("方向:"), this);
    m_212 = new QComboBox(false, this);
    m_212->insertItem(QTextCodec::codecForName("GBK")->toUnicode("向前"), 0);
    m_212->insertItem(QTextCodec::codecForName("GBK")->toUnicode("向后"), 1);
    QBoxLayout *layout = new QHBoxLayout();
    layout->addSpacing(10);
    layout->addWidget(m_188);
    layout->addStretch();
    QBoxLayout *layout2 = new QHBoxLayout();
    layout2->addSpacing(10);
    layout2->addWidget(m_192);
    layout2->addWidget(m_196);
    layout2->addStretch();
    QBoxLayout *layout3 = new QHBoxLayout();
    layout3->addSpacing(10);
    layout3->addWidget(m_200);
    layout3->addWidget(m_204);
    layout3->addStretch();
    QBoxLayout *layout4 = new QHBoxLayout();
    layout4->addSpacing(10);
    layout4->addWidget(m_216);
    layout4->addWidget(m_220);
    layout4->addStretch();
    QBoxLayout *layout5 = new QHBoxLayout();
    layout5->addSpacing(10);
    layout5->addWidget(m_208);
    layout5->addWidget(m_212);
    layout5->addStretch();
    QBoxLayout *layout6 = new QVBoxLayout(this);
    layout6->addLayout(layout);
    layout6->addSpacing(5);
    layout6->addLayout(layout2);
    layout6->addSpacing(5);
    layout6->addLayout(layout3);
    layout6->addSpacing(5);
    layout6->addLayout(layout4);
    layout6->addSpacing(5);
    layout6->addLayout(layout5);
    layout6->addStretch();
    m_224 = 0;
    connect(m_188, SIGNAL(clicked()), this, SLOT(setObjShowClicked()));
    connect(m_220, SIGNAL(activated(int)), this, SLOT(setSpeed(int)));
    connect(m_212, SIGNAL(activated(int)), this, SLOT(setDirect(int)));
    connect(m_196, SIGNAL(clicked()), this, SLOT(relabelClicked()));
}

void DMSPropertyAreaDlg::InitUI(QValueListIterator<QCanvasItem*> it, QCanvasItemList items, int index)
{
    bool on HOST_ZERO;
    m_188->setGeometry(0, 0, 80, 21);
    on = ((DMSRegion *)*it)->m_164;
    m_188->setChecked(on);
    m_204->setGeometry(0, 42, 30, 21);
    m_208->setGeometry(30, 44, 40, 16);
    m_208->setBackgroundColor(((DMSRegion *)*it)->dmsFillColor());
    m_212->move(0, 67);
    m_212->setFixedSize(m_212->sizeHint());
    m_216->setGeometry(m_212->x() + m_212->width(), m_212->y(), 115, 21);
    m_216->clear();
    int style = ((DMSRegion *)*it)->m_140;
    int current = 0;
    for (int i = 0; i < 10; i++) {
        m_216->insertItem(tr(fillStyleNames[i].latin1()), i);
        if (style == fillStyles[i])
            current = i;
    }
    m_216->setCurrentItem(current);
    m_220->move(0, 92);
    m_220->setFixedSize(m_220->sizeHint());
    m_224->move(m_220->x() + m_220->width(), m_220->y());
    m_224->setFixedSize(115, 21);
    m_224->clear();
    for (int i = 0; i < 2; i++)
        m_224->insertItem(tr(fillModeNames[i].latin1()));
    int mode = -1;
    if (((DMSRegion *)*it)->m_120 == 0)
        mode = 0;
    else if (((DMSRegion *)*it)->m_120 == 2)
        mode = 1;
    if (mode != -1)
        m_224->setCurrentItem(mode);
}

DMSPropertyAreaDlg::DMSPropertyAreaDlg(QValueListIterator<QCanvasItem*> valueListIterator, QCanvasItemList items, QWidget *parent2, const char *name)
    : QFrame(parent2, name)
{
    m_188 = new QCheckBox(tr("显示对象"), this);
    m_204 = new QLabel(tr("填色:"), this);
    m_208 = new PressLabel(QTextCodec::codecForName("GBK")->toUnicode("    "), this);
    m_212 = new QLabel(tr("填充类型:"), this);
    m_216 = new QComboBox(false, this);
    m_220 = new QLabel(tr("填充模式:"), this);
    m_224 = new QComboBox(false, this);
    connect(m_188, SIGNAL(clicked()), parent(), SLOT(SetObjchkClicked()));
    connect(m_208, SIGNAL(clicked(QLabel *)), parent(), SLOT(SetFillColorClicked(QLabel *)));
    connect(m_216, SIGNAL(activated (int)), parent(), SLOT(SetFillTypeClicked(int)));
    connect(m_224, SIGNAL(activated (int)), parent(), SLOT(FillModeClicked(int)));
}

void DMSPropertyPicDlg::InitUI(QValueListIterator<QCanvasItem*> it, QCanvasItemList items, int index)
{
    bool on HOST_ZERO;
    QString str;
    DMSPoint *point;
    m_188->setGeometry(0, 0, 80, 21);
    on = ((DMSImage *)*it)->m_164;
    m_188->setChecked(on);
    m_192->setGeometry(0, 26, 80, 21);
    on = ((DMSImage *)*it)->m_376 == 0;
    m_192->setChecked(on);
    m_200->setGeometry(0, 52, 40, 21);
    m_204->setGeometry(50, 52, 90, 21);
    if (((DMSImage *)*it)->m_384)
        point = ((DMSImage *)*it)->m_380;
    else
        point = 0;
    m_204->clear();
    m_204->insertItem(tr("不关联"), 0);
    int n = 1;
    int current = 0;
    for (QValueListIterator<QCanvasItem *> i = items.begin(); i != items.end(); ++i) {
        str = ((DMSPropertyDlg *)parent()->parent())->GetPAttrValue(i);
        if (str.length() != 0) {
            if (point == (DMSPoint *)*i)
                current = n;
            m_204->insertItem(str, n);
            n++;
        }
    }
    m_204->setCurrentItem(current);
}

DMSPropertyPicDlg::DMSPropertyPicDlg(QValueListIterator<QCanvasItem*> valueListIterator, QCanvasItemList items, QWidget *parent2, const char *name)
    : QFrame(parent2, name)
{
    m_188 = new QCheckBox(tr("显示对象"), this);
    m_192 = new QCheckBox(tr("固定对象"), this);
    m_200 = new QLabel(tr("起点:"), this);
    m_204 = new QComboBox(false, this);
    connect(m_188, SIGNAL(clicked()), parent(), SLOT(SetObjchkClicked()));
    connect(m_192, SIGNAL(clicked()), parent(), SLOT(SetMoveClicked()));
    connect(m_204, SIGNAL(activated(int)), parent(), SLOT(SetStartPlaceClicked(int)));
}

void DMSPropertyTextDlg::InitUI(QValueListIterator<QCanvasItem*> it, QCanvasItemList items, int index)
{
    bool on HOST_ZERO;
    QColor color;
    QString str;
    QCanvasItemList list = items;
    DMSPoint *point;
    m_188->setGeometry(0, 0, 80, 21);
    on = ((DMSText *)*it)->m_164;
    m_188->setChecked(on);
    m_192->setGeometry(0, 26, 80, 21);
    on = ((DMSText *)*it)->m_380 == 0;
    m_192->setChecked(on);
    m_220->setBackgroundColor(Qt::blue);
    m_220->setGeometry(0, 78, 30, 21);
    QString text = ((DMSText *)*it)->text();
    m_224->setText(text);
    m_224->setMaxLength(100);
    m_224->setGeometry(30, 78, 140, 21);
    m_224->m_204 = false;
    m_224->setReadOnly(true);
    m_224->setFont(((DMSText *)*it)->font());
    m_216->setGeometry(0, 104, 40, 21);
    m_228->setGeometry(40, 104, 26, 19);
    m_228->setFont(QFont("times", 14, QFont::Bold));
    m_232->setGeometry(80, 104, 26, 19);
    m_232->setFont(QFont("times", 14, QFont::Normal, true));
    m_200->setGeometry(0, 130, 30, 21);
    m_204->setGeometry(30, 132, 40, 16);
    color = ((DMSText *)*it)->dmsColor();
    m_204->setBackgroundColor(color);
    m_236->setGeometry(90, 130, 30, 21);
    m_240->setGeometry(120, 130, 50, 21);
    int current = 0;
    m_240->clear();
    QFont font = ((DMSText *)*it)->font();
    int size = font.pointSize();
    for (int i = 0; i < 9; i++) {
        int number = fontSizes[i];
        str.setNum(number);
        m_240->insertItem(str, i);
        if (number <= size)
            current = i;
    }
    m_240->setCurrentItem(current);
    m_208->setGeometry(0, 52, 40, 21);
    m_212->setGeometry(50, 52, 90, 21);
    if (((DMSText *)*it)->m_388)
        point = ((DMSText *)*it)->m_384;
    else
        point = 0;
    m_212->clear();
    m_212->insertItem(tr("不关联"), 0);
    int n = 1;
    current = 0;
    for (QValueListIterator<QCanvasItem *> i = list.begin(); i != list.end(); ++i) {
        str = ((DMSPropertyDlg *)parent()->parent())->GetPAttrValue(i);
        if (str.length() != 0) {
            if (point == (DMSPoint *)*i)
                current = n;
            m_212->insertItem(QTextCodec::codecForName("GBK")->toUnicode(str.latin1()), n);
            n++;
        }
    }
    m_212->setCurrentItem(current);
}

DMSPropertyTextDlg::DMSPropertyTextDlg(QValueListIterator<QCanvasItem*> valueListIterator, QCanvasItemList items, QWidget *parent2, const char *name)
    : QFrame(parent2, name)
{
    m_188 = new QCheckBox(tr("显示对象"), this);
    m_192 = new QCheckBox(tr("固定对象"), this);
    m_200 = new QLabel(tr("颜色:"), this);
    m_204 = new PressLabel(QTextCodec::codecForName("GBK")->toUnicode("    "), this);
    m_208 = new QLabel(tr("起点:"), this);
    m_212 = new QComboBox(false, this);
    m_220 = new PressLabel(tr("编辑:"), this);
    m_224 = new PressLineEdit("", this);
    m_216 = new QLabel(tr("字体:"), this);
    m_228 = new QPushButton(tr("B"), this, "ColorBtn");
    m_232 = new QPushButton(tr("/"), this, "ColorBtn");
    m_236 = new QLabel(tr("大小:"), this);
    m_240 = new QComboBox(false, this);
    connect(m_188, SIGNAL(clicked()), parent(), SLOT(SetObjchkClicked()));
    connect(m_192, SIGNAL(clicked()), parent(), SLOT(SetMoveClicked()));
    connect(m_212, SIGNAL(activated(int)), parent(), SLOT(SetStartPlaceClicked(int)));
    connect(m_228, SIGNAL(clicked()), parent(), SLOT(BoldBtnClicked()));
    connect(m_232, SIGNAL(clicked()), parent(), SLOT(XietiBtnClicked()));
    connect(m_204, SIGNAL(clicked(QLabel *)), parent(), SLOT(SetColorClicked(QLabel *)));
    connect(m_240, SIGNAL(activated(int)), parent(), SLOT(SetDotSizeClicked(int)));
    connect(m_220, SIGNAL(clicked(QLabel *)), parent(), SLOT(SetFuncClicked(QLabel *)));
    connect(m_224, SIGNAL(clicked()), this, SLOT(testFuncClicked()));
    connect(this, SIGNAL(signalLineeditClick(QLabel *)), parent(), SLOT(SetFuncClicked(QLabel *)));
}

void DMSPropertyAngleDlg::InitUI(QValueListIterator<QCanvasItem*> it, QCanvasItemList items, int index)
{
    bool on HOST_ZERO;
    m_188->setGeometry(0, 0, 80, 21);
    on = ((DMSAngle *)*it)->m_164;
    m_188->setChecked(on);
    m_192->setGeometry(0, 21, 80, 21);
    on = ((DMSAngle *)*it)->m_116;
    m_192->setChecked(on);
    m_196->setGeometry(0, 47, 30, 21);
    m_200->setGeometry(30, 47, 40, 16);
    QColor color = ((DMSAngle *)*it)->dmsColor();
    m_200->setBackgroundColor(color);
    m_212->setGeometry(0, 99, 58, 21);
    m_216->setGeometry(58, 99, 100, 21);
    m_216->clear();
    int kind = ((DMSAngle *)*it)->m_396;
    int value = 0;
    if (kind != 0) {
        m_212->show();
        m_216->show();
        if (kind == 1) {
            m_216->insertItem(tr("不显示"), 0);
            m_216->insertItem(tr("显示"), 1);
            value = ((DMSAngle *)*it)->m_392;
        } else {
            m_216->insertItem(tr("显示角度"), 0);
            m_216->insertItem(tr("显示弧度"), 1);
            value = ((DMSMeasureMentAngle *)*it)->m_444;
        }
        if (value >= 2)
            value = 0;
    } else {
        m_212->hide();
        m_216->hide();
    }
    m_216->setCurrentItem(value);
}

DMSPropertyAngleDlg::DMSPropertyAngleDlg(QValueListIterator<QCanvasItem*> valueListIterator, QCanvasItemList items, QWidget *parent2, const char *name)
    : QFrame(parent2, name)
{
    m_188 = new QCheckBox(tr("显示对象"), this);
    m_192 = new QCheckBox(tr("显示标题"), this);
    m_196 = new QLabel(tr("颜色:"), this);
    m_200 = new PressLabel(QTextCodec::codecForName("GBK")->toUnicode("    "), this);
    m_212 = new QLabel(tr("角度显示:"), this);
    m_216 = new QComboBox(false, this);
    connect(m_188, SIGNAL(clicked()), parent(), SLOT(SetObjchkClicked()));
    connect(m_192, SIGNAL(toggled(bool)), parent(), SLOT(SetTitleClicked(bool)));
    connect(m_200, SIGNAL(clicked(QLabel *)), parent(), SLOT(SetColorClicked(QLabel *)));
    connect(m_216, SIGNAL(activated( int)), parent(), SLOT(SetAngleFuncClicked(int)));
}

DMSPropertyPolygonDlg::DMSPropertyPolygonDlg(QValueListIterator<QCanvasItem*> valueListIterator, QCanvasItemList items, QWidget *parent2, const char *name)
    : QFrame(parent2, name)
{
    m_188 = new QCheckBox(tr("显示对象"), this);
    m_196 = new QLabel(tr("颜色:"), this);
    m_200 = new PressLabel(QTextCodec::codecForName("GBK")->toUnicode("    "), this);
    m_204 = new QLabel(tr("线宽:"), this);
    m_208 = new QComboBox(false, this);
    connect(m_188, SIGNAL(clicked()), parent(), SLOT(SetObjchkClicked()));
    connect(m_208, SIGNAL(activated( int)), parent(), SLOT(SetLineWideClicked( int)));
    connect(m_200, SIGNAL(clicked(QLabel *)), parent(), SLOT(SetColorClicked(QLabel *)));
}

void DMSPropertyConicDlg::InitUI(QValueListIterator<QCanvasItem*> it, QCanvasItemList items, int index)
{
    bool on HOST_ZERO;
    QColor color;
    int width HOST_ZERO;
    m_188->setGeometry(0, 0, 80, 21);
    on = ((DMSConicBase *)*it)->m_164;
    m_188->setChecked(on);
    m_192->setGeometry(90, 0, 80, 21);
    on = ((DMSConicBase *)*it)->m_116;
    m_192->setChecked(on);
    m_196->setGeometry(0, 21, 80, 21);
    on = ((DMSConicBase *)*it)->m_132;
    m_196->setChecked(on);
    m_220->setGeometry(0, 47, 30, 21);
    m_224->setGeometry(30, 47, 40, 21);
    m_224->clear();
    for (int i = 1; i < 5; i++)
        m_224->insertItem(digits[i], i - 1);
    width = ((DMSConicBase *)*it)->m_84 - 1;
    if (width < 0 || width > 9)
        width = 0;
    m_224->setCurrentItem(width);
    m_204->setGeometry(90, 47, 30, 21);
    m_208->setGeometry(120, 49, 40, 16);
    color = ((DMSConicBase *)*it)->dmsColor();
    m_208->setBackgroundColor(color);
    m_212->setGeometry(0, 73, 40, 21);
    m_216->setGeometry(40, 73, 126, 21);
    m_216->clear();
    m_216->insertItem(tr("不显示"), 0);
    m_216->insertItem(tr("ax^2+bxy+cy^2+dx+ey=f"), 1);
    m_216->insertItem(tr("标准几何量"), 2);
    int form = ((DMSConicBase *)*it)->m_212 ? ((DMSConicBase *)*it)->m_72 + 1 : 0;
    m_216->setCurrentItem(form);
}

DMSPropertyConicDlg::DMSPropertyConicDlg(QValueListIterator<QCanvasItem*> valueListIterator, QCanvasItemList items, QWidget *parent2, const char *name)
    : QFrame(parent2, name)
{
    m_188 = new QCheckBox(tr("显示对象"), this);
    m_192 = new QCheckBox(tr("显示标题"), this);
    m_196 = new QCheckBox(tr("显示轨迹"), this);
    m_204 = new QLabel(tr("颜色:"), this);
    m_208 = new PressLabel(QTextCodec::codecForName("GBK")->toUnicode("    "), this);
    m_212 = new QLabel(tr("方程式:"), this);
    m_216 = new QComboBox(false, this);
    m_220 = new QLabel(tr("线宽:"), this);
    m_224 = new QComboBox(false, this);
    m_228 = new PressLabel(tr("表达式:"), this);
    m_228->setFixedSize(40, 20);
    m_228->move(m_212->x(), 100);
    m_228->setBackgroundColor(Qt::blue);
    m_232 = new PressLineEdit("", this);
    m_232->setFixedSize(120, 20);
    m_232->move(42, 100);
    m_232->setReadOnly(true);
    connect(m_188, SIGNAL(clicked()), parent(), SLOT(SetObjchkClicked()));
    connect(m_192, SIGNAL(toggled(bool)), parent(), SLOT(SetTitleClicked(bool)));
    connect(m_196, SIGNAL(clicked()), parent(), SLOT(SetTraceClicked()));
    connect(m_216, SIGNAL(activated (int)), parent(), SLOT(SetFunctionClicked(int)));
    connect(m_224, SIGNAL(activated( int)), parent(), SLOT(SetLineWideClicked( int)));
    connect(m_208, SIGNAL(clicked(QLabel *)), parent(), SLOT(SetColorClicked(QLabel *)));
    connect(m_228, SIGNAL(clicked(QLabel *)), parent(), SLOT(SetConicExpClicked(QLabel *)));
    connect(m_232, SIGNAL(clicked()), this, SLOT(testFuncClicked()));
    connect(this, SIGNAL(signalLineeditClick(QLabel *)), parent(), SLOT(SetConicExpClicked(QLabel *)));
}

void DMSPropertySectorDlg::InitUI(QValueListIterator<QCanvasItem*> it, QCanvasItemList items, int index)
{
    QColor color;
    int width HOST_ZERO;
    DMSBaseAttribute *attr;
    if ((*it)->rtti() == 3221)
        attr = (DMSThreePointsBow *)*it;
    else
        attr = (DMSFan *)*it;
    m_188->setGeometry(0, 0, 80, 21);
    m_188->setChecked(attr->m_164);
    m_192->setGeometry(90, 0, 80, 21);
    m_192->setChecked(attr->m_116);
    m_208->setGeometry(0, 21, 30, 21);
    m_212->setGeometry(30, 23, 40, 16);
    color = attr->dmsColor();
    m_212->setBackgroundColor(color);
    m_216->move(m_212->x() + m_212->width() + 6, m_212->y());
    m_216->setFixedSize(m_216->sizeHint());
    m_220->move(m_216->x() + m_216->width(), m_216->y());
    m_220->setFixedSize(40, 16);
    color = attr->dmsFillColor();
    m_220->setBackgroundColor(color);
    m_244->setGeometry(0, 44, m_244->sizeHint().width(), 21);
    m_228->setGeometry(m_244->x() + m_244->width(), 44, 118, 21);
    m_228->clear();
    int style = attr->m_140;
    int current = 0;
    for (int i = 0; i < 10; i++) {
        m_228->insertItem(tr(fillStyleNames[i].latin1()), i);
        if (style == fillStyles[i])
            current = i;
    }
    m_232->move(0, 66);
    m_232->setFixedSize(m_232->sizeHint());
    m_236->move(m_232->x() + m_232->width(), m_232->y());
    m_236->setFixedSize(118, 20);
    m_236->clear();
    for (int i = 0; i < 2; i++)
        m_236->insertItem(tr(fillModeNames[i].latin1()));
    int mode = -1;
    if (attr->m_120 == 0)
        mode = 0;
    else if (attr->m_120 == 2)
        mode = 1;
    if (mode != -1)
        m_236->setCurrentItem(mode);
    m_240->setGeometry(0, 90, 30, 21);
    m_224->setGeometry(30, 90, 56, 21);
    m_224->clear();
    for (int i = 1; i < 5; i++)
        m_224->insertItem(digits[i], i - 1);
    width = attr->m_84 - 1;
    if (width < 0 || width > 9)
        width = 0;
    m_224->setCurrentItem(width);
    m_228->setCurrentItem(current);
    if (current != 0) {
        m_224->setCurrentItem(0);
        attr->setDmsLineWidth(1);
    }
    m_248->setGeometry(0, 115, 210, 70);
    m_248->setFont(QFont("times", 14, QFont::Normal));
    m_196->setGeometry(10, 20, 80, 21);
    m_196->setChecked(attr->m_132);
    if ((*it)->rtti() == 3221) {
        m_248->hide();
        m_196->hide();
    } else {
        m_248->show();
        m_196->show();
    }
}

DMSPropertySectorDlg::DMSPropertySectorDlg(QValueListIterator<QCanvasItem*> valueListIterator, QCanvasItemList items, QWidget *parent2, const char *name)
    : QFrame(parent2, name)
{
    m_188 = new QCheckBox(tr("显示对象"), this);
    m_192 = new QCheckBox(tr("显示标题"), this);
    m_208 = new QLabel(tr("颜色:"), this);
    m_212 = new PressLabel(QTextCodec::codecForName("GBK")->toUnicode("    "), this);
    m_216 = new QLabel(tr("填色:"), this);
    m_220 = new PressLabel(QTextCodec::codecForName("GBK")->toUnicode("    "), this);
    m_240 = new QLabel(tr("线宽:"), this);
    m_224 = new QComboBox(false, this);
    m_244 = new QLabel(tr("填充类型:"), this);
    m_228 = new QComboBox(false, this);
    m_232 = new QLabel(tr("填充模式:"), this);
    m_236 = new QComboBox(false, this);
    m_248 = new QGroupBox(tr("轨迹属性"), this);
    m_196 = new QCheckBox(tr("显示轨迹"), m_248);
    connect(m_188, SIGNAL(clicked()), parent(), SLOT(SetObjchkClicked()));
    connect(m_192, SIGNAL(toggled(bool)), parent(), SLOT(SetTitleClicked(bool)));
    connect(m_196, SIGNAL(clicked()), parent(), SLOT(SetTraceClicked()));
    connect(m_224, SIGNAL(activated( int)), parent(), SLOT(SetLineWideClicked( int)));
    connect(m_212, SIGNAL(clicked(QLabel *)), parent(), SLOT(SetColorClicked(QLabel *)));
    connect(m_220, SIGNAL(clicked(QLabel *)), parent(), SLOT(SetFillColorClicked(QLabel *)));
    connect(m_228, SIGNAL(activated (int)), parent(), SLOT(SetFillTypeClicked(int)));
    connect(m_236, SIGNAL(activated (int)), parent(), SLOT(FillModeClicked(int)));
}

DMSPropertyArcDlg::DMSPropertyArcDlg(QValueListIterator<QCanvasItem*> valueListIterator, QCanvasItemList items, QWidget *parent2, const char *name)
    : QFrame(parent2, name)
{
    m_188 = new QCheckBox(tr("显示对象"), this);
    m_192 = new QCheckBox(tr("显示标题"), this);
    m_196 = new QCheckBox(tr("显示轨迹"), this);
    m_200 = new QLabel(tr("颜色:"), this);
    m_204 = new PressLabel(QTextCodec::codecForName("GBK")->toUnicode("    "), this);
    m_208 = new QLabel(tr("线宽:"), this);
    m_212 = new QComboBox(false, this);
    m_216 = new QLabel(tr("线型:"), this);
    m_220 = new QComboBox(false, this);
    connect(m_188, SIGNAL(clicked()), parent(), SLOT(SetObjchkClicked()));
    connect(m_192, SIGNAL(toggled(bool)), parent(), SLOT(SetTitleClicked(bool)));
    connect(m_196, SIGNAL(clicked()), parent(), SLOT(SetTraceClicked()));
    connect(m_212, SIGNAL(activated( int)), parent(), SLOT(SetLineWideClicked( int)));
    connect(m_220, SIGNAL(activated (int)), parent(), SLOT(SetLineTypeClicked(int)));
    connect(m_204, SIGNAL(clicked(QLabel *)), parent(), SLOT(SetColorClicked(QLabel *)));
}

void DMSPropertyCircleDlg::InitUI(QValueListIterator<QCanvasItem*> it, QCanvasItemList items, int index)
{
    bool on HOST_ZERO;
    int width HOST_ZERO;
    m_188->setGeometry(0, 0, 80, 21);
    on = ((DMSCircle *)*it)->m_164;
    m_188->setChecked(on);
    m_192->setGeometry(90, 0, 80, 21);
    on = ((DMSCircle *)*it)->m_116;
    m_192->setChecked(on);
    m_212->move(0, 21);
    m_212->setFixedSize(m_212->sizeHint());
    m_216->move(m_212->width(), m_212->y());
    m_216->setFrameStyle(34);
    m_216->setFixedSize(20, 16);
    QColor color = ((DMSCircle *)*it)->dmsColor();
    m_216->setBackgroundColor(color);
    m_220->move(m_216->x() + m_216->width() + 2, m_212->y());
    m_220->setFixedSize(m_220->sizeHint());
    m_224->move(m_220->x() + m_220->width() + 2, m_220->y());
    m_224->setFixedSize(20, 16);
    color = ((DMSCircle *)*it)->dmsFillColor();
    m_224->setBackgroundColor(color);
    m_236->move(m_224->x() + m_224->width() + 2, m_224->y());
    m_236->setFixedSize(m_236->sizeHint());
    m_240->move(m_236->x() + m_236->width(), m_236->y());
    m_240->setFixedSize(40, 16);
    m_240->clear();
    for (int i = 1; i < 5; i++)
        m_240->insertItem(digits[i], i - 1);
    width = ((DMSCircle *)*it)->m_84 - 1;
    if (width < 0 || width > 9)
        width = 0;
    m_240->setCurrentItem(width);
    m_244->move(0, 42);
    m_244->setFixedSize(m_244->sizeHint());
    m_248->move(m_244->x() + m_244->width(), m_244->y());
    m_248->setFixedSize(100, 20);
    m_248->clear();
    int style = ((DMSCircle *)*it)->m_140;
    int current = 0;
    for (int i = 0; i < 10; i++) {
        m_248->insertItem(tr(fillStyleNames[i].latin1()), i);
        if (style == fillStyles[i])
            current = i;
    }
    m_248->setCurrentItem(current);
    if (current != 0) {
        m_240->setCurrentItem(0);
        ((DMSCircle *)*it)->setDmsLineWidth(1);
    }
    m_252->move(0, 63);
    m_252->setFixedSize(m_252->sizeHint());
    m_256->move(m_252->x() + m_252->width(), 63);
    m_256->setFixedSize(100, 20);
    m_256->clear();
    for (int i = 0; i < 2; i++)
        m_256->insertItem(tr(fillModeNames[i].latin1()));
    int mode = -1;
    int rasterOp = ((DMSCircle *)*it)->m_120;
    if (rasterOp == 0)
        mode = 0;
    else if (rasterOp == 2)
        mode = 1;
    if (mode != -1)
        m_256->setCurrentItem(mode);
    m_228->setGeometry(0, 90, 40, 21);
    m_232->setGeometry(40, 90, 130, 21);
    m_232->clear();
    m_232->insertItem(tr("不显示"));
    m_232->insertItem(tr("显示"));
    int form = ((DMSCircle *)*it)->m_212 ? ((DMSCircle *)*it)->m_72 + 1 : 0;
    m_232->setCurrentItem(form);
    m_260->setGeometry(0, 115, 210, 70);
    m_260->setFont(QFont("times", 14, QFont::Normal));
    m_196->setGeometry(10, 20, 80, 21);
    on = ((DMSCircle *)*it)->m_132;
    m_196->setChecked(on);
    m_200->setGeometry(100, 20, 80, 21);
    if (((DMSCircle *)*it)->m_228 == 0)
        m_200->setChecked(false);
    else
        m_200->setChecked(true);
    if (m_196->isChecked())
        m_200->show();
    else
        m_200->hide();
}

DMSPropertyCircleDlg::DMSPropertyCircleDlg(QValueListIterator<QCanvasItem*> valueListIterator, QCanvasItemList items, QWidget *parent2, const char *name)
    : QFrame(parent2, name)
{
    m_188 = new QCheckBox(tr("显示对象"), this);
    m_192 = new QCheckBox(tr("显示标题"), this);
    m_212 = new QLabel(tr("颜色:"), this);
    m_216 = new PressLabel(QTextCodec::codecForName("GBK")->toUnicode("    "), this);
    m_220 = new QLabel(tr("填色:"), this);
    m_224 = new PressLabel(QTextCodec::codecForName("GBK")->toUnicode("    "), this);
    m_228 = new QLabel(tr("方程式:"), this);
    m_232 = new QComboBox(false, this);
    m_236 = new QLabel(tr("线宽:"), this);
    m_240 = new QComboBox(false, this);
    m_244 = new QLabel(tr("填充类型:"), this);
    m_248 = new QComboBox(false, this);
    m_252 = new QLabel(tr("填充模式:"), this);
    m_256 = new QComboBox(false, this);
    m_260 = new QGroupBox(tr("轨迹属性"), this);
    m_196 = new QCheckBox(tr("显示轨迹"), m_260);
    m_200 = new QCheckBox(tr("填充轨迹"), m_260);
    connect(m_188, SIGNAL(clicked()), parent(), SLOT(SetObjchkClicked()));
    connect(m_192, SIGNAL(toggled(bool)), parent(), SLOT(SetTitleClicked(bool)));
    connect(m_196, SIGNAL(clicked()), parent(), SLOT(SetTraceClicked()));
    connect(m_200, SIGNAL(clicked()), parent(), SLOT(SetTraceFillClicked()));
    connect(m_216, SIGNAL(clicked(QLabel *)), parent(), SLOT(SetColorClicked(QLabel *)));
    connect(m_224, SIGNAL(clicked(QLabel *)), parent(), SLOT(SetFillColorClicked(QLabel *)));
    connect(m_232, SIGNAL(activated (int)), parent(), SLOT(SetFunctionClicked(int)));
    connect(m_240, SIGNAL(activated( int)), parent(), SLOT(SetLineWideClicked( int)));
    connect(m_248, SIGNAL(activated (int)), parent(), SLOT(SetFillTypeClicked(int)));
    connect(m_256, SIGNAL(activated (int)), parent(), SLOT(FillModeClicked(int)));
}

DMSPropertyLineDlg::DMSPropertyLineDlg(QValueListIterator<QCanvasItem*> valueListIterator, QCanvasItemList items, QWidget *parent2, const char *name)
    : QFrame(parent2, name)
{
    m_188 = new QCheckBox(tr("显示对象"), this);
    m_192 = new QCheckBox(tr("显示标题"), this);
    m_196 = new QCheckBox(tr("显示轨迹"), this);
    m_200 = new QLabel(tr("颜色:"), this);
    m_204 = new PressLabel(QTextCodec::codecForName("GBK")->toUnicode("    "), this);
    m_208 = new QLabel(tr("方程式:"), this);
    m_212 = new QComboBox(false, this);
    m_216 = new QLabel(tr("线宽:"), this);
    m_220 = new QComboBox(false, this);
    m_224 = new QLabel(tr("线型:"), this);
    m_228 = new QComboBox(false, this);
    m_232 = new QLabel(tr("区域显示:"), this);
    m_236 = new QComboBox(false, this);
    connect(m_188, SIGNAL(clicked()), parent(), SLOT(SetObjchkClicked()));
    connect(m_192, SIGNAL(toggled(bool)), parent(), SLOT(SetTitleClicked(bool)));
    connect(m_196, SIGNAL(clicked()), parent(), SLOT(SetTraceClicked()));
    connect(m_204, SIGNAL(clicked(QLabel *)), parent(), SLOT(SetColorClicked(QLabel *)));
    connect(m_212, SIGNAL(activated (int)), parent(), SLOT(SetFunctionClicked(int)));
    connect(m_220, SIGNAL(activated( int)), parent(), SLOT(SetLineWideClicked( int)));
    connect(m_228, SIGNAL(activated (int)), parent(), SLOT(SetLineTypeClicked(int)));
    connect(m_236, SIGNAL(activated (int)), parent(), SLOT(LineAraeFill(int)));
}

DMSPropertyPointDlg::DMSPropertyPointDlg(QValueListIterator<QCanvasItem*> valueListIterator, QCanvasItemList items, QWidget *parent2, const char *name)
    : QFrame(parent2, name)
{
    m_192 = new QCheckBox(tr("显示对象"), this);
    m_188 = new QCheckBox(tr("显示标题"), this);
    m_208 = new QCheckBox(tr("可拖动点"), this);
    m_200 = new QCheckBox(tr("显示坐标值"), this);
    m_220 = new QLabel(tr("颜色:"), this);
    m_224 = new PressLabel(this);
    m_212 = new QLabel(tr("显示坐标:"), this);
    m_216 = new QComboBox(false, this);
    m_236 = new QLabel(tr("点大小:"), this);
    m_240 = new QComboBox(false, this);
    m_228 = new PressLabel(tr("坐标:"), this);
    m_232 = new PressLineEdit(this);
    m_244 = new QGroupBox(tr("轨迹属性"), this);
    m_196 = new QCheckBox(tr("显示轨迹"), m_244);
    m_204 = new QComboBox(false, m_244);
    connect(m_192, SIGNAL(clicked()), parent(), SLOT(SetObjchkClicked()));
    connect(m_188, SIGNAL(toggled(bool)), parent(), SLOT(SetTitleClicked(bool)));
    connect(m_196, SIGNAL(clicked()), parent(), SLOT(SetTraceClicked()));
    connect(m_204, SIGNAL(activated(int)), parent(), SLOT(SetTracePointClicked(int)));
    connect(m_208, SIGNAL(clicked()), parent(), SLOT(SetMoveClicked()));
    connect(m_200, SIGNAL(clicked()), parent(), SLOT(SetHideCValueClicked()));
    connect(m_224, SIGNAL(clicked(QLabel *)), parent(), SLOT(SetColorClicked(QLabel *)));
    connect(m_216, SIGNAL(activated ( int)), parent(), SLOT(SetFunctionClicked(int)));
    connect(m_240, SIGNAL(activated ( int)), parent(), SLOT(SetDotSizeClicked(int)));
    connect(m_228, SIGNAL(clicked(QLabel *)), parent(), SLOT(SetFuncClicked(QLabel *)));
    connect(m_232, SIGNAL(clicked()), this, SLOT(testFuncClicked()));
    connect(this, SIGNAL(signalLineeditClick(QLabel *)), parent(), SLOT(SetFuncClicked(QLabel *)));
}

void DMSPropertyDlg::SetAttrName(QValueListIterator<QCanvasItem*> it, int type, QString name)
{
    if (type == 1) {
        ((DMSPoint *)*it)->setDmsNameStr(name);
    } else if (type == 2) {
        ((DMSLine *)*it)->setDmsNameStr(name);
    } else if (type == 15) {
        ((DMSVector *)*it)->setDmsNameStr(name);
    } else if (type == 16) {
        ((DMSVector *)*it)->setDmsNameStr(name);
    } else if (type == 3) {
        ((DMSCircle *)*it)->setDmsNameStr(name);
    } else if (type == 4) {
        ((DMSArc *)*it)->setDmsNameStr(name);
    } else if (type == 5) {
        ((DMSFan *)*it)->setDmsNameStr(name);
    } else if (type == 6) {
        ((DMSConicBase *)*it)->setDmsNameStr(name);
    } else if (type == 7) {
        ((DMSPolygon *)*it)->setDmsNameStr(name);
    } else if (type == 8) {
        ((DMSAngle *)*it)->setDmsNameStr(name);
    } else if (type == 9) {
#ifdef __mips__
        // Vendor bug: the wrong class, so the name is written 8 bytes before its place.
        ((DMSAngle *)*it)->setDmsNameStr(name);
#else
        ((DMSText *)*it)->setDmsNameStr(name);
#endif
    } else if (type == 11) {
        ((DMSRegion *)*it)->setDmsNameStr(name);
    } else if (type == 17) {
        ((DMSIntervalStepGugan *)*it)->setDmsNameStr(name);
    } else if (type == 18) {
        ((DMSCircleGugan *)*it)->setDmsNameStr(name);
    } else if (type == 22) {
        ((DMSPluralNRoot *)*it)->setDmsNameStr(name);
    } else if (type == 13) {
        ((DMSAngle *)*it)->setDmsNameStr(name);
    } else if (type == 31) {
        ((DMSCtrlButton *)*it)->setDmsNameStr(name);
    }
}

int DMSPropertyDlg::ReplaceName(QString oldName, QString newName)
{
    QString str;
    int kind = m_368;
    for (QValueListIterator<QCanvasItem *> it = m_420.begin(); it != m_420.end(); ++it) {
        int type = GetAttrValue(it);
        if (type != 0) {
            str = GetAttrName(it, type);
            if (oldName == QTextCodec::codecForName("GBK")->toUnicode(str.latin1())) {
                if (!NameResult(type)) {
                    SetAttrName(it, type, QTextCodec::codecForName("GBK")->fromUnicode(newName));
                    int pos = 0;
                    for (int i = 0; i < 31; i++)
                        pos += InsertItemObj(i + 1, pos, false);
                    m_368 = kind;
                }
                return 1;
            }
        }
    }
    return 0;
}

void DMSPropertyDlg::RenameObjectClicked()
{
    QString name;
    QString other;
    int index = m_228->currentItem();
    if (!m_364)
        return;
    int type = GetAttrValue(m_216);
    if (NameResult(type))
        return;
    name = GetAttrName(m_216, type);
    CDInputDialog *dialog = new CDInputDialog(QTextCodec::codecForName("GBK")->toUnicode(name.latin1()), 1, this, "", true);
    dialog->SetCaption(tr("修改名称"));
    dialog->SetLabel(tr("输入新名称:"));
    dialog->setIm(31, 1);
    dialog->showMaximized();
    if (gScreenFlag == 1)
        dialog->move(80, 16);
    if (dialog->exec(false) == 1) {
        QString str;
        str = dialog->m_220->text();
        if (str.length() != 0) {
            int rename = 1;
            if (nameCollionCheck(str) != 0) {
                rename = 0;
                if (name != str) {
                    int i = 0;
                    while (true) {
                        QString num;
                        num.setNum(i);
                        other = str + num;
                        if (nameCollionCheck(other) == 0)
                            break;
                        i++;
                    }
                    QString msg = tr("是否把现有的名称:") + str;
                    msg += tr("\n改为新的名称:") + other;
                    if (QMessageBox::information(this, tr("与现有的名称重名"), msg, tr("确认"), tr("取消"), 0, 0, 1) == 0) {
                        if (ReplaceName(str, other) != 0)
                            rename = 2;
                    }
                }
            }
            if (rename) {
                removeObjectName(name);
                if (type == 2)
                    str = tr(lineNames[m_368].latin1());
                else
                    str = tr(attrNames[type].latin1());
                str += dialog->m_220->text();
                m_228->changeItem(str, index);
                str = QTextCodec::codecForName("GBK")->fromUnicode(dialog->m_220->text());
                SetAttrName(m_216, type, str);
                m_388 = true;
            }
        }
    }
    delete dialog;
}

void DMSPropertyPointDlg::InitUI(QValueListIterator<QCanvasItem*> it, QCanvasItemList items, int index, bool param)
{
    bool on HOST_ZERO;
    QString str("");
    int width HOST_ZERO;
    m_192->setGeometry(0, 0, 80, 21);
    on = ((DMSPoint *)*it)->m_164;
    m_192->setChecked(on);
    m_188->setGeometry(90, 0, 80, 21);
    on = ((DMSPoint *)*it)->m_116;
    m_188->setChecked(on);
    m_208->setGeometry(0, 21, 80, 21);
    on = ((DMSPoint *)*it)->m_412 != 0;
    m_208->setChecked(on);
    m_200->setGeometry(0, 21, 80, 21);
#ifndef __mips__
    if (!param)     // vendor: reads behind an ordinary point; the box is hidden then
        on = true;
    else
#endif
    on = !((DMSParameterPoint *)*it)->getExpShow();
    m_200->setChecked(on);
    if (((DMSPoint *)*it)->m_416) {
        if (!param) {
            m_208->hide();
            m_200->hide();
        } else {
            m_208->hide();
            m_200->show();
        }
    } else {
        m_208->show();
        m_200->hide();
    }
    m_236->setGeometry(0, 44, 40, 21);
    m_240->setGeometry(40, 44, 40, 21);
    m_240->clear();
    for (int i = 3; i < 10; i++)
        m_240->insertItem(digits[i], i - 3);
    width = ((DMSPoint *)*it)->m_84 - 3;
    if (width < 0 || width > 7)
        width = 0;
    m_240->setCurrentItem(width);
    m_220->setGeometry(90, 44, 30, 21);
    m_224->setGeometry(120, 46, 40, 16);
    QColor color = ((DMSPoint *)*it)->dmsColor();
    m_224->setBackgroundColor(color);
    m_212->setGeometry(0, 66, 60, 21);
    m_216->setGeometry(60, 66, 100, 21);
    m_216->clear();
    m_216->insertItem(tr("不显示"), 0);
    m_216->insertItem(tr("显示直角坐标"), 1);
    m_216->insertItem(tr("显示极坐标"), 2);
    int form = ((DMSPoint *)*it)->m_212 ? ((DMSPoint *)*it)->m_72 + 1 : 0;
    m_216->setCurrentItem(form);
    m_228->setBackgroundColor(Qt::blue);
    m_228->setGeometry(0, 88, 45, 21);
    m_232->setGeometry(45, 88, 120, 21);
    if (param) {
        m_228->show();
        m_232->show();
        str = "(" + QString(((DMSParameterPoint *)*it)->m_488) + "," + QString(((DMSParameterPoint *)*it)->m_496) + ")";
    } else {
        m_228->hide();
        m_232->hide();
    }
    m_232->setText(QTextCodec::codecForName("GBK")->toUnicode(str.latin1()));
    m_232->setReadOnly(true);
    m_244->setGeometry(0, 110, 210, 55);
    m_244->setFont(QFont("times", 14, QFont::Normal));
    m_196->setGeometry(10, 14, 80, 21);
    on = ((DMSPoint *)*it)->m_132;
    m_196->setChecked(on);
    m_204->setGeometry(85, 14, 80, 21);
    m_204->clear();
    m_204->insertItem(tr("点轨迹"), 0);
    m_204->insertItem(tr("线型轨迹"), 1);
    int mode;
    if (((DMSPoint *)*it)->m_228 == 0)
        mode = 0;
    else if (((DMSPoint *)*it)->m_228 == 1)
        mode = 1;
    else
        mode = 2;
    m_204->setCurrentItem(mode);
    if (m_196->isChecked())
        m_204->show();
    else
        m_204->hide();
}

static QImage qembed_findImage_utility(const QString &name)
{
    if (!QFile::exists(QPEApplication::qpeDir().append("pics/np1000/dms/") + name + ".png"))
        printf("no file'image name =%s\n", name.latin1());
    return QImage(QPEApplication::qpeDir().append("pics/np1000/dms/") + name + ".png");
}

DMSPropertyFuncDlg::DMSPropertyFuncDlg(QValueListIterator<QCanvasItem*> valueListIterator, QCanvasItemList items, QWidget *parent2, const char *name)
    : QFrame(parent2, name)
{
    m_188 = new QCheckBox(tr("显示对象"), this);
    m_192 = 0;
    m_200 = new PressLabel(tr("函数:"), this);
    m_204 = new PressLineEdit(this);
    m_208 = new QLabel(tr("颜色:"), this);
    m_212 = new PressLabel(QTextCodec::codecForName("GBK")->toUnicode("    "), this);
    m_196 = new QCheckBox(tr("显示轨迹"), this);
    m_216 = new QLabel(tr("线宽:"), this);
    m_220 = new QComboBox(false, this);
    m_224 = new QLabel(tr("线型:"), this);
    m_228 = new QComboBox(false, this);
    QString str;
    m_220->clear();
    for (int i = 1; i < 5; i++) {
        str = digits[i];
        m_220->insertItem(QTextCodec::codecForName("GBK")->toUnicode(str.latin1()), i - 1);
    }
    m_228->clear();
    m_228->insertItem("");
    for (int i = 0; i < 5; i++) {
        QPixmap pixmap;
        pixmap.convertFromImage(qembed_findImage_utility(lineStyles[i]));
        m_228->insertItem(pixmap);
    }
    connect(m_188, SIGNAL(clicked()), parent(), SLOT(SetObjchkClicked()));
    connect(m_200, SIGNAL(clicked(QLabel *)), parent(), SLOT(SetFuncClicked(QLabel *)));
    connect(m_204, SIGNAL(clicked()), this, SLOT(testFuncClicked()));
    connect(this, SIGNAL(signalLineeditClick(QLabel *)), parent(), SLOT(SetFuncClicked(QLabel *)));
    connect(m_212, SIGNAL(clicked(QLabel *)), parent(), SLOT(SetColorClicked(QLabel *)));
    connect(m_196, SIGNAL(clicked()), parent(), SLOT(SetTraceClicked()));
    m_192 = new QCheckBox(tr("显示名称"), this);
    connect(m_192, SIGNAL(clicked()), parent(), SLOT(SetObjectNameClicked()));
    connect(m_220, SIGNAL(activated( int)), parent(), SLOT(SetLineWideClicked( int)));
    connect(m_228, SIGNAL(activated (int)), parent(), SLOT(SetLineTypeClicked(int)));
}

void DMSPropertyArcDlg::InitUI(QValueListIterator<QCanvasItem*> it, QCanvasItemList items, int index)
{
    bool on HOST_ZERO;
    QColor color;
    m_188->setGeometry(0, 0, 80, 21);
    on = ((DMSArc *)*it)->m_164;
    m_188->setChecked(on);
    m_192->setGeometry(90, 0, 80, 21);
    on = ((DMSArc *)*it)->m_116;
    m_192->setChecked(on);
    m_196->setGeometry(0, 21, 80, 21);
    on = ((DMSArc *)*it)->m_132;
    m_196->setChecked(on);
    m_200->setGeometry(0, 42, 30, 21);
    m_204->setGeometry(30, 44, 40, 16);
    color = ((DMSArc *)*it)->dmsColor();
    m_204->setBackgroundColor(color);
    m_208->setGeometry(0, 73, 30, 21);
    m_212->setGeometry(30, 73, 40, 21);
    m_212->clear();
    for (int i = 1; i < 5; i++)
        m_212->insertItem(digits[i], i - 1);
    m_212->setCurrentItem(((DMSArc *)*it)->getDmsArcStyle());
    m_216->setGeometry(0, 99, 30, 21);
    m_220->setGeometry(30, 99, 90, 21);
    m_220->insertItem("", 0);
    for (int i = 0; i < 2; i++) {
        QPixmap pixmap;
        pixmap.convertFromImage(qembed_findImage_utility(lineStyles[i]));
        m_220->insertItem(pixmap, i + 1);
    }
    m_220->setMaxCount(5);
    m_220->setCurrentItem(((DMSArc *)*it)->m_88);
}

void DMSPropertyLineDlg::InitUI(QValueListIterator<QCanvasItem*> it, QCanvasItemList items, int index)
{
    bool on HOST_ZERO;
    QString str;
    int width HOST_ZERO;
    m_188->setGeometry(0, 0, 80, 21);
    on = ((DMSLine *)*it)->m_164;
    m_188->setChecked(on);
    m_192->setGeometry(90, 0, 80, 21);
    on = ((DMSLine *)*it)->m_116;
    m_192->setChecked(on);
    m_196->setGeometry(0, 21, 80, 21);
    on = ((DMSLine *)*it)->m_132;
    m_196->setChecked(on);
    m_200->setGeometry(90, 21, 30, 21);
    m_204->setGeometry(120, 23, 40, 16);
    QColor color = ((DMSLine *)*it)->dmsColor();
    m_204->setBackgroundColor(color);
    m_208->setGeometry(0, 47, 40, 21);
    m_212->setGeometry(40, 47, 120, 21);
    m_212->clear();
    m_212->insertItem(tr("不显示"), 0);
    m_212->insertItem(tr("显示"));
    if (((DMSLine *)*it)->m_212)
        width = ((DMSLine *)*it)->m_72;
    else
        width = 0;
    m_212->setCurrentItem(width);
    m_216->setGeometry(0, 73, 30, 21);
    m_220->setGeometry(30, 73, 40, 21);
    m_220->clear();
    for (int i = 1; i < 5; i++) {
        str = digits[i];
        m_220->insertItem(QTextCodec::codecForName("GBK")->toUnicode(str.latin1()), i - 1);
    }
    width = ((DMSLine *)*it)->m_84;
    if (width - 1 < 0 || width - 1 > 9)
        width = 1;
    m_220->setCurrentItem(width - 1);
    m_224->setGeometry(0, 99, 30, 21);
    m_228->setGeometry(30, 99, 90, 21);
    m_228->clear();
    m_228->insertItem("");
    for (int i = 0; i < 5; i++) {
        QPixmap pixmap;
        pixmap.convertFromImage(qembed_findImage_utility(lineStyles[i]));
        m_228->insertItem(pixmap);
    }
    m_228->setCurrentItem(((DMSLine *)*it)->m_88);
    if (width == 1) {
        m_224->show();
        m_228->show();
    } else {
        m_224->hide();
        m_228->hide();
    }
    if ((*it)->rtti() == 1297 || (*it)->rtti() == 1302 || (*it)->rtti() == 1303) {
        m_232->move(0, 125);
        m_232->setFixedSize(m_232->sizeHint());
        m_236->move(m_232->x() + m_232->width() + 2, m_232->y());
        m_236->setFixedSize(115, 21);
        m_236->clear();
        QString names[3] = { QObject::tr("不显示"), "", "" };
        QString express = ((DMSLine *)*it)->getSpecExpress();
        names[1] = express + ">0";
        names[2] = express + "<0";
        for (int i = 0; i < 3; i++)
            m_236->insertItem(tr(names[i].latin1()));
        m_232->show();
        m_236->show();
        m_236->setCurrentItem(((DMSZLine *)*it)->getLineFillType());
    } else {
        m_232->hide();
        m_236->hide();
    }
}

void DMSPropertyDlg::initUI(QCanvasItemList items)
{
    m_220 = new QGroupBox(tr("对象"), this);
    m_220->setGeometry(5, 5, 90, 206);
    m_220->setFont(QFont("times", 14, QFont::Normal));
    m_224 = new QGroupBox(tr("属性设置"), this);
    m_224->setGeometry(100, 5, 220, 185);
    m_224->setFont(QFont("times", 14, QFont::Normal));
    m_228 = new DMSListBox(this);
    m_228->setGeometry(10, 20, 80, 161);
    int pos = 0;
    for (int i = 0; i < 31; i++)
        pos += InsertItemObj(i + 1, pos, true);
    m_228->setCurrentItem(0);
    QPixmap pixmap;
    pixmap.convertFromImage(qembed_findImage_utility("edit"));
    m_232 = new DmsSkinButton(this, pixmap, pixmap, pixmap, "", true);
    m_232->setGeometry(20, 184, 25, 23);
    m_232->setFont(QFont("times", 14, QFont::Normal));
    pixmap.convertFromImage(qembed_findImage_utility("rename"));
    m_236 = new DmsSkinButton(this, pixmap, pixmap, pixmap, "", true);
    m_236->setGeometry(57, 184, 25, 23);
    m_236->setFont(QFont("times", 14, QFont::Normal));
    m_240 = new QPushButton(tr("关闭"), this, "EnterBtn");
    m_240->setGeometry(260, 190, 40, 23);
    m_240->setFont(QFont("times", 14, QFont::Normal));
    connect(m_232, SIGNAL(clicked()), this, SLOT(PlaceBtnClicked()));
    connect(m_236, SIGNAL(clicked()), this, SLOT(RenameObjectClicked()));
    connect(m_240, SIGNAL(clicked()), this, SLOT(enterBtnClicked()));
    connect(m_228, SIGNAL(highlighted( int)), this, SLOT(enterObjectselected( int)));
}

void DMSPropertyDlg::SetFuncClicked(QLabel *)
{
    int type = GetAttrValue(m_216);
    if (type == 12) {
        QString str = m_292->m_204->text();
        str = str.replace(QRegExp("y="), "");
        DMSDialog *dialog = new DMSDialog(2);
        dialog->setValueText(str);
        dialog->SetCoordFunc(((DMSFunction *)*m_216)->m_456 != 0);
        bool left = false;
        bool right = false;
        if (((DMSFunction *)*m_216)->m_376 == 3) {
            left = true;
            right = true;
        } else if (((DMSFunction *)*m_216)->m_376 == 2) {
            right = true;
        } else if (((DMSFunction *)*m_216)->m_376 == 1) {
            left = true;
        }
        double min = ((DMSFunction *)*m_216)->m_384;
        double max = ((DMSFunction *)*m_216)->m_392;
        dialog->SetSegment(left, right);
        dialog->SetValue(min, max);
        if (dialog->exec(false) == 1) {
            str = dialog->getValueVal();
            m_292->m_204->setText(QTextCodec::codecForName("GBK")->toUnicode(("y=" + str).latin1()));
            ((DMSFunction *)*m_216)->setExpress(str);
            str = dialog->getCoordFunc();
            ((DMSFunction *)*m_216)->setPolar(dialog->m_400 != 0);
            ((DMSFunction *)*m_216)->setTyped(str);
            ((DMSFunction *)*m_216)->setModified(true);
            left = dialog->getLeftSegment();
            right = dialog->getRightSegment();
            min = dialog->getLeftValue();
            max = dialog->getRightValue();
            int kind;
            if (left && right)
                kind = 3;
            else if (left && !right)
                kind = 1;
            else if (!left && right)
                kind = 2;
            else
                kind = 4;
            ((DMSFunction *)*m_216)->m_376 = kind;
            ((DMSFunction *)*m_216)->m_384 = min;
            ((DMSFunction *)*m_216)->m_392 = max;
            ((DMSFunction *)*m_216)->setDmsNameStr(str);
            ((DMSFunction *)*m_216)->setDmsHideName(false);
            disconnect(m_228, 0, 0, 0);
            m_228->changeItem(QTextCodec::codecForName("GBK")->toUnicode((attrNames[12] + str).latin1()), m_228->currentItem());
            connect(m_228, SIGNAL(highlighted( int)), this, SLOT(enterObjectselected( int)));
        }
        delete dialog;
    } else if (type == 19) {
        QString value;
        value = QString(((DMSVariables *)*m_216)->m_400);
        QString name = ((DMSVariables *)*m_216)->m_376;
        DMSDialog *dialog = new DMSDialog(1, this, 0, 0, true);
        dialog->setNameText(QTextCodec::codecForName("GBK")->toUnicode(name.latin1()));
        dialog->setValueText(QTextCodec::codecForName("GBK")->toUnicode(value.latin1()));
        dialog->SetVarNameEdit(true);
        dialog->showMaximized();
        if (gScreenFlag == 1)
            dialog->move(80, 16);
        if (dialog->exec(false) == 1) {
            name = dialog->getValueVal();
            value = dialog->getValueName();
            m_320->m_204->setText(QTextCodec::codecForName("GBK")->toUnicode((value + "=" + name).latin1()));
            ((DMSVariables *)*m_216)->setChangeExpress(name);
        }
        delete dialog;
    } else if (type == 1) {
        QString x = ((DMSParameterPoint *)*m_216)->m_488;
        QString y = ((DMSParameterPoint *)*m_216)->m_496;
        DMSDialog *dialog = new DMSDialog(3);
        dialog->setLabelName(tr("X的表达式"));
        dialog->setLabelText(tr("Y的表达式"));
        dialog->setNameText(QTextCodec::codecForName("GBK")->toUnicode(x.latin1()));
        dialog->setValueText(QTextCodec::codecForName("GBK")->toUnicode(y.latin1()));
        if (dialog->exec(false) == 1) {
            y = dialog->getValueVal();
            x = dialog->getValueName();
            m_248->m_232->setText(QTextCodec::codecForName("GBK")->toUnicode(("(" + x + "," + y + ")").latin1()));
            ((DMSParameterPoint *)*m_216)->setChangeExpressX(x);
            ((DMSParameterPoint *)*m_216)->setChangeExpressY(y);
        }
        delete dialog;
    } else if (type == 23) {
        QString str = ((DMSLink *)*m_216)->m_404;
        DMSDialog *dialog = new DMSDialog(0);
        dialog->setLabelText(tr("旋转角度表达式"));
        dialog->setCaption(tr("变换"));
        dialog->setValueText(QTextCodec::codecForName("GBK")->toUnicode(str.latin1()));
        if (dialog->exec(false) == 1) {
            str = dialog->getValueVal();
            ((DMSLink *)*m_216)->ResetExp(str, 0);
            str = ((DMSLink *)*m_216)->m_392->dmsName() + "对" + ((DMSLink *)*m_216)->m_396->dmsName() + "旋转: " + dialog->getValueVal();
            m_336->m_204->setText(QTextCodec::codecForName("GBK")->toUnicode(str.latin1()));
        }
        delete dialog;
    } else if (type == 24) {
        QString str = ((DMSLink *)*m_216)->m_404;
        DMSDialog *dialog = new DMSDialog(0);
        dialog->setLabelText(tr("旋转角度表达式"));
        dialog->setCaption(tr("设置旋转角度"));
        dialog->setValueText(QTextCodec::codecForName("GBK")->toUnicode(str.latin1()));
        if (dialog->exec(false) == 1) {
            str = dialog->getValueVal();
            ((DMSLink *)*m_216)->ResetExp(str, 0);
            str = ((DMSLink *)*m_216)->m_392->dmsName() + "对" + ((DMSLink *)*m_216)->m_396->dmsName() + "缩放: " + dialog->getValueVal();
            m_340->m_204->setText(QTextCodec::codecForName("GBK")->toUnicode(str.latin1()));
        }
        delete dialog;
    } else if (type == 25) {
        QString x = ((DMSLink *)*m_216)->m_404;
        QString y = ((DMSLink *)*m_216)->m_408;
        DMSDialog *dialog = new DMSDialog(3);
        dialog->setLabelName(tr("X平移表达式"));
        dialog->setLabelText(tr("Y平移表达式"));
        dialog->setNameText(x);
        dialog->setValueText(y);
        dialog->setCaption(tr("设置平移量"));
        if (dialog->exec(false) == 1) {
            y = dialog->getValueVal();
            x = dialog->getValueName();
            m_344->m_204->setText("[" + x + "," + y + "]");
            ((DMSLink *)*m_216)->ResetExp(x, 0);
            ((DMSLink *)*m_216)->ResetExp(y, 1);
        }
        delete dialog;
    } else if (type == 9) {
        QString str = ((DMSText *)*m_216)->text();
        CDInputDialog *dialog = new CDInputDialog(str, 0, 0, "", true);
        dialog->SetCaption(tr("修改文字"));
        dialog->SetLabel(QTextCodec::codecForName("GBK")->toUnicode(""));
        dialog->setIm(31, 1);
        if (dialog->exec(true) == 1) {
            str = dialog->m_220->text();
            m_280->m_224->setText(str);
            ((DMSText *)*m_216)->setText(str);
        }
        delete dialog;
    } else if (type == 26) {
        qDebug("RTTISOLVEFUN");
        DMSSolveFunctionRoot *root = (DMSSolveFunctionRoot *)*m_216;
        if (root->m_468 == 0) {
            DMSBinarySolveFunctionDlg *dialog = new DMSBinarySolveFunctionDlg(0, 0, true);
            dialog->setInput(QString(root->m_428));
            dialog->ShowParaValue(QString(root->m_392), QString(root->m_396), root->m_480);
            if (dialog->exec(false) == 1) {
                root->setChangeExpress(QString(dialog->m_308));
                root->setfunctionPara(0, QString(dialog->m_316), QString(dialog->m_320));
                root->m_480 = dialog->m_376;
                root->setDmsNameStr(QString("f(x)=") + QString(dialog->m_308));
                root->setDmsHideName(false);
                root->drawfunction();
            }
            delete dialog;
        } else {
            DMSNewtonSolveFunctionDlg *dialog = new DMSNewtonSolveFunctionDlg(0, 0, true);
            dialog->setInput(QString(root->m_428));
            dialog->ShowParaValue(QString(root->m_392), QString::number(root->m_400), root->m_480);
            if (dialog->exec(false) == 1) {
                root->setChangeExpress(QString(dialog->m_308));
                root->setfunctionPara(1, QString(dialog->m_316), "");
                root->m_480 = dialog->m_376;
                root->m_400 = dialog->m_320;
                root->setDmsNameStr(QString("f(x)=") + QString(dialog->m_308));
                root->setDmsHideName(false);
                root->drawfunction();
            }
            delete dialog;
        }
        m_348->m_204->setText(QTextCodec::codecForName("GBK")->toUnicode(QString(root->m_428).latin1()));
        if (root->canvas())
            root->canvas()->update();
    } else if (type == 27) {
        qDebug("RTTISOLVEFUN");
        DMSFunctionIntegral *integral = (DMSFunctionIntegral *)*m_216;
        DMSIntegralDlg *dialog = new DMSIntegralDlg(0, 0, true);
        dialog->setInput(QString(integral->m_432));
        dialog->setLowerLimit(QString(integral->m_392));
        dialog->setUpperLimit(QString(integral->m_396));
        dialog->setMethod(integral->m_472);
        dialog->setPrecision(QString(integral->m_464));
        if (dialog->exec(false) == 1) {
            integral->setfunctionPara(dialog->m_384, QString(dialog->m_316), QString(dialog->m_320), QString(dialog->m_324));
            integral->setExpress(QString(dialog->m_308));
            integral->drawfunction();
        }
        delete dialog;
        m_352->m_204->setText(QTextCodec::codecForName("GBK")->toUnicode(QString(integral->m_432).latin1()));
        if (integral->canvas())
            integral->canvas()->update();
    } else if (type == 28) {
        qDebug("RTTIPNTITR");
        DMSPntIterate *iterate = (DMSPntIterate *)*m_216;
        DMSDialog *dialog = new DMSDialog(3);
        dialog->setCaption(tr("点列迭代表达式:"));
        dialog->setLabelName(tr("   Xn+1:"));
        dialog->setLabelText(tr("   Yn+1："));
        dialog->setNameText(QString(iterate->m_400));
        dialog->setValueText(QString(iterate->m_404));
        dialog->setFixedSize(gScreenWidth, gScreenHeight);
        dialog->showMaximized();
        dialog->RedirectXBtn("n");
        if (dialog->exec(false) == 1) {
            iterate->setExpressionX(dialog->getValueName());
            iterate->setExpressionY(dialog->getValueVal());
        }
        delete dialog;
        m_352->m_204->setText(QTextCodec::codecForName("GBK")->toUnicode((QString(iterate->m_400) + ";" + QString(iterate->m_404)).latin1()));
        if (iterate->canvas())
            iterate->canvas()->update();
    }
}

void DMSPropertyFuncDlg::InitUI(QValueListIterator<QCanvasItem*> it, QCanvasItemList items, int index, int kind)
{
    QString str;
    if (kind == 0 && m_192) {
        QHBoxLayout *row1 = new QHBoxLayout();
        row1->addSpacing(10);
        row1->addWidget(m_188);
        row1->addWidget(m_192);
        QHBoxLayout *row2 = new QHBoxLayout();
        row2->addSpacing(10);
        row2->addWidget(m_196);
        row2->addSpacing(10);
        row2->addWidget(m_208);
        row2->addWidget(m_212);
        row2->addStretch();
        QHBoxLayout *row3 = new QHBoxLayout();
        row3->addSpacing(10);
        row3->addWidget(m_216);
        row3->addWidget(m_220);
        row3->addStretch();
        QHBoxLayout *row4 = new QHBoxLayout();
        row4->addSpacing(10);
        row4->addWidget(m_224);
        row4->addWidget(m_228);
        row4->addStretch();
        QHBoxLayout *row5 = new QHBoxLayout();
        row5->addSpacing(10);
        row5->addWidget(m_200);
        row5->addWidget(m_204);
        QVBoxLayout *layout = new QVBoxLayout(this);
        layout->addSpacing(10);
        layout->addLayout(row1);
        layout->addSpacing(10);
        layout->addLayout(row2);
        layout->addSpacing(10);
        layout->addLayout(row3);
        layout->addSpacing(10);
        layout->addLayout(row4);
        layout->addSpacing(10);
        layout->addLayout(row5);
        layout->addStretch();
        m_220->setCurrentItem(((DMSFunction *)*it)->dmsLineWidth() - 1);
        m_228->setCurrentItem(((DMSFunction *)*it)->dmsLineStyle());
    } else {
        m_216->hide();
        m_220->hide();
        m_224->hide();
        m_228->hide();
    }
    if (kind > 0)
        m_188->setGeometry(45, 10, 75, 21);
    if (kind >= 4) {
        m_188->hide();
    } else {
        m_188->show();
        bool on HOST_ZERO;
        if (kind > 0)
            on = ((DMSVariables *)*it)->m_164;
        else
            on = ((DMSFunction *)*it)->m_164;
        m_188->setChecked(on);
    }
    if (kind != 0) {
        m_192->hide();
    } else {
        m_192->show();
        m_192->setChecked(((DMSFunction *)*it)->m_472);
    }
    if (kind > 0)
        m_196->setGeometry(45, 42, 70, 21);
    if (kind >= 4) {
        m_196->hide();
    } else {
        m_196->show();
        if (kind > 0) {
            m_196->hide();
            m_196->setChecked(false);
        } else {
            m_196->show();
            m_196->setChecked(((DMSFunction *)*it)->m_132);
        }
    }
    if (kind > 0) {
        m_208->setGeometry(45, 73, 40, 21);
        m_212->setGeometry(85, 73, 40, 16);
    }
    if (kind == 0) {
        m_208->show();
        m_212->show();
        m_212->setBackgroundColor(QColor(((DMSFunction *)*it)->m_92));
    } else {
        m_208->hide();
        m_212->hide();
    }
    m_200->setBackgroundColor(Qt::blue);
    if (kind > 0) {
        m_200->setGeometry(0, 105, 30, 21);
        m_204->setGeometry(30, 105, 120, 21);
    }
    m_200->show();
    m_204->show();
    if (kind == 0) {
        m_200->setText(tr("函数:"));
        str = "y=" + ((DMSFunction *)*it)->GetExpress();
        qDebug("sss");
    } else if (kind == 1) {
        m_200->setText(tr("参数:"));
        QString value;
        value = QString(((DMSVariables *)*it)->m_400);
        str = QString(((DMSVariables *)*it)->m_376) + "=" + value;
    } else if (kind == 4) {
        m_200->setText(tr("旋转:"));
        str = ((DMSLink *)*it)->m_392->dmsName() + "对" + ((DMSLink *)*it)->m_396->dmsName() + "旋转: " + QString(((DMSLink *)*it)->m_404);
    } else if (kind == 5) {
        m_200->setText(tr("缩放:"));
        str = ((DMSLink *)*it)->m_392->dmsName() + "对" + ((DMSLink *)*it)->m_396->dmsName() + "缩放: " + QString(((DMSLink *)*it)->m_404);
    } else if (kind == 6) {
        m_200->setText(tr("平移:"));
        str = "[" + QString(((DMSLink *)*it)->m_404) + "," + QString(((DMSLink *)*it)->m_408) + "]";
    } else if (kind == 8) {
        DMSSolveFunctionRoot *root = (DMSSolveFunctionRoot *)*it;
        QHBoxLayout *row1 = new QHBoxLayout();
        QLabel *label = new QLabel(tr("区间:"), this);
        label->show();
        row1->addWidget(label);
        if (root->m_468 == 1)
            label->hide();
        QLabel *range = new QLabel(this);
        range->show();
        row1->addWidget(range);
        QString text = QString("[") + QString(root->m_392) + "," + QString(root->m_396) + "]";
        range->setText(text);
        row1->addStretch();
        if (root->m_468 == 1)
            range->hide();
        QHBoxLayout *row2 = new QHBoxLayout();
        QLabel *label2 = new QLabel(tr("过程:"), this);
        label2->show();
        row2->addWidget(label2);
        QTextView *view = new QTextView(this);
        view->show();
        row2->addWidget(view);
        QString steps("");
        int count = root->m_496;
        tag_CDMSPOINT *points = root->m_488;
        for (int i = 0; i < count; i++) {
            steps += QString::number(i + 1) + ". ";
            steps += "(x=" + PointSavePos(points[i].x) + ", ";
            steps += "y=" + PointSavePos(points[i].y) + ")";
            steps += "\n";
        }
        view->setText(steps);
        QHBoxLayout *row3 = new QHBoxLayout();
        QLabel *label3 = new QLabel(tr("结果:"), this);
        label3->show();
        row3->addWidget(label3);
        QLabel *result = new QLabel(this);
        result->show();
        row3->addWidget(result);
        row3->addStretch();
        QString last("(x=");
        last += PointSavePos(points[count - 1].x) + ", y=";
        last += PointSavePos(points[count - 1].y) + ")";
        result->setText(last);
        m_200->setText(tr("编辑:"));
        str = QString(((DMSSolveFunctionRoot *)*it)->m_428);
        QHBoxLayout *row4 = new QHBoxLayout();
        row4->addWidget(m_200);
        row4->addWidget(m_204);
        QVBoxLayout *layout = new QVBoxLayout(this);
        layout->addLayout(row1);
        layout->addLayout(row2);
        layout->addLayout(row3);
        layout->addSpacing(5);
        layout->addLayout(row4);
        layout->addSpacing(1);
    } else if (kind == 9) {
        m_200->setText(tr("编辑:"));
        str = QString(((DMSFunctionIntegral *)*it)->m_432);
    } else if (kind == 10) {
        m_200->setText(tr("编辑:"));
        str = QString(((DMSPntIterate *)*it)->m_400) + ";" + QString(((DMSPntIterate *)*it)->m_404);
    } else {
        m_200->hide();
        m_204->hide();
    }
    m_204->setText(QTextCodec::codecForName("GBK")->toUnicode(str.latin1()));
    m_204->setReadOnly(true);
}

void DMSPropertyDlg::enterObjectselected(int)
{
    m_212 = m_228->currentItem();
    m_216 = GetListAttr(m_212);
    m_360 = GetAttrValue(m_216);
    m_232->hide();
    m_236->show();
    if (m_360 == 1) {
        if (!m_389[m_360 - 1]) {
            m_248 = new DMSPropertyPointDlg(m_216, m_420, this);
            m_389[m_360 - 1] = true;
            m_244->addWidget(m_248, 0);
        }
        m_248->InitUI(m_216, m_420, m_212, m_377);
        m_244->raiseWidget(m_248);
        if (m_377 != true)
            m_232->show();
    } else if (m_360 == 2) {
        if (!m_389[m_360 - 1]) {
            m_252 = new DMSPropertyLineDlg(m_216, m_420, this);
            m_389[m_360 - 1] = true;
            m_244->addWidget(m_252, 1);
        }
        m_252->InitUI(m_216, m_420, m_212);
        if (((DMSLine *)*m_216)->m_477)
            m_236->hide();
        m_244->raiseWidget(m_252);
    } else if (m_360 == 3) {
        if (!m_389[m_360 - 1]) {
            m_256 = new DMSPropertyCircleDlg(m_216, m_420, this);
            m_389[m_360 - 1] = true;
            m_244->addWidget(m_256, 2);
        }
        m_256->InitUI(m_216, m_420, m_212);
        m_244->raiseWidget(m_256);
        m_236->hide();
    } else if (m_360 == 4) {
        if (!m_389[m_360 - 1]) {
            m_260 = new DMSPropertyArcDlg(m_216, m_420, this);
            m_389[m_360 - 1] = true;
            m_244->addWidget(m_260, 3);
        }
        m_260->InitUI(m_216, m_420, m_212);
        m_244->raiseWidget(m_260);
        m_236->hide();
    } else if (m_360 == 5) {
        if (!m_389[m_360 - 1]) {
            m_264 = new DMSPropertySectorDlg(m_216, m_420, this);
            m_389[m_360 - 1] = true;
            m_244->addWidget(m_264, 4);
        }
        m_264->InitUI(m_216, m_420, m_212);
        m_244->raiseWidget(m_264);
        m_236->hide();
    } else if (m_360 == 6) {
        if (!m_389[m_360 - 1]) {
            m_268 = new DMSPropertyConicDlg(m_216, m_420, this);
            m_389[m_360 - 1] = true;
            m_244->addWidget(m_268, 5);
        }
        m_268->InitUI(m_216, m_420, m_212);
        if ((*m_216)->rtti() == 1616) {
            m_268->m_228->show();
            m_268->m_232->setText(QTextCodec::codecForName("GBK")->toUnicode(QString(((DMSFunctionConic *)*m_216)->m_1892).latin1()));
            m_268->m_232->show();
            qDebug("FunctionConic");
        } else {
            m_268->m_228->hide();
            m_268->m_232->hide();
        }
        m_244->raiseWidget(m_268);
    } else if (m_360 == 7) {
        if (!m_389[m_360 - 1]) {
            m_272 = new DMSPropertyPolygonDlg(m_216, m_420, this);
            m_389[m_360 - 1] = true;
            m_244->addWidget(m_272, 6);
        }
        m_272->InitUI(m_216, m_420, m_212, m_384);
        m_244->raiseWidget(m_272);
        m_236->hide();
    } else if (m_360 == 8) {
        if (!m_389[m_360 - 1]) {
            m_276 = new DMSPropertyAngleDlg(m_216, m_420, this);
            m_389[m_360 - 1] = true;
            m_244->addWidget(m_276, 7);
        }
        m_276->InitUI(m_216, m_420, m_212);
        if (m_372 != 0)
            m_276->m_192->show();
        else
            m_276->m_192->hide();
        m_244->raiseWidget(m_276);
    } else if (m_360 == 9) {
        if (!m_389[m_360 - 1]) {
            m_280 = new DMSPropertyTextDlg(m_216, m_420, this);
            m_389[m_360 - 1] = true;
            m_244->addWidget(m_280, 8);
        }
        m_280->InitUI(m_216, m_420, m_212);
        m_244->raiseWidget(m_280);
        m_236->hide();
    } else if (m_360 == 10) {
        if (!m_389[m_360 - 1]) {
            m_284 = new DMSPropertyPicDlg(m_216, m_420, this);
            m_389[m_360 - 1] = true;
            m_244->addWidget(m_284, 9);
        }
        m_284->InitUI(m_216, m_420, m_212);
        m_244->raiseWidget(m_284);
        m_236->hide();
    } else if (m_360 == 11) {
        if (!m_389[m_360 - 1]) {
            m_288 = new DMSPropertyAreaDlg(m_216, m_420, this);
            m_389[m_360 - 1] = true;
            m_244->addWidget(m_288, 10);
        }
        m_288->InitUI(m_216, m_420, m_212);
        m_236->hide();
        m_244->raiseWidget(m_288);
    } else if (m_360 == 12) {
        if (!m_389[m_360 - 1]) {
            m_292 = new DMSPropertyFuncDlg(m_216, m_420, this);
            m_389[m_360 - 1] = true;
            m_244->addWidget(m_292, 11);
        }
        m_292->InitUI(m_216, m_420, m_212, 0);
        m_244->raiseWidget(m_292);
        m_236->hide();
    } else if (m_360 == 19) {
        if (!m_389[m_360 - 1]) {
            m_320 = new DMSPropertyFuncDlg(m_216, m_420, this);
            m_389[m_360 - 1] = true;
            m_244->addWidget(m_320, 18);
        }
        m_320->InitUI(m_216, m_420, m_212, 1);
        m_244->raiseWidget(m_320);
        m_236->hide();
    } else if (m_360 == 20 || m_360 == 30) {
        if (!m_389[m_360 - 1]) {
            m_324 = new DMSPropertyFuncDlg(m_216, m_420, this);
            m_389[m_360 - 1] = true;
            m_244->addWidget(m_324, 19);
        }
        m_324->InitUI(m_216, m_420, m_212, 2);
        m_244->raiseWidget(m_324);
        m_236->hide();
    } else if (m_360 == 21) {
        if (!m_389[m_360 - 1]) {
            m_328 = new DMSPropertyFuncDlg(m_216, m_420, this);
            m_389[m_360 - 1] = true;
            m_244->addWidget(m_328, 20);
        }
        m_328->InitUI(m_216, m_420, m_212, 3);
        m_244->raiseWidget(m_328);
        m_236->hide();
    } else if (m_360 == 17) {
        if (!m_389[m_360 - 1]) {
            m_296 = new DMSGuganFrm(this);
            connect(m_296, SIGNAL(roomclicked( double,double,double,double,int,int)), this, SLOT(SetRoomClicked( double,double,double,double,int,int)));
            m_389[m_360 - 1] = true;
            m_244->addWidget(m_296, 16);
        }
        m_296->InitUI();
        double min = ((DMSIntervalStepGugan *)*m_216)->m_512;
        double max = ((DMSIntervalStepGugan *)*m_216)->m_520;
        double step = ((DMSIntervalStepGugan *)*m_216)->m_528;
        double value = ((DMSIntervalStepGugan *)*m_216)->m_496;
        int move = ((DMSIntervalStepGugan *)*m_216)->m_536;
        m_296->SetRoom(min, max, value);
        m_296->SetStep(step);
        m_296->SetMoveMode(move);
        m_244->raiseWidget(m_296);
    } else if (m_360 == 18) {
        if (!m_389[m_360 - 1]) {
            m_308 = new DMSCircleGuganFrm(this);
            connect(m_308, SIGNAL(roomclicked( double,double,double,double,int,int)), this, SLOT(SetRoomClicked( double,double,double,double,int,int)));
            m_389[m_360 - 1] = true;
            m_244->addWidget(m_308, 17);
        }
        m_308->InitUI();
        double min = ArcToAngle(((DMSCircleGugan *)*m_216)->m_488);
        double max = ArcToAngle(((DMSCircleGugan *)*m_216)->m_496);
        double step = ArcToAngle(((DMSCircleGugan *)*m_216)->m_504);
        double value = ArcToAngle(((DMSCircleGugan *)*m_216)->m_464);
        int move = ((DMSCircleGugan *)*m_216)->m_480;
        int show = ((DMSCircleGugan *)*m_216)->m_476;
        m_308->SetRoom(min, max, value);
        m_308->SetStep(step);
        m_308->SetMoveMode(move);
        m_308->SetShowMode(show);
        m_244->raiseWidget(m_308);
    } else if (m_360 == 15) {
        if (!m_389[m_360 - 1]) {
            m_300 = new DMSPropertyVectorDlg(m_216, m_420, this);
            m_389[m_360 - 1] = true;
            m_244->addWidget(m_300, 14);
        }
        m_300->InitUI(m_216, m_420, m_212, m_380);
        m_244->raiseWidget(m_300);
    } else if (m_360 == 16) {
        if (!m_389[m_360 - 1]) {
            m_304 = new DMSPropertyVectorDlg(m_216, m_420, this);
            m_389[m_360 - 1] = true;
            m_244->addWidget(m_304, 15);
        }
        m_304->InitUI(m_216, m_420, m_212, m_380);
        m_244->raiseWidget(m_304);
        m_236->hide();
    } else if (m_360 == 22) {
        if (!m_389[m_360 - 1]) {
            m_332 = new DMSPropertyVectorDlg(m_216, m_420, this);
            m_389[m_360 - 1] = true;
            m_244->addWidget(m_332, 21);
        }
        m_332->InitUI(m_216, m_420, m_212, m_380);
        m_244->raiseWidget(m_332);
        m_236->hide();
    } else if (m_360 == 13) {
        if (!m_389[m_360 - 1]) {
            m_312 = new DMSPropertyLabelDlg(m_216, m_420, this);
            m_389[m_360 - 1] = true;
            m_244->addWidget(m_312, 12);
        }
        m_312->InitUI(m_216, m_420, m_212);
        m_244->raiseWidget(m_312);
    } else if (m_360 == 14) {
        if (!m_389[m_360 - 1]) {
            m_316 = new DMSPropertyLabelDlg(m_216, m_420, this);
            m_389[m_360 - 1] = true;
            m_244->addWidget(m_316, 13);
        }
        m_316->InitUI(m_216, m_420, m_212);
        m_244->raiseWidget(m_316);
    } else if (m_360 == 23) {
        if (!m_389[m_360 - 1]) {
            m_336 = new DMSPropertyFuncDlg(m_216, m_420, this);
            m_389[m_360 - 1] = true;
            m_244->addWidget(m_336, 22);
        }
        m_336->InitUI(m_216, m_420, m_212, 4);
        m_244->raiseWidget(m_336);
        m_236->hide();
    } else if (m_360 == 24) {
        if (!m_389[m_360 - 1]) {
            m_340 = new DMSPropertyFuncDlg(m_216, m_420, this);
            m_389[m_360 - 1] = true;
            m_244->addWidget(m_340, 23);
        }
        m_340->InitUI(m_216, m_420, m_212, 5);
        m_244->raiseWidget(m_340);
    } else if (m_360 == 25) {
        if (!m_389[m_360 - 1]) {
            m_344 = new DMSPropertyFuncDlg(m_216, m_420, this);
            m_389[m_360 - 1] = true;
            m_244->addWidget(m_344, 24);
        }
        m_344->InitUI(m_216, m_420, m_212, 6);
        m_244->raiseWidget(m_344);
        m_236->hide();
    } else if (m_360 == 26) {
        qDebug("RTTISOLVEFUN");
        m_348 = new DMSPropertyFuncDlg(m_216, m_420, this);
        m_389[m_360 - 1] = true;
        m_244->addWidget(m_348, 25);
        m_348->InitUI(m_216, m_420, m_212, 8);
        m_244->raiseWidget(m_348);
        m_236->hide();
    } else if (m_360 == 27) {
        if (!m_389[m_360 - 1]) {
            m_352 = new DMSPropertyFuncDlg(m_216, m_420, this);
            m_389[m_360 - 1] = true;
            m_244->addWidget(m_352, 26);
        }
        m_352->InitUI(m_216, m_420, m_212, 9);
        m_244->raiseWidget(m_352);
        m_236->hide();
    } else if (m_360 == 28) {
        qDebug("RTTIPNTITR");
        if (!m_389[m_360 - 1]) {
            m_352 = new DMSPropertyFuncDlg(m_216, m_420, this);
            m_389[m_360 - 1] = true;
            m_244->addWidget(m_352, 26);
        }
        m_352->InitUI(m_216, m_420, m_212, 10);
        m_244->raiseWidget(m_352);
        m_236->hide();
    } else if (m_360 == 29) {
        if (!m_389[4]) {
            m_264 = new DMSPropertySectorDlg(m_216, m_420, this);
            m_389[4] = true;
            m_244->addWidget(m_264, 4);
        }
        m_264->InitUI(m_216, m_420, m_212);
        m_244->raiseWidget(m_264);
        m_236->hide();
    } else if (m_360 == 31) {
        if (!m_389[m_360 - 1]) {
            m_356 = new DMSPropertyButtonDlg(m_216, m_420, this);
            m_389[30] = true;
            m_244->addWidget(m_356, 31);
        }
        m_356->InitUI(m_216, m_420, m_212, 0);
        m_244->raiseWidget(m_356);
    }
}

DMSPropertyDlg::DMSPropertyDlg(QCanvasItemList items, QWidget *parent, const char *name)
    : NMQDialog(parent, name, true)
{
    QFont font2(font());
    font2.setPointSize(14);
    clearWFlags(WStyle_ContextHelp);
    setFont(font2);
    setCaption(tr("属性"));
    QPEApplication::setInputMethodHint(this, QPEApplication::AlwaysOff);
    m_420 = items;
    m_376 = false;
    m_388 = false;
    initUI(m_420);
    m_212 = m_228->currentItem();
    m_364 = m_228->count() != 0;
    if (!m_364)
        return;
    m_216 = GetListAttr(m_212);
    m_244 = new QWidgetStack(this);
    m_244->setGeometry(105, 19, 210, 170);
    for (int i = 0; i < 31; i++)
        m_389[i] = false;
    enterObjectselected(m_212);
}
