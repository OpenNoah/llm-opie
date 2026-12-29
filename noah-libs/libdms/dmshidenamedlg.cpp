// Dialog: show or hide objects or their names.

#include <iostream>     // vendor: not used
#include "dmscolors.h"
#include "dmsnames.h"
#include "dmscolortable.h"

#include <qcanvas.h>
#include <qcheckbox.h>
#include <qfont.h>
#include <qgroupbox.h>
#include <qheader.h>
#include <qlistview.h>
#include <qpushbutton.h>
#include <qtextcodec.h>
#include <qvaluelist.h>

#include "dmsexpressiontext.h"
#include "dmsformulaimage.h"
#include "dmsfunction.h"
#include "dmsvector.h"
#include "dmslink.h"
#include "dmsgeometry.h"
#include "dmshidenamedlg.h"
#include "dmsline.h"
#include "dmspoint.h"
#include "dmspolygon.h"
#include "dmstext.h"
#include "nmqdialog.h"
#include "qpeapplication.h"
#include <qobjectlist.h>  // not needed; with it the compiler makes the same code as the vendor's
#include <qtextbrowser.h>  // not needed; with it the compiler makes the same code as the vendor's

static const QString attrNames[29] = {
    " ", QObject::tr("点 "), QObject::tr("线 "), QObject::tr("圆 "), "", "", QObject::tr("曲线 "),
    QObject::tr("多边形 "), QObject::tr("多边形 "), QObject::tr("多边形 "), QObject::tr("角 "), QObject::tr("文本 "),
    QObject::tr("图片 "), QObject::tr("区域 "), QObject::tr("函数 y="), QObject::tr("角标注 "), QObject::tr("直线标注 "),
    QObject::tr("向量 "), QObject::tr("复数 "), QObject::tr("区间滑杆 "), QObject::tr("圆形滑杆 "), QObject::tr("参数 "),
    QObject::tr("测量 "), QObject::tr("计算 "), QObject::tr("开方复数 "), QObject::tr("旋转 "), QObject::tr("缩放 "),
    QObject::tr("平移 "), QObject::tr("弓形 ")
};
static const QString lineNames[3] = { QObject::tr("直线 "), QObject::tr("射线 "), QObject::tr("线段 ") };

