// Dialog that plays the animations: which objects move, how fast, forwards or backwards.

#include <iostream>     // vendor: not used
#include "dmsnames.h"
#include "dmscolortable.h"

#include <semaphore.h>
#include <stdio.h>

#include <qapplication.h>
#include <qcombobox.h>
#include <qfile.h>
#include <qimage.h>
#include <qlabel.h>
#include <qlayout.h>
#include <qpen.h>
#include <qpixmap.h>
#include <qpushbutton.h>
#include <qtextcodec.h>
#include <qtimer.h>

#include "dmsbaseattribute.h"
#include "dmscanvas.h"
#include "dmscartoondlg.h"
#include "dmscirclegugan.h"
#include "dmsexpressiontext.h"
#include "dmsformulaimage.h"
#include "dmsgeometry.h"
#include "dmsglobals.h"
#include "dmsobjectlist.h"
#include "dmsonpoint.h"
#include "dmspointlink.h"
#include "dmsconstrainpoint.h"
#include "mylabel.h"
#include "qpeapplication.h"
#include "dmshostinit.h"

bool bCartoonUpdate;

// the intervals of the timer. vendor quirk: no value for the entry 延迟T, setTimeClicked takes the number behind the table (part of a colour)
#ifdef __mips__
static const int s_intervals[3] = { 50, 200, 300 };
#else
static const int s_intervals[4] = { 50, 200, 300, 255 };
#endif
static int s_interval = s_intervals[0];
static uint s_ticks;
static int s_colorIndex;

static QImage qembed_findImage_utility(const QString &name);

DMSCartoonDlg::DMSCartoonDlg(QWidget *parent, const char *name)
    : QWidget(parent, name, 17)
{
    m_212 = 0;
    m_216 = 0;
    m_204 = 0;
    setFont(QFont("times", 12, 50));
    move(0, 0);
    bool ok = isApp;
    clearWFlags(WStyle_Title);
    if (ok)
        qApp->installEventFilter(this);
    m_220 = new QTimer(this);
    connect(m_220, SIGNAL(timeout()), this, SLOT(dispMoving()));
    initUI();
    m_224 = true;
    m_208 = false;
    m_172.setAutoDelete(false);
    sem_init(&m_228, 0, 1);
    m_272 = false;
}

void DMSCartoonDlg::initUI()
{
    m_268 = new QHBoxLayout(this);
    QPixmap pixmap;
    pixmap.convertFromImage(qembed_findImage_utility("Animation"));
    m_252 = new MyLabel(this);
    m_252->setPixmap(pixmap);
    m_252->setBackgroundColor(Qt::cyan);
    m_252->setFrameShape(QFrame::StyledPanel);
    m_268->addWidget(m_252);
    m_252->move(0, 0);
    m_268->addSpacing(3);
    pixmap.convertFromImage(qembed_findImage_utility("MoveDirect"));
    m_248 = new QPushButton(this);
    m_248->setPixmap(pixmap);
    m_248->setFixedWidth(30);
    m_268->addWidget(m_248);
    connect(m_248, SIGNAL(clicked()), this, SLOT(directClicked()));
    m_268->addSpacing(1);
    pixmap.convertFromImage(qembed_findImage_utility("MovePlay"));
    m_244 = new QPushButton(this);
    m_244->setPixmap(pixmap);
    m_244->setFixedSize(m_244->sizeHint());
    m_268->addWidget(m_244);
    connect(m_244, SIGNAL(clicked()), this, SLOT(clickedPlayButton()));
    m_268->addSpacing(3);
    m_256 = new QLabel(tr("物体"), this);
    m_256->setFixedSize(m_256->sizeHint());
    m_268->addWidget(m_256);
    m_156 = new QComboBox(false, this);
    m_156->setFixedWidth(40);
    m_156->setFixedHeight(m_156->sizeHint().height());
    m_268->addWidget(m_156);
    connect(m_156, SIGNAL(activated ( int )), this, SLOT(objectComboBoxAct( int )));
    m_268->addStretch(1);
    m_260 = new QLabel(tr("步长"), this);
    m_260->setFixedSize(m_260->sizeHint());
    m_268->addWidget(m_260);
    m_164 = new QComboBox(false, this);
    m_164->setFixedWidth(50);
    m_164->setFixedHeight(m_164->sizeHint().height());
    connect(m_164, SIGNAL(activated ( int)), this, SLOT(SpaceActivated ( int )));
    m_268->addWidget(m_164);
    m_268->addStretch(1);
    m_264 = new QLabel(tr("速度"), this);
    m_264->setFixedSize(m_264->sizeHint());
    m_268->addWidget(m_264);
    m_168 = new QComboBox(false, this);
    initSpeedCombox();
    m_168->setFixedWidth(40);
    m_168->setFixedHeight(m_168->sizeHint().height());
    m_168->setCurrentItem(0);
    connect(m_168, SIGNAL(activated ( int)), this, SLOT(SpeedActivated ( int )));
    m_268->addWidget(m_168);
    m_268->addStretch(1);
    pixmap.convertFromImage(qembed_findImage_utility("MoveClose"));
    m_160 = new QPushButton(this);
    m_160->setPixmap(pixmap);
    connect(m_160, SIGNAL(clicked()), this, SLOT(ClickedExitBt( )));
    m_268->addWidget(m_160);
    setFixedHeight(sizeHint().height());
    setFixedWidth(gScreenWidth);
}

