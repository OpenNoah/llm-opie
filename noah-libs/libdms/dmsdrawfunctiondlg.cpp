// Dialog: a function put together from templates (points, distances, areas ...).

#include <string.h>

#include <qcanvas.h>
#include <qcombobox.h>
#include <qdialog.h>
#include <qlineedit.h>
#include <qlistbox.h>
#include <qpushbutton.h>
#include <qtextbrowser.h>
#include <qtextcodec.h>

#include "dmsdrawfunchelpdlg.h"
#include "dmsdrawfunctiondlg.h"
#include "dmsline.h"
#include "dmspoint.h"
#include "dmspolygon.h"
#include "dmshostinit.h"
#include <qmap.h>  // not needed; with it the compiler makes the same code as the vendor's
#include <iostream>     // vendor: not used
#include "dmscolortable.h"
#include "dmsnames.h"

static const QString pointNames[14] = {
    QObject::tr("点及向量"), "Point", "Ratiopoint", "Center", "Focus", "Vertex", "Centroid",
    "Intersect", "Root", "Extremum", "InflectionPoint", "Vection", "Direction",
    "PerpendicularVector"
};

static const QString lineNames[17] = {
    QObject::tr("线"), "line", "perpendicular", "linebisector", "AngularBisector",
    "AngularBisector", "Tangent", "CommonTangent", "Asymptote", "Directrix", "Axes", "FirstAxis",
    "SecondAxis", "Polar", "Diameter", "Segment", "Ray"
};

static const QString angleNames[3] = {
    QObject::tr("角"), "Angle", "Corner"
};

static const QString conicNames[13] = {
    QObject::tr("曲线"), "Circle", "Ellipse", "Hyperbola", "Parabola", "Conic", "Semicircle",
    "CircularArc", "CircumcircularArc", "Arc", "CurcularSector", "CircumcircularSector", "Sector"
};

static const QString polygonNames[14] = {
    QObject::tr("多边形"), "polygon", "CalHighline", "Callptriangle", "Callatriangle",
    "Calrtriangle", "Callrtriangle", "Calpatallelogram", "Callozenge", "Calsquare",
    "Calrectangular", "Caltrapezoids", "Calitrapezoid", "Calrtrapeziod"
};

static const QString otherNames[3] = {
    QObject::tr("其它函数"), "e", "π"
};

bool DMSDrawFunctionDlg::IsCharAlpha(char c)
{
    return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z');
}

void DMSDrawFunctionDlg::enterFuhaodelClicked()
{
    m_168->backspace();
    m_168->setFocus();
}

DMSDrawFunctionDlg::~DMSDrawFunctionDlg()
{
    if (m_172) {
        delete m_172;
        m_172 = 0;
    }
    if (m_176) {
        delete m_176;
        m_176 = 0;
    }
    if (m_180) {
        delete m_180;
        m_180 = 0;
    }
    if (m_184) {
        delete m_184;
        m_184 = 0;
    }
    if (m_168) {
        delete m_168;
        m_168 = 0;
    }
    if (m_208) {
        delete m_208;
        m_208 = 0;
    }
    if (m_200) {
        delete m_200;
        m_200 = 0;
    }
    if (m_204) {
        delete m_204;
        m_204 = 0;
    }
    if (m_212) {
        delete m_212;
        m_212 = 0;
    }
    if (m_216) {
        delete m_216;
        m_216 = 0;
    }
    if (m_220) {
        delete m_220;
        m_220 = 0;
    }
    if (m_224) {
        delete m_224;
        m_224 = 0;
    }
    if (m_228) {
        delete m_228;
        m_228 = 0;
    }
    if (m_232) {
        delete m_232;
        m_232 = 0;
    }
    if (m_236) {
        delete m_236;
        m_236 = 0;
    }
    if (m_240) {
        delete m_240;
        m_240 = 0;
    }
    if (m_244) {
        delete m_244;
        m_244 = 0;
    }
    if (m_248) {
        delete m_248;
        m_248 = 0;
    }
    if (m_252) {
        delete m_252;
        m_252 = 0;
    }
    if (m_256) {
        delete m_256;
        m_256 = 0;
    }
    if (m_260) {
        delete m_260;
        m_260 = 0;
    }
    if (m_264) {
        delete m_264;
        m_264 = 0;
    }
    if (m_268) {
        delete m_268;
        m_268 = 0;
    }
    if (m_196) {
        delete m_196;
        m_196 = 0;
    }
}

