// COptionWindow: all that is known about a question, with its films (libqview.so).
#include "coptionwindow.h"

#include <string.h>

#include <qaccel.h>
#include <qheader.h>
#include <qlayout.h>
#include <qtable.h>
#include <qtooltip.h>

#include "../libprecise/readzip.h"
#include "crubricwindow.h"
#include "ctable.h"
#include "qview.h"

COptionWindow::COptionWindow(CRubric *r, QWidget *parent, const char *name)
    : VMQDialog(parent, name)
{
    clearWFlags(WStyle_Minimize);
    QFont f(font());
    f.setPointSize(12);
    setFont(f);
    rubric = r;
    initUI();
    QAccel *accel = new QAccel(this);
    accel->connectItem(accel->insertItem(Key_Escape), this, SLOT(close()));
}

void COptionWindow::initUI()
{
    setCaption(tr("试题信息(编号%1)").arg(rubric->id));
    QFrame *frame = new QFrame(this);
    QVBoxLayout *top = new QVBoxLayout(this);
    top->addWidget(frame);
    QVBoxLayout *layout = new QVBoxLayout(frame, 7);
    layout->setSpacing(-1);
    layout->setMargin(3);

    QHBoxLayout *line1 = new QHBoxLayout(layout);
    line1->setSpacing(-1);
    QLabel *label1 = new QLabel(tr("科目"), frame);
    line1->addWidget(label1);
    label1->setFixedWidth(60);
    label1->setFixedHeight(18);
    label1->setFrameStyle(QFrame::Panel | QFrame::Sunken);
    lbSubject = new QLabel(rubric->subject, frame);
    line1->addWidget(lbSubject);
    lbSubject->setFixedHeight(18);
    lbSubject->setFrameStyle(QFrame::Panel | QFrame::Sunken);
    lbSubject->setAlignment(AlignCenter);
    lbSubject->setBackgroundColor(colorGroup().background());
    QLabel *label2 = new QLabel(tr("题型"), frame);
    line1->addWidget(label2);
    label2->setFixedWidth(80);
    label2->setFixedHeight(18);
    label2->setFrameStyle(QFrame::Panel | QFrame::Sunken);
    lbType = new QLabel(rubric->type, frame);
    line1->addWidget(lbType);
    lbType->setFixedHeight(18);
    lbType->setFrameStyle(QFrame::Panel | QFrame::Sunken);
    lbType->setBackgroundColor(colorGroup().background());
    lbType->setAlignment(AlignCenter);

    QHBoxLayout *line2 = new QHBoxLayout(layout);
    QLabel *label3 = new QLabel(tr("年级"), frame);
    line2->addWidget(label3);
    label3->setFixedHeight(18);
    label3->setFixedWidth(60);
    label3->setFrameStyle(QFrame::Panel | QFrame::Sunken);
    lbGrade = new QLabel(rubric->grade, frame);
    line2->addWidget(lbGrade);
    lbGrade->setFixedHeight(18);
    lbGrade->setFrameStyle(QFrame::Panel | QFrame::Sunken);
    lbGrade->setAlignment(AlignCenter);
    lbGrade->setBackgroundColor(colorGroup().background());
    QLabel *label4 = new QLabel(tr("学期"), frame);
    line2->addWidget(label4);
    label4->setFixedHeight(18);
    label4->setFixedWidth(80);
    label4->setFrameStyle(QFrame::Panel | QFrame::Sunken);
    lbTerm = new QLabel(rubric->term, frame);
    line2->addWidget(lbTerm);
    lbTerm->setFixedHeight(18);
    lbTerm->setFrameStyle(QFrame::Panel | QFrame::Sunken);
    lbTerm->setAlignment(AlignCenter);
    lbTerm->setBackgroundColor(colorGroup().background());

    QHBoxLayout *line3 = new QHBoxLayout(layout);
    QLabel *label5 = new QLabel(tr("难度"), frame);
    line3->addWidget(label5);
    label5->setFixedHeight(18);
    label5->setFixedWidth(60);
    label5->setFrameStyle(QFrame::Panel | QFrame::Sunken);
    lbDifficulty = new QLabel(rubric->difficulty, frame);
    line3->addWidget(lbDifficulty);
    lbDifficulty->setFixedHeight(18);
    lbDifficulty->setFrameStyle(QFrame::Panel | QFrame::Sunken);
    lbDifficulty->setAlignment(AlignCenter);
    lbDifficulty->setBackgroundColor(colorGroup().background());
    QLabel *label6 = new QLabel(tr("参考答题时间"), frame);
    line3->addWidget(label6);
    label6->setFixedHeight(18);
    label6->setFixedWidth(80);
    label6->setFrameStyle(QFrame::Panel | QFrame::Sunken);
    lbTime = new QLabel(second2full(rubric->time.toInt()), frame);
    line3->addWidget(lbTime);
    lbTime->setFixedHeight(18);
    lbTime->setFrameStyle(QFrame::Panel | QFrame::Sunken);
    lbTime->setAlignment(AlignCenter);
    lbTime->setBackgroundColor(colorGroup().background());

    QHBoxLayout *line4 = new QHBoxLayout(layout);
    QLabel *label7 = new QLabel(tr("重要性"), frame);
    line4->addWidget(label7);
    label7->setFixedHeight(18);
    label7->setFixedWidth(60);
    label7->setFrameStyle(QFrame::Panel | QFrame::Sunken);
    lbImportance = new QLabel(rubric->importance, frame);
    line4->addWidget(lbImportance);
    lbImportance->setFixedHeight(18);
    lbImportance->setFrameStyle(QFrame::Panel | QFrame::Sunken);
    lbImportance->setAlignment(AlignCenter);
    lbImportance->setBackgroundColor(colorGroup().background());
    QLabel *label8 = new QLabel(tr("参考分数"), frame);
    line4->addWidget(label8);
    label8->setFixedHeight(18);
    label8->setFixedWidth(80);
    label8->setFrameStyle(QFrame::Panel | QFrame::Sunken);
    lbScore = new QLabel(rubric->score, frame);
    line4->addWidget(lbScore);
    lbScore->setFixedHeight(18);
    lbScore->setFrameStyle(QFrame::Panel | QFrame::Sunken);
    lbScore->setAlignment(AlignCenter);
    lbScore->setBackgroundColor(colorGroup().background());

    QHBoxLayout *line5 = new QHBoxLayout(layout);
    QLabel *label9 = new QLabel(tr("认知分类"), frame);
    line5->addWidget(label9);
    label9->setFixedHeight(18);
    label9->setFixedWidth(60);
    label9->setFrameStyle(QFrame::Panel | QFrame::Sunken);
    QString bloom = parseBloom(rubric->bloom.latin1());
    lbBloom = new QLabel(bloom, frame);
    line5->addWidget(lbBloom);
    lbBloom->setFixedHeight(18);
    lbBloom->setFrameStyle(QFrame::Panel | QFrame::Sunken);
    lbBloom->setAlignment(AlignCenter);
    lbBloom->setBackgroundColor(colorGroup().background());

    QHBoxLayout *line6 = new QHBoxLayout(layout);
    QLabel *label10 = new QLabel(tr("解题方法"), frame);
    line6->addWidget(label10);
    label10->setFixedHeight(18);
    label10->setFixedWidth(60);
    label10->setFrameStyle(QFrame::Panel | QFrame::Sunken);
    QString strategies;
    for (QStringList::Iterator it = rubric->strategies.begin(); it != rubric->strategies.end(); ++it) {
        if (*it != "\n") {
            if (strategies.length() > 0)
                strategies = strategies + tr("、") + *it;
            else
                strategies = strategies + *it;
        }
    }
    lbStrategies = new QLabel(strategies, frame);
    line6->addWidget(lbStrategies);
    lbStrategies->setFixedHeight(18);
    lbStrategies->setFrameStyle(QFrame::Panel | QFrame::Sunken);
    lbStrategies->setAlignment(AlignCenter);
    lbStrategies->setBackgroundColor(colorGroup().background());

    QHBoxLayout *line7 = new QHBoxLayout(layout);
    QLabel *label11 = new QLabel(tr("包含的\n知识点"), frame);
    label11->setFixedWidth(60);
    line7->addWidget(label11);
    label11->setFrameStyle(QFrame::Panel | QFrame::Sunken);
    table = new CTable(KNOWLEDGE_POINTS, 3, frame);
    table->setHScrollBarMode(QScrollView::AlwaysOff);
    table->setVScrollBarMode(QScrollView::AlwaysOff);
    line7->addWidget(table);
    table->setReadOnly(true);
    table->setFixedHeight(106);
    table->verticalHeader()->hide();
    table->setLeftMargin(0);
    table->setColumnWidth(0, 50);
    table->setColumnWidth(1, 150);
    table->setColumnWidth(2, 50);
    table->horizontalHeader()->setLabel(0, tr(" 编号"));
    table->horizontalHeader()->setResizeEnabled(false, 0);
    table->horizontalHeader()->setLabel(1, tr("          名称"));
    table->horizontalHeader()->setResizeEnabled(false, 1);
    table->horizontalHeader()->setLabel(2, tr(" 学习"));
    table->horizontalHeader()->setResizeEnabled(false, 2);
    for (int i = 0; i < KNOWLEDGE_POINTS; i++) {
        table->setRowHeight(i, 17);
        if (rubric->points[i].kpid != QString::null) {
            table->setText(i, 0, rubric->points[i].kpid);
            table->setText(i, 1, rubric->points[i].name);
            if (!(rubric->points[i].film.stripWhiteSpace() == "") && !(rubric->points[i].film.stripWhiteSpace() == QString::null)) {
                if (gs_loadZip(rubric->file.latin1())) {
                    int offset, size;
                    if (gs_zipFileList->search_file(rubric->points[i].film.stripWhiteSpace().latin1(), &offset, &size) == 0) {
                        CStudyButton *b = new CStudyButton(rubric->points[i].film, tr("播放"), table);
                        connect(b, SIGNAL(signal_study(QString &)), this, SLOT(slot_play(QString &)));
                        table->setCellWidget(i, 2, b);
                    }
                }
            }
        }
    }
    QToolTipGroup *group = new QToolTipGroup(this);
    tip = new TableToolTip(table, group);
    connect(table, SIGNAL(currentChanged ( int, int )), this, SLOT(procShowCellTip(int, int)));
    connect(table, SIGNAL(clicked(int,int,int, const QPoint &)), this, SLOT(procShowCellTip(int,int,int, const QPoint &)));
    connect(table, SIGNAL(pressed(int,int,int, const QPoint &)), this, SLOT(procShowCellTip(int,int,int, const QPoint &)));
    layout->addStretch(1);
}

