// Help for the templates of DMSDrawFunctionDlg.

#include <iostream>     // vendor: not used
#include "dmscolortable.h"
#include "dmsnames.h"

#include <qfile.h>
#include <qimage.h>
#include <qlayout.h>
#include <qscrollview.h>
#include <qtextbrowser.h>
#include <stdio.h>

#include "dmsdrawfunchelpdlg.h"
#include "nmqdialog.h"
#include "qpeapplication.h"
#include "windowdecorationinterface.h"

static QImage qembed_findImage_utility(const QString &name);

DMSDrawFuncHelpDlg::DMSDrawFuncHelpDlg(QString str, QWidget *parent, const char *name, int n)
    : NMQDialog(parent, name, true)
{
    QFont font2(font());
    font2.setPointSize(12);
    setFont(font2);
    setCaption(tr("帮助"));
    SetCustomButtons(2);
    clearWFlags(WStyle_ContextHelp);
    setBackgroundColor(Qt::white);
    m_212 = new QTextBrowser(this, "line");
    QHBoxLayout *layout = new QHBoxLayout(this);
    layout->addWidget(m_212);
    m_212->setVScrollBarMode(QScrollView::AlwaysOn);
    m_212->setHScrollBarMode(QScrollView::AlwaysOff);
    m_320 = n;
    m_324 = QString(str);
    if (m_320 == 0)
        displayhelp();
    else
        displaycommint();
    m_332 = true;
}

void DMSDrawFuncHelpDlg::ButtonClicked(WindowDecorationInterface::Button button)
{
    if (button == WindowDecorationInterface::ExtraA) {
        if (m_332)
            displayhelp();
        else
            gethome();
    } else if (button == WindowDecorationInterface::ExtraB) {
        if (m_320 == 1)
            displaycommint();
    }
}

void DMSDrawFuncHelpDlg::displayhelp()
{
    setCaption(tr("系统帮助"));
    m_328 = QPEApplication::qpeDir();
    m_328.append("help/zh_CN/html/dms/index.html");
    m_212->setSource(m_328);
    m_336 = m_212->text();
    m_332 = false;
}

void DMSDrawFuncHelpDlg::gethome()
{
    setCaption(tr("系统帮助"));
    m_212->setText(m_336, QString::null);
}

void DMSDrawFuncHelpDlg::displaycommint()
{
    setCaption(tr("课件帮助"));
    m_212->setText(m_324, QString::null);
}

DMSDrawFuncHelpDlg::~DMSDrawFuncHelpDlg()
{
    if (m_212) {
        delete m_212;
        m_212 = 0;
    }
}

QImage DMSDrawFuncHelpDlg::GetButtonImage(WindowDecorationInterface::Button button, int state) const
{
    bool pressed = false;
    if (state & 1)
        pressed = (state & 2) != 0;
    QImage image;
    switch (button) {
    case WindowDecorationInterface::ExtraA:
        if (pressed)
            image = qembed_findImage_utility("home_clk");
        else
            image = qembed_findImage_utility("home");
        break;
    case WindowDecorationInterface::ExtraB:
        if (m_320 == 1) {
            if (pressed)
                image = qembed_findImage_utility("Dms_help_clk");
            else
                image = qembed_findImage_utility("Dms_help");
        }
        break;
    default:
        image = qembed_findImage_utility("translateview");
        break;
    }
    return image;
}

static QImage qembed_findImage_utility(const QString &name)
{
    if (!QFile::exists(QPEApplication::qpeDir().append("pics/np1000/dms/") + name + ".png"))
        printf("no file'image name =%s\n", name.latin1());
    return QImage(QPEApplication::qpeDir().append("pics/np1000/dms/") + name + ".png");
}

QString DMSDrawFuncHelpDlg::GetButtonTip(WindowDecorationInterface::Button button)
{
    QString tip;
    QString unused = tr("已经禁止");
    switch (button) {
    case WindowDecorationInterface::ExtraA:
        tip = tr("系统帮助");
        break;
    case WindowDecorationInterface::ExtraB:
        tip = tr("课件帮助");
        break;
    default:
        break;
    }
    return tip;
}

int DMSDrawFuncHelpDlg::FindFunction(char *name)
{
    return 0;
}