bool DMSHideNameDlg::GetCheckHide(QValueListIterator<QCanvasItem *> it, int type)
{
    if (type == 1) {
        if (m_252 != 0)
            return ((DMSPoint *)*it)->m_116;
        return ((DMSPoint *)*it)->m_164;
    } else if (type == 2) {
        if (m_252 != 0)
            return ((DMSLine *)*it)->m_116;
        return ((DMSLine *)*it)->m_164;
    } else if (type == 17) {
        if (m_252 != 0)
            return ((DMSLine *)*it)->m_116;
        return ((DMSLine *)*it)->m_164;
    } else if (type == 3) {
        if (m_252 != 0)
            return ((DMSPoint *)*it)->m_116;
        return ((DMSPoint *)*it)->m_164;
    } else if (type == 4) {
        if (m_252 != 0)
            return ((DMSLine *)*it)->m_116;
        return ((DMSLine *)*it)->m_164;
    } else if (type == 5) {
        if (m_252 != 0)
            return ((DMSPoint *)*it)->m_116;
        return ((DMSPoint *)*it)->m_164;
    } else if (type == 6) {
        if (m_252 != 0)
            return ((DMSPoint *)*it)->m_116;
        return ((DMSPoint *)*it)->m_164;
    } else if (type == 7) {
        if (m_252 != 0)
            return ((DMSPolygon *)*it)->m_116;
        return ((DMSPolygon *)*it)->m_164;
    } else if (type == 8) {
        if (m_252 != 0)
            return ((DMSPolygon *)*it)->m_116;
        return ((DMSPolygon *)*it)->m_164;
    } else if (type == 9) {
        if (m_252 != 0)
            return ((DMSPolygon *)*it)->m_116;
        return ((DMSPolygon *)*it)->m_164;
    } else if (type == 10) {
        if (m_252 != 0)
            return ((DMSLine *)*it)->m_116;
        return ((DMSLine *)*it)->m_164;
    } else if (type == 11) {
        if (m_252 != 0)
            return ((DMSText *)*it)->m_116;
        return ((DMSText *)*it)->m_164;
    } else if (type == 12) {
        if (m_252 != 0)
            return ((DMSPolygon *)*it)->m_116;
        return ((DMSPolygon *)*it)->m_164;
    } else if (type == 13) {
        if (m_252 != 0)
            return ((DMSPolygon *)*it)->m_116;
        return ((DMSPolygon *)*it)->m_164;
    } else if (type == 18) {
        if (m_252 != 0)
            return ((DMSLine *)*it)->m_116;
        return ((DMSLine *)*it)->m_164;
    } else if (type == 16) {
        return false;
    } else if (type == 15) {
        if (m_252 != 0)
            return ((DMSLine *)*it)->m_116;
        return ((DMSLine *)*it)->m_164;
    } else if (type == 14) {
        if (m_252 != 0)
            return ((DMSFunction *)*it)->m_472;
        return ((DMSFunction *)*it)->m_164;
    } else if (type == 21) {
        if (m_252 != 0)
            return ((DMSText *)*it)->m_116;
        return ((DMSText *)*it)->m_164;
    } else if (type == 22) {
        if (m_252 != 0)
            return ((DMSText *)*it)->m_116;
        return ((DMSText *)*it)->m_164;
    } else if (type == 23) {
        if (m_252 != 0)
            return ((DMSText *)*it)->m_116;
        return ((DMSText *)*it)->m_164;
    } else if (type == 24) {
        if (m_252 != 0)
            return ((DMSPolygon *)*it)->m_116;
        return ((DMSPolygon *)*it)->m_164;
    } else if (type == 28) {
        if (m_252 != 0)
            return ((DMSPolygon *)*it)->m_116;
        return ((DMSPolygon *)*it)->m_164;
    }
    return false;
}

QString DMSHideNameDlg::GetAttrName(QValueListIterator<QCanvasItem *> it, int type)
{
    if (type == 1)
        return ((DMSPoint *)*it)->m_124;
    else if (type == 2)
        return ((DMSLine *)*it)->m_124;
    else if (type == 17)
        return ((DMSLine *)*it)->m_124;
    else if (type == 18)
        return ((DMSLine *)*it)->m_124;
    else if (type == 3)
        return ((DMSPoint *)*it)->m_124;
    else if (type == 4)
        return ((DMSLine *)*it)->m_124;
    else if (type == 5)
        return ((DMSPoint *)*it)->m_124;
    else if (type == 6)
        return ((DMSPoint *)*it)->m_124;
    else if (type == 7)
        return ((DMSPolygon *)*it)->m_124;
    else if (type == 8)
        return ((DMSPolygon *)*it)->m_124;
    else if (type == 9)
        return ((DMSPolygon *)*it)->m_124;
    else if (type == 10)
        return ((DMSLine *)*it)->m_124;
    else if (type == 11)
        return ((DMSText *)*it)->m_124;
    else if (type == 12)
        return ((DMSPolygon *)*it)->m_124;
    else if (type == 14)
        return ((DMSPolygon *)*it)->m_124;
    else if (type == 13)
        return ((DMSPolygon *)*it)->m_124;
    else if (type == 19)
        return ((DMSLine *)*it)->m_124;
    else if (type == 20)
        return ((DMSLine *)*it)->m_124;
    else if (type == 15)
        return ((DMSLine *)*it)->m_124;
    else if (type == 21)
        return ((DMSText *)*it)->m_124;
    else if (type == 23)
        return ((DMSText *)*it)->m_124;
    else if (type == 22)
        return ((DMSText *)*it)->m_124;
    else if (type == 24)
        return ((DMSPolygon *)*it)->m_124;
    else if (type == 25)
        return "trans";
    else if (type == 26)
        return "zoom";
    else if (type == 27)
        return "move";
    else if (type == 28)
        return ((DMSPolygon *)*it)->m_124;
    return QTextCodec::codecForName("GBK")->toUnicode("");
}

