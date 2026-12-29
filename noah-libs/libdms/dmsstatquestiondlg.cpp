// Dialog: a question with a text above it.

#include "dmscolortable.h"
#include "dmsnames.h"

#include <stdio.h>

#include <qapplication.h>
#include <qfile.h>
#include <qimage.h>
#include <qlayout.h>
#include <qmultilineedit.h>
#include <qtextcodec.h>
#include <qtextview.h>

#include "dmsstathelpdlg.h"
#include "dmsstatquestiondlg.h"
#include "nmqdialog.h"
#include "qpeapplication.h"
#include "windowdecorationinterface.h"

static QImage qembed_findImage_utility(const QString &name);

QImage DMSStatQuestiondlg::GetButtonImage(WindowDecorationInterface::Button button, int state) const
{
    bool clicked = (state & 1) && (state & 2);
    int index = button - 4;
    QString names[3] = { "help", "filenew", "filesave" };
    switch (button) {
    case WindowDecorationInterface::ExtraC:
        if (clicked)
            return qembed_findImage_utility(names[index] + "_clk");
        return qembed_findImage_utility(names[index]);
    case WindowDecorationInterface::ExtraB:
        if (clicked)
            return qembed_findImage_utility(names[index] + "_clk");
        return qembed_findImage_utility(names[index]);
    case WindowDecorationInterface::ExtraA:
        if (clicked)
            return qembed_findImage_utility(names[index] + "_clk");
        return qembed_findImage_utility(names[index]);
    default:
        if (clicked)
            return qembed_findImage_utility(names[0] + "_clk");
        return qembed_findImage_utility(names[0]);
    }
}

void DMSStatQuestiondlg::ButtonClicked(WindowDecorationInterface::Button button)
{
    switch (button) {
    case WindowDecorationInterface::ExtraB:
        Refresh();
        break;
    case WindowDecorationInterface::ExtraC:
        FileSave();
        break;
    case WindowDecorationInterface::ExtraA:
        Help();
        break;
    default:
        break;
    }
}

bool DMSStatQuestiondlg::eventFilter(QObject *obj, QEvent *e)
{
    bool ok;
    if ((e->type() == QEvent::KeyPress || e->type() == QEvent::KeyRelease) && ((QKeyEvent *)e)->key() == Qt::Key_Help) {
        ok = true;
        if (!m_272) {
            Help();
            ok = true;
        }
    } else {
        ok = QObject::eventFilter(obj, e);
    }
    return ok;
}

static QImage qembed_findImage_utility(const QString &name)
{
    if (!QFile::exists(QPEApplication::qpeDir().append("pics/np1000/dms/") + name + ".png"))
        printf("no file'image name =%s\n", name.latin1());
    return QImage(QPEApplication::qpeDir().append("pics/np1000/dms/") + name + ".png");
}

void DMSStatQuestiondlg::Help()
{
    DMSStatHelpdlg *statHelpdlg = new DMSStatHelpdlg(this);
    statHelpdlg->setCaption(tr("帮助-添加试题"));
    QString str("<div align=center><font color=#FF6600 size=5>添加试题帮助</font></div>");
    str = str + "<font color=#0000FF>一&nbsp;功能介绍&nbsp;：</font>";
    str = str + "<br><b>&nbsp;&nbsp;&nbsp;&nbsp;此模块为了用户添加试题而设计，当没有试题存在时，编辑区域为空白，请用户添加试题内容。当用户打开一个存在试题的文件时，请编辑试题区域的内容，一定记得保存试题哦！</b>";
    str = str + "<br><font color=#0000FF>二&nbsp;功能说明&nbsp;：</font>";
    str = str + "<br><b>&nbsp;&nbsp;&nbsp;&nbsp;1&nbsp;保存&nbsp;：&nbsp;单击此按钮，保存统计试题的文本内容，编辑完成以后必须进入统计主界面编辑表格，进行统计作图和计算，最后必须点击主界面的保存按钮保存统计的所有内容。当试题为空时试题的文本内容不被保存。</b>";
    str = str + "<br><b>&nbsp;&nbsp;&nbsp;&nbsp;2&nbsp;清空&nbsp;：&nbsp;单击此按钮，清空试题编辑区域内容。</b>";
    str = str + "<br><b>&nbsp;&nbsp;&nbsp;&nbsp;3&nbsp;帮助&nbsp;：&nbsp;单击此按钮，查看相关帮助。</b>";
    statHelpdlg->m_216->setText(tr(str.latin1()));
    m_272 = true;
    statHelpdlg->exec(true);
    delete statHelpdlg;
    m_272 = false;
}

DMSStatQuestiondlg::~DMSStatQuestiondlg()
{
    if (m_212)
        delete m_212;
    if (m_216)
        delete m_216;
    qApp->installEventFilter(this);
}

QString DMSStatQuestiondlg::GetButtonTip(WindowDecorationInterface::Button button)
{
    QString str;
    switch (button) {
    case WindowDecorationInterface::ExtraC:
        str = tr("保存");
        break;
    case WindowDecorationInterface::ExtraB:
        str = tr("清空");
        break;
    case WindowDecorationInterface::ExtraA:
        str = tr("帮助");
        break;
    default:
        str = NMTitleButtonsInterface::GetButtonTip(button);
        break;
    }
    return str;
}

void DMSStatQuestiondlg::FileSave()
{
    if (m_216->text() != "") {
        m_220.m_36 = 32;
        m_220.m_40 = QTextCodec::codecForName("GBK")->fromUnicode(m_216->text());
    }
    accept();
}

void DMSStatQuestiondlg::Refresh()
{
    m_216->setText("");
}

DMSStatQuestiondlg::DMSStatQuestiondlg(QWidget *parent, const char *name)
    : NMQDialog(parent, name, true)
{
    initUI();
}

void DMSStatQuestiondlg::initUI()
{
    clearWFlags(WStyle_ContextHelp);
    SetCustomButtons(3);
    setFont(QFont("times", 14, 50));
    qApp->installEventFilter(this);
    m_272 = false;
    m_212 = new QGridLayout(this, 1, 1, 0, 0, "MainLayout");
    m_216 = new QMultiLineEdit(this);
    m_216->setDefInputMethods(543, 2);
    m_212->addWidget(m_216, 0, 0);
    m_216->setReadOnly(false);
}

void DMSStatQuestiondlg::closeEvent(QCloseEvent *closeEvent2)
{
    closeEvent2->accept();
}
