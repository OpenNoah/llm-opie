#include "ExerciseUIResult.h"

#include <VFaceIcon.h>
#include <VIcon2Button.h>
#include <qlabel.h>
#include <qpainter.h>
#include <qpixmap.h>
#include <qtimer.h>
#include <stdio.h>

#include "ExerciseControl.h"
#include "PLCommon.h"

// Escape: on, like a tap
class ExerciseUIResultEF : public QObject
{
public:
    ExerciseUIResultEF(QObject *parent) : QObject(parent) {}

protected:
    bool eventFilter(QObject *, QEvent *e)
    {
        if (e->type() == QEvent::KeyPress && ((QKeyEvent *)e)->key() == Qt::Key_Escape) {
            printf("key escape\n");
            if (parent()) {
                ((ExerciseUIResult *)parent())->control()->acceptResult();
                return TRUE;
            }
        }
        return FALSE;
    }
};

class ExerciseUIResultMouse : public QObject
{
public:
    ExerciseUIResultMouse(ExerciseUIResult *page) : QObject(page), m_page(page) { printf("ExerciseUIResultMouse init\n"); }
    ~ExerciseUIResultMouse() { printf("ExerciseUIResultMouse uninit\n"); }

protected:
    bool eventFilter(QObject *, QEvent *e)
    {
        if (e->type() == QEvent::MouseButtonPress) {
            m_page->control()->acceptResult();
            return TRUE;
        }
        return FALSE;
    }

private:
    ExerciseUIResult *m_page;
};

struct ExerciseUIResultPrivate
{
    ExerciseUIResultPrivate()
        : back(0), help(0), unused1(0), unused2(0), good(0), bad(0), rightFaces(0), wrongFaces(0), frame(0), finished(0),
          helped(0)
    {
    }
    VIcon2Button *back;
    VIcon2Button *help;
    void *unused1;
    void *unused2;
    VIcon2Button *good;
    VIcon2Button *bad;
    VIcon2Button *resume;
    VFaceIcon *rightFaces;
    VFaceIcon *wrongFaces;
    VFaceIcon *allFaces;
    QLabel *frame;
    QLabel *finished;
    QLabel *helped;
    QLabel *perfect;
    ExerciseUIResultMouse *mouse;
    ExerciseUIResultEF *filter;
    QTimer *timer;
};

ExerciseUIResult::ExerciseUIResult(ExerciseControl *control, bool &group)
    : NMFullscreenDialog(), m_control(control), d(0), m_groupTotal(1), m_group(group)
{
    setBackgroundColor(QColor(Qt::white));
    setBackgroundPixmap(QPixmap(PL_PIC "pl_winbg.png"));
    d = new ExerciseUIResultPrivate;
    d->filter = new ExerciseUIResultEF(this);
    installEventFilter(d->filter);
    d->mouse = new ExerciseUIResultMouse(this);
    d->back = new VIcon2Button(PL_PIC "pl_button_back.png", PL_PIC "pl_button_back_on.png", this);
    d->back->move(3, 6);
    d->help = new VIcon2Button(PL_PIC "pl_button_help.png", PL_PIC "pl_button_help_on.png", this);
    d->help->move(289, 6);
    d->good = new VIcon2Button(PL_PIC "pl_exercise_deco_goodx.png", PL_PIC "pl_exercise_deco_goodx.png", this);
    d->good->move(25, 174);
    d->bad = new VIcon2Button(PL_PIC "pl_exercise_deco_badx.png", PL_PIC "pl_exercise_deco_badx.png", this);
    d->bad->move(128, 174);
    d->resume = new VIcon2Button(PL_PIC "resume.png", PL_PIC "resumePress.png", this);
    d->resume->move(217, 165);
    d->frame = new QLabel(this);
    d->frame->setGeometry(20, 55, 281, 100);
    d->frame->setBackgroundPixmap(QPixmap(PL_PIC "pl_exercise_frame_groupstat.png"));
    d->frame->installEventFilter(d->mouse);
    d->allFaces = new VFaceIcon(PL_PIC "pl_exer_smile_big.png", PL_PIC "pl_exer_bigx.png", PL_PIC "pl_exer_num_big%1.png", d->frame);
    d->allFaces->setGeometry(47, 40, 133, 53);
    d->allFaces->hide();
    d->allFaces->installEventFilter(d->mouse);
    d->perfect = new QLabel(d->frame);
    d->perfect->setBackgroundPixmap(QPixmap(PL_PIC "pl_exercise_text_perfect.png"));
    d->perfect->setGeometry(190, 72, 69, 19);
    d->perfect->hide();
    d->perfect->installEventFilter(d->mouse);
    d->rightFaces = new VFaceIcon(PL_PIC "pl_exercise_deco_good_s.png", true, d->frame);
    d->rightFaces->setGeometry(100, 38, 173, 26);
    d->rightFaces->installEventFilter(d->mouse);
    d->wrongFaces = new VFaceIcon(PL_PIC "pl_exercise_deco_bad_s.png", false, d->frame);
    d->wrongFaces->setGeometry(100, 70, 173, 26);
    d->wrongFaces->installEventFilter(d->mouse);
    d->finished = new QLabel(d->frame);
    d->finished->setGeometry(24, 40, 70, 20);
    d->finished->setBackgroundColor(QColor(Qt::white));
    d->finished->installEventFilter(d->mouse);
    d->finished->setText("<font color=#000000>" + tr("完成练习:") + "</font>");
    d->finished->setTextFormat(Qt::RichText);
    d->helped = new QLabel(d->frame);
    d->helped->setGeometry(24, 70, 70, 20);
    d->helped->setBackgroundColor(QColor(Qt::white));
    // Vendor bug: finished once more instead of helped
    d->finished->installEventFilter(d->mouse);
    d->helped->setText("<font color=#000000>" + tr("使用帮助:") + "</font>");
    d->helped->setTextFormat(Qt::RichText);
    d->timer = new QTimer(this);
    connect(d->timer, SIGNAL(timeout()), this, SLOT(procTimer()));
    connect(d->back, SIGNAL(clicked()), this, SLOT(procBack()));
    connect(d->help, SIGNAL(clicked()), this, SLOT(openHelp()));
    connect(d->resume, SIGNAL(clicked()), this, SLOT(doResume()));
}