void DMSCartoonDlg::stopMoveObject(DMSBaseAttribute *attr)
{
    m_204 = attr;
    stopClicked();
}

bool DMSCartoonDlg::eventFilter(QObject *obj, QEvent *e)
{
    if (e->type() == QEvent::KeyPress) {
        if (isApp) {
            ushort key = ((QKeyEvent *)e)->key();
            switch (key) {
            case Qt::Key_Left:
                PauseAll();
                return true;
            case Qt::Key_Up:
                stopClicked();
                return true;
            case Qt::Key_Down:
                directClicked();
                return true;
            case Qt::Key_Right:
                PlayAll();
                return true;
            }
        }
    }
    return QObject::eventFilter(obj, e);
}

void DMSCartoonDlg::stopClicked()
{
    if (!m_204)
        return;
    pressStopStatus();
    QListIterator<DMSBaseAttribute> it(m_172);
    for (DMSBaseAttribute *attr = it.toFirst(); attr; attr = ++it) {
        if (attr == m_204) {
            m_172.remove(attr);
            break;
        }
    }
    int index = -1;
    int count = m_156->count();
    for (int i = 0; i < count; i++) {
        if (QString(m_204->m_124) == m_156->text(i)) {
            m_156->removeItem(i);
            index = i;
            break;
        }
    }
    count = m_156->count();
    if (count > 1) {
        if (index > count - 1)
            return;
        if (index == count)
            index--;
        m_156->setCurrentItem(index);
        dispCurrMovable(index);
    } else {
        m_164->clear();
        m_168->clear();
        m_156->clear();
        m_204 = 0;
        m_220->stop();
        m_224 = true;
    }
}

void DMSCartoonDlg::addMovingObject(DMSBaseAttribute *object)
{
    int index = 0;
    QListIterator<DMSBaseAttribute> it(m_172);
    DMSBaseAttribute *attr;
    for (attr = it.toFirst(); attr; attr = ++it) {
        if (attr == object)
            break;
        index++;
    }
    if (!attr) {
        m_172.append(object);
        ReinitObjectComboBox();
        if (!m_220->isActive() && m_224) {
            m_220->start(s_interval, true);
            m_224 = false;
        }
        object->m_176 = 0;
        dispCurrMovable(index);
        m_156->setCurrentItem(index);
    } else {
        object->m_176 = 0;
        dispCurrMovable(index);
        m_156->setCurrentItem(index);
    }
}