int DMSHideNameDlg::GetAttrValue(QValueListIterator<QCanvasItem *> it)
{
    QString str;
    int ret;
    int type;
    int rtti = (*it)->rtti();
    if ((rtti & 0xff00) == 0x300) {
        if ((rtti & 0xff0f) == 0x303) {
            m_240 = true;
            ret = 1;
            type = 1;
        } else {
            m_240 = false;
            ret = 1;
            type = 1;
        }
    } else if ((rtti & 0xff00) == 0x500) {
        int k = rtti & 0xfff0;
        if (k == 0x570) {
            if ((rtti & 0xffff) == 0x574) {
                ret = 19;
                type = 19;
            }
            else if ((rtti & 0xffff) == 0x573) {
                ret = 20;
                type = 20;
            }
            else
                return 0;
        } else if (k == 0x520) {
            if ((rtti & 0x52f) == 0x523) {
                m_244 = 1;
                ret = 18;
                type = 18;
            } else if ((rtti & 0x52f) == 0x525) {
                m_244 = 0;
                ret = 24;
                type = 24;
            } else if (((DMSVector *)*it)->m_496 == 1) {
                m_244 = 1;
                ret = 18;
                type = 18;
            } else {
                m_244 = 2;
                ret = 17;
                type = 17;
            }
        } else if (k == 0x510) {
            m_256 = 0;
            ret = 2;
            type = 2;
        } else if (k == 0x550) {
            m_256 = 1;
            ret = 2;
            type = 2;
        } else if (k == 0x530 || k == 0x540) {
            m_256 = 2;
            ret = 2;
            type = 2;
        } else {
            return 0;
        }
    } else if ((rtti & 0xff00) == 0x400) {
        if ((rtti & 0xfff0) == 0x420) {
            ret = 4;
            type = 4;
        }
        else if ((rtti & 0xfff0) == 0x430) {
            ret = 5;
            type = 5;
        }
        else {
            ret = 3;
            type = 3;
        }
    } else if ((rtti & 0xff00) == 0x600) {
        ret = 6;
        type = 6;
    } else if ((rtti & 0xff00) == 0x700) {
        int k = rtti & 0xfff0;
        if (k == 0x740) {
            ret = 13;
            type = 13;
        } else if (m_252 == 0) {
            m_248 = k;
            if (k == 0x730) {
                ret = 7;
                type = 7;
            } else if (k == 0x720) {
                ret = 8;
                type = 8;
            } else if (k == 0x710) {
                m_248 = rtti & 0xffff;
                if (m_248 == 0x711) {
                    ret = 8;
                    type = 8;
                }
                else if (m_248 == 0x712) {
                    ret = 9;
                    type = 9;
                }
                else {
                    ret = 7;
                    type = 7;
                }
            } else {
                return 0;
            }
        } else {
            return 0;
        }
    } else if ((rtti & 0xff00) == 0x800) {
        int k = rtti & 0xfff0;
        if (k == 0x830) {
            m_260 = 0;
        } else if (k == 0x810) {
            if ((rtti & 0xffff) == 0x813)
                m_260 = 10;
            else
                m_260 = 1;
        } else {
            m_260 = 1;
        }
        if (m_260 == 10) {
            ret = 15;
            type = 15;
        } else {
            ret = 10;
            type = 10;
        }
    } else if ((rtti & 0xff00) == 0xb00) {
        if ((rtti & 3) == 1) {
            ret = 11;
            type = 11;
        }
        else if ((rtti & 3) == 2) {
            ret = 12;
            type = 12;
        }
        else
            return 0;
    } else if ((rtti & 0xff00) == 0xc00) {
        ret = rtti & 0xcf0;
        type = ret;
        if (ret == 0xc50) {
            ret = 14;
            type = 14;
        } else if (ret == 0xc20) {
            int k = ((DMSLink *)*it)->m_368 % 10;
            if (k == 1) {
                ret = 25;
                type = 25;
            }
            else if (k == 2) {
                ret = 26;
                type = 26;
            }
            else if (k == 3) {
                ret = 27;
                type = 27;
            }
        } else if (rtti == 0xc95) {
            ret = 28;
            type = 28;
        } else {
            return 0;
        }
    } else if ((rtti & 0xff00) == 0x900) {
        if ((rtti & 0xfff0) == 0x910)
            return 0;
        else if ((rtti & 0xfff0) == 0x920) {
            ret = 15;
            type = 15;
        }
        else
            return 0;
    } else if ((rtti & 0xff00) == 0xa00) {
        int k = rtti & 0xa0f;
        if (k == 0xa01) {
            ret = 21;
            type = 21;
        }
        else if (k == 0xa02) {
            ret = 23;
            type = 23;
        }
        else if (k == 0xa03 || k == 0xa04) {
            ret = 22;
            type = 22;
        }
        else
            return 0;
    } else {
        return 0;
    }
    str = GetAttrName(it, type);
    if (str.length() == 0)
        return 0;
    return ret;
}

