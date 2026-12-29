// Dialog: data and settings of a diagram.

#include "dmscolortable.h"
#include "dmsnames.h"

#include <stdio.h>

#include <qbuttongroup.h>
#include <qcheckbox.h>
#include <qfile.h>
#include <qframe.h>
#include <qimage.h>
#include <qlabel.h>
#include <qlineedit.h>
#include <qmessagebox.h>
#include <qpixmap.h>
#include <qpushbutton.h>
#include <qradiobutton.h>
#include <qtextcodec.h>
#include <qwidgetstack.h>

#include "dmsglobals.h"
#include "dmsgraphicwizard.h"
#include "dmsstatspinbox.h"
#include "nmqdialog.h"
#include "qpeapplication.h"

bool DMSGraphicWizard::getAxesParameter()
{
    return m_296->isChecked();
}

DMSGraphicWizard::~DMSGraphicWizard()
{
}

int DMSGraphicWizard::getDataType()
{
    int n = 0;
    if (!m_252->isChecked()) {
        if (m_244->isChecked())
            return 1;
        if (m_248->isChecked())
            n = 2;
    }
    return n;
}

int DMSGraphicWizard::getDrawType()
{
    int n = 0;
    if (!m_324->isChecked()) {
        if (m_332->isChecked())
            return 1;
        if (m_328->isChecked())
            n = 2;
    }
    return n;
}

void DMSGraphicWizard::AutoTeam(int n2)
{
    int n = !m_292->isChecked();
    m_284->setEnabled(n);
    m_288->setEnabled(n);
    m_268->setEnabled(n);
}

int DMSGraphicWizard::getTeamNum()
{
    if (!m_292->isChecked())
        return m_268->value();
    return m_360;
}

void DMSGraphicWizard::languageChange()
{
    m_216->setText(tr("上一步"));
    m_220->setText(tr("下一步"));
    m_236->setTitle(tr("数据类型:"));
    m_240->setTitle(QString::null);
    m_244->setText(tr("频数"));
    m_248->setText(tr("频率"));
    m_252->setText(tr("原始值"));
    m_296->setText(tr("以水平为x轴"));
    m_264->setTitle(tr("统计参数:"));
    m_272->setText(tr("组距:"));
    m_276->setText(tr("组数:"));
    m_280->setText(tr("起始值:"));
    m_284->setText(QTextCodec::codecForName("GBK")->toUnicode("0"));
    m_288->setText(QTextCodec::codecForName("GBK")->toUnicode("1"));
    m_292->setText(tr("按数据量分组"));
    m_304->setTitle(tr("选择图表类型:"));
    m_324->setText(tr("直方图"));
    m_328->setText(tr("饼状图"));
    m_332->setText(tr("折线图"));
    m_344->setTitle(tr("参数确认:"));
    m_348->setText(tr("完成"));
}

void DMSGraphicWizard::setDataInfo(int n2, int n3)
{
    m_360 = n2;
    m_364 = n3;
    m_256->setText(tr("总共:") + QString::number(m_360 * m_364) + tr("条数据") + "\n  " + QString::number(m_360) + tr("行 * ") + QString::number(m_364) + tr("列"));
}

double DMSGraphicWizard::getTeamStep()
{
    return m_288->text().toDouble();
}

double DMSGraphicWizard::getTeamStart()
{
    return m_284->text().toDouble();
}

static QImage qembed_findImage_utility(const QString &name)
{
    if (!QFile::exists(QPEApplication::qpeDir().append("pics/np1000/dms/") + name + ".png"))
        printf("no file'image name =%s\n", name.latin1());
    return QImage(QPEApplication::qpeDir().append("pics/np1000/dms/") + name + ".png");
}

