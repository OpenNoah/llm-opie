// Dialog: a table of values of a function.

#include "dmsnames.h"
#include "dmscolortable.h"

#include <qcheckbox.h>
#include <qgroupbox.h>
#include <qheader.h>
#include <qlabel.h>
#include <qlayout.h>
#include <qlineedit.h>
#include <qlistbox.h>
#include <qpushbutton.h>
#include <qtable.h>

#include "dmsbaseattribute.h"
#include "dmsexpressiontext.h"
#include "dmsformulaimage.h"
#include "dmsfunction.h"
#include "dmsfuntabledlg.h"
#include "dmsgeometry.h"
#include "dmsglobals.h"
#include "nmqdialog.h"
#include "qpeapplication.h"

DMSFunTableDlg::~DMSFunTableDlg()
{
    QPEApplication::setInputMethodHint(this, QPEApplication::AlwaysOff);
}

void DMSFunTableDlg::showTable()
{
    int index = m_220->currentItem();
    if (index >= 0 && index < (int)m_268.size()) {
        DMSFunction *func = (DMSFunction *)m_268.at(index);
        if (m_288->isChecked()) {
            func->m_496 = true;
            func->setModified(true);
            func->m_504 = m_236->text().toDouble();
            func->m_512 = m_244->text().toDouble();
            func->m_520 = m_252->text().toDouble();
        } else {
            func->m_496 = false;
            func->setModified(true);
            func->m_504 = 0;
            func->m_512 = 0;
            func->m_520 = 0;
        }
    }
}

void DMSFunTableDlg::showItem(int index)
{
    if (index >= 0 && index < (int)m_268.size()) {
        DMSFunction *func = (DMSFunction *)m_268.at(index);
        m_280 = func;
        m_228->setText(tr(func->GetExpress().latin1()));
        m_236->setText("-4");
        m_244->setText("4");
        m_252->setText("0.5");
        m_288->setChecked(false);
    }
}

void DMSFunTableDlg::loadObjList()
{
    m_268.clear();
    QListIterator<DMSBaseAttribute> it(DMSBaseAttribute::m_ItemIdList);
    it.toFirst();
    DMSBaseAttribute *attr;
    while ((attr = it.current())) {
        if (attr->getRTTI() == 3152) {
            m_268.push_back(attr);
            m_220->insertItem(tr((QString("y=") + attr->dmsName()).latin1()));
        }
        ++it;
    }
    if (m_268.size() != 0)
        showItem(0);
}

void DMSFunTableDlg::initUI()
{
    m_284 = 5;
    clearWFlags(WStyle_ContextHelp);
    m_280 = 0;
    setCaption(tr("函数表格"));
    setFont(QFont("times", 16, 50));
    m_212 = new QGroupBox(tr("对象"), this);
    m_212->setGeometry(2, 2, 116, 210);
    m_216 = new QGroupBox(tr("属性"), this);
    m_216->setGeometry(122, 2, 196, 210);
    m_220 = new QListBox(m_212);
    m_220->setGeometry(5, 22, 106, 180);
    connect(m_220, SIGNAL(highlighted(int)), this, SLOT(showItem(int)));
    QWidget *widget = new QWidget(this);
    widget->setGeometry(125, 22, 190, 185);
    m_224 = new QLabel(tr("函数表达式:"), widget);
    m_228 = new QLineEdit(widget);
    m_228->setEdited(false);
    m_228->setReadOnly(true);
    m_232 = new QLabel(tr("x开始值:"), widget);
    m_236 = new QLineEdit(widget);
    m_236->setDefInputMethods(6, 2);
    m_240 = new QLabel(tr("x结束值:"), widget);
    m_244 = new QLineEdit(widget);
    m_244->setDefInputMethods(6, 2);
    m_248 = new QLabel(tr("步长:"), widget);
    m_252 = new QLineEdit(widget);
    m_252->setDefInputMethods(6, 2);
    m_256 = new QPushButton(tr("计算"), widget);
    connect(m_256, SIGNAL(clicked()), this, SLOT(calCurrentShow()));
    m_288 = new QCheckBox(tr("显示"), widget);
    connect(m_288, SIGNAL(clicked()), this, SLOT(showTable()));
    m_264 = new QTable(m_284, 2, widget);
    m_264->setFixedSize(180, 120);
    QHeader *header = m_264->horizontalHeader();
    header->setLabel(0, "x");
    header->setLabel(1, "y");
    QBoxLayout *layout = new QHBoxLayout();
    layout->addWidget(m_224);
    layout->addWidget(m_228);
    QBoxLayout *layout2 = new QHBoxLayout();
    layout2->addWidget(m_232);
    layout2->addWidget(m_236);
    layout2->addWidget(m_240);
    layout2->addWidget(m_244);
    QBoxLayout *layout3 = new QHBoxLayout();
    layout3->addWidget(m_248);
    layout3->addWidget(m_252);
    layout3->addWidget(m_256);
    layout3->addWidget(m_288);
    QBoxLayout *layout4 = new QVBoxLayout(widget);
    layout4->addLayout(layout);
    layout4->addLayout(layout2);
    layout4->addLayout(layout3);
    layout4->addWidget(m_264);
    if (gScreenWidth == 320) {
        showMaximized();
    } else {
        setFixedSize(320, 220);
        move((gScreenWidth - 320) / 2, (gScreenHeight - 240) / 2);
    }
}

