/*
 * zjgsselect.cpp: ZJGSSelect (see zjgsselect.h).
 *
 * Reconstructed from the vendor binary.
 */
#include <qpe/noahstage.h>       // NOAH_STAGE: host builds
#include <qlabel.h>
#include <qpixmap.h>
#include <qcombobox.h>
#include <qpushbutton.h>
#include <qtextcodec.h>
#include "zjgsglobal.h"
#include "zjgsmainwidget.h"
#include "zjgsselect.h"

const char *arDegree[] = {
    "第一级", "第二级", "第三级", "第四级", "第五级", "第六级", "第七级", "第八级", "第九级", "第十级"
};
const char *arGroup[] = { "第一组", "第二组", "第三组", "第四组", "第五组" };

ZJGSSelect::ZJGSSelect(int background, QWidget *parent, const char *name)
    : NMQWidget(parent, name, WType_TopLevel | WStyle_Dialog)
{
    NOAH_VIEW_SCALED(this)
    setCaption(QTextCodec::codecForName("gb2312")->toUnicode("造句高手"));
    qt_vendor_reserved = TRUE;
    clearWFlags(WStyle_Minimize);
    setSizePolicy(QSizePolicy(QSizePolicy::Fixed, QSizePolicy::Fixed));
    m_background = background;
    m_pGroup = 0;
    m_pDegree = 0;
    m_pLabelDegree = 0;
    m_pLabelGroup = 0;
    m_pOk = 0;
    m_pCancel = 0;
    m_pMain = 0;
    QPixmap pixmap(so_qembed_findData("gr_view_bk.png"));
    setBackgroundPixmap(pixmap);
    createWidget();
    SetCustomButtons(1);
}

ZJGSSelect::~ZJGSSelect()
{
    DELETE_PTR(m_pGroup)
    DELETE_PTR(m_pDegree)
    DELETE_PTR(m_pLabelDegree)
    DELETE_PTR(m_pLabelGroup)
    DELETE_PTR(m_pOk)
    DELETE_PTR(m_pCancel)
    DELETE_PTR(m_pMain)
}

void ZJGSSelect::createWidget()
{
    int i;
    m_pLabelDegree = new QLabel(tr("难    度"), this);
    m_pLabelDegree->setGeometry(40, 40, 70, 20);
    m_pLabelDegree->setBackgroundOrigin(ParentOrigin);
    m_pLabelDegree->setBackgroundPixmap(*backgroundPixmap());

    m_pLabelGroup = new QLabel(tr("组    别"), this);
    m_pLabelGroup->setGeometry(40, 88, 70, 20);
    m_pLabelGroup->setBackgroundOrigin(ParentOrigin);
    m_pLabelGroup->setBackgroundPixmap(*backgroundPixmap());

    m_pDegree = new QComboBox(FALSE, this);
    m_pDegree->setGeometry(120, 40, 150, 24);
    for (i = 0; i < 10; i++)
        m_pDegree->insertItem(tr(arDegree[i]));
    m_pDegree->setFocusPolicy(StrongFocus);
    m_pDegree->setSizeLimit(4);
    m_pDegree->setInsertionPolicy(QComboBox::AtCurrent);

    m_pGroup = new QComboBox(FALSE, this);
    m_pGroup->setGeometry(120, 88, 150, 24);
    for (i = 0; i < 5; i++)
        m_pGroup->insertItem(tr(arGroup[i]));
    m_pGroup->setFocusPolicy(StrongFocus);
    m_pGroup->setSizeLimit(4);
    m_pGroup->setInsertionPolicy(QComboBox::AtCurrent);

    m_pOk = new QPushButton(tr("确定"), this);
    connect(m_pOk, SIGNAL(clicked()), this, SLOT(OkClick()));
    m_pOk->setGeometry(104, 150, 48, 24);
    m_pOk->setBackgroundOrigin(ParentOrigin);
    m_pOk->setBackgroundPixmap(*backgroundPixmap());

    m_pCancel = new QPushButton(tr("返回"), this);
    connect(m_pCancel, SIGNAL(clicked()), this, SLOT(close()));
    m_pCancel->setGeometry(180, 150, 48, 24);
    m_pCancel->setBackgroundOrigin(ParentOrigin);
    m_pCancel->setBackgroundPixmap(*backgroundPixmap());
}

void ZJGSSelect::OkClick()
{
    int group = m_pGroup->currentItem();
    int degree = m_pDegree->currentItem();
    DELETE_PTR(m_pMain)
    m_pMain = new ZJGSMainWidget(m_background, group, degree, this, "mainwindow");
    m_pMain->showMaximized();
}

void ZJGSSelect::paintEvent(QPaintEvent *e)
{
    setFixedSize(320, 222);
    QWidget::paintEvent(e);
}

void ZJGSSelect::keyPressEvent(QKeyEvent *e)
{
    if (e->key() == Key_Return || e->key() == Key_Enter)
        OkClick();
    else if (e->key() == Key_Escape)
        close();
    else
        QWidget::keyPressEvent(e);
}

QString ZJGSSelect::GetButtonImageSrc(WindowDecorationInterface::Button, int) const
{
    return g_ZJGS_Opie_Pic_Path;
}

QString ZJGSSelect::buttonText(WindowDecorationInterface::Button b, const QString &text)
{
    QString s;
    if (b == WindowDecorationInterface::ExtraA)
        s = text;
    return s;
}

void ZJGSSelect::ButtonClicked(WindowDecorationInterface::Button)
{
}

int ZJGSSelect::GetButtonIntervalWidth(WindowDecorationInterface::Button)
{
    return 0;
}