void DMSGraphicWizard::PageChange(int page)
{
    int skip = 0;
    switch (m_352) {
    case 0:
        if (getDrawType() == 3) {
            if (m_364 > 2)
                QMessageBox::information(0, tr("提示"), tr("在绘制坐标图中，") + "\n" + tr("输入数据只有前2列生效。"));
            accept();
        }
        break;
    case 1:
        if (page == 2) {
            if (getDataType() == 0) {
                m_292->setChecked(true);
                skip = 1;
            } else {
                m_292->setChecked(false);
            }
        }
        break;
    case 2:
        if (m_284->text() == "" || m_288->text() == "") {
            QMessageBox::information(0, tr("提示"), tr("输入不能为空。"));
            return;
        }
        if (m_284->isEnabled() && m_288->isEnabled()) {
            bool ok1 = false;
            bool ok2 = false;
            m_284->text().toDouble(&ok1);
            double d = m_288->text().toDouble(&ok2);
            if (!ok1 || !ok2) {
                QMessageBox::information(0, tr("提示"), tr("请输入数值。"));
                return;
            }
            if (!(d > 0 && d < 999999)) {
                QMessageBox::information(0, tr("提示"), tr("需要输入一个大于0的数。"));
                return;
            }
        }
        break;
    }
    m_352 = page + skip;
    m_228->raiseWidget(m_352);
    setCaption(tr("图表向导 第") + QString::number(m_352 + 1) + "/4" + tr("步"));
    m_216->setEnabled(m_352 != 0);
    m_220->setText(m_352 == m_356 - 1 ? tr("完成") : tr("下一步"));
    m_228->widget(2)->setEnabled(getDataType() != 0);
    QString draw[4] = { tr("直方图"), tr("折线图"), tr("饼状图"), tr("坐标图") };
    QString data[3] = { tr("原始值"), tr("频数"), tr("频率") };
    m_348->setText(tr("图象类型:") + draw[getDrawType()] + "\n" + tr("数据类型:") + data[getDataType()] + "\n" + tr("数据分组:") + (m_292->isChecked() ? tr("数据量") : tr("自定义")));
}

void DMSGraphicWizard::ShowPre()
{
    if (m_352 < 1)
        return;
    PageChange(m_352 - 1);
}

void DMSGraphicWizard::ShowNext()
{
    if (m_352 < m_356 - 1) {
        PageChange(m_352 + 1);
        return;
    }
    accept();
}