bool DMSCartoonDlg::load(QDataStream &s)
{
    int version;
    m_208 = true;
    s >> version;
    bool ok;
    if (version < 1) {
        ok = false;
    } else {
        int count = 0;
        s >> count;
        int id = 0;
        for (int i = 0; i < count; i++) {
            s >> id;
            DMSBaseAttribute *attr = m_pDMSObjectList->find(id);
            if (!attr) {
                qWarning("load DMSCartoonDlg Point!!!%d", count);
                return false;
            }
            m_172.append(attr);
        }
        ReinitObjectComboBox();
        if (m_172.count() != 0 && !m_220->isActive() && m_224) {
            m_224 = false;
            m_220->start(4000, true);
        }
        if (m_156->currentItem() >= 0) {
            dispCurrMovable(m_156->currentItem());
            RefurbishPlayBt();
        }
        ok = true;
    }
    if (version > 1) {
        int magic = 0;
        s >> magic;
        if (magic != 0x55aa55aa)
            return false;
    }
    return ok;
}

void DMSCartoonDlg::changeCurrentDisplay()
{
    int n = m_156->currentItem();
    if (n < 0)
        return;
    dispCurrMovable(n);
}

void DMSCartoonDlg::objectComboBoxAct(int index)
{
    if (m_272) {
        if (index < (int)m_172.count()) {
            m_272 = false;
            dispCurrMovable(index);
        } else {
            m_164->clear();
            m_168->clear();
            m_204 = 0;
        }
    } else {
        if (index < (int)m_172.count()) {
            dispCurrMovable(index);
        } else {
            m_272 = true;
            m_164->clear();
            m_168->clear();
            m_204 = 0;
        }
    }
}

void DMSCartoonDlg::dispCurrMovable(int index)
{
    DMSBaseAttribute *attr = m_172.at(index);
    if (!attr)
        return;
    if (attr == m_204 && attr->getThisPointer()->rtti() != 770 && attr->getRTTI() != 3220)
        return;
    m_204 = attr;
    initStepCombox();
    initSpeedCombox();
    int rtti = m_204->getThisPointer()->rtti();
    if (rtti == 770) {
    } else if (rtti == 773 || rtti == 3220) {
        int step = m_204->m_48;
        int speed = m_204->m_152;
        m_164->setEnabled(true);
        m_164->setCurrentItem(step - 1);
        m_168->setCurrentItem(getSpeedIndex(speed));
        if (m_204->m_292 == 2)
            m_168->setCurrentItem(3);
    }
    RefurbishPlayBt();
}

void DMSCartoonDlg::initStepCombox()
{
    m_164->clear();
    if (!m_204)
        return;
    if (m_204->getThisPointer()->rtti() == 770) {
        QCanvasItem *item = ((DMSConstrainPoint *)m_204)->m_492;
        int rtti = item->rtti();
        if (rtti == 1395 || rtti == 1396) {
            double step;
            if (rtti == 1395)
                step = ArcToAngle(((DMSCircleGugan *)((DMSConstrainPoint *)m_204)->m_492)->m_504);
            else
                step = ((DMSIntervalStepGugan *)((DMSConstrainPoint *)m_204)->m_492)->m_528;
            m_164->insertItem(QString::number(step, 'g', 2));
            m_164->setCurrentItem(m_164->count() - 1);
            m_164->setEnabled(false);
        }
    } else if (m_204->getThisPointer()->rtti() == 773) {
        int n = dmsInt(((DMSONPoint *)m_204)->getObjectMaxLenght());
        if (n > 15)
            n = 15;
        for (int i = 1; i <= n; i++)
            m_164->insertItem(QString::number(i));
    } else if (m_204->getThisPointer()->rtti() == 3220) {
        int n = dmsInt(((DMSPointLink *)m_204)->getObjectMaxLenght());
        if (n > 15)
            n = 15;
        for (int i = 1; i <= n; i++)
            m_164->insertItem(QString::number(i));
    }
}

