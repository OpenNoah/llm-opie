// Dialog for moving, turning, scaling and mirroring an object.

#include "dmscolortable.h"
#include "dmsnames.h"

#include <qcheckbox.h>
#include <qlineedit.h>
#include <qmessagebox.h>
#include <qpushbutton.h>
#include <qtextcodec.h>

#include "dmsdialog.h"
#include "translatedlg.h"

TranslateDlg::TranslateDlg(QWidget *parent, const char *name, bool modal, WFlags f)
    : NMQDialog(parent, name, modal, f)
{
    clearWFlags(WStyle_ContextHelp);
    if (!name)
        setName("Translate");

    m_244 = new QLineEdit(this, "lblArgO");
    m_244->setGeometry(QRect(80, 50, 50, 18));

    m_212 = new QPushButton(this, "btnApply");
    m_212->setGeometry(QRect(150, 70, 45, 21));
    connect(m_212, SIGNAL(clicked()), this, SLOT(Apply()));

    m_224 = new QLineEdit(this, "lblSender");
    m_224->setGeometry(QRect(10, 10, 61, 18));
    m_224->setReadOnly(true);
    m_224->setText(tr("对象:"));

    m_228 = new QLineEdit(this, "lblRef");
    m_228->setGeometry(QRect(10, 30, 60, 18));
    m_228->setReadOnly(true);
    m_228->setText(tr("参照:"));

    m_232 = new QLineEdit(this, "lblArg");
    m_232->setGeometry(QRect(10, 50, 60, 18));
    m_232->setReadOnly(true);
    m_232->setText("Args:");

    m_236 = new QLineEdit(this, "lblSenderO");
    m_236->setGeometry(QRect(80, 10, 100, 18));
    m_236->setReadOnly(true);

    m_240 = new QLineEdit(this, "lblRefO");
    m_240->setGeometry(QRect(80, 30, 100, 18));
    m_240->setReadOnly(true);

    m_216 = new QPushButton(this, "btnCancel");
    m_216->setGeometry(QRect(90, 70, 45, 21));
    connect(m_216, SIGNAL(clicked()), this, SLOT(Cancel()));

    m_248 = new QCheckBox(tr("新建"), this);
    m_248->setFixedWidth(70);
    m_248->move(10, 70);

    resize(QSize(202, 98).expandedTo(minimumSizeHint()));
    setFixedSize(202, 98);
    m_212->setText(tr("应用"));
    m_216->setText(tr("取消"));

    m_220 = new QPushButton(this);
    m_220->setFixedSize(m_216->size());
    m_220->move(140, 48);
    m_220->setText(tr("参数"));
    connect(m_220, SIGNAL(clicked()), this, SLOT(SetRotateArg()));
    m_220->hide();

    m_252 = "0";
    m_256 = "0";
    m_248->setChecked(true);
}

TranslateDlg::~TranslateDlg()
{
}

double TranslateDlg::ShowMe(QString sender, QString refer, int type, QString value)
{
    m_236->setText(sender);
    m_240->setText(refer);
    m_244->setText(value);
    m_264 = 0;
    m_268 = 0;
    m_272 = type;
    switch (type) {
    case 0:
        setCaption(tr("对称--点"));
        m_232->hide();
        m_244->hide();
        break;
    case 1:
        setCaption(tr("旋转"));
        m_220->show();
        m_232->setText(tr("角度:"));
        break;
    case 2:
        setCaption(tr("缩放"));
        m_220->show();
        m_232->setText(tr("比例:"));
        break;
    case 3:
        setCaption(tr("平移"));
        m_232->setText(tr("向量:"));
        break;
    case 4:
        setCaption(tr("对称--线"));
        m_232->hide();
        m_244->hide();
        break;
    default:
        setCaption(tr("变换"));
        break;
    }
    if (exec(false) == 1)
        return 1;
    return 0;
}

void TranslateDlg::setSender(QString name)
{
    m_236->setText(QTextCodec::codecForName("GBK")->toUnicode(name.latin1()));
}

void TranslateDlg::setRefer(QString name)
{
    m_240->setText(QTextCodec::codecForName("GBK")->toUnicode(name.latin1()));
}

void TranslateDlg::Apply()
{
    m_252 = m_252 == "0" ? m_244->text() : m_252;
    if (m_252 == "")
        QMessageBox::warning(0, tr("警告"), tr("请输入参数。"));
    else
        accept();
}

// The parameter dialog; types 11 and 12 count as 1 and 2.
void TranslateDlg::SetRotateArg()
{
    DMSDialog *dlg = new DMSDialog(0, this);
    if (m_272 % 10 == 1) {
        dlg->setCaption(tr("设置旋转角度"));
        dlg->setLabelText(tr("旋转角度表达式："));
    } else if (m_272 % 10 == 2) {
        dlg->setCaption(tr("设置缩放比例"));
        dlg->setLabelText(tr("缩放比例表达式："));
    }
    dlg->setValue(m_244->text());
    if (dlg->exec(false) == 1) {
        if (m_272 % 10 == 1 || m_272 % 10 == 2) {
            m_252 = dlg->getValueVal();
            m_244->setText(QTextCodec::codecForName("GBK")->toUnicode(m_252.latin1()));
        }
    }
    delete dlg;
}

void TranslateDlg::Cancel()
{
    close(false);
}

// vendor: checks nothing
double TranslateDlg::CheckValue(QString, int)
{
    return 1;
}