void DMSDrawFunctionDlg::HelpBtnClicked()
{
    int i;
    int pos = m_168->cursorPosition();
    HOST_COPY(m_272, m_168->text().ascii(), sizeof(m_272));
    char name[24];
    int start;
    name[0] = 0;
    bool found = false;
    for (i = 0; i < 200; i++) {
        if (IsCharAlpha(m_272[i]) && IsCharAlpha(m_272[i + 1]) && IsCharAlpha(m_272[i + 2])
            && ((i > 0 && !IsCharAlpha(m_272[i - 1])) || i == 0)) {
            if (i >= pos && found)
                break;
            start = i;
            found = true;
            i += 3;
        } else if (m_272[i] == 0) {
            break;
        }
    }
    if (found) {
        int end;
        for (end = start + 2; end < 200; end++) {
            if (!IsCharAlpha(m_272[end]))
                break;
        }
        m_272[end] = 0;
        HOST_COPY(name, m_272 + start, sizeof(name));
    }
    DMSDrawFuncHelpDlg *dlg = new DMSDrawFuncHelpDlg(QString(name), (QWidget *)parent(), 0, 0);
    dlg->exec(true);
    delete dlg;
}

void DMSDrawFunctionDlg::enterObjectselected(const QString &str)
{
    int i;
    for (i = 0; i < 20; i++) {
        if (IsCharAlpha(str.at(i)))
            break;
        if (str.at(i) < ' ')
            break;
    }
    m_168->insert(QTextCodec::codecForName("GBK")->toUnicode(str.latin1() + i));
    m_168->cursorLeft(false, 0);
    m_168->setFocus();
}

void DMSDrawFunctionDlg::InputFunction(int n)
{
    strcat(m_472, "[]");
    if (n != 0)
        m_168->insert(QTextCodec::codecForName("GBK")->toUnicode(m_472));
    m_168->cursorLeft(false);
    m_168->setFocus();
}

void DMSDrawFunctionDlg::InputOther(int n)
{
    strcpy(m_472, otherNames[n].latin1());
    InputFunction(n);
    m_192->setCurrentItem(0);
}

void DMSDrawFunctionDlg::InputPolygon(int n)
{
    strcpy(m_472, polygonNames[n].latin1());
    InputFunction(n);
    m_188->setCurrentItem(0);
}

void DMSDrawFunctionDlg::InputConic(int n)
{
    strcpy(m_472, conicNames[n].latin1());
    InputFunction(n);
    m_184->setCurrentItem(0);
}

void DMSDrawFunctionDlg::InputAngle(int n)
{
    strcpy(m_472, angleNames[n].latin1());
    InputFunction(n);
    m_180->setCurrentItem(0);
}

void DMSDrawFunctionDlg::InputLine(int n)
{
    strcpy(m_472, lineNames[n].latin1());
    InputFunction(n);
    m_176->setCurrentItem(0);
}

void DMSDrawFunctionDlg::InputPoint(int n)
{
    strcpy(m_472, pointNames[n].latin1());
    InputFunction(n);
    m_172->setCurrentItem(0);
}

void DMSDrawFunctionDlg::enterFuhaorkClicked()
{
    m_168->insert(")");
    m_168->setFocus();
}

void DMSDrawFunctionDlg::enterFuhaolkClicked()
{
    m_168->insert("(");
    m_168->setFocus();
}

void DMSDrawFunctionDlg::enterFuhaoDouhaoClicked()
{
    m_168->insert(",");
    m_168->setFocus();
}

void DMSDrawFunctionDlg::enterFuhaodotClicked()
{
    m_168->insert(".");
    m_168->setFocus();
}