CStudyButton::CStudyButton(const QString &f, const QString &text, QWidget *parent, const char *name)
    : VMQSkinButton(text, parent, QString(QV_ICONPATH) + "PLAY_NOR.png", QString(QV_ICONPATH) + "PLAY_CLK.png", QString(QV_ICONPATH) + "PLAY_GRY.png")
{
    film = f;
    connect(this, SIGNAL(clicked()), this, SLOT(slot_study()));
}

void COptionWindow::slot_return()
{
    close();
}

// "1,7": the names of the numbers, at most four
QString COptionWindow::parseBloom(const char *text)
{
    if (!text)
        return QString::null;
    int n = strlen(text);
    QString names;
    QString number;
    int count = 0;
    for (int i = 0; i < n && count != 4; i++) {
        if (text[i] >= '0' && text[i] <= '9') {
            number = number + text[i];
        } else {
            count++;
            if (number != "" && number != QString::null) {
                if (names.length() > 0)
                    names = names + tr("、") + tr(getBloomName24(number.toInt()).latin1());
                else
                    names = tr(getBloomName24(number.toInt()).latin1());
                number = "";
            }
        }
    }
    if (number != "" && number != QString::null && count < 4) {
        if (names.length() > 0)
            names = names + tr("、") + tr(getBloomName24(number.toInt()).latin1());
        else
            names = tr(getBloomName24(number.toInt()).latin1());
    }
    return names;
}

