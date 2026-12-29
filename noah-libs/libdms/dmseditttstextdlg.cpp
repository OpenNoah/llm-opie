// Dialog: the spoken text of the recorded steps; actions and widgets that belong to it.

#include <iostream>     // vendor: not used
#include "dmscolortable.h"
#include "dmsnames.h"

#include <qaction.h>
#include <qcombobox.h>
#include <qglist.h>
#include <qhbox.h>
#include <qiconset.h>
#include <qlabel.h>
#include <qlayout.h>
#include <qlineedit.h>
#include <qmessagebox.h>
#include <qmultilineedit.h>
#include <qpushbutton.h>
#include <qscrollview.h>
#include <qtextcodec.h>
#include <qtextview.h>
#include <qvbox.h>

#include "dmsaction.h"
#include "dmsbaseattribute.h"
#include "dmseditttstextdlg.h"
#include "dmsexpressiontext.h"
#include "dmsformulaimage.h"
#include "dmsgeometry.h"
#include "dmsglobals.h"
#include "dmsrecord.h"
#include "mainwindow.h"
#include "nmqdialog.h"
#include "qpeapplication.h"
#include "dmshostinit.h"

void DMSAction::activate()
{
    activated();
}

void DMSAction::emitActivate()
{
    signalActivated(QString(m_40));
}

DMSAction::DMSAction(QObject *obj, const char *name, bool ok)
    : QAction(obj, name, ok)
{
    m_40 = "";
}

DMSAction::DMSAction(const QString &text, const QString &menuText, int accel, QObject *parent, const char *name, bool toggle)
    : QAction(text, menuText, accel, parent, name, toggle)
{
}

DMSAction::DMSAction(const QString &text, const QIconSet &icon, const QString &menuText, int accel, QObject *parent, const char *name, bool toggle)
    : QAction(text, icon, menuText, accel, parent, name, toggle)
{
}

DMSAction::DMSAction(QString str, QObject *obj, const char *name, bool ok)
    : QAction(obj, name, ok)
{
    m_40 = str;
}

MyQLineEdit::MyQLineEdit(int n, DMSRecordItem *recordItem, QWidget *parent, const char *name)
    : QLineEdit(parent, name)
{
    setFocusPolicy(ClickFocus);
    m_204 = recordItem;
    m_208 = n;
    connect(this, SIGNAL(textChanged(const QString &)), this, SLOT(changeText()));
}

MyMulLineEditDlg::~MyMulLineEditDlg()
{
    QPEApplication::setInputMethodHint(this, QPEApplication::AlwaysOff);
}

void MyTextView::viewportMousePressEvent(QMouseEvent *e)
{
    QWidget::mousePressEvent(e);
    emitClick(this, m_196);
}

MyTextView::MyTextView(DMSRecordItem *recordItem, QWidget *parent, const char *name)
    : QTextView(parent, name)
{
    m_196 = recordItem;
}

DMSEditTTStextDlg::~DMSEditTTStextDlg()
{
}

void MyQLineEdit::changeText()
{
    QString str = text();
    if (m_208 == 0)
        m_204->m_24 = dmsInt(str.toDouble() * 1000);
    else if (m_208 == 1)
        m_204->m_28 = QString(QTextCodec::codecForName("GBK")->fromUnicode(str));
}

MyMulLineEditDlg::MyMulLineEditDlg(QString str, QWidget *parent, const char *name)
    : NMQDialog(parent, name, true, 0, true)
{
    setCaption(tr("输入界面"));
    clearWFlags(WStyle_ContextHelp);
    QPEApplication::setInputMethodHint(this, QPEApplication::AlwaysOn);
    m_212 = new QMultiLineEdit(this);
    setFocusProxy(m_212);
    m_212->setText(str);
    m_212->setWrapPolicy(QMultiLineEdit::Anywhere);
    m_212->setWordWrap(QMultiLineEdit::WidgetWidth);
    m_212->setFrameStyle(0);
    m_212->setDefInputMethods(31, 8);
    m_216 = new QPushButton(tr("确定"), this);
    connect(m_216, SIGNAL(clicked()), this, SLOT(accept()));
    m_220 = new QPushButton(tr("取消"), this);
    connect(m_220, SIGNAL(clicked()), this, SLOT(reject()));
    QBoxLayout *layout = new QHBoxLayout();
    layout->addStretch();
    layout->addWidget(m_216);
    layout->addStretch();
    layout->addWidget(m_220);
    layout->addStretch();
    QBoxLayout *layout2 = new QVBoxLayout(this);
    layout2->addWidget(m_212);
    layout2->addLayout(layout);
}