void DMSDrawFunctionDlg::enterFuhao9Clicked()
{
    m_168->insert("9");
    m_168->setFocus();
}

void DMSDrawFunctionDlg::enterFuhao8Clicked()
{
    m_168->insert("8");
    m_168->setFocus();
}

void DMSDrawFunctionDlg::enterFuhao7Clicked()
{
    m_168->insert("7");
    m_168->setFocus();
}

void DMSDrawFunctionDlg::enterFuhao6Clicked()
{
    m_168->insert("6");
    m_168->setFocus();
}

void DMSDrawFunctionDlg::enterFuhao5Clicked()
{
    m_168->insert("5");
    m_168->setFocus();
}

void DMSDrawFunctionDlg::enterFuhao4Clicked()
{
    m_168->insert("4");
    m_168->setFocus();
}

void DMSDrawFunctionDlg::enterFuhao3Clicked()
{
    m_168->insert("3");
    m_168->setFocus();
}

void DMSDrawFunctionDlg::enterFuhao2Clicked()
{
    m_168->insert("2");
    m_168->setFocus();
}

void DMSDrawFunctionDlg::enterFuhao1Clicked()
{
    m_168->insert("1");
    m_168->setFocus();
}

void DMSDrawFunctionDlg::enterFuhao0Clicked()
{
    m_168->insert("0");
    m_168->setFocus();
}

void DMSDrawFunctionDlg::enterBtnClicked()
{
    HOST_COPY(m_272, m_168->text().ascii(), sizeof(m_272));
    accept();
}

