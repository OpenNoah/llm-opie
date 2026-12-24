// The window with a diagram, and the settings of the table.

#include "dmspublic.h"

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

int DMSStatTablesetdlg::getNumCols()
{
    return m_236;
}

int DMSStatTablesetdlg::getNumRows()
{
    return m_240;
}

QList<tag_RowInfo> DMSStatTablesetdlg::getRowInfo()
{
    return m_276;
}

QList<tag_tableList> DMSStatTablesetdlg::getTableInfo()
{
    return m_244;
}

DMSStatTablesetdlg::~DMSStatTablesetdlg()
{
    FreeTABLELIST(m_244);
}

void DMSStatTablesetdlg::UpdateRowTitle(int row)
{
    m_224->setText(QTextCodec::codecForName("GBK")->toUnicode(m_276.at(row)->label.latin1()));
}

void DMSStatTablesetdlg::currentRowChange(int n)
{
    UpdateRowTitle(n);
}

void DMSStatTablesetdlg::UpdateColTitle(int col)
{
    m_216->setText(QTextCodec::codecForName("GBK")->toUnicode(m_244.at(col)->label.latin1()));
}

void DMSStatTablesetdlg::currentColChange(int n)
{
    UpdateColTitle(n);
}

void DMSStatTablesetdlg::colCountChannge(int cols)
{
    m_236 = cols;
    int value = m_212->value();
    m_212->setMaxValue(m_236 - 1);
    if (value > m_236 - 1)
        m_212->setValue(m_236 - 1);
    for (int i = m_244.count(); i < m_236; i++) {
        tag_tableList *info = new tag_tableList;
        info->col = i;
        info->label = getDefaultLabel(i);
        m_244.append(info);
    }
}

void DMSStatTablesetdlg::rowCountChange(int rows)
{
    m_240 = rows;
    int value = m_220->value();
    m_220->setMaxValue(m_240 - 1);
    if (value > m_240 - 1)
        m_220->setValue(m_240 - 1);
    for (int i = m_276.count(); i < m_240; i++) {
        tag_RowInfo *info = new tag_RowInfo;
        info->row = i;
        info->label = QString::number(i);
        m_276.append(info);
    }
}

void DMSStatTablesetdlg::initData()
{
    int cols = m_244.count();
    if (cols == 0)
        return;
    m_216->setText(QTextCodec::codecForName("GBK")->toUnicode(m_244.at(0)->label.latin1()));
    m_212->setMaxValue(cols - 1);
    int rows = m_276.count();
    if (rows == 0)
        return;
    m_224->setText(QTextCodec::codecForName("GBK")->toUnicode(m_276.at(0)->label.latin1()));
    m_220->setMaxValue(rows - 1);
    if (m_228->maxValue() < cols)
        m_228->setMaxValue(cols);
    m_228->setValue(cols);
    if (m_232->maxValue() < rows)
        m_232->setMaxValue(rows);
    m_232->setValue(rows);
}

