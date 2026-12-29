// GDKViewHtml (see gdkviewhtml.h).

#include <iostream>
#include "gdkviewhtml.h"
#include <qapplication.h>
#include <qtextbrowser.h>
#include <qtextcodec.h>
#include <qregexp.h>
#include <qfile.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define DMSNAMES_H      // vendor: GDK was built with an older dmslink.h, without the names
#include "dms.h"
#include "dmathview.h"
#include "dmspoint.h"
#include "dmsline.h"
#include "dmsthreecircle.h"
#include "dmsregion.h"
#include "dmsarc.h"
#include "dmsfan.h"
#include "dmsconicbase.h"
#include "dmspolygon.h"
#include "dmsthreepointangle.h"
#include "dmstext.h"
#include "dmsimage.h"
#include "dmsfunction.h"
#include "dmsvector.h"
#include "dmscirclegugan.h"
#include "dmsanglemark.h"
#include "dmsvariables.h"
#include "dmspluralnroot.h"
#include "dmslink.h"
#include "nk2skinbutton.h"
#include "nk2messagebox.h"
#include "nk2inputdialog.h"
#include "nk2waitdialog.h"
#include "gdkcodes.h"
#include "gdkattributehtml.h"
#include "gdksametypehtml.h"
#include "gdkfavorites.h"

// The kinds of GetAttrValue(), as the text names them.
static const QString s_kinds[24] = {
    "", "点", "线", "圆", "弧", "扇形", "曲线", "多边形", "角", "文本", "图片", "区域",
    "函数", "角标注", "直线标注", "向量", "复数", "区间滑杆", "圆形滑竿", "参数", "测量", "计算", "开方复数", "变换"
};
static const QString s_lineKinds[3] = { "直线 ", "射线 ", "线段 " };
static const QString s_dropped[12] = { "0", "1", "2", "3", "4", "5", "6", "7", "8", "9", "(", ")" };
static const QString s_help = QTextCodec::codecForName("GBK")->toUnicode("<b>☆ 请按 [ 输入 ] 键开始查看解答和图片演示过程 ,<br/>☆ 请按 [ ↓ ] 键正向查看 , 请按 [ ↑ ] 反向查看 ,<br>"
    "☆ 请按 [ ← ] 查看上题 , 请按 [ → ] 查看下题 ,<br></b>");

GDKViewHtml *GDKViewHtml::s_pWindow = 0;
ulong GDKViewHtml::s_dwCurFontSize = 12;

void GDKViewHtml::freeWindow()
{
    if (s_pWindow) {
        delete s_pWindow;
        s_pWindow = 0;
    }
}

void GDKViewHtml::closeEvent(QCloseEvent *e)
{
    NK2Window::closeEvent(e);
    if (s_pWindow) {
        delete s_pWindow;
        s_pWindow = 0;
    }
}

void GDKViewHtml::showEvent(QShowEvent *e)
{
    NK2Window::showEvent(e);
}

void GDKViewHtml::RemoveFile(QString file)
{
#ifdef NOAH_HOST_PORT
    QFile::remove(file);
#else
    char name[100];
    strcpy(name, file.latin1());
    remove(name);
#endif
}

QString GDKViewHtml::GetAttrName(QValueListIterator<QCanvasItem *> it, int kind)
{
    if (kind == 1)
        return ((DMSPoint *)*it)->m_124;
    else if (kind == 2)
        return ((DMSLine *)*it)->m_124;
    else if (kind == 15)
        return ((DMSLine *)*it)->m_124;
    else if (kind == 16)
        return ((DMSLine *)*it)->m_124;
    else if (kind == 3)
        return ((DMSCircle *)*it)->m_124;
    else if (kind == 4)
        return ((DMSArc *)*it)->m_124;
    else if (kind == 5)
        return ((DMSFan *)*it)->m_124;
    else if (kind == 6)
        return ((DMSConicBase *)*it)->m_124;
    else if (kind == 7)
        return ((DMSPolygon *)*it)->m_124;
    else if (kind == 8)
        return ((DMSAngle *)*it)->m_124;
    else if (kind == 9)
        return ((DMSText *)*it)->m_124;
    else if (kind == 10)
        return ((DMSImage *)*it)->m_124;
    else if (kind == 12)
        return ((DMSFunction *)*it)->m_124;
    else if (kind == 11)
        return ((DMSRegion *)*it)->m_124;
    else if (kind == 17)
        return ((DMSIntervalStepGugan *)*it)->m_124;
    else if (kind == 18)
        return ((DMSCircleGugan *)*it)->m_124;
    else if (kind == 13)
        return ((DMSAngleMark *)*it)->m_124;
    else if (kind == 19 || kind == 21 || kind == 20)
        return ((DMSVariables *)*it)->m_124;
    else if (kind == 22)
        return ((DMSPluralNRoot *)*it)->m_124;
    else if (kind == 23)
        return "trans";
    else if (kind == 24)
        return "zoom";
    else if (kind == 25)
        return "move";
    else
        return "";
}