DMSHideNameDlg::~DMSHideNameDlg()
{
}

void DMSHideNameDlg::SetAllClicked()
{
    bool on = m_236->isChecked();
    for (QValueListIterator<QCheckListItem *> it = m_268.begin(); it != m_268.end(); ++it)
        (*it)->setOn(on);
}

void DMSHideNameDlg::SetTitleClicked(int type, QValueListIterator<QCanvasItem *> it, bool on)
{
    bool hide = !on;
    if (type == 1) {
        if (m_252 == 0) {
            if (on)
                ((DMSPoint *)*it)->setDmsHideName(hide);
            ((DMSPoint *)*it)->setDmsHideAndEnable(hide);
        } else {
            ((DMSPoint *)*it)->setDmsHideName(hide);
        }
    } else if (type == 2) {
        if (m_252 == 0) {
            if (on)
                ((DMSLine *)*it)->setDmsHideName(hide);
            ((DMSLine *)*it)->setDmsHideAndEnable(hide);
        } else {
            ((DMSLine *)*it)->setDmsHideName(hide);
        }
    } else if (type == 17) {
        if (m_252 == 0) {
            if (on)
                ((DMSLine *)*it)->setDmsHideName(hide);
            ((DMSLine *)*it)->setDmsHideAndEnable(hide);
        } else {
            ((DMSLine *)*it)->setDmsHideName(hide);
        }
    } else if (type == 3) {
        if (m_252 == 0) {
            if (on)
                ((DMSPoint *)*it)->setDmsHideName(hide);
            ((DMSPoint *)*it)->setDmsHideAndEnable(hide);
        } else {
            ((DMSPoint *)*it)->setDmsHideName(hide);
        }
    } else if (type == 4) {
        if (m_252 == 0) {
            if (on)
                ((DMSLine *)*it)->setDmsHideName(hide);
            ((DMSLine *)*it)->setDmsHideAndEnable(hide);
        } else {
            ((DMSLine *)*it)->setDmsHideName(hide);
        }
    } else if (type == 5) {
        if (m_252 == 0) {
            if (on)
                ((DMSPoint *)*it)->setDmsHideName(hide);
            ((DMSPoint *)*it)->setDmsHideAndEnable(hide);
        } else {
            ((DMSPoint *)*it)->setDmsHideName(hide);
        }
    } else if (type == 6) {
        if (m_252 == 0) {
            if (on)
                ((DMSPoint *)*it)->setDmsHideName(hide);
            ((DMSPoint *)*it)->setDmsHideAndEnable(hide);
        } else {
            ((DMSPoint *)*it)->setDmsHideName(hide);
        }
    } else if (type == 7) {
        if (m_252 == 0) {
            if (on)
                ((DMSPolygon *)*it)->setDmsHideName(hide);
            ((DMSPolygon *)*it)->setDmsHideAndEnable(hide);
        } else {
            ((DMSPolygon *)*it)->setDmsHideName(hide);
        }
    } else if (type == 8) {
        if (m_252 == 0) {
            if (on)
                ((DMSPolygon *)*it)->setDmsHideName(hide);
            ((DMSPolygon *)*it)->setDmsHideAndEnable(hide);
        } else {
            ((DMSPolygon *)*it)->setDmsHideName(hide);
        }
    } else if (type == 9) {
        if (m_252 == 0) {
            if (on)
                ((DMSPolygon *)*it)->setDmsHideName(hide);
            ((DMSPolygon *)*it)->setDmsHideAndEnable(hide);
        } else {
            ((DMSPolygon *)*it)->setDmsHideName(hide);
        }
    } else if (type == 10) {
        if (m_252 == 0) {
            if (on)
                ((DMSLine *)*it)->setDmsHideName(hide);
            ((DMSLine *)*it)->setDmsHideAndEnable(hide);
        } else {
            ((DMSLine *)*it)->setDmsHideName(hide);
        }
    } else if (type == 11) {
        if (m_252 == 0) {
            if (on)
                ((DMSText *)*it)->setDmsHideName(hide);
            ((DMSText *)*it)->setDmsHideAndEnable(hide);
        } else {
            ((DMSText *)*it)->setDmsHideName(hide);
        }
    } else if (type == 12) {
        if (m_252 == 0) {
            if (on)
                ((DMSPolygon *)*it)->setDmsHideName(hide);
            ((DMSPolygon *)*it)->setDmsHideAndEnable(hide);
        } else {
            ((DMSPolygon *)*it)->setDmsHideName(hide);
        }
    } else if (type == 13) {
        if (m_252 == 0) {
            if (on)
                ((DMSPolygon *)*it)->setDmsHideName(hide);
            ((DMSPolygon *)*it)->setDmsHideAndEnable(hide);
        } else {
            ((DMSPolygon *)*it)->setDmsHideName(hide);
        }
    } else if (type == 18) {
        if (m_252 == 0) {
            if (on)
                ((DMSLine *)*it)->setDmsHideName(hide);
            ((DMSLine *)*it)->setDmsHideAndEnable(hide);
        } else {
            ((DMSLine *)*it)->setDmsHideName(hide);
        }
    } else if (type == 16) {
    } else if (type == 15) {
        if (m_252 == 0) {
            if (on)
                ((DMSLine *)*it)->setDmsHideName(hide);
            ((DMSLine *)*it)->setDmsHideAndEnable(hide);
        } else {
            ((DMSLine *)*it)->setDmsHideName(hide);
        }
    } else if (type == 14) {
        if (m_252 == 0) {
            if (on)
                ((DMSFunction *)*it)->setFunctionShowNaneEnable(hide);
            ((DMSFunction *)*it)->setDmsHideAndEnable(hide);
        } else {
            ((DMSFunction *)*it)->setFunctionShowNaneEnable(hide);
        }
    } else if (type == 21) {
        if (m_252 == 0) {
            if (on)
                ((DMSText *)*it)->setDmsHideName(hide);
            ((DMSText *)*it)->setDmsHideAndEnable(hide);
        } else {
            ((DMSText *)*it)->setDmsHideName(hide);
        }
    } else if (type == 22) {
        if (m_252 == 0) {
            if (on)
                ((DMSText *)*it)->setDmsHideName(hide);
            ((DMSText *)*it)->setDmsHideAndEnable(hide);
        } else {
            ((DMSText *)*it)->setDmsHideName(hide);
        }
    } else if (type == 23) {
        if (m_252 == 0) {
            if (on)
                ((DMSText *)*it)->setDmsHideName(hide);
            ((DMSText *)*it)->setDmsHideAndEnable(hide);
        } else {
            ((DMSText *)*it)->setDmsHideName(hide);
        }
    } else if (type == 24) {
        if (m_252 == 0) {
            if (on)
                ((DMSPolygon *)*it)->setDmsHideName(hide);
            ((DMSPolygon *)*it)->setDmsHideAndEnable(hide);
        } else {
            ((DMSPolygon *)*it)->setDmsHideName(hide);
        }
    } else if (type == 28) {
        if (m_252 == 0) {
            if (on)
                ((DMSPolygon *)*it)->setDmsHideName(hide);
            ((DMSPolygon *)*it)->setDmsHideAndEnable(hide);
        } else {
            ((DMSPolygon *)*it)->setDmsHideName(hide);
        }
    }
}