void DMSCartoonDlg::ReinitObjectComboBox()
{
    int n = m_156->currentItem();
    m_156->clear();
    QListIterator<DMSBaseAttribute> listIterator(m_172);
    for (DMSBaseAttribute *attr = listIterator.toFirst(); attr; attr = ++listIterator)
        m_156->insertItem(QTextCodec::codecForName("GBK")->toUnicode(QString(attr->m_124).latin1()));
    if (n < m_156->count())
        m_156->setCurrentItem(n);
    m_156->insertItem(tr("全选"));
}

void DMSCartoonDlg::clickedPlayButton()
{
    if (!m_272) {
        if (m_204) {
            if (m_204->m_176 == 0)
                pauseClicked();
            else
                playClicked();
            RefurbishPlayBt();
        }
    } else {
        QListIterator<DMSBaseAttribute> it(m_172);
        bool playing = false;
        for (DMSBaseAttribute *attr = it.toFirst(); attr && !playing; attr = ++it) {
            if (attr->m_292 != 1)
                continue;
            if (attr->m_176 == 0)
                playing = true;
            break;
        }
        if (!playing)
            PlayAll();
        else
            PauseAll();
        RefurbishPlayBt();
    }
}

void DMSCartoonDlg::PauseAll()
{
    QListIterator<DMSBaseAttribute> listIterator(m_172);
    for (DMSBaseAttribute *attr = listIterator.toFirst(); attr; attr = ++listIterator)
        attr->m_176 = 1;
    RefurbishPlayBt();
}

void DMSCartoonDlg::ResumeAll()
{
    PlayAll();
}

void DMSCartoonDlg::PlayAll()
{
    QListIterator<DMSBaseAttribute> it(m_172);
    for (DMSBaseAttribute *attr = it.toFirst(); attr; attr = ++it)
        attr->m_176 = 0;
    if (m_172.count() != 0 && !m_220->isActive() && m_224) {
        m_220->start(s_interval, true);
        m_224 = false;
    }
    RefurbishPlayBt();
}

static QImage qembed_findImage_utility(const QString &name)
{
    if (!QFile::exists(QPEApplication::qpeDir().append("pics/np1000/dms/") + name + ".png"))
        printf("no file'image name =%s\n", name.latin1());
    return QImage(QPEApplication::qpeDir().append("pics/np1000/dms/") + name + ".png");
}

void DMSCartoonDlg::RefurbishPlayBt()
{
    if (!m_272) {
        if (m_204) {
            QPixmap pixmap;
            if (!m_224 && m_204->m_176 == 0)
                pixmap.convertFromImage(qembed_findImage_utility("MovePause"));
            else
                pixmap.convertFromImage(qembed_findImage_utility("MovePlay"));
            m_244->setPixmap(pixmap);
        }
    } else {
        QListIterator<DMSBaseAttribute> it(m_172);
        DMSBaseAttribute *found = 0;
        for (DMSBaseAttribute *attr = it.toFirst(); attr && !found; attr = ++it) {
            if (attr->m_292 != 1)
                continue;
            found = attr;
            break;
        }
        QPixmap pixmap2;
        if (found) {
            if (found->m_176 == 0)
                pixmap2.convertFromImage(qembed_findImage_utility("MovePause"));
            else
                pixmap2.convertFromImage(qembed_findImage_utility("MovePlay"));
            m_244->setPixmap(pixmap2);
        }
    }
}

void DMSCartoonDlg::initSpeedCombox()
{
    m_168->clear();
    if (m_204) {
        m_168->insertItem(tr("快"));
        m_168->insertItem(tr("中"));
        m_168->insertItem(tr("慢"));
        if (m_172.count() == 2)
            m_168->insertItem(tr("延迟T"));
    }
}

