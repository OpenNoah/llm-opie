// NK2QTestWindow (see nk2qtestwindow.h).

#include "nk2qtestwindow.h"
#include <qhbox.h>
#include <qlabel.h>
#include <qlayout.h>
#include <qlineedit.h>
#include <qpushbutton.h>
#include <dlfcn.h>
#include <unistd.h>
#include "ekqmsgwindow.h"
#include "libs.h"

NK2QTestWindow::NK2QTestWindow(QString &path, QWidget *parent, const char *name)
    : NMQDialog(parent, name, FALSE, WType_TopLevel | WStyle_Dialog, true)
{
    m_path = path;
    setCaption(tr("试题验证程序(仅供测试使用)"));
    QHBox *idBox = new QHBox(this);
    QLabel *label = new QLabel(tr("试题编号: "), idBox);
    label->setFixedSize(80, 24);
    m_id = new QLineEdit(idBox);
    m_id->setDefInputMethods(2, 2);
    m_id->setFixedSize(160, 24);
    QPushButton *button = new QPushButton(tr("确定"), idBox);
    button->setFixedSize(60, 24);
    connect(button, SIGNAL(clicked()), this, SLOT(searchByID()));
    QHBox *orderBox = new QHBox(this);
    label = new QLabel(tr("起始序号: "), orderBox);
    label->setFixedSize(80, 24);
    m_first = new QLineEdit(orderBox);
    m_first->setDefInputMethods(2, 2);
    m_first->setFixedSize(60, 24);
    label = new QLabel(tr("题数: "), orderBox);
    label->setFixedSize(40, 24);
    m_count = new QLineEdit(orderBox);
    m_count->setDefInputMethods(2, 2);
    m_count->setFixedSize(50, 24);
    button = new QPushButton(tr("确定"), orderBox);
    button->setFixedSize(60, 24);
    connect(button, SIGNAL(clicked()), this, SLOT(searchByOrderID()));
    QVBoxLayout *layout = new QVBoxLayout(this);
    layout->addSpacing(10);
    layout->addWidget(idBox);
    layout->addSpacing(20);
    layout->addWidget(orderBox);
    layout->addStretch(10);
}

NK2QTestWindow::~NK2QTestWindow()
{
}

void NK2QTestWindow::searchByID()
{
    QString id = m_id->text().local8Bit();
    waitThread();
    if (openQview()) {
        typedef void (*Search)(QString id, QString path);
        Search f = (Search)dlsym(qview_handle, "NK2_SearchByID");
        if (f)
            f(id, m_path);
        else {
            EKQMsgWindow w(tr("加载搜索函数失败"), 2000, this);
            w.exec();
        }
    } else {
        EKQMsgWindow w(tr("加载搜索引擎失败"), 2000, this);
        w.exec();
    }
}

void NK2QTestWindow::searchByOrderID()
{
    bool ok = false;
    int first = m_first->text().toInt(&ok);
    if (!ok || first <= 0) {
        EKQMsgWindow w(tr("起始序号输入有误"), 2000, this);
        w.exec();
        return;
    }
    int count = m_count->text().toInt(&ok);
    if (!ok || count <= 0) {
        EKQMsgWindow w(tr("题数输入有误"), 2000, this);
        w.exec();
        return;
    }
    waitThread();
    if (openQview()) {
        typedef void (*Search)(int first, int count, QString path);
        Search f = (Search)dlsym(qview_handle, "NK2_SearchByOrderID");
        if (f)
            f(first, count, m_path);
        else {
            EKQMsgWindow w(tr("加载搜索函数失败"), 2000, this);
            w.exec();
        }
    } else {
        EKQMsgWindow w(tr("加载搜索引擎失败"), 2000, this);
        w.exec();
    }
}