DMSFunTableDlg::DMSFunTableDlg(int n, QWidget *parent, char *name)
    : NMQDialog(parent, name, true, 0, true)
{
    initUI();
    loadObjList();
    m_264->setColumnWidth(0, 63);
    m_264->setColumnWidth(1, 63);
}

DMSFunTableDlg::DMSFunTableDlg(QWidget *parent, char *name)
    : NMQDialog(parent, name, true, 0, true)
{
    initUI();
    loadObjList();
    m_264->setColumnWidth(0, 63);
    m_264->setColumnWidth(1, 63);
}

QString DMSFunTableDlg::replace(QString str, double d)
{
    int pos;
    pos = str.find("exp");
    while (pos >= 0) {
        str = str.replace(pos, 3, "NOAH");
        pos = str.find("exp");
    }
    pos = str.find("x");
    while (pos >= 0) {
        str = str.replace(pos, 1, QString("(") + QString::number(d) + ")");
        pos = str.find("x");
    }
    pos = str.find("NOAH");
    while (pos >= 0) {
        str = str.replace(pos, 4, "exp");
        pos = str.find("NOAH");
    }
    return str;
}

void DMSFunTableDlg::calCurrentShow()
{
    double step;
    if (!m_280)
        return;
    m_284 = 5;
    m_264->setNumRows(m_284);
    for (int i = 0; i < 5; i++) {
        m_264->clearCell(i, 0);
        m_264->clearCell(i, 1);
    }
    QString str(m_280->m_416.latin1());
    if (m_236->text().length() == 0 || m_244->text().length() == 0 || m_252->text().length() == 0) {
        qDebug("-----<Null>----");
        return;
    }
    double start = m_236->text().toDouble();
    double end = m_244->text().toDouble();
    step = m_252->text().toDouble();
    if (start < end && step > 0) {
    } else if (start > end && step < 0) {
        double t = start;
        start = end;
        end = t;
        step = -step;
    } else {
        qDebug("-----<Null 00>----");
        return;
    }
    end = step + end;
    int err = 0;
    int row = 0;
    QString empty("");
    for (double x = start; x < end; x += step) {
        if (row >= m_284) {
            m_284 += 5;
            m_264->setNumRows(m_284);
        }
        QString exp = replace(str, x);
        QString out("");
        QString name("");
        ReplaceVariables(out, exp, name);
        double y = FunctionValue(out.latin1(), &err);
        if (err == 0) {
            m_264->setText(row, 0, QString::number(x));
            m_264->setText(row, 1, QString::number(y));
        }
        row++;
    }
}
