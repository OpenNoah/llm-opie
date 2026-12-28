// HBBookSelector (see hbbookselector.h).

#include "hbbookselector.h"
#include <qtimer.h>
#include <qscrollview.h>        // not needed; with it the compiler makes the same code as the vendor's
#include <qlineedit.h>          // not needed; with it the compiler makes the same code as the vendor's
#include <qtextcodec.h>
#include <qapplication.h>
#include <qlayout.h>
#include "mlpublic.h"
#include "mlearn.h"
#include "ezitembtn.h"          // not needed; with it the compiler makes the same code as the vendor's
#include "mlearnitembtn.h"
#include "mlwaiting.h"

static int s_selected;              // the subject whose button is highlighted

HBBookSelector::HBBookSelector(QWidget *parent, const char *name, WFlags f, bool hasTaskBar)
    : NMQWidget(parent, name, f, hasTaskBar), m_title(0), m_current(0), m_unused(0), m_clicked(FALSE),
      m_col(0), m_row(0)
{
#ifndef __mips__
    m_waiting = 0;
#endif
    setFont(QFont(QString("noah"), 12));
    m_path = QString::fromLocal8Bit(ML_PIC_PATH);
    m_items.clear();
    initUI();
}

HBBookSelector::~HBBookSelector()
{
}

void HBBookSelector::initUI()
{
    setCaption(QTextCodec::codecForName("GBK")->toUnicode(QString("学科学习")));
    initIconView();
}

void HBBookSelector::initIconView()
{
#ifdef NOAH_HOST_RESIZE
    resize(320, 214);
#else
    setFixedSize(320, 214);
#endif
    m_grid = new QGridLayout(this, 3, 4, 2, 2);
    for (int i = 0; i < 10; i++) {
        QString name = QTextCodec::codecForName("GBK")->toUnicode(subjectNames[i]);
        MLEARNItembtn *item = new MLEARNItembtn(name, i, m_path, QString::fromLatin1(subjectPics[i]),
                                                QString::fromLatin1(subjectPicsClk[i]), this);
        m_items[i] = item;
        m_grid->addWidget(item, i >> 2, i % 4);
        connect(item, SIGNAL(clicked(int)), this, SLOT(procIconViewItemClicked(int)));
    }
    m_items[0]->setActive(TRUE);
}

void HBBookSelector::procIconViewItemClicked(int index)
{
    m_clicked = FALSE;
    setCurrentItem(index);
    if (m_clicked)
        QTimer::singleShot(3, this, SLOT(procTimer()));
}

void HBBookSelector::stopWaiting()
{
#ifndef __mips__
    // vendor: a second Enter before the timer deletes the same window twice
    if (!m_waiting)
        return;
#endif
    m_waiting->close();
    delete m_waiting;
#ifndef __mips__
    m_waiting = 0;
#endif
}

void HBBookSelector::setCurrentItem(int index)
{
    m_current = index;
    if (m_current == s_selected) {
        m_clicked = TRUE;
        return;
    }
    m_items[m_current]->setActive(TRUE);
    m_items[s_selected]->setActive(FALSE);
    s_selected = m_current;
    m_clicked = TRUE;
}

void HBBookSelector::startWaiting()
{
    m_title = QTextCodec::codecForName("GBK")->toUnicode(subjectNames[m_current]);
    m_title = m_title.stripWhiteSpace();
    MLearn *learn = new MLearn(m_current, m_title, this, "MultiLearning");
    stopWaiting();
    learn->showMaximized();
    learn->exec(FALSE);
    delete learn;
}

void HBBookSelector::procTimer()
{
    enterIntoLearn();
}

void HBBookSelector::keyPressEvent(QKeyEvent *e)
{
    switch (e->key()) {
    case Key_Escape:
        close();
        break;
    case Key_Enter:
        enterIntoLearn();
        break;
    case Key_Left:
        m_current = (m_current + 9) % 10;
        setCurrentItem(m_current);
        break;
    case Key_Right:
        m_current = (m_current + 1) % 10;
        setCurrentItem(m_current);
        break;
    case Key_Up:
        if (m_row == 0) {
            m_col = (m_col + 3) % 4;
            if (m_col == 2 || m_col == 3)
                m_row = 1;
            else
                m_row = 2;
        } else {
            m_row--;
        }
        m_current = m_row * 4 + m_col;
        setCurrentItem(m_current);
        break;
    case Key_Down: {
        int wrap;
        if (m_col == 2 || m_col == 3) {
            wrap = m_row;
            m_row = (m_row + 1) % 2;
        } else {
            wrap = m_row >> 1;
            m_row = (m_row + 1) % 3;
        }
        if (wrap)
            m_col = (m_col + 1) % 4;
        m_current = m_row * 4 + m_col;
        setCurrentItem(m_current);
        break;
    }
    default:
        QWidget::keyPressEvent(e);
        break;
    }
}

void HBBookSelector::enterIntoLearn()
{
    m_waiting = new MLWaiting(this, "mlearnWaiting");
    m_waiting->show();
    qApp->processEvents();
    QTimer::singleShot(5, this, SLOT(startWaiting()));
}