void GDKViewHtml::showImage(bool show, QString file)
{
    if (show) {
        m_dms->show();
        if (m_hasImage) {
            for (int i = 0; i < GDK_LINES; i++) {
                if (m_lines[i]) {
                    delete m_lines[i];
                    m_lines[i] = 0;
                }
            }
            for (int i = 0; i < 10; i++) {
                if (m_regions[i]) {
                    delete m_regions[i];
                    m_regions[i] = 0;
                }
            }
            // RE: vendor: 10 instead of 6: the last four are the first of m_regions, which are 0 by now
#ifdef __mips__
            for (int i = 0; i < 10; i++) {
#else
            for (int i = 0; i < GDK_CIRCLES; i++) {
#endif
                if (m_circles[i]) {
                    delete m_circles[i];
                    m_circles[i] = 0;
                }
            }
        }
        if (m_view->loadAllObject(file)) {
            m_items = m_view->canvas()->allItems();
            m_view->ZoomDms(m_width, m_height);
            m_view->setMyGrid(false);
            m_view->setMyAxes(false);
            m_hasImage = true;
            for (int i = 0; i < GDK_LINES; i++)
                m_lines[i] = new DMSLine(m_view->canvas());
            for (int i = 0; i < GDK_CIRCLES; i++)
                m_circles[i] = new DMSThreeCircle(m_view->canvas());
            for (int i = 0; i < GDK_REGIONS; i++)
                m_regions[i] = new DMSRegion(m_view->canvas());
#ifdef NOAH_HOST_RESIZE
            place(true);
#else
            m_dms->setGeometry(320 - m_width, 0, m_width, m_height);
            m_question->setGeometry(0, 0, 320 - m_width, m_height);
            m_solution->setGeometry(0, m_height, 320, 216 - m_height);
#endif
            m_view->canvas()->update();
        } else {
            m_hasImage = false;
            m_dms->hide();
#ifdef NOAH_HOST_RESIZE
            place(false);
#else
            m_question->setGeometry(0, 0, 320, 100);
            m_solution->setGeometry(0, 100, 320, 116);
#endif
        }
    } else {
        m_dms->hide();
#ifdef NOAH_HOST_RESIZE
        place(false);
#else
        m_question->setGeometry(0, 0, 320, 100);
        m_solution->setGeometry(0, 100, 320, 116);
#endif
    }
}

#ifdef NOAH_HOST_RESIZE
void GDKViewHtml::place(bool drawing)
{
    const int high = drawing ? m_height : 100 * height() / 214;
    m_dms->setGeometry(width() - m_width, 0, m_width, m_height);
    m_question->setGeometry(0, 0, drawing ? width() - m_width : width(), high);
    m_solution->setGeometry(0, high, width(), height() + 2 - high);
}

void GDKViewHtml::resizeEvent(QResizeEvent *e)
{
    NK2Window::resizeEvent(e);
    const int w = width() / 2, h = 140 * height() / 214;
    if (!m_dms || (w == m_width && h == m_height))
        return;
    m_width = w;
    m_height = h;
    showImage(m_show, m_file);          // the drawing is loaded again: it is scaled only once
    if (m_demo && m_show && m_hasImage)
        ImgDemo(*m_demo);
}
#endif

int GDKViewHtml::GetAttrValue(QValueListIterator<QCanvasItem *> it)
{
    QString name;
    uint rtti = (*it)->rtti();
    int ret = 0;
    int kind = 0;
    if ((rtti & 0xff00) == 0x300) {
        ret = kind = 1;
        if ((rtti & 0xff0f) == 0x303)
            m_pointKind = true;
        else
            m_pointKind = false;
    } else if ((rtti & 0xff00) == 0x500) {
        if ((rtti & 0xfff0) == 0x570) {
            if ((rtti & 0xffff) == 0x574) {
                ret = kind = 17;
            } else if ((rtti & 0xffff) == 0x573) {
                ret = kind = 18;
            } else {
                return 0;
            }
        } else if ((rtti & 0xfff0) == 0x520) {
            if ((rtti & 0x52f) == 0x523) {
                ret = kind = 16;
                m_circleKind = 1;
            } else if ((rtti & 0x52f) == 0x525) {
                ret = kind = 22;
                m_circleKind = 0;
            } else if (((DMSVector *)*it)->m_496 == 1) {
                ret = kind = 16;
                m_circleKind = 1;
            } else {
                ret = kind = 15;
                m_circleKind = 2;
            }
        } else if ((rtti & 0xfff0) == 0x510) {
            ret = kind = 2;
            m_lineKind = 0;
        } else if ((rtti & 0xfff0) == 0x550) {
            ret = kind = 2;
            m_lineKind = 1;
        } else if ((rtti & 0xfff0) == 0x530 || (rtti & 0xfff0) == 0x540) {
            ret = kind = 2;
            m_lineKind = 2;
        } else {
            return 0;
        }
    } else if ((rtti & 0xff00) == 0x400) {
        if ((rtti & 0xfff0) == 0x420) {
            ret = kind = 4;
        } else if ((rtti & 0xfff0) == 0x430) {
            ret = kind = 5;
        } else {
            ret = kind = 3;
        }
    } else if ((rtti & 0xff00) == 0x600) {
        ret = kind = 6;
    } else if ((rtti & 0xff00) == 0x700) {
        if ((rtti & 0xfff0) == 0x740)
            ret = 11;
        else
            ret = 7;
        m_angleKind = rtti & 0xfff0;
        if (m_angleKind == 0x730) {
            m_angleKind = 0;
        } else if (m_angleKind == 0x720) {
            m_angleKind = 1;
        } else if (m_angleKind == 0x710) {
            m_angleKind = rtti & 0xffff;
            if (m_angleKind == 0x711)
                m_angleKind = 1;
            else if (m_angleKind == 0x712)
                m_angleKind = 2;
        } else {
            m_angleKind = 100;
        }
        kind = ret;
    } else if ((rtti & 0xff00) == 0x800) {
        if ((rtti & 0xfff0) == 0x830)
            m_textKind = false;
        else
            m_textKind = true;
        ret = kind = 8;
    } else if ((rtti & 0xff00) == 0xb00) {
        if ((rtti & 3) == 1) {
            ret = kind = 9;
        } else if ((rtti & 3) == 2) {
            ret = kind = 10;
        } else {
            return 0;
        }
    } else if ((rtti & 0xff00) == 0xc00) {
        ret = rtti & 0xcf0;
        if (ret == 0xc50) {
            ret = kind = 12;
        } else if (ret == 0xc20) {
            kind = ret;
            int type = ((DMSLink *)*it)->m_368 % 10;
            if (type == 1) {
                ret = kind = 23;
            } else if (type == 2) {
                ret = kind = 24;
            } else if (type == 3) {
                ret = kind = 25;
            }
        } else {
            return 0;
        }
    } else if ((rtti & 0xff00) == 0x900) {
        if ((rtti & 0xfff0) == 0x910) {
            return 0;
        } else if ((rtti & 0xfff0) == 0x920) {
            ret = kind = 13;
        } else {
            return 0;
        }
    } else if ((rtti & 0xff00) == 0xa00) {
        if ((rtti & 0xa0f) == 0xa01) {
            ret = kind = 19;
        } else if ((rtti & 0xa0f) == 0xa02) {
            ret = kind = 21;
        } else if ((rtti & 0xa0f) == 0xa03 || (rtti & 0xa0f) == 0xa04) {
            ret = kind = 20;
        } else {
            return 0;
        }
    } else {
        return 0;
    }
    name = GetAttrName(it, kind);
    if (name.length() == 0)
        return 0;
    return ret;
}

void GDKViewHtml::changeTextViewFont()
{
    int y = m_question->contentsY();
    int height = m_question->contentsHeight();
    QFont font(m_question->font());
    font.setPointSize(s_dwCurFontSize);
    m_question->setFont(font);
    int y2 = m_solution->contentsY();
    int height2 = m_solution->contentsHeight();
    QFont font2(m_solution->font());
    font2.setPointSize(s_dwCurFontSize);
    m_solution->setFont(font2);
    if (m_btnZoom) {
        if (s_dwCurFontSize == 16) {
            m_btnZoom->setIconSet(gdkLoadPixmap(QString("zoomout")), gdkLoadPixmap(QString("zoomout_clk")),
                                  gdkLoadPixmap(QString("zoomout_gry")));
            m_btnZoom->setText(tr("字体缩小"));
        } else {
            m_btnZoom->setIconSet(gdkLoadPixmap(QString("zoomin")), gdkLoadPixmap(QString("zoomin_clk")),
                                  gdkLoadPixmap(QString("zoomin_gry")));
            m_btnZoom->setText(tr("字体放大"));
        }
    }
    m_question->setText(m_question->text(), QString::null);
    y = y * m_question->contentsHeight() / height;
    m_question->setContentsPos(0, y);
    m_solution->setText(m_solution->text(), QString::null);
    y2 = y2 * m_solution->contentsHeight() / height2;
    m_solution->setContentsPos(0, y2);
}

void GDKViewHtml::procTitleButtonClicked()
{
    if (s_dwCurFontSize == 16)
        s_dwCurFontSize = 12;
    else
        s_dwCurFontSize = 16;
    changeTextViewFont();
}

void GDKViewHtml::refreshPackages()
{
    if (m_hasImage) {
        showImage(m_show, m_file);
        m_view->canvas()->update();
    }
}

void GDKViewHtml::showFavorites()
{
    QString msg = tr("已经保存到收藏夹:");
    QString name = GDKFavorites::selectName(this);
    if (!name.isEmpty()) {
        tagDataPackInfo info;
        NK2_NOH_GetDataPackInfo(&info, 0);
        if (!GDKFavorites::addLemma(name, m_no.toUInt(), info))
            msg = tr("该收藏夹已满:");
        (msg += " ") += name;
        NK2MessageBox::setCloseTime(2000);
        NK2MessageBox::information(this, QString::null, msg);
    }
}

void GDKViewHtml::showAttribute()
{
    GDKAttributeHtml::showWindow(m_path, this);
}

void GDKViewHtml::showSameHtml()
{
    GDKSameTypeHtml::showTypeWindow(m_item, m_no, 0);
}

void GDKViewHtml::initTitleWidgets()
{
    m_btnGoto = new NK2SkinButton(customBar(), gdkLoadPixmap(QString("goto")),
            gdkLoadPixmap(QString("goto_clk")), gdkLoadPixmap(QString("goto_gry")), tr("跳转"));
    connect(m_btnGoto, SIGNAL(clicked()), this, SLOT(procGoto()));
    m_btnSame = new NK2SkinButton(customBar(), gdkLoadPixmap(QString("same")),
            gdkLoadPixmap(QString("same_clk")), gdkLoadPixmap(QString("same_gry")), tr("同类型题"));
    connect(m_btnSame, SIGNAL(clicked()), this, SLOT(showSameHtml()));
    m_btnAttribute = new NK2SkinButton(customBar(), gdkLoadPixmap(QString("properties")),
            gdkLoadPixmap(QString("properties_clk")), gdkLoadPixmap(QString("properties_gry")), tr("题目属性"));
    connect(m_btnAttribute, SIGNAL(clicked()), this, SLOT(showAttribute()));
    m_btnFavorites = new NK2SkinButton(customBar(), gdkLoadPixmap(QString("favorites")),
            gdkLoadPixmap(QString("favorites_clk")), gdkLoadPixmap(QString("favorites_gry")), tr("收藏夹"));
    connect(m_btnFavorites, SIGNAL(clicked()), this, SLOT(showFavorites()));
    m_btnRefresh = new NK2SkinButton(customBar(), gdkLoadPixmap(QString("refresh")),
            gdkLoadPixmap(QString("refresh_clk")), gdkLoadPixmap(QString("refresh_gry")), tr("刷新图形"));
    connect(m_btnRefresh, SIGNAL(clicked()), this, SLOT(refreshPackages()));
    m_btnZoom = new NK2SkinButton(customBar(), gdkLoadPixmap(QString("zoomin")),
            gdkLoadPixmap(QString("zoomin_clk")), gdkLoadPixmap(QString("zoomin_gry")), tr("字体大小"));
    connect(m_btnZoom, SIGNAL(clicked()), this, SLOT(procTitleButtonClicked()));
}

GDKViewHtml::~GDKViewHtml()
{
    if (m_hasImage) {
        for (int i = 0; i < GDK_LINES; i++) {
            if (m_lines[i]) {
                delete m_lines[i];
                m_lines[i] = 0;
            }
        }
        for (int i = 0; i < GDK_CIRCLES; i++) {
            if (m_circles[i]) {
                delete m_circles[i];
                m_circles[i] = 0;
            }
        }
        for (int i = 0; i < GDK_REGIONS; i++) {
            if (m_regions[i]) {
                delete m_regions[i];
                m_regions[i] = 0;
            }
        }
        if (m_dms) {
            delete m_dms;
            m_dms = 0;
        }
    }
    for (int i = 0; i < m_picCount; i++)
        RemoveFile(m_pics[i]);
    for (int i = 0; i < m_drawingCount; i++)
        RemoveFile(GDK_TMP + m_drawings[i] + ".dms");
    RemoveFile(m_tmpFile);
#ifdef NOAH_HOST_RESIZE
    delete m_demo;
#endif
    if (m_btnGoto) {
        delete m_btnGoto;
        m_btnGoto = 0;
    }
    if (m_btnSame) {
        delete m_btnSame;
        m_btnSame = 0;
    }
    if (m_btnAttribute) {
        delete m_btnAttribute;
        m_btnAttribute = 0;
    }
    if (m_btnFavorites) {
        delete m_btnFavorites;
        m_btnFavorites = 0;
    }
    if (m_btnRefresh) {
        delete m_btnRefresh;
        m_btnRefresh = 0;
    }
    if (m_btnZoom) {
        delete m_btnZoom;
        m_btnZoom = 0;
    }
    if (m_question) {
        delete m_question;
        m_question = 0;
    }
    if (m_solution) {
        delete m_solution;
        m_solution = 0;
    }
}

QString GDKViewHtml::decomposePath(QString path)
{
    // the path's bytes are GBK, one byte a character, as are this file's: "＼" is two characters
    QString parts[10];
    QString parts2[10];         // unused
    QString rest = path + "＼";
    rest = rest.replace(QRegExp(QString("\\")), QString("＼"));
    int last = 0;
    int pos = rest.find("＼");
    while (pos != -1) {
        parts[last] = rest.mid(0, pos);
        rest = rest.remove(0, pos + 2);
        pos = rest.find("＼");
        last++;
    }
    last--;
    return parts[last];
}

QString GDKViewHtml::getImageLoad(QString name)
{
    return "<img src = " + GDK_PICS_PATH + name + ".png>";
}

void GDKViewHtml::ReadHtml(QString content)
{
    m_titlePos = content.find("<题/>");
    m_problemPos = content.find("<问/>");
    m_solvePos = content.find("<解/>");
    if (m_titlePos != -1 && m_problemPos != -1 && m_solvePos != -1) {
        m_title = content.mid(m_titlePos + 5, m_problemPos - m_titlePos - 5);
        m_title.replace(QRegExp(QString("<br/>")), QString(""));
        m_problem = content.mid(m_problemPos + 5, m_solvePos - m_problemPos - 5);
        m_problem.replace(QRegExp(QString("<br/>")), QString(""));
        m_solve = content.right(content.length() - m_solvePos - 5);
        m_solve.replace(QRegExp(QString("＜!")), QString("<!"));
        m_solve.replace(QRegExp(QString("/＞")), QString("/>"));
        if (m_title == "")
            m_question->setText(QTextCodec::codecForName("GBK")->toUnicode(
                    ("<b>" + getImageLoad("problem") + m_problem + "</b>").latin1()), QString::null);
        else
            m_question->setText(QTextCodec::codecForName("GBK")->toUnicode(
                    ("<b>" + getImageLoad("title") + m_title + "<br>" + getImageLoad("problem") + m_problem
                     + "</b>").latin1()), QString::null);
        // The steps: the lines that are not empty.
        m_stepCount = 0;
        QString lines[GDK_MAX_STEPS];
        QString rest(m_solve);
        int i = 0;
        int pos = rest.find("<br/>");
        if (pos == -1) {
            lines[0] = rest;
        } else {
#ifdef __mips__
            while (pos != -1) {
#else
            while (pos != -1 && i < GDK_MAX_STEPS) {        // Vendor bug: not tested
#endif
                lines[i] = rest.mid(0, pos + 5);
                if (lines[i] != "<br/>") {
                    m_steps[m_stepCount] = lines[i];
                    m_stepCount++;
                }
                rest = rest.remove(0, pos + 5);
                pos = rest.find("<br/>");
                i++;
            }
        }
    } else
        m_question->setText(QTextCodec::codecForName("GBK")->toUnicode(content.latin1()), QString::null);
}

void GDKViewHtml::initUI()
{
    initTitleWidgets();
    setFont(QFont("times", 14));
    setFixedSize(320, 214);
    m_curStep = -1;
    m_width = 160;
    m_height = 140;
    m_drawingStep = 0;
    m_curDrawing = 0;
    m_hasImage = false;
    m_show = 0;
    m_no = decomposePath(m_path);
    setCaption(QTextCodec::codecForName("GBK")->toUnicode(("第" + m_no + "题").latin1()));
    m_question = new QTextBrowser(this, 0);
    m_question->setTextFormat(Qt::RichText);
    QColorGroup group(colorGroup());
    QColor color(group.foreground());
    if (color.red() == 255) {
        // a dark theme: the pictures are black on white
        QColorGroup paper(m_question->paperColorGroup());
        paper.setBrush(QColorGroup::Text, QBrush(QColor(0, 0, 0)));
        m_question->setPaperColorGroup(paper);
        m_question->setPaper(QBrush(QColor(220, 220, 220)));
    }
    m_question->setVScrollBarMode(QScrollView::AlwaysOn);
    m_question->setHScrollBarMode(QScrollView::AlwaysOn);
    m_solution = new QTextBrowser(this, 0);
    m_solution->setTextFormat(Qt::RichText);
    if (color.red() == 255) {
        QColorGroup paper(m_solution->paperColorGroup());
        paper.setBrush(QColorGroup::Text, QBrush(QColor(0, 0, 0)));
        m_solution->setPaperColorGroup(paper);
        m_solution->setPaper(QBrush(QColor(220, 220, 220)));
    }
    m_solution->setVScrollBarMode(QScrollView::AlwaysOn);
    m_solution->setHScrollBarMode(QScrollView::AlwaysOff);
    m_solution->setFocus();
    m_solution->setText(s_help, QString::null);
    // The pictures ("/src..gif") are copied to /tmp.
    int start[1000];
    int stop[1000];
    QString files[1000];
    QString rest(m_content);
    QString rest2(m_content);
    int p = m_content.find("/src");
    int q = m_content.find("gif");
    m_picCount = 0;
#ifdef __mips__
    while (p != -1 && q != -1) {
#else
    while (p != -1 && q != -1 && m_picCount < 1000 && m_picCount < GDK_MAX_PICS) {      // Vendor bug: not tested
#endif
        rest = rest.mid(p + 4, rest.length() - p - 4);
        rest2 = rest2.mid(q + 3, rest2.length() - q - 3);
        if (m_picCount == 0) {
            start[m_picCount] = p;
            stop[m_picCount] = q;
        } else {
            start[m_picCount] = start[m_picCount - 1] + p + 4;
            stop[m_picCount] = stop[m_picCount - 1] + q + 3;
        }
        files[m_picCount] = m_content.mid(start[m_picCount], stop[m_picCount] - start[m_picCount] + 3);
        m_pics[m_picCount] = files[m_picCount];
        m_pics[m_picCount].replace(QRegExp(QString("/src/photo/body/")), QString(GDK_TMP));
        NK2_NOH_CopyFile(QTextCodec::codecForName("GBK")->fromUnicode(files[m_picCount]),
                         QTextCodec::codecForName("GBK")->fromUnicode(m_pics[m_picCount]));
        p = rest.find("/src");
        q = rest2.find("gif");
        m_picCount++;
    }
    m_content.replace(QRegExp(QString("/src/photo/body/")), QString(GDK_TMP));
    ReadHtml(m_content);
    // The drawings named in the steps: <!name/>.
    m_drawingCount = 0;
    for (int i = 0; i < m_stepCount; i++) {
        QString steps[GDK_MAX_STEPS];
        steps[i] = m_steps[i];
        steps[i].replace(QRegExp(QString("<br/>")), QString(""));
#ifndef __mips__
        if (m_drawingCount == GDK_DRAWINGS)             // Vendor bug: not tested
            break;
#endif
        if (steps[i].find("<!") != -1 && steps[i].find("/>") != -1) {
            if (steps[i].mid(steps[i].find("<!") + 2, steps[i].find("/>") - steps[i].find("<!") - 2) != "") {
                m_drawings[m_drawingCount] = steps[i].mid(steps[i].find("<!") + 2,
                                                          steps[i].find("/>") - steps[i].find("<!") - 2);
                m_drawingCount++;
            }
        }
    }
    m_dms = new DMS(this, 0, 0);
    m_view = m_dms->m_160;
    m_dms->setType(false);
    bool found = false;
    bool own = false;           // the theme's own drawing is among them
    for (int i = 0; i < m_drawingCount; i++) {
        m_packFile = "/dms/" + m_drawings[i] + ".dms";
        m_tmpFile = GDK_TMP + m_drawings[i] + ".dms";
        m_drawingFound[i] = NK2_NOH_CopyFile(QTextCodec::codecForName("GBK")->fromUnicode(m_packFile),
                                             QTextCodec::codecForName("GBK")->fromUnicode(m_tmpFile));
        own = false;
        if (m_drawings[i] == m_no) {
            found = m_drawingFound[i];
            own = true;
        }
    }
    if (!own) {
        m_packFile = "/dms/" + m_no + ".dms";
        m_tmpFile = GDK_TMP + m_no + ".dms";
        found = NK2_NOH_CopyFile(QTextCodec::codecForName("GBK")->fromUnicode(m_packFile),
                                 QTextCodec::codecForName("GBK")->fromUnicode(m_tmpFile));
    }
    m_show = found;
    m_file = GDK_TMP + m_no + ".dms";
    showImage(m_show, m_file);
    s_dwCurFontSize = 12;
}

GDKViewHtml::GDKViewHtml(tagFileItemStruct item, const QString &path, const QString &content, QWidget *parent,
                         const char *name)
    : NK2Window(parent, "viewhtml", 1, 0)
{
    m_item = item;
    m_path = path;
    m_content = content;
#ifndef __mips__
    // Vendor bug: read before they are set
    m_dms = 0;
    m_drawingCount = m_picCount = 0;
    for (int i = 0; i < GDK_LINES; i++)
        m_lines[i] = 0;
    for (int i = 0; i < GDK_CIRCLES; i++)
        m_circles[i] = 0;
    for (int i = 0; i < GDK_REGIONS; i++)
        m_regions[i] = 0;
#endif
#ifdef NOAH_HOST_RESIZE
    m_demo = 0;
#endif
    initUI();
}

void GDKViewHtml::showWindow(tagFileItemStruct item, const QString &path, const QString &content, QWidget *parent,
                             const char *name)
{
    if (s_pWindow) {
        delete s_pWindow;
        s_pWindow = 0;
    }
    s_pWindow = new GDKViewHtml(item, path, content, parent, name);
    s_pWindow->showMaximized();
}


void GDKViewHtml::procGoto()
{
    bool ok = false;
    static QString s_text("");
    NK2InputDialog::setPixmap(gdkLoadPixmap(QString("bg_find")));
    s_text = NK2InputDialog::getText(tr("跳至"), QTextCodec::codecForName("GBK")->toUnicode("请输入题号："),
                                     s_text, &ok, this, "input");
    if ( ok && !s_text.isEmpty() ) {
        s_text.toInt(&ok);
        QString msg("");
        if (!ok) {
            msg = tr("输入无效!");
        } else {
            tagFileItemStruct item = NK2_NOH_GetFileIndex(QTextCodec::codecForName("GBK")->fromUnicode(s_text));
            if (item.offset == (nk2_ulong32)-2) {
                msg = tr("没有这个题号");
            } else if (item.offset == (nk2_ulong32)-1) {
                msg = tr("没有这个题号");
            } else {
                NK2WaitDialog *wait = new NK2WaitDialog(QString(""), this, "WaitDlg");
                wait->start();
                qApp->processEvents();
                char *content = 0;
                char name[256] = "";
                NK2_GDK_GetPathName(item, name);
                NK2_NOH_GetFileAllContent(item, &content);
                QString path(name);
                QString text(content);
                if (content) {
                    free(content);
                    content = 0;
                }
                wait->stop();
                delete wait;
                close();
                showWindow(item, path, text, 0, 0);
            }
        }
        if (!msg.isEmpty()) {
            NK2MessageBox::setCloseTime(2000);
            NK2MessageBox::information(this, QString::null, msg);
        }
    }
}

// "A" or "A'": a point's name in a list of points; the quote belongs to it.
#define PRIME(s, n) (qstrcmp(s.mid(n, 1), "'") == 0 || qstrcmp(s.mid(n, 1), "\"") == 0)
// The item is the point named at pos.
#define NAMED(s, pos, n, point) \
    if (qstrcmp(item, "点" + s.mid(pos, n)) == 0) \
        point = (DMSPoint *)*it
#define IS(s, t) qstrcmp(s, t) == 0
#define SEGMENT(n, p, q, color) \
    m_lines[n]->setStartPoint(p); \
    m_lines[n]->setEndPoint(q); \
    m_lines[n]->AnimateFocus(4, 15); \
    m_lines[n]->m_40 = QPen(color, 3, Qt::SolidLine); \
    m_lines[n]->setZ(m_lines[n]->z() + 20); \
    m_lines[n]->setDmsHideAndEnable(true)

// Shows what the step speaks of: s1 is the kind of the figure, s5 its points, s3 those of a second one.
void GDKViewHtml::ImgDemo(tagGdkParse parse)
{
    int line[6];
    int region[2];
    for (int j = 0; j < 6; j++)
        line[j] = 0;
    for (int j = 0; j < 2; j++)
        region[j] = 0;
    int lines = 0;
    int regions = 0;
    for (int i = 0; i < parse.count; i++) {
        std::cout << "n=" << i << "::" << parse.s2[i].latin1() << parse.s3[i].latin1() << parse.s1[i].latin1()
                  << parse.s4[i].latin1() << parse.s5[i].latin1() << std::endl;
        std::cout << "------------------------------------------" << std::endl;
        m_points[0] = 0;
        m_points[1] = 0;
        m_points[2] = 0;
        m_points[3] = 0;
        m_points[4] = 0;
        m_points[5] = 0;
        QString item;
        QString name;
        m_items = m_view->canvas()->allItems();
        for (QCanvasItemList::Iterator it = m_items.begin(); it != m_items.end(); ++it) {
            int kind = GetAttrValue(it);
            if (kind == 0)
                continue;
            if (kind == 2)
                item = s_lineKinds[m_lineKind];
#ifndef __mips__
            // RE: the kinds 24 and 25 have no name, the vendor reads behind the table (no point's name either)
            else if (kind >= (int)(sizeof(s_kinds) / sizeof(s_kinds[0])))
                item = "";
#endif
            else
                item = s_kinds[kind];
            name = GetAttrName(it, kind);
            item = item + name;
            if (IS(parse.s1[i], "点") || IS(parse.s1[i], "圆心")) {
                if (PRIME(parse.s5[i], 1)) {
                    NAMED(parse.s5[i], 0, 2, m_points[0]);
                } else {
                    NAMED(parse.s5[i], 0, 1, m_points[0]);
                }
            } else if (IS(parse.s1[i], "线段") || IS(parse.s1[i], "连接") || IS(parse.s1[i], "连结") || IS(parse.s1[i], "延长") ||
                       IS(parse.s1[i], "弦") || IS(parse.s1[i], "高") || IS(parse.s1[i], "边") || IS(parse.s1[i], "径") ||
                       IS(parse.s1[i], "⊥") || IS(parse.s1[i], "∥") || IS(parse.s1[i], "=") || IS(parse.s1[i], "+") ||
                       IS(parse.s1[i], "-") || IS(parse.s1[i], ":") || IS(parse.s1[i], "×") || IS(parse.s1[i], "÷") ||
                       IS(parse.s1[i], "*") || IS(parse.s1[i], "~") || IS(parse.s1[i], "·") || IS(parse.s1[i], "≤") ||
                       IS(parse.s1[i], "≥") || IS(parse.s1[i], "≠") || IS(parse.s1[i], "&gt;") || IS(parse.s1[i], "&lt;")) {
                if (PRIME(parse.s5[i], 1)) {
                    if (PRIME(parse.s5[i], 3)) {
                        NAMED(parse.s5[i], 0, 2, m_points[0]);
                        NAMED(parse.s5[i], 2, 2, m_points[1]);
                    } else {
                        NAMED(parse.s5[i], 0, 2, m_points[0]);
                        NAMED(parse.s5[i], 2, 1, m_points[1]);
                    }
                } else {
                    if (PRIME(parse.s5[i], 2)) {
                        NAMED(parse.s5[i], 0, 1, m_points[0]);
                        NAMED(parse.s5[i], 1, 2, m_points[1]);
                    } else {
                        NAMED(parse.s5[i], 0, 1, m_points[0]);
                        NAMED(parse.s5[i], 1, 1, m_points[1]);
                    }
                }
                if (PRIME(parse.s3[i], 1)) {
                    if (PRIME(parse.s3[i], 3)) {
                        NAMED(parse.s3[i], 0, 2, m_points[2]);
                        NAMED(parse.s3[i], 2, 2, m_points[3]);
                    } else {
                        NAMED(parse.s3[i], 0, 2, m_points[2]);
                        NAMED(parse.s3[i], 2, 1, m_points[3]);
                    }
                } else {
                    if (PRIME(parse.s3[i], 2)) {
                        NAMED(parse.s3[i], 0, 1, m_points[2]);
                        NAMED(parse.s3[i], 1, 2, m_points[3]);
                    } else {
                        NAMED(parse.s3[i], 0, 1, m_points[2]);
                        NAMED(parse.s3[i], 1, 1, m_points[3]);
                    }
                }
            } else if (IS(parse.s1[i], "线") || IS(parse.s1[i], "∠") || IS(parse.s1[i], "角") || IS(parse.s1[i], "△") ||
                       IS(parse.s1[i], "三角形") || IS(parse.s1[i], "∽") || IS(parse.s1[i], "≌") || IS(parse.s1[i], "圆")) {
                if (PRIME(parse.s5[i], 1)) {
                    if (PRIME(parse.s5[i], 3)) {
                        if (PRIME(parse.s5[i], 5)) {
                            NAMED(parse.s5[i], 0, 2, m_points[0]);
                            NAMED(parse.s5[i], 2, 2, m_points[1]);
                            NAMED(parse.s5[i], 4, 2, m_points[2]);
                        } else {
                            NAMED(parse.s5[i], 0, 2, m_points[0]);
                            NAMED(parse.s5[i], 2, 2, m_points[1]);
                            NAMED(parse.s5[i], 4, 1, m_points[2]);
                        }
                    } else {
                        if (PRIME(parse.s5[i], 4)) {
                            NAMED(parse.s5[i], 0, 2, m_points[0]);
                            NAMED(parse.s5[i], 2, 1, m_points[1]);
                            NAMED(parse.s5[i], 3, 2, m_points[2]);
                        } else {
                            NAMED(parse.s5[i], 0, 2, m_points[0]);
                            NAMED(parse.s5[i], 2, 1, m_points[1]);
                            NAMED(parse.s5[i], 3, 1, m_points[2]);
                        }
                    }
                } else {
                    if (PRIME(parse.s5[i], 2)) {
                        if (PRIME(parse.s5[i], 4)) {
                            NAMED(parse.s5[i], 0, 1, m_points[0]);
                            NAMED(parse.s5[i], 1, 2, m_points[1]);
                            NAMED(parse.s5[i], 3, 2, m_points[2]);
                        } else {
                            NAMED(parse.s5[i], 0, 1, m_points[0]);
                            NAMED(parse.s5[i], 1, 2, m_points[1]);
                            NAMED(parse.s5[i], 3, 1, m_points[2]);
                        }
                    } else {
                        if (PRIME(parse.s5[i], 3)) {
                            NAMED(parse.s5[i], 0, 1, m_points[0]);
                            NAMED(parse.s5[i], 1, 1, m_points[1]);
                            NAMED(parse.s5[i], 2, 2, m_points[2]);
                        } else {
                            NAMED(parse.s5[i], 0, 1, m_points[0]);
                            NAMED(parse.s5[i], 1, 1, m_points[1]);
                            NAMED(parse.s5[i], 2, 1, m_points[2]);
                        }
                    }
                }
                if (PRIME(parse.s3[i], 1)) {
                    if (PRIME(parse.s3[i], 3)) {
                        if (PRIME(parse.s3[i], 5)) {
                            NAMED(parse.s3[i], 0, 2, m_points[3]);
                            NAMED(parse.s3[i], 2, 2, m_points[4]);
                            NAMED(parse.s3[i], 4, 2, m_points[5]);
                        } else {
                            NAMED(parse.s3[i], 0, 2, m_points[3]);
                            NAMED(parse.s3[i], 2, 2, m_points[4]);
                            NAMED(parse.s3[i], 4, 1, m_points[5]);
                        }
                    } else {
                        if (PRIME(parse.s3[i], 4)) {
                            NAMED(parse.s3[i], 0, 2, m_points[3]);
                            NAMED(parse.s3[i], 2, 1, m_points[4]);
                            NAMED(parse.s3[i], 3, 2, m_points[5]);
                        } else {
                            NAMED(parse.s3[i], 0, 2, m_points[3]);
                            NAMED(parse.s3[i], 2, 1, m_points[4]);
                            NAMED(parse.s3[i], 3, 1, m_points[5]);
                        }
                    }
                } else {
                    if (PRIME(parse.s3[i], 2)) {
                        if (PRIME(parse.s3[i], 4)) {
                            NAMED(parse.s3[i], 0, 1, m_points[3]);
                            NAMED(parse.s3[i], 1, 2, m_points[4]);
                            NAMED(parse.s3[i], 3, 2, m_points[5]);
                        } else {
                            NAMED(parse.s3[i], 0, 1, m_points[3]);
                            NAMED(parse.s3[i], 1, 2, m_points[4]);
                            NAMED(parse.s3[i], 3, 1, m_points[5]);
                        }
                    } else {
                        if (PRIME(parse.s3[i], 3)) {
                            NAMED(parse.s3[i], 0, 1, m_points[3]);
                            NAMED(parse.s3[i], 1, 1, m_points[4]);
                            NAMED(parse.s3[i], 2, 2, m_points[5]);
                        } else {
                            NAMED(parse.s3[i], 0, 1, m_points[3]);
                            NAMED(parse.s3[i], 1, 1, m_points[4]);
                            NAMED(parse.s3[i], 2, 1, m_points[5]);
                        }
                    }
                }
            } else if (IS(parse.s1[i], "四边形") || IS(parse.s1[i], "正方形") || IS(parse.s1[i], "长方形") ||
                       IS(parse.s1[i], "菱形") || IS(parse.s1[i], "梯形")) {
                if (PRIME(parse.s5[i], 1)) {
                    if (PRIME(parse.s5[i], 3)) {
                        if (PRIME(parse.s5[i], 5)) {
                            if (PRIME(parse.s5[i], 7)) {
                                NAMED(parse.s5[i], 0, 2, m_points[0]);
                                NAMED(parse.s5[i], 2, 2, m_points[1]);
                                NAMED(parse.s5[i], 4, 2, m_points[2]);
                                NAMED(parse.s5[i], 6, 2, m_points[3]);
                            } else {
                                NAMED(parse.s5[i], 0, 2, m_points[0]);
                                NAMED(parse.s5[i], 2, 2, m_points[1]);
                                NAMED(parse.s5[i], 4, 2, m_points[2]);
                                NAMED(parse.s5[i], 6, 1, m_points[3]);
                            }
                        } else {
                            if (PRIME(parse.s5[i], 6)) {
                                NAMED(parse.s5[i], 0, 2, m_points[0]);
                                NAMED(parse.s5[i], 2, 2, m_points[1]);
                                NAMED(parse.s5[i], 4, 1, m_points[2]);
                                NAMED(parse.s5[i], 5, 2, m_points[3]);
                            } else {
                                NAMED(parse.s5[i], 0, 2, m_points[0]);
                                NAMED(parse.s5[i], 2, 2, m_points[1]);
                                NAMED(parse.s5[i], 4, 1, m_points[2]);
                                NAMED(parse.s5[i], 5, 1, m_points[3]);
                            }
                        }
                    } else {
                        if (PRIME(parse.s5[i], 4)) {
                            if (PRIME(parse.s5[i], 6)) {
                                NAMED(parse.s5[i], 0, 2, m_points[0]);
                                NAMED(parse.s5[i], 2, 1, m_points[1]);
                                NAMED(parse.s5[i], 3, 2, m_points[2]);
                                NAMED(parse.s5[i], 5, 2, m_points[3]);
                            } else {
                                NAMED(parse.s5[i], 0, 2, m_points[0]);
                                NAMED(parse.s5[i], 2, 1, m_points[1]);
                                NAMED(parse.s5[i], 3, 2, m_points[2]);
                                NAMED(parse.s5[i], 5, 1, m_points[3]);
                            }
                        } else {
                            if (PRIME(parse.s5[i], 5)) {
                                NAMED(parse.s5[i], 0, 2, m_points[0]);
                                NAMED(parse.s5[i], 2, 1, m_points[1]);
                                NAMED(parse.s5[i], 3, 1, m_points[2]);
                                NAMED(parse.s5[i], 4, 2, m_points[3]);
                            } else {
                                NAMED(parse.s5[i], 0, 2, m_points[0]);
                                NAMED(parse.s5[i], 2, 1, m_points[1]);
                                NAMED(parse.s5[i], 3, 1, m_points[2]);
                                NAMED(parse.s5[i], 4, 1, m_points[3]);
                            }
                        }
                    }
                } else {
                    if (PRIME(parse.s5[i], 2)) {
                        if (PRIME(parse.s5[i], 4)) {
                            if (PRIME(parse.s5[i], 6)) {
                                NAMED(parse.s5[i], 0, 1, m_points[0]);
                                NAMED(parse.s5[i], 1, 2, m_points[1]);
                                NAMED(parse.s5[i], 3, 2, m_points[2]);
                                NAMED(parse.s5[i], 5, 2, m_points[3]);
                            } else {
                                NAMED(parse.s5[i], 0, 1, m_points[0]);
                                NAMED(parse.s5[i], 1, 2, m_points[1]);
                                NAMED(parse.s5[i], 3, 2, m_points[2]);
                                NAMED(parse.s5[i], 5, 1, m_points[3]);
                            }
                        } else {
                            if (PRIME(parse.s5[i], 5)) {
                                NAMED(parse.s5[i], 0, 1, m_points[0]);
                                NAMED(parse.s5[i], 1, 2, m_points[1]);
                                NAMED(parse.s5[i], 3, 1, m_points[2]);
                                NAMED(parse.s5[i], 4, 2, m_points[3]);
                            } else {
                                NAMED(parse.s5[i], 0, 1, m_points[0]);
                                NAMED(parse.s5[i], 1, 2, m_points[1]);
                                NAMED(parse.s5[i], 3, 1, m_points[2]);
                                NAMED(parse.s5[i], 4, 1, m_points[3]);
                            }
                        }
                    } else {
                        if (PRIME(parse.s5[i], 3)) {
                            if (PRIME(parse.s5[i], 5)) {
                                NAMED(parse.s5[i], 0, 1, m_points[0]);
                                NAMED(parse.s5[i], 1, 1, m_points[1]);
                                NAMED(parse.s5[i], 2, 2, m_points[2]);
                                NAMED(parse.s5[i], 4, 2, m_points[3]);
                            } else {
                                NAMED(parse.s5[i], 0, 1, m_points[0]);
                                NAMED(parse.s5[i], 1, 1, m_points[1]);
                                NAMED(parse.s5[i], 2, 2, m_points[2]);
                                NAMED(parse.s5[i], 4, 1, m_points[3]);
                            }
                        } else {
                            if (PRIME(parse.s5[i], 4)) {
                                NAMED(parse.s5[i], 0, 1, m_points[0]);
                                NAMED(parse.s5[i], 1, 1, m_points[1]);
                                NAMED(parse.s5[i], 2, 1, m_points[2]);
                                NAMED(parse.s5[i], 3, 2, m_points[3]);
                            } else {
                                NAMED(parse.s5[i], 0, 1, m_points[0]);
                                NAMED(parse.s5[i], 1, 1, m_points[1]);
                                NAMED(parse.s5[i], 2, 1, m_points[2]);
                                NAMED(parse.s5[i], 3, 1, m_points[3]);
                            }
                        }
                    }
                }
            }
        }
#ifndef __mips__
        if (lines + parse.a[i] > GDK_LINES || regions + parse.b[i] > GDK_REGIONS)
            break;                      // Vendor bug: not tested
#endif
        lines += parse.a[i];
        regions += parse.b[i];
        line[0] = lines - parse.a[i];
        line[1] = line[0] + 1;
        line[2] = line[0] + 2;
        line[3] = line[0] + 3;
        line[4] = line[0] + 4;
        line[5] = line[0] + 5;
        region[0] = regions - parse.b[i];
        region[1] = region[0] + 1;
        if (IS(parse.s1[i], "点") || IS(parse.s1[i], "圆心")) {
            if (m_points[0]) {
                m_points[0]->AnimateFocus(4, 15);
                m_points[0]->setDmsHideAndEnable(true);
            }
        } else if (IS(parse.s1[i], "线段") || IS(parse.s1[i], "连接") || IS(parse.s1[i], "连结") || IS(parse.s1[i], "延长") ||
                   IS(parse.s1[i], "弦") || IS(parse.s1[i], "高") || IS(parse.s1[i], "线") || IS(parse.s1[i], "边") ||
                   IS(parse.s1[i], "径")) {
            if (m_points[0] && m_points[1] && m_points[2]) {
                SEGMENT(line[0], m_points[0], m_points[2], QColor(255, 0, 0));
            } else if (m_points[0] && m_points[1]) {
                SEGMENT(line[0], m_points[0], m_points[1], QColor(255, 0, 0));
            }
        } else if (IS(parse.s1[i], "⊥") || IS(parse.s1[i], "∥")) {
            if (m_points[0] && m_points[1]) {
                SEGMENT(line[0], m_points[0], m_points[1], QColor(128, 0, 255));
            }
            if (m_points[2] && m_points[3]) {
                SEGMENT(line[1], m_points[2], m_points[3], QColor(128, 0, 255));
            }
        } else if (IS(parse.s1[i], "=") || IS(parse.s1[i], "+") || IS(parse.s1[i], "-") || IS(parse.s1[i], ":") ||
                   IS(parse.s1[i], "×") || IS(parse.s1[i], "÷") || IS(parse.s1[i], "*") || IS(parse.s1[i], "~") ||
                   IS(parse.s1[i], "·") || IS(parse.s1[i], "≤") || IS(parse.s1[i], "≥") || IS(parse.s1[i], "&gt;") ||
                   IS(parse.s1[i], "&lt;")) {
            if (m_points[0] && m_points[1]) {
                SEGMENT(line[0], m_points[0], m_points[1], QColor(255, 0, 128));
            }
            if (m_points[2] && m_points[3]) {
                SEGMENT(line[1], m_points[2], m_points[3], QColor(0, 128, 255));
            }
        } else if (IS(parse.s1[i], "∠") || IS(parse.s1[i], "角")) {
            if (m_points[0] && m_points[1] && m_points[2]) {
                SEGMENT(line[0], m_points[0], m_points[1], QColor(128, 64, 64));
                SEGMENT(line[1], m_points[1], m_points[2], QColor(128, 64, 64));
            }
        } else if (IS(parse.s1[i], "△") || IS(parse.s1[i], "三角形")) {
            if (m_points[0] && m_points[1] && m_points[2]) {
                SEGMENT(line[0], m_points[0], m_points[1], QColor(255, 0, 255));
                SEGMENT(line[1], m_points[1], m_points[2], QColor(255, 0, 255));
                SEGMENT(line[2], m_points[0], m_points[2], QColor(255, 0, 255));
                m_regions[region[0]]->GDKclear();
                m_regions[region[0]]->setDmsHideAndEnable(false);
                m_regions[region[0]]->addPoint(m_points[0]);
                m_regions[region[0]]->addPoint(m_points[1]);
                m_regions[region[0]]->addPoint(m_points[2]);
                m_regions[region[0]]->addPoint(m_points[0]);
                m_regions[region[0]]->drawregion();
                m_regions[region[0]]->setDmsFillColor(QColor(255, 0, 255));
                m_regions[region[0]]->setDmsFillStyle(Qt::DiagCrossPattern);
                m_regions[region[0]]->setZ(m_regions[region[0]]->z() + 20);
                m_regions[region[0]]->setDmsHideAndEnable(true);
            }
        } else if (IS(parse.s1[i], "圆")) {
#ifndef __mips__
            if (i >= GDK_CIRCLES)       // Vendor bug: not tested
                continue;
#endif
            if (m_points[0] && m_points[1] && m_points[2]) {
                m_circles[i]->setFirstPoint(m_points[0]);
                m_circles[i]->setSecondPoint(m_points[1]);
                m_circles[i]->setThirdPoint(m_points[2]);
                m_circles[i]->setDmsColor(QColor(255, 0, 255));
                m_circles[i]->setDmsLineWidth(2);
                m_circles[i]->getCenter()->setDmsHideAndEnable(false);
                m_circles[i]->setZ(m_circles[i]->z() + 20);
                m_circles[i]->setDmsHideAndEnable(true);
            }
        } else if (IS(parse.s1[i], "∽") || IS(parse.s1[i], "≌")) {
            if (m_points[0] && m_points[1] && m_points[2]) {
                SEGMENT(line[0], m_points[0], m_points[1], QColor(128, 0, 0));
                SEGMENT(line[1], m_points[1], m_points[2], QColor(128, 0, 0));
                SEGMENT(line[2], m_points[0], m_points[2], QColor(128, 0, 0));
                m_regions[region[0]]->GDKclear();
                m_regions[region[0]]->setDmsHideAndEnable(false);
                m_regions[region[0]]->addPoint(m_points[0]);
                m_regions[region[0]]->addPoint(m_points[1]);
                m_regions[region[0]]->addPoint(m_points[2]);
                m_regions[region[0]]->addPoint(m_points[0]);
                m_regions[region[0]]->drawregion();
                m_regions[region[0]]->setDmsFillColor(QColor(128, 0, 0));
                m_regions[region[0]]->setDmsFillStyle(Qt::BDiagPattern);
                m_regions[region[0]]->setZ(m_regions[region[0]]->z() + 20);
                m_regions[region[0]]->setDmsHideAndEnable(true);
            }
            if (m_points[3] && m_points[4] && m_points[5]) {
                SEGMENT(line[3], m_points[3], m_points[4], QColor(0, 0, 255));
                SEGMENT(line[4], m_points[4], m_points[5], QColor(0, 0, 255));
                SEGMENT(line[5], m_points[3], m_points[5], QColor(0, 0, 255));
                m_regions[region[1]]->GDKclear();
                m_regions[region[1]]->setDmsHideAndEnable(false);
                m_regions[region[1]]->addPoint(m_points[3]);
                m_regions[region[1]]->addPoint(m_points[4]);
                m_regions[region[1]]->addPoint(m_points[5]);
                m_regions[region[1]]->addPoint(m_points[3]);
                m_regions[region[1]]->drawregion();
                m_regions[region[1]]->setDmsFillColor(QColor(0, 0, 255));
                m_regions[region[1]]->setDmsFillStyle(Qt::FDiagPattern);
                m_regions[region[1]]->setZ(m_regions[region[1]]->z() + 20);
                m_regions[region[1]]->setDmsHideAndEnable(true);
            }
        } else if (IS(parse.s1[i], "四边形") || IS(parse.s1[i], "正方形") || IS(parse.s1[i], "长方形") ||
                   IS(parse.s1[i], "菱形") || IS(parse.s1[i], "梯形")) {
            if (m_points[0] && m_points[1] && m_points[2] && m_points[3]) {
                SEGMENT(line[0], m_points[0], m_points[1], QColor(255, 128, 0));
                SEGMENT(line[1], m_points[1], m_points[2], QColor(255, 128, 0));
                SEGMENT(line[2], m_points[2], m_points[3], QColor(255, 128, 0));
                SEGMENT(line[3], m_points[3], m_points[0], QColor(255, 128, 0));
                m_regions[region[0]]->GDKclear();
                m_regions[region[0]]->setDmsHideAndEnable(false);
                m_regions[region[0]]->addPoint(m_points[0]);
                m_regions[region[0]]->addPoint(m_points[1]);
                m_regions[region[0]]->addPoint(m_points[2]);
                m_regions[region[0]]->addPoint(m_points[3]);
                m_regions[region[0]]->addPoint(m_points[0]);
                m_regions[region[0]]->drawregion();
                m_regions[region[0]]->setDmsFillColor(QColor(255, 128, 0));
                m_regions[region[0]]->setDmsFillStyle(Qt::CrossPattern);
                m_regions[region[0]]->setZ(m_regions[region[0]]->z() + 20);
                m_regions[region[0]]->setDmsHideAndEnable(true);
            }
        }
        m_view->canvas()->update();
    }
}

void GDKViewHtml::keyReleaseEvent(QKeyEvent *e)
{
    ushort key = e->key();
    if (key != Qt::Key_Up && key != Qt::Key_Down && key != Qt::Key_Enter && key != Qt::Key_Right && key != Qt::Key_Left)
        return;
    if (key == Qt::Key_Up) {
        m_shown = "";
        m_step = "";
    } else if (key == Qt::Key_Down) {
        m_shown = "";
        m_step = "";
    } else if (key == Qt::Key_Enter) {
        m_shown = "";
        m_step = "";
    }
    if (key == Qt::Key_Up || key == Qt::Key_Down || key == Qt::Key_Enter) {
        if (key == Qt::Key_Down || key == Qt::Key_Enter) {
            m_curStep++;
            if (m_curStep >= 0 && m_curStep <= m_stepCount) {
                for (int i = 0; i < m_curStep; i++)
                    m_shown = m_shown + m_steps[i];
                m_step = m_steps[m_curStep];
            } else {
                m_curStep = 0;
                m_step = m_steps[0];
            }
        } else {
            m_curStep--;
            if (m_curStep >= 0 && m_curStep <= m_stepCount) {
                for (int i = 0; i < m_curStep; i++)
                    m_shown = m_shown + m_steps[i];
                m_step = m_steps[m_curStep];
            } else {
                m_curStep = m_stepCount;
                if (m_curStep == 0) {
                    m_step = m_steps[0];
                } else {
                    // all the steps, none of them coloured
                    for (int i = 0; i < m_curStep; i++)
                        m_shown = m_shown + m_steps[i];
                }
            }
        }
        m_solution->setFocus();
        m_solution->setTextFormat(Qt::RichText);
        m_solution->setText(getImageLoad("solve"), QString::null);
        m_solution->append(QTextCodec::codecForName("GBK")->toUnicode(
                ("<b>" + m_shown + "<font color=#8000ff size=4>" + m_step + "</font></b>").latin1()));
        m_solution->viewport()->update();
        m_solution->show();
        m_solution->scrollBy(0, 2000);
        if (m_drawings[0] != "") {
            // "<!name/>": the step's drawing
            QString text;
            QString name;
            text = m_step.replace(QRegExp(QString("<br/>")), QString(""));
            if (text.find("<!") != -1 && text.find("/>") != -1) {
                name = text.mid(text.find("<!") + 2, text.find("/>") - text.find("<!") - 2);
                if (name != "") {
                    m_drawingStep = m_curStep;
                    for (int i = 0; i < m_drawingCount; i++) {
                        if (m_drawings[i] == name)
                            m_curDrawing = i - 1;
                    }
                    text = m_step.replace(QRegExp("<!" + name + "/>"), QString(""));
                }
            }
            if (key == Qt::Key_Up) {
                if (m_curStep + 1 == m_drawingStep) {
                    if (m_curDrawing != -1) {
                        m_show = m_drawingFound[m_curDrawing];
                        m_file = GDK_TMP + m_drawings[m_curDrawing] + ".dms";
                        showImage(m_show, m_file);
                    }
                } else if (m_curStep == m_stepCount) {
                    m_show = m_drawingFound[m_drawingCount - 1];
                    m_file = GDK_TMP + m_drawings[m_drawingCount - 1] + ".dms";
                    showImage(m_show, m_file);
                }
            } else if (key == Qt::Key_Down || key == Qt::Key_Enter) {
                if (name != "") {
                    m_show = m_drawingFound[m_curDrawing + 1];
                    m_file = GDK_TMP + m_drawings[m_curDrawing + 1] + ".dms";
                    showImage(m_show, m_file);
                }
            }
        }
        if (m_hasImage) {
            int pos;
            do {
                pos = m_step.find("<img");
                int end = m_step.find(">", pos);
                m_step = m_step.replace(pos, end - pos + 1, QString(""));
            } while (pos != -1);
            for (int i = 0; i < 12; i++)
                m_step.replace(QRegExp(s_dropped[i]), QString(""));
            m_step.replace(QRegExp(QString("＜")), QString("&lt;"));
            m_step.replace(QRegExp(QString("＞")), QString("&gt;"));
            m_step = m_step.stripWhiteSpace();
            tagGdkParse parse;
            parse = GDKPARSE(m_step);
            for (int i = 0; i < GDK_LINES; i++) {
                if (m_lines[i]->m_368 && m_lines[i]->m_372)
                    m_lines[i]->setDmsHideAndEnable(false);
            }
            for (int i = 0; i < GDK_CIRCLES; i++) {
                if ( !m_circles[i]->m_448 || !m_circles[i]->m_452 || !m_circles[i]->m_456 )
                    continue;
                m_circles[i]->setDmsHideAndEnable(false);
            }
            for (int i = 0; i < GDK_REGIONS; i++)
                m_regions[i]->setDmsHideAndEnable(false);
            m_view->canvas()->update();
#ifdef NOAH_HOST_RESIZE
            delete m_demo;
            m_demo = new tagGdkParse(parse);
#endif
            ImgDemo(parse);
        }
    } else if (key == Qt::Key_Right) {
        NK2WaitDialog *wait = new NK2WaitDialog(QString(""), this, "WaitDlg");
        wait->start();
        qApp->processEvents();
        char *content = 0;
        char name[256] = "";
        int pos = m_path.findRev("\\");
        QString last = m_path.right(m_path.length() - pos - 1);
        bool ok = true;
        int no = last.toInt(&ok);
        QString number;
        tagFileItemStruct item;
        do {
            no++;
            number = number.setNum(no);
            item = NK2_NOH_GetFileIndex(QTextCodec::codecForName("GBK")->fromUnicode(number));
        } while (item.offset == (nk2_ulong32)-1);
        if (item.offset != (nk2_ulong32)-2 && item.offset != (nk2_ulong32)-1) {
            NK2_GDK_GetPathName(item, name);
            NK2_NOH_GetFileAllContent(item, &content);
            QString path(name);
            QString text(content);
            if (content) {
                free(content);
                content = 0;
            }
            wait->stop();
            delete wait;
            close();
            showWindow(item, path, text, 0, 0);
        } else {
            wait->stop();
            delete wait;
            QString msg("已到最后一题！");
            NK2MessageBox::setCloseTime(2000);
            NK2MessageBox::information(this, QString::null, tr(msg));
        }
    } else if (key == Qt::Key_Left) {
        NK2WaitDialog *wait = new NK2WaitDialog(QString(""), this, "WaitDlg");
        wait->start();
        qApp->processEvents();
        char *content = 0;
        char name[256] = "";
        int pos = m_path.findRev("\\");
        QString last = m_path.right(m_path.length() - pos - 1);
        bool ok = true;
        int no = last.toInt(&ok);
        QString number;
        tagFileItemStruct item;
        do {
            no--;
            number = number.setNum(no);
            item = NK2_NOH_GetFileIndex(QTextCodec::codecForName("GBK")->fromUnicode(number));
        } while (item.offset == (nk2_ulong32)-1);
        if (item.offset != (nk2_ulong32)-2 && item.offset != (nk2_ulong32)-1) {
            NK2_GDK_GetPathName(item, name);
            NK2_NOH_GetFileAllContent(item, &content);
            QString path(name);
            QString text(content);
            if (content) {
                free(content);
                content = 0;
            }
            wait->stop();
            delete wait;
            close();
            showWindow(item, path, text, 0, 0);
        } else {
            wait->stop();
            delete wait;
            QString msg("已到第一题！");
            NK2MessageBox::setCloseTime(2000);
            NK2MessageBox::information(this, QString::null, tr(msg));
        }
    }
}