DMSGraphicWizard::DMSGraphicWizard(QWidget *parent, const char *name, bool ok, WFlags wFlags)
    : NMQDialog(parent, name, true, wFlags, true)
{
    clearWFlags(WStyle_ContextHelp);
    if (!name)
        setName("DMSGraphicWizard");
    setMaximumSize(QSize(gScreenWidth, gScreenHeight));
    m_216 = new QPushButton(this, "pushButton1");
    m_216->setEnabled(false);
    m_216->setGeometry(QRect(130, 170, 70, 25));
    m_220 = new QPushButton(this, "pushButton2");
    m_220->setGeometry(QRect(210, 170, 70, 25));
    m_224 = new QFrame(this, "line1");
    m_224->setGeometry(QRect(20, 150, 260, 20));
    m_224->setFrameShape(QFrame::HLine);
    m_224->setFrameShadow(QFrame::Sunken);
    m_224->setFrameShape(QFrame::HLine);
    m_228 = new QWidgetStack(this, "widgetStack1");
    m_228->setGeometry(QRect(20, 10, 260, 150));
    m_228->setFrameShape(QFrame::Box);
    m_232 = new QWidget(m_228, "page0");
    m_236 = new QButtonGroup(m_232, "buttonGroup1_2");
    m_236->setGeometry(QRect(5, 0, 250, 140));
    m_240 = new QButtonGroup(m_236, "buttonGroup6");
    m_240->setGeometry(QRect(20, 20, 90, 100));
    m_244 = new QRadioButton(m_240, "radioButton18");
    m_244->setGeometry(QRect(10, 40, 50, 21));
    m_248 = new QRadioButton(m_240, "radioButton17");
    m_248->setGeometry(QRect(10, 70, 50, 21));
    m_252 = new QRadioButton(m_240, "radioButton19");
    m_252->setGeometry(QRect(10, 10, 70, 21));
    m_252->setChecked(true);
    m_256 = new QLabel(m_236, "textLabel8");
    m_256->setGeometry(QRect(119, 35, 111, 101));
    m_296 = new QCheckBox(m_236, "checkBox10");
    m_296->setGeometry(QRect(119, 30, 111, 21));
    m_228->addWidget(m_232, 1);
    m_260 = new QWidget(m_228, "page1");
    m_264 = new QButtonGroup(m_260, "buttonGroup1_2_3");
    m_264->setGeometry(QRect(5, 0, 250, 140));
    m_268 = new DMSStatSpinBox(1, 100, 1, m_264, "spinBox1");
    m_268->setRange(1, 100);
    m_268->setGeometry(QRect(80, 80, 40, 21));
    m_268->setValue(3);
    m_272 = new QLabel(m_264, "textLabel5");
    m_272->setGeometry(QRect(20, 50, 36, 21));
    m_276 = new QLabel(m_264, "textLabel6");
    m_276->setGeometry(QRect(20, 80, 36, 21));
    m_280 = new QLabel(m_264, "textLabel4");
    m_280->setGeometry(QRect(20, 20, 50, 31));
    m_284 = new QLineEdit(m_264, "lineEdit1");
    m_284->setGeometry(QRect(80, 20, 60, 22));
    m_284->setMaxLength(6);
    m_288 = new QLineEdit(m_264, "lineEdit2");
    m_288->setGeometry(QRect(80, 50, 60, 22));
    m_288->setMaxLength(6);
    m_292 = new QCheckBox(m_264, "checkBox9");
    m_292->setGeometry(QRect(20, 110, 120, 21));
    m_228->addWidget(m_260, 2);
    m_300 = new QWidget(m_228, "page2");
    m_304 = new QButtonGroup(m_300, "buttonGroup1");
    m_304->setGeometry(QRect(5, 0, 250, 140));
    QPixmap pixmap;
    m_312 = new QLabel(m_304, "pixmapLabel3_2_2");
    m_312->setGeometry(QRect(180, 70, 50, 50));
    m_312->setFrameShape(QFrame::Box);
    m_312->setScaledContents(true);
    pixmap.convertFromImage(qembed_findImage_utility("gpie"));
    m_312->setPixmap(pixmap);
    m_316 = new QLabel(m_304, "pixmapLabel2_2_2");
    m_316->setGeometry(QRect(100, 80, 50, 50));
    m_316->setFrameShape(QFrame::Box);
    m_316->setScaledContents(true);
    pixmap.convertFromImage(qembed_findImage_utility("gline"));
    m_316->setPixmap(pixmap);
    m_320 = new QLabel(m_304, "pixmapLabel1_2_2");
    m_320->setGeometry(QRect(20, 70, 50, 50));
    m_320->setFrameShape(QFrame::Box);
    m_320->setScaledContents(true);
    pixmap.convertFromImage(qembed_findImage_utility("grect"));
    m_320->setPixmap(pixmap);
    m_324 = new QRadioButton(m_304, "radioButton4_2_2");
    m_324->setGeometry(QRect(15, 20, 70, 20));
    m_324->setAutoRepeat(true);
    m_324->setChecked(true);
    m_328 = new QRadioButton(m_304, "radioButton6_2_2");
    m_328->setGeometry(QRect(175, 20, 70, 21));
    m_328->setAutoRepeat(true);
    m_332 = new QRadioButton(m_304, "radioButton5_2_2");
    m_332->setGeometry(QRect(95, 40, 70, 20));
    m_332->setAutoRepeat(true);
    m_228->addWidget(m_300, 0);
    m_340 = new QWidget(m_228, "page");
    m_344 = new QButtonGroup(m_340, "buttonGroup1_2_2");
    m_344->setGeometry(QRect(5, 0, 250, 140));
    m_348 = new QLabel(m_344, "textLabel3");
    m_348->setGeometry(QRect(50, 20, 150, 90));
    m_228->addWidget(m_340, 3);
    languageChange();
    connect(m_220, SIGNAL(clicked()), this, SLOT(ShowNext()));
    connect(m_216, SIGNAL(clicked()), this, SLOT(ShowPre()));
    connect(m_292, SIGNAL(stateChanged ( int)), this, SLOT(AutoTeam(int)));
    m_284->setDefInputMethods(514, 2);
    m_288->setDefInputMethods(514, 2);
    m_356 = 4;
    m_352 = 0;
    PageChange(0);
}
