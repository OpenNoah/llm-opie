// Buffon's experiment: pins thrown on parallel lines give an approximation of pi.

#include <iostream>     // vendor: not used
#include "dmscolortable.h"
#include "dmsnames.h"

#include <math.h>
#include <stdlib.h>
#include <string.h>

#include <qcanvas.h>
#include <qlabel.h>
#include <qlineedit.h>
#include <qmessagebox.h>
#include <qpen.h>
#include <qpushbutton.h>
#include <qtextcodec.h>

#include "buffonthrowingpin.h"
#include "dmsgeometry.h"
#include "dmsglobals.h"
#include "global.h"
#include "dmshostinit.h"

BuffonThrowingPin::BuffonThrowingPin(QWidget *parent, const char *name)
    : NMQDialog(parent, name, true, 17, true)
{
    clearWFlags(WStyle_Title);
    m_pins.setAutoDelete(true);
    m_titleLabel = new QLabel(this);
    m_titleLabel->setText(tr("蒲丰投针实验"));
    m_titleLabel->move(3, 3);
    m_titleLabel->setFont(QFont("helvetica", 18));
    m_titleLabel->show();
    m_canvas = new QCanvas(250, 160);
    QCanvasView *view = new QCanvasView(m_canvas, this);
    view->move(66, 54);
    view->setFixedSize(252, 164);
    view->setHScrollBarMode(QScrollView::AlwaysOff);
    view->setVScrollBarMode(QScrollView::AlwaysOff);
    m_distance = 160 / 7.0;
    qDebug("h=%f,lcanvas->height()=%d", m_distance, m_canvas->height());
    initUI();
    m_k = 0;
    m_running = false;
    m_started = false;
    m_pinCount = 0;
}

void BuffonThrowingPin::initUI()
{
    m_piLabel = new QLabel(this);
    QFont font("times", 8);
    m_piLabel->setFont(font);
    m_piLabel->setText(tr("<font color=purple>pi的近似值2an/h*k=</font>"));
    m_piLabel->text();
    m_piLabel->move(140, 5);
    m_piLabel->setFixedSize(110, 20);
    m_piEdit = new QLineEdit(this, QTextCodec::codecForName("GBK")->toUnicode("pi edit").latin1());
    m_piEdit->setGeometry(250, 5, 68, 20);
    m_piEdit->setReadOnly(true);
    m_nLabel = new QLabel(this);
    m_nLabel->setFont(font);
    m_nLabel->setText(tr("<font color=red>投针次数n=</font>"));
    m_nLabel->setGeometry(3, 32, 70, 20);
    m_nEdit = new QLineEdit("1000", this);
    m_nEdit->setGeometry(74, 32, 45, 20);
    m_nEdit->setDefInputMethods(2, 2);
    m_kLabel = new QLabel(this);
    m_kLabel->setFont(font);
    m_kLabel->setText(tr("<font color=blue>相交次数k=</font>"));
    m_kLabel->setGeometry(120, 32, 70, 20);
    m_kEdit = new QLineEdit(this, QTextCodec::codecForName("GBK")->toUnicode("k edit").latin1());
    m_kEdit->setGeometry(190, 32, 40, 20);
    m_kEdit->setReadOnly(true);
    m_aLabel = new QLabel(this);
    m_aLabel->setFont(font);
    m_aLabel->setText(tr("<font color=orange>针长a=</font>"));
    m_aLabel->setGeometry(230, 32, 40, 20);
    m_aEdit = new QLineEdit("1", this);
    m_aEdit->setGeometry(270, 32, 30, 20);
    m_aEdit->setDefInputMethods(2, 2);
    m_startButton = new QPushButton(tr("开始"), this);
    m_startButton->setFont(font);
    m_startButton->setGeometry(3, 64, 60, 17);
    connect(m_startButton, SIGNAL(clicked()), this, SLOT(restart()));
    m_switchButton = new QPushButton(tr("继续投针"), this);
    m_switchButton->setFont(font);
    m_switchButton->setGeometry(3, 84, 60, 17);
    connect(m_switchButton, SIGNAL(clicked()), this, SLOT(SwitchTimer()));
    m_clearButton = new QPushButton(tr("清零"), this);
    m_clearButton->setFont(font);
    m_clearButton->setGeometry(3, 104, 30, 17);
    connect(m_clearButton, SIGNAL(clicked()), this, SLOT(clearZero()));
    m_quitButton = new QPushButton(tr("退出"), this);
    m_quitButton->setFont(font);
    m_quitButton->setGeometry(3, 124, 30, 17);
    connect(m_quitButton, SIGNAL(clicked()), this, SLOT(close()));
    for (int i = 0; i < 7; i++) {
        m_line = new QCanvasLine(m_canvas);
        m_line->setPoints(0, dmsPix(i * m_distance), 250, dmsPix(i * m_distance));
        m_line->show();
    }
    m_line = new QCanvasLine(m_canvas);
    m_line->setPoints(0, dmsPix(7 * m_distance - 1), 250, dmsPix(7 * m_distance - 1));
    m_line->show();
}

void BuffonThrowingPin::SwitchTimer()
{
    if (!m_started)
        restart();
    m_length = getValueA();
    m_n = getValueN();
    if (m_length <= 0 || m_length > m_distance) {
        switch (QMessageBox::warning(this, tr("输入错误"), tr("a不能为空且0<a<1 \n请重新输入"))) {
        case 0:
            m_aEdit->clear();
            m_aEdit->setFocus();
            return;
        }
    } else if (m_n <= 0) {
        switch (QMessageBox::warning(this, tr("输入错误"), tr("n不能为空且n>0\n请重新输入"))) {
        case 0:
            m_nEdit->clear();
            m_nEdit->setFocus();
            return;
        }
    } else if (!m_running) {
        m_timerId = startTimer(70);
        m_switchButton->setText(tr("停止投针"));
        m_running = true;
    } else {
        killTimer(m_timerId);
        m_switchButton->setText(tr("继续投针"));
        m_running = false;
    }
    m_length = m_length * 22.857142;
}