void DMSStatTablesetdlg::initUI()
{
    setFont(QFont("times", 14, 50));
    QIntValidator *intValidator = new QIntValidator(this);
    clearWFlags(WStyle_ContextHelp);
    setCaption(tr("设置"));
    QBoxLayout *layout = new QVBoxLayout(this);
    QGroupBox *groupBox = new QGroupBox(tr("标题"), this);
    layout->addWidget(groupBox);
    QGridLayout *grid = new QGridLayout(groupBox, 2, 3, 15, 5, "QGridLayout");
    QLabel *label = new QLabel(tr("列标题"), groupBox);
    label->setFixedSize(label->sizeHint());
    grid->addWidget(label, 1, 0);
    m_212 = new DMSStatSpinBox(groupBox);
    grid->addWidget(m_212, 1, 1);
    m_212->setFixedWidth(80);
    m_212->setValidator(intValidator);
    m_212->setMinValue(0);
    m_216 = new QLineEdit(groupBox);
    grid->addWidget(m_216, 1, 2);
    m_216->setDefInputMethods(31, 8);
    label = new QLabel(tr("行标题"), groupBox);
    label->setFixedSize(label->sizeHint());
    grid->addWidget(label, 0, 0);
    m_220 = new DMSStatSpinBox(groupBox);
    m_220->setFixedWidth(80);
    m_220->setValidator(intValidator);
    m_220->setMinValue(0);
    grid->addWidget(m_220, 0, 1);
    m_224 = new QLineEdit(groupBox);
    grid->addWidget(m_224, 0, 2);
    m_224->setDefInputMethods(31, 8);
    QVGroupBox *widget = new QVGroupBox(tr("大小"), this, 0);
    layout->addWidget(widget);
    QHBox *hBox = new QHBox(widget);
    label = new QLabel(tr("行数"), hBox);
    label->setFixedSize(label->sizeHint());
    m_232 = new DMSStatSpinBox(1, 500, 1, hBox);
    m_232->setValidator(intValidator);
    label->setBuddy(m_232);
    hBox = new QHBox(widget);
    label = new QLabel(tr("列数"), hBox);
    label->setFixedSize(label->sizeHint());
    m_228 = new DMSStatSpinBox(1, 500, 1, hBox);
    m_228->setValidator(intValidator);
    label->setBuddy(m_228);
    hBox = new QHBox(this);
    layout->addWidget(hBox);
    QPushButton *btn = new QPushButton(tr("确定"), hBox);
    btn->setFixedSize(btn->sizeHint());
    connect(btn, SIGNAL(clicked()), this, SLOT(clickedOK()));
    btn = new QPushButton(tr("取消"), hBox);
    btn->setFixedSize(btn->sizeHint());
    connect(btn, SIGNAL(clicked()), this, SLOT(clickedNO()));
    connect(m_212, SIGNAL(valueChanged ( int )), this, SLOT(currentColChange(int)));
    connect(m_220, SIGNAL(valueChanged ( int )), this, SLOT(currentRowChange(int)));
    connect(m_228, SIGNAL(valueChanged ( int )), this, SLOT(colCountChannge(int)));
    connect(m_232, SIGNAL(valueChanged ( int )), this, SLOT(rowCountChange(int)));
    connect(m_216, SIGNAL(textChanged ( const QString & )), this, SLOT(ColTitleChanged(const QString &)));
    connect(m_224, SIGNAL(textChanged ( const QString & )), this, SLOT(RowTitleChanged(const QString &)));
    initData();
}

DMSStatTablesetdlg::DMSStatTablesetdlg(QList<tag_tableList> cols, QList<tag_RowInfo> rows, QWidget *parent)
    : NMQDialog(parent, 0, true, 0, true)
{
    m_244 = cols;
    m_276 = rows;
    m_240 = cols.count();
    m_236 = rows.count();
    initUI();
}

void DMSStatTablesetdlg::ColTitleChanged(const QString &str)
{
    m_244.at(m_212->value())->label = QTextCodec::codecForName("GBK")->fromUnicode(str);
}

void DMSStatTablesetdlg::RowTitleChanged(const QString &str)
{
    m_276.at(m_220->value())->label = QTextCodec::codecForName("GBK")->fromUnicode(str);
}

void DMSStatTablesetdlg::closeEvent(QCloseEvent *closeEvent2)
{
    QCopChannel::send(QCString("QPE/IME"), QCString("hideInputMethod()"));
    closeEvent2->accept();
}

void DMSStatTablesetdlg::clickedNO()
{
    QCopChannel::send(QCString("QPE/IME"), QCString("hideInputMethod()"));
    reject();
}

void DMSStatTablesetdlg::clickedOK()
{
    QCopChannel::send(QCString("QPE/IME"), QCString("hideInputMethod()"));
    accept();
}
