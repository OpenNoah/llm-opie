// The window with a diagram.

#include "dmscolortable.h"
#include "dmsnames.h"

#include <qcopchannel_qws.h>
#include <qcstring.h>
#include <qdialog.h>
#include <qglist.h>
#include <qgroupbox.h>
#include <qhbox.h>
#include <qlabel.h>
#include <qlayout.h>
#include <qlineedit.h>
#include <qpainter.h>
#include <qpixmap.h>
#include <qpushbutton.h>
#include <qspinbox.h>
#include <qtextbrowser.h>
#include <qtextcodec.h>
#include <qvalidator.h>
#include <qvgroupbox.h>

#include "dmsglobals.h"
#include "dmsgraphic.h"
#include "dmsgraphicwidget.h"
#include "dmsstatresultdlg.h"
#include "dmsstatspinbox.h"
#include "dmsstattablesetdlg.h"
#include "dmstypes.h"
#include "myqtable.h"
#include "nmqdialog.h"
#include <qapplication.h>  // not needed; with it the compiler makes the same code as the vendor's

void DMSGraphicWidget::closeEvent(QCloseEvent *closeEvent2)
{
    if (m_168)
        delete m_168;
    delete this;
    qDebug("DMSGraphicWidget closed.");
}

void DMSGraphicWidget::paintEvent(QPaintEvent *e)
{
    if (m_168) {
        QPixmap pixmap(QSize(width(), height()));
        QPainter painter((QPaintDevice *)&pixmap);
        QPainter::cleanup();
        m_168->m_164 = &painter;
        m_168->RePaint();
        bitBlt((QPaintDevice *)this, 0, 0, (QPaintDevice *)&pixmap, 0, 0, width(), height());
        m_172->move(width() - 70, height() - 45);
        if (m_168->m_228 == 2 && 2 < m_168->m_224)
            m_172->show();
        else
            m_172->hide();
    }
}

DMSGraphicWidget::DMSGraphicWidget(QWidget *parent)
    : QDialog(parent, "DMSGraphicWidget")
{
    clearWFlags(WStyle_ContextHelp);
    m_168 = 0;
    m_172 = new QPushButton(this);
    m_172->setText(tr("更多信息"));
    m_172->setFont(QFont("times", 12, 50));
    m_172->setFixedWidth(60);
    connect(m_172, SIGNAL(clicked()), this, SLOT(setData()));
}

void DMSGraphicWidget::setData()
{
    if (QString(m_168->m_232) != "") {
        DMSStatResultdlg *dlg = new DMSStatResultdlg(this);
        dlg->setFixedSize(295, 150);
        dlg->setCaption(tr("饼图详细信息"));
        QString str("<table border=1 cellspacing=0 cellpadding=0 width=280><tr><td> </td>");
        for (int i = 0; i < m_168->m_220; i++)
            str = str + "<td>行" + QString::number(i) + "</td>";
        str = str + "</tr>" + QString(m_168->m_232) + "</table>";
        dlg->m_216->setText(tr(str.latin1()), QString::null);
        dlg->show();
    }
}