DMSCartoonDlg::~DMSCartoonDlg()
{
    if (isApp)
        qApp->removeEventFilter(this);
    m_220->stop();
    m_224 = true;
    sem_wait((sem_t *)&m_228);
    if (m_220) {
        delete m_220;
        m_220 = 0;
    }
    m_172.clear();
    if (m_156) {
        delete m_156;
        m_156 = 0;
    }
    if (m_160) {
        delete m_160;
        m_160 = 0;
    }
    if (m_164) {
        delete m_164;
        m_164 = 0;
    }
    if (m_168) {
        delete m_168;
        m_168 = 0;
    }
    if (m_244) {
        delete m_244;
        m_244 = 0;
    }
    if (m_248) {
        delete m_248;
        m_248 = 0;
    }
    if (m_252) {
        delete m_252;
        m_252 = 0;
    }
    if (m_256) {
        delete m_256;
        m_256 = 0;
    }
    if (m_260) {
        delete m_260;
        m_260 = 0;
    }
    if (m_264) {
        delete m_264;
        m_264 = 0;
    }
    if (m_268) {
        delete m_268;
        m_268 = 0;
    }
    sem_destroy((sem_t *)&m_228);
}

void DMSCartoonDlg::initCartoonStatus()
{
    m_220->stop();
    m_224 = true;
    m_156->clear();
    m_164->clear();
    m_164->setCurrentItem(-1);
    m_168->setCurrentItem(-1);
    m_204 = 0;
    m_172.clear();
}

void DMSCartoonDlg::dispMoving()
{
    int colors[8][3] = {
        { 255, 0, 0 }, { 255, 97, 0 }, { 255, 255, 0 }, { 0, 255, 0 },
        { 0, 255, 255 }, { 0, 0, 255 }, { 128, 42, 42 }, { 160, 32, 240 }
    };
    if (m_224)
        return;
    sem_wait(&m_228);
    m_220->stop();
    bool moved = false;
    QListIterator<DMSBaseAttribute> it(m_172);
    for (DMSBaseAttribute *attr = it.toFirst(); attr; attr = ++it) {
        if (m_224) {
            sem_post(&m_228);
            return;
        }
        if (attr->m_176 == 0 && HOST_NOT_ZERO(attr->m_156) && s_ticks % attr->m_156 == 0) {
            if (attr->m_292 == 1) {
                attr->drawMoveCartoon();
                moved = true;
            } else if (attr->m_292 == 2) {
                QListIterator<DMSBaseAttribute> it2(m_172);
                for (DMSBaseAttribute *attr2 = it2.toFirst(); attr2; attr2 = ++it2) {
                    if (attr != attr2 && attr2->m_292 == 1 && attr2->isMoveCycleChange()) {
                        attr->drawMoveCartoon();
                        uint n = s_colorIndex % 8;
                        s_colorIndex++;
                        if (n > 8)
                            n = 0;
                        int r = colors[n][0];
                        int g = colors[n][1];
                        int b = colors[n][2];
                        QListIterator<DMSBaseAttribute> it3(DMSBaseAttribute::m_ItemIdList);
                        for (DMSBaseAttribute *item = it3.toFirst(); item; item = ++it3) {
                            if (item->m_132) {
                                QPen pen(item->m_100);
                                pen.setColor(QColor(r, g, b));
                                item->setDmsPen(pen);
                            }
                        }
                        moved = true;
                        break;
                    }
                }
            }
        }
    }
    s_ticks++;
    if (s_ticks == 0xffffffff)
        s_ticks = 0;
    if (m_224) {
        sem_post(&m_228);
        return;
    }
    if (moved && m_pCanvas) {
        bCartoonUpdate = true;
        m_pCanvas->update();
    }
    if (!m_224)
        m_220->start(s_interval, true);
    sem_post(&m_228);
}