void DMSEditTTStextDlg::addObjectCombox()
{
    QList<DMSBaseAttribute> *list = &DMSBaseAttribute::m_ItemIdList;
    int n = list->count();
    for (int i = 0; i < n; i++) {
        QString str = list->at(i)->dmsName();
        if (list->at(i)->m_76 >= 0 && "" != str)
            m_236->insertItem(QTextCodec::codecForName("GBK")->toUnicode(str.latin1()));
    }
}

void DMSEditTTStextDlg::addObjectName(const QString &name)
{
    for (int i = 0; i < m_308.count(); i++) {
        QLineEdit *edit = m_308.at(i);
        if (edit && edit->hasFocus()) {
            QString str = edit->text();
            if (str.length() != 0)
                str += ";" + name;
            else
                str = name;
            edit->setText(str);
            break;
        }
    }
}

void DMSEditTTStextDlg::editTtsText(MyTextView *textView, DMSRecordItem *recordItem)
{
    MyMulLineEditDlg *mulLineEditDlg = new MyMulLineEditDlg(QString(recordItem->m_20), this);
    mulLineEditDlg->showMaximized();
    if (mulLineEditDlg->exec(false) == 1) {
        recordItem->setTtsText(mulLineEditDlg->m_212->text());
        textView->setText(mulLineEditDlg->m_212->text());
    }
    delete mulLineEditDlg;
}

QString DMSEditTTStextDlg::getOptName(DMSRecordItem *item)
{
    if (!item)
        return "";
    int type = item->m_0;
    QString str("");
    switch (type) {
    case 0:
        str = tr("标题栏按钮");
        break;
    case 1:
        str = tr("标题栏菜单");
        break;
    case 2:
    case 3:
    case 4:
        str = (*m_pMainWin->getMenuString())[QString(item->m_4)];
        break;
    case 5: {
        QString name(item->m_4);
        if (name == "MousePressEvent")
            str = tr("按下鼠标");
        else if (name == "MouseMoveEvent")
            str = tr("移动鼠标");
        else if (name == "MouseReleaseEvent")
            str = tr("松开鼠标");
        break;
    }
    case 6:
        str = tr("输入对话框");
        break;
    case 10:
        str = tr("用户事件操作");
        break;
    }
    return str;
}

void DMSEditTTStextDlg::displayCurrStepWidget(int)
{
    QList<DMSRecordItem> *list = m_pRecordObj->m_36;
    if (!list) {
        qDebug("-------------------0000000---------");
        return;
    }
    if (m_264) {
        delete m_264;
        m_264 = 0;
        m_304.clear();
    }
    m_264 = new QVBox(m_232->viewport());
    m_232->addChild(m_264);
    m_264->show();
    m_264->setFixedWidth(gScreenWidth - 20);
    QLabel *label = new QLabel(tr("操作过程:"), m_264);
    label->show();
    QVBox *vbox = new QVBox(m_264);
    vbox->show();
    m_308.clear();
    for (int i = 0; i < (int)list->count(); i++) {
        DMSRecordItem *item = list->at(i);
        label = new QLabel(tr("  操作") + QString::number(i + 1) + ":", vbox);
        label->show();
        QHBox *hbox = new QHBox(vbox);
        hbox->setSpacing(10);
        hbox->show();
        label = new QLabel(tr("     操作:"), hbox);
        label->show();
        label = new QLabel(getOptName(item), hbox);
        label->setAlignment(1);
        hbox->setStretchFactor(label, 1);
        label->show();
        hbox = new QHBox(vbox);
        hbox->setSpacing(10);
        hbox->show();
        label = new QLabel(tr("     文本:"), hbox);
        label->setAlignment(9);
        label->show();
        MyTextView *view = new MyTextView(item, hbox);
        view->setFixedHeight(68);
        view->setHScrollBarMode(QScrollView::AlwaysOff);
        connect(view, SIGNAL(emitClick(MyTextView*,DMSRecordItem *)), this, SLOT(editTtsText( MyTextView*,DMSRecordItem * )));
        view->setText(QString(item->m_20));
        view->show();
        hbox = new QHBox(vbox);
        hbox->setSpacing(10);
        hbox->show();
        label = new QLabel(tr("     时间间隔:"), hbox);
        label->setAlignment(33);
        label->show();
        MyQLineEdit *edit = new MyQLineEdit(0, item, hbox);
        edit->setText(QString::number(item->m_24 / 1000.0));
        hbox->setStretchFactor(edit, 1);
        edit->show();
        edit->setDefInputMethods(2, 2);
        label = new QLabel(tr("秒           "), hbox);
        label->setAlignment(33);
        label->show();
        hbox = new QHBox(vbox);
        hbox->setSpacing(10);
        hbox->show();
        label = new QLabel(tr("     闪烁对象:"), hbox);
        label->setAlignment(33);
        label->show();
        edit = new MyQLineEdit(1, item, hbox);
        m_308.append(edit);
        edit->setText(QTextCodec::codecForName("GBK")->toUnicode(QString(item->m_28).latin1()));
        edit->setInputMethodEnable(false);
        hbox->setStretchFactor(edit, 1);
        edit->show();
        edit->setDefInputMethods(31, 1);
        m_304.insert(view, edit);
    }
}

