#include "casprogfundlg.h"

#include <qfont.h>
#include <qframe.h>

#include "casfunction.h"
#include "casfunctionchn.h"

CASProgFunDlg::CASProgFunDlg(QWidget *parent, const char *name, bool modal, int f, bool hasTaskBar, bool chinese)
    : NMQDialog(parent, name, TRUE)
{
    setCaption(tr("输入计算函数"));
    setFont(QFont("times", 15));
    setFixedSize(245, 170);
    clearWFlags(WStyle_ContextHelp);
    initUI(chinese);
}

CASProgFunDlg::~CASProgFunDlg()
{
}

void CASProgFunDlg::initUI(bool chinese)
{
    if (!chinese) {
        m_function = new CASFunction(this);
        m_function->setGeometry(10, 10, 237, 162);
        m_function->setFont(QFont("times", 14));
        connect(m_function, SIGNAL(clickinput(QString)), this, SLOT(InputClicked(QString)));
    } else {
        m_function = new CASFunctionChn(this);
        m_function->setGeometry(10, 10, 237, 162);
        m_function->setFont(QFont("times", 14));
        connect(m_function, SIGNAL(clickinput(QString)), this, SLOT(InputClicked(QString)));
    }
}

void CASProgFunDlg::InputClicked(QString s)
{
    m_text = s;
    accept();
}