void DMSCartoonDlg::save(QDataStream &s)
{
    s << 2;
    s << m_172.count();
    QListIterator<DMSBaseAttribute> it(m_172);
    for (DMSBaseAttribute *attr = it.toFirst(); attr; attr = ++it)
        s << attr->m_76;
    s << 0x55aa55aa;
}

void DMSCartoonDlg::SpeedActivated(int index)
{
    if (index > 2) {
        if (m_204) {
            m_204->m_292 = 2;
            QListIterator<DMSBaseAttribute> it(m_172);
            for (DMSBaseAttribute *attr = it.toFirst(); attr; attr = ++it) {
                if (attr != m_204 && attr->m_292 == 2)
                    attr->m_292 = 1;
            }
        }
    } else {
        setTimeClicked();
        bool playing = m_204 && m_204->m_292 == 2;
        if (playing)
            m_204->m_292 = 1;
    }
}

void DMSCartoonDlg::StopAll()
{
    QListIterator<DMSBaseAttribute> listIterator(m_172);
    for (DMSBaseAttribute *attr = listIterator.toFirst(); attr; attr = ++listIterator) {
        m_172.remove(attr);
        attr->m_176 = 2;
    }
    m_220->stop();
    m_224 = true;
}

void DMSCartoonDlg::playClicked()
{
    if (m_204) {
        pressPlayStatus();
        if (m_208) {
            m_208 = false;
            QListIterator<DMSBaseAttribute> it(m_172);
            for (DMSBaseAttribute *attr = it.toFirst(); attr; attr = ++it)
                attr->m_176 = 0;
        }
        if (m_172.count() != 0 && !m_220->isActive() && m_224) {
            m_220->start(s_interval, true);
            m_224 = false;
        }
    }
}

void DMSCartoonDlg::mouseMoveEvent(QMouseEvent *e)
{
    int n;
    if (e) {
        QWidget::mouseMoveEvent(e);
        move(e->globalPos().x() - m_212 + x(), e->globalPos().y() - m_216 + y());
        n = e->globalPos().x();
        m_216 = e->globalPos().y();
        m_212 = n;
    }
}

void DMSCartoonDlg::mousePressEvent(QMouseEvent *e)
{
    int n;
    if (e) {
        QWidget::mousePressEvent(e);
        n = e->globalPos().x();
        m_216 = e->globalPos().y();
        m_212 = n;
    }
}

void DMSCartoonDlg::pressPlayStatus()
{
    m_204->m_176 = 0;
}

void DMSCartoonDlg::pressPauseStatus()
{
    m_204->m_176 = 1;
}

void DMSCartoonDlg::pressStopStatus()
{
    m_204->m_176 = 2;
}

void DMSCartoonDlg::setTimeClicked()
{
    int n = s_intervals[m_168->currentItem()];
    if (!m_204 || n < 50 || 2000 < n)
        return;
    m_204->setDmsInterval(n);
}

void DMSCartoonDlg::SpaceActivated(int n)
{
    setStepClicked();
}

void DMSCartoonDlg::setStepClicked()
{
    int n = m_164->currentItem();
    if (m_204)
        m_204->m_48 = n + 1;
}

int DMSCartoonDlg::getSpeedIndex(int speed)
{
    int index = 0;
    if (speed == 50)
        index = 0;
    else if (speed == 200)
        index = 1;
    else if (speed != 300)
        index = -1;
    else
        index = 2;
    return index;
}

int DMSCartoonDlg::getStepIndex(int n)
{
    return -1;
}

void DMSCartoonDlg::ClickedExitBt()
{
    close(false);
}

void DMSCartoonDlg::directClicked()
{
    if (m_204)
        m_204->m_160 = (uint)(m_204->m_160 == 0);
}

void DMSCartoonDlg::pauseClicked()
{
    if (m_204)
        m_204->m_176 = 1;
}