void DMSEditTTStextDlg::clickAddBtn()
{
    QList<DMSRecordItem> *list = m_pRecordObj->m_36;
    int index;
    if ("" == m_256->text()) {
        index = list->count();
    } else {
        int n = m_256->text().toInt();
        if (n < 1 || (int)list->count() < n - 1) {
            QMessageBox::information(this, tr("警告"), tr(QString("超过范围,必须在[1,") + QString::number(list->count() + 1) + "]之间!!"));
            return;
        }
        index = n - 1;
    }
    DMSRecordItem *item = new DMSRecordItem(10, "UserEvent");
    list->insert(index, item);
    displayCurrStepWidget(0);
}

void DMSEditTTStextDlg::initUI()
{
    QScrollView *scrollView = new QScrollView(this);
    int n2 = gScreenHeight - 40;
    m_232 = scrollView;
    scrollView->setMaximumSize(gScreenWidth, n2);
    m_232->setVScrollBarMode(QScrollView::AlwaysOn);
    m_256 = new QLineEdit(this);
    m_256->setMaxLength(4);
    m_256->setMaximumWidth(30);
    m_256->setDefInputMethods(2, 2);
    m_248 = new QPushButton(tr("添加"), this);
    connect(m_248, SIGNAL(clicked()), this, SLOT(clickAddBtn()));
    m_260 = new QLineEdit(this);
    m_260->setMaxLength(4);
    m_260->setMaximumWidth(30);
    m_260->setDefInputMethods(2, 2);
    m_252 = new QPushButton(tr("删除"), this);
    connect(m_252, SIGNAL(clicked()), this, SLOT(clickDeleteBtn()));
    m_236 = new QComboBox(false, this);
    m_236->setFocusPolicy(NoFocus);
    connect(m_236, SIGNAL(activated( const QString & )), this, SLOT(addObjectName( const QString & )));
    addObjectCombox();
    m_240 = new QPushButton(tr("完成"), this);
    connect(m_240, SIGNAL(clicked()), this, SLOT(enterBtnClicked()));
    QBoxLayout *layout = new QHBoxLayout();
    layout->addSpacing(10);
    layout->addWidget(m_256);
    layout->addWidget(m_248);
    layout->addSpacing(10);
    layout->addWidget(m_260);
    layout->addWidget(m_252);
    layout->addStretch();
    layout->addWidget(m_236);
    layout->addStretch();
    layout->addWidget(m_240);
    layout->addSpacing(20);
    QBoxLayout *layout2 = new QVBoxLayout(this);
    layout2->addWidget(m_232);
    layout2->addLayout(layout);
    m_264 = 0;
    m_300 = 0;
    displayCurrStepWidget(0);
}

DMSEditTTStextDlg::DMSEditTTStextDlg(QWidget *parent, const char *name)
    : NMQDialog(parent, name, true, 0, true)
{
    clearWFlags(WStyle_ContextHelp);
    setCaption(tr("编辑演示文本"));
    setFont(QFont("times", 16, 50));
    SetCustomButtons(0);
    initUI();
}

void DMSEditTTStextDlg::enterBtnClicked()
{
    QList<DMSRecordItem> *list = m_pRecordObj->m_36;
    QString str("");
    for (int i = 0; i < (int)list->count(); i++) {
        str = list->at(i)->parseGlitterName();
        if ("" != str) {
            QMessageBox::information(this, tr("警告"), tr("未能找到操作") + QString::number(i + 1) + tr("的提示对象:") + str);
            return;
        }
    }
    accept();
}

void DMSEditTTStextDlg::clickDeleteBtn()
{
    QList<DMSRecordItem> *list = m_pRecordObj->m_36;
    int index;
    if ("" == m_260->text()) {
        index = list->count() - 1;
    } else {
        int n = m_260->text().toInt();
        if (n < 1 || (int)list->count() < n) {
            QMessageBox::information(this, tr("警告"), tr(QString("超过范围,必须在[1,") + QString::number(list->count()) + "]之间!!"));
            return;
        }
        index = n - 1;
        if (index != (int)list->count() && list->at(index)->m_0 != 10) {
            QMessageBox::information(this, tr("警告"), tr("只能删除用户自定义事件\n或者最后的事件!!"));
            return;
        }
    }
    list->remove(index);
    displayCurrStepWidget(0);
}