int DMSHideNameDlg::InsertItemObj(int type, int, bool init)
{
    QString prefix;
    QString name;
    int count = 0;
    for (QValueListIterator<QCanvasItem *> it = m_264.begin(); it != m_264.end(); ++it) {
        if (GetAttrValue(it) == type) {
            if (init) {
                if (type == 2)
                    prefix = lineNames[m_256];
                else
                    prefix = attrNames[type];
                name = GetAttrName(it, type);
                bool shown = GetCheckHide(it, type);
                QCheckListItem *item = new QCheckListItem(m_224, tr(prefix.latin1()) + QTextCodec::codecForName("GBK")->toUnicode(name.latin1()), QCheckListItem::CheckBox);
                item->setOn(!shown);
                m_268.append(item);
            } else {
                SetTitleClicked(type, it, (*m_272)->isOn());
                ++m_272;
            }
            count++;
        }
    }
    return count;
}

void DMSHideNameDlg::enterBtnClicked()
{
    m_272 = m_268.begin();
    int n = 0;
    for (int i = 0; i < 28; i++)
        n += InsertItemObj(i + 1, n, false);
    accept();
}

void DMSHideNameDlg::initUI(QCanvasItemList)
{
    m_220 = new QGroupBox(QTextCodec::codecForName("GBK")->toUnicode(""), this);
    m_220->setGeometry(2, 2, 156, 180);
    m_220->setFont(QFont("times", 14, 50));
    m_224 = new QListView(this);
    m_224->setRootIsDecorated(false);
    m_224->addColumn("");
    m_224->header()->hide();
    m_224->setGeometry(2, 2, 156, 154);
    m_268.clear();
    int i = 0;
    int n = 0;
    for (; i < 28; i++)
        n += InsertItemObj(i + 1, n, true);
    m_224->setCurrentItem(0);
    m_224->setSorting(-1, false);
    m_236 = new QCheckBox(tr("全选"), this);
    m_236->setGeometry(8, 156, 144, 21);
    m_228 = new QPushButton(tr("应用列表"), this, "EnterBtn");
    m_228->setGeometry(17, 185, 60, 21);
    m_228->setFont(QFont("times", 14, 50));
    m_232 = new QPushButton(tr("所见选取"), this, "CancelBtn");
    m_232->setGeometry(87, 185, 60, 21);
    m_232->setFont(QFont("times", 14, 50));
    connect(m_228, SIGNAL(clicked()), this, SLOT(enterBtnClicked()));
    connect(m_232, SIGNAL(clicked()), this, SLOT(reject()));
    connect(m_236, SIGNAL(clicked( )), this, SLOT(SetAllClicked()));
}

DMSHideNameDlg::DMSHideNameDlg(QCanvasItemList items, int mode, QWidget *parent, const char *name)
    : NMQDialog(parent, name, true)
{
    m_252 = mode;
    QFont f(font());
    f.setPointSize(14);
    setFont(f);
    if (m_252 == 0)
        setCaption(tr("隐藏对象"));
    else
        setCaption(tr("隐藏名称"));
    setFixedSize(160, 208);
    QPEApplication::setInputMethodHint(this, QPEApplication::AlwaysOff);
    m_264 = items;
    clearWFlags(WStyle_ContextHelp);
    initUI(items);
}
