// YccTestMain (see ycctestmain.h).

#include "ycctestmain.h"
#include <qcombobox.h>
#include <qlineedit.h>
#include <qpainter.h>
#include <qtimer.h>
#include "yccpublic.h"
#include "yccfileread.h"
#include "yccbutton.h"
#include "yccanswerending.h"
#include "ycctestfilebrowse.h"

#ifndef __mips__
bool timeAsked;                     // that the time is over: once, in the window that is open
#endif
int costTime;                       // minutes since the start of the mock exam
QTimer constTime;                   // one minute

YccTestMain::YccTestMain(unsigned int offset, QWidget *parent, QString title, bool modal, WFlags f, bool hasTaskBar)
    : NMQDialog(parent, title, modal, f, hasTaskBar)
{
    QPixmap back, normal, pressed;
    m_started = FALSE;
    setCaption(title);
    YCC_LOAD(back, "bg_test.png");
    setBackgroundPixmap(back);
    m_nianJi = new QComboBox(this);
    m_nianJi->setGeometry(140, 60, 120, 20);
    connect(m_nianJi, SIGNAL(activated (int)), this, SLOT(selecteNianJi(int)));
    m_taoTi = new QComboBox(this);
    m_taoTi->setGeometry(140, 87, 120, 20);
    connect(m_taoTi, SIGNAL(activated (int)), this, SLOT(selecteTaoTi(int)));
    m_time = new QLineEdit(this);
    m_time->setGeometry(140, 114, 120, 20);
    m_time->setReadOnly(TRUE);
    YCC_LOAD(normal, "button1_nor.png");
    YCC_LOAD(pressed, "button1_clk.png");
    m_start = new yccButton(normal, pressed, "开始", this);
    m_start->setGeometry(100, 141, normal.width(), normal.height());
    connect(m_start, SIGNAL(pressed ()), this, SLOT(startButPressed()));
    m_exit = new yccButton(normal, pressed, "退出", this);
    m_exit->setGeometry(200, 141, normal.width(), normal.height());
    connect(m_exit, SIGNAL(pressed ()), this, SLOT(close()));
    if (!yccFR.createDirData(offset))
        return;
    initListView();
    connect(&constTime, SIGNAL(timeout()), this, SLOT(timeOutSlots()));
    showMaximized();
}

YccTestMain::~YccTestMain()
{
    if (constTime.isActive())
        constTime.stop();
}

void YccTestMain::initListView()
{
    for (unsigned int i = 0; i < tdd.num; i++)
        m_nianJi->insertItem(YCC_GBK(tdd.name[i]));
    selecteNianJi(0);
}

void YccTestMain::selecteNianJi(int index)
{
    tId.dirIndex = index;
    if (!yccFR.createTestTaoTi())
        return;
    m_taoTi->clear();
    for (unsigned int i = 0; i < tId.taoTiNum; i++)
        m_taoTi->insertItem(YCC_GBK(tId.taoTi[i]));
    selecteTaoTi(0);
}

void YccTestMain::selecteTaoTi(int index)
{
    tId.taoTiIndex = index;
    m_time->setText(YCC_GBK(QString::number(40) + "分钟"));
}

void YccTestMain::paintEvent(QPaintEvent *e)
{
    QPainter p(this);
    p.setPen(colorGroup().foreground());
    int h = p.fontMetrics().height();
#ifdef NOAH_HOST_PORT
    // beside the boxes, wherever they are
    QWidget *box[] = { m_nianJi, m_taoTi, m_time };
    const char *text[] = { "年级选择:", "试卷选择:", "考试时间:" };
    for (int i = 0; i < 3; i++)
        p.drawText(box[i]->x() - 80, box[i]->y() + h, YCC_GBK(text[i]));
#else
    p.drawText(60, h + 60, YCC_GBK("年级选择:"));
    p.drawText(60, h + 87, YCC_GBK("试卷选择:"));
    p.drawText(60, h + 114, YCC_GBK("考试时间:"));
#endif
    QWidget::paintEvent(e);
}

void YccTestMain::keyPressEvent(QKeyEvent *e)
{
    switch (e->key()) {
    case Key_Enter:
        startButPressed();
        break;
    default:
        QDialog::keyPressEvent(e);
        break;
    }
}

// Finds the entry of the chosen paper in the package.
void YccTestMain::startButPressed()
{
    if (fseek(fpr, mIndex.dir[defaultType] + mIndex.dirList[defaultType] + tdd.offset[tId.dirIndex], SEEK_SET))
        return;
    if (fseek(fpr, 7, SEEK_CUR))
        return;
    if (fseek(fpr, tId.taoTiNum * 4 + 1 + tId.taoTiIndex * 5, SEEK_CUR))
        return;
    if (fread(&tId.index, 1, 4, fpr) != 4)
        return;
    if (!yccFR.createTestIndex())
        return;
    m_started = TRUE;
    testStart();
}

void YccTestMain::testStart()
{
    costTime = 0;
#ifndef __mips__
    timeAsked = FALSE;
#endif
    YccTestFileBrowse form(this, QString::null, FALSE, WType_TopLevel, FALSE);
    form.setName("testFileBrowse");
    connect(this, SIGNAL(timeOutSignals ()), &form, SLOT(refurbishTitle()));
    constTime.start(60000);
    form.exec(FALSE);
    if (constTime.isActive())
        constTime.stop();
    if (form.getReturn()) {
        YccAnswerEnding ending(this, QString::null, FALSE, WType_TopLevel, FALSE);
        ending.setName("answerEnding");
        ending.exec(FALSE);
    }
}

void YccTestMain::timeOutSlots()
{
    costTime++;
    emit timeOutSignals();
}