// Throws all pins.
void BuffonThrowingPin::restart()
{
    Global::hideInputMethod();
    m_pinCount = 0;
    m_length = getValueA();
    if (m_length <= 0 || m_length > 1) {
        switch (QMessageBox::warning(this, tr("输入错误"), tr("a不能为空且0<a<=1 \n请重新输入"))) {
        case 0:
            m_aEdit->clear();
            m_aEdit->setFocus();
            return;
        }
    }
    m_k = 0;
    m_length = m_length * 22.857142;
    m_pins.clear();
    m_n = getValueN();
    if (m_n <= 0) {
        switch (QMessageBox::warning(this, tr("输入错误"), tr("n不能为空且n>0\n请重新输入"))) {
        case 0:
            m_nEdit->clear();
            m_nEdit->setFocus();
            return;
        }
    }
    for (int i = 0; i < m_n; i++) {
        throwingPin();
        m_k += m_crossed;
    }
    updateK(m_k);
    m_started = true;
    m_piEdit->clear();
    calculatePI();
}

int BuffonThrowingPin::getValueN()
{
    bool ok;
    return m_nEdit->text().toInt(&ok);
}

double BuffonThrowingPin::getValueA()
{
    bool ok;
    return m_aEdit->text().toDouble(&ok);
}

void BuffonThrowingPin::timerEvent(QTimerEvent *)
{
    continueThrowingPin();
    m_canvas->update();
}

void BuffonThrowingPin::continueThrowingPin()
{
    Global::hideInputMethod();
    throwingPin();
    m_n++;
    m_nEdit->clear();
    m_nEdit->insert(QString::number(m_n));
    m_k += m_crossed;
    updateK(m_k);
    calculatePI();
}

void BuffonThrowingPin::updateK(int k)
{
    m_kEdit->clear();
    m_kEdit->insert(QString::number(k));
}

void BuffonThrowingPin::clearZero()
{
    Global::hideInputMethod();
    m_nEdit->clear();
    m_kEdit->clear();
    m_aEdit->clear();
    m_piEdit->clear();
    m_k = 0;
    m_started = false;
    if (m_running)
        killTimer(m_timerId);
    if (m_k == 0)
        m_piEdit->insert(0);
    m_switchButton->setText(tr("继续投针"));
    m_pins.clear();
    m_canvas->update();
}

void BuffonThrowingPin::calculatePI()
{
    m_piEdit->clear();
    double pi = 2 * m_length * m_n / (m_k * m_distance);
    m_piEdit->setEnabled(true);
    m_piEdit->insert(QString::number(pi));
}

BuffonThrowingPin::~BuffonThrowingPin()
{
    Global::hideInputMethod();
    m_pins.clear();
    delete m_canvas;
}

// Only the first 1000 pins are drawn, then the drawing starts again.
void BuffonThrowingPin::throwingPin()
{
    double angle = (float)rand() / RAND_MAX * M_PI * 2;
    float x = (float)rand() / RAND_MAX * 250;
    float y = (float)rand() / RAND_MAX * 160;
    double y1 = y;
    double x1 = x;
    double x2 = m_length * cos(angle) + x1;
    double y2 = y1 + sin(angle) * m_length;
    m_crossed = cross(y1, y2);
    if (m_pinCount <= 1000) {
        m_pin = new QCanvasLine(m_canvas);
        m_pins.append(m_pin);
        m_pin->setPoints(dmsPix(x1), dmsPix(y1), dmsPix(x2), dmsPix(y2));
        if (m_crossed == 1) {
            m_pin->setPen(QPen(Qt::red));
            m_pin->show();
        } else {
            m_pin->show();
        }
        m_pinCount++;
    } else {
        m_pins.clear();
        m_pinCount = 1;
    }
    m_canvas->update();
}

int BuffonThrowingPin::cross(double y1, double y2)
{
    for (int i = 0; i < 8; i++) {
        double y = i * m_distance;
        if ((y1 <= y && y <= y2) || (y2 <= y && y <= y1))
            return 1;
    }
    return 0;
}

// The tangent of the function f with the derivative df at the x of the screen position p, over the whole window. If the
// function has no value there, *ok is 0 and the line is not set (vendor; all 0 in the host version).
Tag_CDMSLine TangentFunPoint(char *f, char *df, tag_CDMSPOINT p, int *ok)
{
#ifdef __mips__
    Tag_CDMSLine line;
#else
    Tag_CDMSLine line = {0};
#endif
    if (strcmp(f, "") == 0 || strcmp(df, "") == 0) {
        *ok = 0;
        return line;
    }
    double x = ScreenXtoX(p.x);
    double y = ScreenYtoY(p.y);     // not used
    y = VariableFunctionValue(f, x, ok);
    if (*ok == 0)
        return line;
    double k = VariableFunctionValue(df, x, ok);
    if (*ok == 0)
        return line;
    tag_CDMSPOINT p1, p2;
    line.a = -k;
    line.b = 1;
    line.c = x * k - y;
    line.type = 0;
    line.x1 = XtoScreenX(x);
    line.y1 = YtoScreenY(y);
    line.x2 = XtoScreenX(x + 1);
    line.y2 = YtoScreenY(-(line.a * (x + 1) + line.c));
    Line_two(line, &p1, &p2);
    line.x1 = p1.x;
    line.y1 = p1.y;
    line.x2 = p2.x;
    line.y2 = p2.y;
    return line;
}
