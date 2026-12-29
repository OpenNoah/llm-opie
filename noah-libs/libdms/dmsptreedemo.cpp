// The window showing the growing and moving tree of Pythagoras.

#include "dmscolortable.h"
#include "dmsnames.h"
#include <iostream>     // vendor: not used

#include <qbrush.h>
#include <qcanvas.h>
#include <qpushbutton.h>
#include <qtimer.h>

#include "cmathparser.h"
#include "dmsgeometry.h"
#include "ptree.h"

DMSPTreeDemo::DMSPTreeDemo(QCanvas *canvas, QWidget *parent, const char *name, WFlags f)
    : QCanvasView(canvas, parent, name, f)
{
    m_switchButton = new QPushButton(tr("运动"), this);
    m_running = false;
    m_switchButton->show();
    m_switchButton->move(10, 170);
    m_switchButton->setFixedSize(60, 23);
    connect(m_switchButton, SIGNAL(clicked()), this, SLOT(SwitchTimer()));
    m_closeButton = new QPushButton(tr("关闭"), this);
    m_closeButton->show();
    m_closeButton->move(10, 200);
    m_closeButton->setFixedSize(60, 23);
    connect(m_closeButton, SIGNAL(clicked()), this, SLOT(Close()));
    m_infoTimer = new QTimer(this);
    connect(m_infoTimer, SIGNAL(timeout()), this, SLOT(ShowInfo()));
    m_infoTimer->start(100);
}

void DMSPTreeDemo::ShowDemo()
{
    m_canvas = new QCanvas(300, 220);
    setCanvas(m_canvas);
    m_title = new QCanvasText(tr("       勾股树分形图"), m_canvas);
    m_title->move(50, 0);
    m_title->setZ(6001);
    m_title->show();
    m_info = new QCanvasText("", m_canvas);
    m_info->move(m_canvas->width(), 20);
    m_info->setZ(6000);
    m_info->setText(tr("勾股定理(西方称毕达哥拉斯定理): 在中国古代数学著作 《周髀 算经》中记录:故折矩，勾广三，股修四，径隅五,即\"勾三股四弦五\"。本示例是依据该定理作出的分形图。一个大正方形与它边上两相连小正方形分别以自身一边围成一个直角三角形，大正方形的面积等于这两个小正方形面积之和。使用触笔拖动最大正方形的右下角可以观察勾股树的变化。"));
    m_info->show();
    QFont font = m_title->font();
    font.setPointSize((int)(font.pointSize() * 0.7));
    m_info->setFont(font);
    PTree::container = m_canvas;
    PTree::angle = 45;
    m_tree = new PTree(0, m_canvas);
    QPoint a((m_canvas->width() - 40) / 2, m_canvas->height() - 10);
    QPoint b((m_canvas->width() + 40) / 2, m_canvas->height() - 10);
    m_tree->FixMe(a, b);
    m_tree->ShowMe();
    m_tree->ShowChild();
    m_canvas->update();
    showFullScreen();
}

void DMSPTreeDemo::SwitchTimer()
{
    if (!m_running) {
        m_timerId = startTimer(100);
        m_switchButton->setText(tr("停止"));
        m_running = true;
    } else {
        killTimer(m_timerId);
        m_switchButton->setText(tr("运动"));
        m_running = false;
    }
}

// All colours of the tree as sectors of a disk (not used).
void DMSPTreeDemo::ShowDisk()
{
    int c = PTree::Colornum;
    for (int i = 0; i < c; i++) {
        QCanvasEllipse *e = new QCanvasEllipse(100, 100, 0, 5760 - i * 5760 / c, m_canvas);
        e->setZ(5000 + i);
        int k = i % (c / 4);
        int n = c / 12;
        int red = k - (int)max(0.0, k - n);
        k = k - red;
        int green = k - (int)max(0.0, k - n);
        k = k - green;
        int blue = k - (int)max(0.0, k - n);
        QColor color(red * 255 / n, green * 255 / n, blue * 255 / n);
        e->setBrush(QBrush(color));
        e->show();
        m_canvas->update();
        if (i * 360 / c > 90)
            i = c;
    }
}

// The text runs from right to left.
void DMSPTreeDemo::ShowInfo()
{
    double x;
    if (m_info->x() < -m_info->boundingRect().width())
        x = m_canvas->width();
    else
        x = m_info->x() - 3;
    m_info->move(x, m_info->y());
    if (!m_running)
        m_canvas->update();
}

DMSPTreeDemo::~DMSPTreeDemo()
{
    delete m_switchButton;
    delete m_closeButton;
    delete m_tree;
    delete m_title;
    delete m_infoTimer;
    delete m_canvas;
}

void DMSPTreeDemo::viewportMouseMoveEvent(QMouseEvent *e)
{
    m_tree->UpdateByPointC(e->pos());
}

void DMSPTreeDemo::timerEvent(QTimerEvent *)
{
    PTree::angle += 1;
    if (PTree::angle == 90)
        PTree::angle = 0;
    m_tree->ShowChild();
    m_tree->canvas()->update();
}

void DMSPTreeDemo::setPTree(PTree *tree)
{
    m_tree = tree;
}

void DMSPTreeDemo::Close()
{
    delete this;
}

void DMSPTreeDemo::keyPressEvent(QKeyEvent *e)
{
    if (e->key() == Qt::Key_Escape)
        Close();
}
