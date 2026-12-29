// Dialog: where the name of an object stands.

#include "dmscolortable.h"
#include "dmsnames.h"

#include <qcanvas.h>
#include <qglist.h>
#include <qhbox.h>
#include <qlayout.h>
#include <qlistbox.h>
#include <qpushbutton.h>
#include <qtextcodec.h>

#include "dmsglobals.h"
#include "dmsline.h"
#include "dmsnameposdlg.h"
#include "dmspoint.h"
#include "nmqdialog.h"

void DMSNamePosDlg::clickedOKBt()
{
    QCanvasItem *item = m_216.at(m_212->currentItem());
    int n = item->rtti() & 0xff00;
    if (n == 0x300) {
        m_248 = (DMSPoint *)item;
        accept();
    } else if (n != 0x500) {
        accept();
    } else {
        m_248 = (DMSLine *)item;
        accept();
    }
}

void DMSNamePosDlg::initUI()
{
    QBoxLayout *layout = new QVBoxLayout(this);
    m_212 = new QListBox(this);
    layout->addWidget(m_212);
    QHBox *hBox = new QHBox(this);
    layout->addWidget(hBox);
    m_252 = new QPushButton(hBox);
    m_252->setText(tr("确定"));
    connect(m_252, SIGNAL(clicked()), this, SLOT(clickedOKBt()));
    m_252->setFixedSize(m_252->sizeHint());
    m_256 = new QPushButton(hBox);
    m_256->setText(tr("取消"));
    connect(m_256, SIGNAL(clicked()), this, SLOT(reject ()));
    m_256->setFixedSize(m_256->sizeHint());
}

DMSNamePosDlg::DMSNamePosDlg(QWidget *parent, const char *name)
    : NMQDialog(parent, name, true)
{
    QFont font2(font());
    font2.setPixelSize(12);
    setFont(font2);
    setCaption(tr("名称"));
    setFixedSize(gScreenWidth / 3, gScreenHeight - 30);
    move(gScreenWidth - gScreenWidth / 3 - 3, 0);
    initUI();
    clearWFlags(WStyle_ContextHelp);
}

void DMSNamePosDlg::displayDLG()
{
    QString str;
    for (int i = 0; i < (int)m_216.count(); i++) {
        QCanvasItem *item = m_216.at(i);
        str = "";
        int n = item->rtti() & 0xff00;
        switch (n) {
        case 0x300:
            str += QTextCodec::codecForName("GBK")->toUnicode("点");
            m_248 = (DMSPoint *)item;
            str += QTextCodec::codecForName("GBK")->toUnicode(QString(m_248->m_124).latin1());
            m_212->insertItem(str);
            break;
        case 0x500:
            str += QTextCodec::codecForName("GBK")->toUnicode("线");
            m_248 = (DMSLine *)item;
            str += QTextCodec::codecForName("GBK")->toUnicode(QString(m_248->m_124).latin1());
            m_212->insertItem(str);
            break;
        }
    }
}

DMSNamePosDlg::~DMSNamePosDlg()
{
}