ExerciseUIResult::~ExerciseUIResult()
{
    d->timer->stop();
    StopMp3();
    if (d)
        delete d;
}

void ExerciseUIResult::updateView(List<ExerciseRecord> *records)
{
    Group *group = 0;
    m_right = 0;
    m_count = records->list->count();
    m_perfect = false;
    for (ExerciseRecord *r = records->list->first(); r; r = records->list->next()) {
        if (group == 0)
            group = r->getWord()->ownerDivision()->ownerGroup();
        if (r->getStatus() == 0)
            m_right++;
    }
    if (m_right == m_count)
        m_perfect = true;
    // Vendor bug: exercise is not deleted
    GroupExercise *exercise = group->getExerciseStat(gCurrentAccount);
    m_groupPassed = exercise->getPassedCount();
    m_groupTips = exercise->getTipsUsedCount();
    m_groupTotal = exercise->getTotalCount();
#ifndef __mips__
    delete exercise;
#endif
    if (m_group)
        d->resume->hide();
    if (m_perfect) {
        d->allFaces->setNum(m_count);
        d->allFaces->show();
        d->perfect->show();
        d->rightFaces->hide();
        d->wrongFaces->hide();
        d->finished->hide();
        d->helped->hide();
    } else {
        d->rightFaces->setNum(m_right);
        d->wrongFaces->setNum(m_count - m_right);
        d->allFaces->hide();
        d->perfect->hide();
        d->rightFaces->show();
        d->wrongFaces->show();
        d->finished->show();
        d->helped->show();
    }
    d->timer->start(800, TRUE);
}

void ExerciseUIResult::paintEvent(QPaintEvent *)
{
    QPainter p(this);
    int passed = m_groupPassed * 270 / m_groupTotal;
    int tips = m_groupTips * 270 / m_groupTotal;
    p.setPen(Qt::black);
    p.drawRect(24, 195, 272, 26);
    p.drawText(65, 192, QString("%1").arg(m_groupPassed));
    p.drawText(174, 192, QString("%1").arg(m_groupTips));
    p.fillRect(25, 196, passed, 24, QBrush(QColor(0, 255, 0)));
    p.fillRect(passed + 25, 196, tips, 24, QBrush(QColor(255, 0, 0)));
    p.fillRect(passed + tips + 25, 196, 270 - passed - tips, 24, QBrush(QColor(255, 255, 255)));
    p.drawText(25, 196, 270, 24, Qt::AlignRight, QString("Total: %1").arg(m_groupTotal));
    p.end();
}

void ExerciseUIResult::mousePressEvent(QMouseEvent *)
{
    StopMp3();
    m_control->acceptResult();
}

void ExerciseUIResult::procHelp()
{
}

void ExerciseUIResult::procTimer()
{
    playmp3(PL_SOUND "pl_sound_exResult.mp3");
}

void ExerciseUIResult::doResume()
{
    StopMp3();
    m_control->nextExercise();
}

void ExerciseUIResult::procBack()
{
    StopMp3();
    m_control->closeView();
}