void DMSDrawFunctionDlg::initUI(QCanvasItemList items)
{
    setBackgroundColor(Qt::white);
    m_168 = new QLineEdit("", this);
    m_168->setMaxLength(199);
    m_168->setGeometry(4, 4, 288, 21);
    m_196 = new QListBox(this);
    m_196->setGeometry(78, 30, 84, 120);
    for (QCanvasItemList::Iterator it = items.begin(); it != items.end(); ++it) {
        char name[20];
        switch ((*it)->rtti() % 10) {
        case 0:
            strcpy(name, "点: ");
            HOST_APPEND(name, ((DMSPoint *)*it)->dmsName().latin1(), sizeof(name));
            break;
        case 1:
            strcpy(name, "线: ");
            HOST_APPEND(name, ((DMSLine *)*it)->dmsName().latin1(), sizeof(name));
            break;
        case 2:
            strcpy(name, "圆: ");
            HOST_APPEND(name, ((DMSPoint *)*it)->dmsName().latin1(), sizeof(name));
            break;
        case 3:
            strcpy(name, "弧: ");
            HOST_APPEND(name, ((DMSLine *)*it)->dmsName().latin1(), sizeof(name));
            break;
        case 4:
            strcpy(name, "扇形: ");
            HOST_APPEND(name, ((DMSPoint *)*it)->dmsName().latin1(), sizeof(name));
            break;
        case 5:
            strcpy(name, "曲线: ");
            break;
        case 6:
            strcpy(name, "多边形: ");
            HOST_APPEND(name, ((DMSPolygon *)*it)->dmsName().latin1(), sizeof(name));
            break;
        case 7:
            strcpy(name, "角: ");
            HOST_APPEND(name, ((DMSLine *)*it)->dmsName().latin1(), sizeof(name));
            break;
        default:
            continue;
        }
        m_196->insertItem(QTextCodec::codecForName("GBK")->toUnicode(name));
    }
    m_172 = new QComboBox(false, this);
    m_172->setGeometry(170, 30, 120, 21);
    for (int i = 0; i < 4; i++)
        m_172->insertItem(QTextCodec::codecForName("GBK")->toUnicode(pointNames[i].latin1()));
    m_172->setCurrentItem(0);
    m_172->setMaxCount(3);
    m_176 = new QComboBox(false, this);
    m_176->setGeometry(170, 55, 120, 21);
    m_176->setEditable(false);
    m_176->setAutoCompletion(true);
    for (int i = 0; i < 15; i++)
        m_176->insertItem(QTextCodec::codecForName("GBK")->toUnicode(lineNames[i].latin1()));
    m_176->setCurrentItem(0);
    m_176->setMaxCount(14);
    m_180 = new QComboBox(false, this);
    m_180->setGeometry(170, 80, 120, 21);
    m_180->setEditable(false);
    for (int i = 0; i < 3; i++)
        m_180->insertItem(QTextCodec::codecForName("GBK")->toUnicode(angleNames[i].latin1()));
    m_180->setCurrentItem(0);
    m_180->setMaxCount(2);
    m_184 = new QComboBox(false, this);
    m_184->setGeometry(170, 105, 120, 21);
    m_184->setEditable(false);
    for (int i = 0; i < 3; i++)
        m_184->insertItem(QTextCodec::codecForName("GBK")->toUnicode(conicNames[i].latin1()));
    m_184->setCurrentItem(0);
    m_184->setMaxCount(2);
    m_188 = new QComboBox(false, this);
    m_188->setGeometry(170, 130, 120, 21);
    m_188->setEditable(false);
    for (int i = 0; i < 3; i++)
        m_188->insertItem(QTextCodec::codecForName("GBK")->toUnicode(polygonNames[i].latin1()));
    m_188->setCurrentItem(0);
    m_188->setMaxCount(2);
    m_192 = new QComboBox(false, this);
    m_192->setGeometry(170, 155, 120, 21);
    m_192->setEditable(false);
    for (int i = 0; i < 3; i++)
        m_192->insertItem(QTextCodec::codecForName("GBK")->toUnicode(otherNames[i].latin1()));
    m_192->setCurrentItem(0);
    m_192->setMaxCount(2);
    m_208 = new QPushButton(tr("帮助"), this, "EnterBtn");
    m_208->setGeometry(10, 160, 40, 21);
    m_208->setFont(QFont("times", 14, 50));
    m_200 = new QPushButton(tr("确定"), this, "EnterBtn");
    m_200->setGeometry(60, 160, 40, 21);
    m_200->setFont(QFont("times", 14, 50));
    m_204 = new QPushButton(tr("取消"), this, "CancelBtn");
    m_204->setGeometry(110, 160, 40, 21);
    m_204->setFont(QFont("times", 14, 50));
    m_212 = new QPushButton(QTextCodec::codecForName("GBK")->toUnicode("0"), this, "Fuhao0");
    m_212->setGeometry(10, 30, 18, 20);
    m_216 = new QPushButton(QTextCodec::codecForName("GBK")->toUnicode("1"), this, "Fuhao1");
    m_216->setGeometry(30, 30, 18, 20);
    m_220 = new QPushButton(QTextCodec::codecForName("GBK")->toUnicode("2"), this, "Fuhao2");
    m_220->setGeometry(50, 30, 18, 20);
    m_224 = new QPushButton(QTextCodec::codecForName("GBK")->toUnicode("3"), this, "Fuhao3");
    m_224->setGeometry(10, 53, 18, 20);
    m_228 = new QPushButton(QTextCodec::codecForName("GBK")->toUnicode("4"), this, "Fuhao4");
    m_228->setGeometry(30, 53, 18, 20);
    m_232 = new QPushButton(QTextCodec::codecForName("GBK")->toUnicode("5"), this, "Fuhao5");
    m_232->setGeometry(50, 53, 18, 20);
    m_236 = new QPushButton(QTextCodec::codecForName("GBK")->toUnicode("6"), this, "Fuhao6");
    m_236->setGeometry(10, 76, 18, 20);
    m_240 = new QPushButton(QTextCodec::codecForName("GBK")->toUnicode("7"), this, "Fuhao7");
    m_240->setGeometry(30, 76, 18, 20);
    m_244 = new QPushButton(QTextCodec::codecForName("GBK")->toUnicode("8"), this, "Fuhao8");
    m_244->setGeometry(50, 76, 18, 20);
    m_248 = new QPushButton(QTextCodec::codecForName("GBK")->toUnicode("9"), this, "Fuhao9");
    m_248->setGeometry(10, 99, 18, 20);
    m_252 = new QPushButton(QTextCodec::codecForName("GBK")->toUnicode("."), this, "Fuhaodot");
    m_252->setGeometry(30, 99, 18, 20);
    m_256 = new QPushButton(QTextCodec::codecForName("GBK")->toUnicode(","), this, "Fuhaox");
    m_256->setGeometry(50, 99, 18, 20);
    m_260 = new QPushButton(QTextCodec::codecForName("GBK")->toUnicode("("), this, "Fuhaolk");
    m_260->setGeometry(10, 122, 18, 20);
    m_264 = new QPushButton(QTextCodec::codecForName("GBK")->toUnicode(")"), this, "Fuhaork");
    m_264->setGeometry(30, 122, 18, 20);
    m_268 = new QPushButton(QTextCodec::codecForName("GBK")->toUnicode("<-"), this, "Fuhaodel");
    m_268->setGeometry(50, 122, 18, 20);
    connect(m_208, SIGNAL(clicked()), this, SLOT(HelpBtnClicked()));
    connect(m_200, SIGNAL(clicked()), this, SLOT(enterBtnClicked()));
    connect(m_204, SIGNAL(clicked()), this, SLOT(reject()));
    connect(m_172, SIGNAL(activated(int)), this, SLOT(InputPoint(int)));
    connect(m_176, SIGNAL(activated(int)), this, SLOT(InputLine(int)));
    connect(m_180, SIGNAL(activated(int)), this, SLOT(InputAngle(int)));
    connect(m_184, SIGNAL(activated(int)), this, SLOT(InputConic(int)));
    connect(m_188, SIGNAL(activated(int)), this, SLOT(InputPolygon(int)));
    connect(m_192, SIGNAL(activated(int)), this, SLOT(InputOther(int)));
    connect(m_212, SIGNAL(clicked()), this, SLOT(enterFuhao0Clicked()));
    connect(m_216, SIGNAL(clicked()), this, SLOT(enterFuhao1Clicked()));
    connect(m_220, SIGNAL(clicked()), this, SLOT(enterFuhao2Clicked()));
    connect(m_224, SIGNAL(clicked()), this, SLOT(enterFuhao3Clicked()));
    connect(m_228, SIGNAL(clicked()), this, SLOT(enterFuhao4Clicked()));
    connect(m_232, SIGNAL(clicked()), this, SLOT(enterFuhao5Clicked()));
    connect(m_236, SIGNAL(clicked()), this, SLOT(enterFuhao6Clicked()));
    connect(m_240, SIGNAL(clicked()), this, SLOT(enterFuhao7Clicked()));
    connect(m_244, SIGNAL(clicked()), this, SLOT(enterFuhao8Clicked()));
    connect(m_248, SIGNAL(clicked()), this, SLOT(enterFuhao9Clicked()));
    connect(m_252, SIGNAL(clicked()), this, SLOT(enterFuhaodotClicked()));
    connect(m_256, SIGNAL(clicked()), this, SLOT(enterFuhaoDouhaoClicked()));
    connect(m_260, SIGNAL(clicked()), this, SLOT(enterFuhaolkClicked()));
    connect(m_264, SIGNAL(clicked()), this, SLOT(enterFuhaorkClicked()));
    connect(m_268, SIGNAL(clicked()), this, SLOT(enterFuhaodelClicked()));
    connect(m_196, SIGNAL(selected( const QString &)), this, SLOT(enterObjectselected( const QString &)));
    connect(m_196, SIGNAL(doubleClicked ( const QString &)), this, SLOT(enterObjectselected( const QString &)));
}

DMSDrawFunctionDlg::DMSDrawFunctionDlg(QCanvasItemList items, QWidget *parent, const char *name)
    : QDialog(parent, name, true)
{
    QFont f(font());
    f.setPointSize(9);
    setFont(f);
    setCaption(tr("输入计算函数"));
    setFixedSize(300, 190);
    initUI(items);
}