// Hours, minutes and seconds in words
QString COptionWindow::second2full(int seconds)
{
    QString sec = QString::null;
    QString min = QString::null;
    QString hour = QString::null;
    int s = seconds % 60;
    int m = seconds / 60;
    if (s != 0)
        sec = tr("%1秒").arg(s);
    if (m != 0) {
        int n = m % 60;
        int h = m / 60;
        if (n != 0) {
            if (sec != QString::null)
                min = tr("%1分").arg(n);
            else
                min = tr("%1分钟").arg(n);
        }
        // RE: vendor: divides once too often, so less than 60 hours are shown as "0小时"
        if (h != 0)
#ifdef __mips__
            hour = tr("%1小时").arg(h / 60);
#else
            hour = tr("%1小时").arg(h);
#endif
    }
    return hour + min + sec;
}

void COptionWindow::slot_play(QString &name)
{
    CRubricWindow::openFileInZip(rubric->file, name, tr("知识点学习"), this);
}

COptionWindow::~COptionWindow()
{
    delete tip;
    tip = NULL;
}

void COptionWindow::paintEvent(QPaintEvent *e)
{
    QWidget::paintEvent(e);
}

void COptionWindow::procShowCellTip(int row, int col, int button, const QPoint &pos)
{
    tip->showTip(row, col);
}

void CStudyButton::slot_study()
{
    emit signal_study(film);
}

CStudyLabel::CStudyLabel(const QString &f, const QString &text, QWidget *parent, const char *name)
    : QLabel(text, parent, name), film(f)
{
    connect(this, SIGNAL(clicked()), this, SLOT(slot_study()));
}

void CStudyLabel::slot_study()
{
    emit signal_study(film);
}

void COptionWindow::procShowCellTip(int row, int col)
{
}

inline QString getBloomName24(int code)
{
    switch (code) {
    case 0:
        return "记忆~事实";
    case 1:
        return "理解~事实";
    case 2:
        return "应用~事实";
    case 3:
        return "分析~事实";
    case 4:
        return "评价~事实";
    case 5:
        return "创新~事实";
    case 6:
        return "记忆~概念";
    case 7:
        return "理解~概念";
    case 8:
        return "应用~概念";
    case 9:
        return "分析~概念";
    case 10:
        return "评价~概念";
    case 11:
        return "创新~概念";
    case 12:
        return "记忆~程序";
    case 13:
        return "理解~程序";
    case 14:
        return "应用~程序";
    case 15:
        return "分析~程序";
    case 16:
        return "评价~程序";
    case 17:
        return "创新~程序";
    case 18:
        return "记忆~元认知";
    case 19:
        return "理解~元认知";
    case 20:
        return "应用~元认知";
    case 21:
        return "分析~元认知";
    case 22:
        return "评价~元认知";
    case 23:
        return "创新~元认知";
    default:
        return QString::null;
    }
}
