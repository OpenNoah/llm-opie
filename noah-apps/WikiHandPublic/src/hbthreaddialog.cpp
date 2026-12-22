// HBThreadDialog (see hbthreaddialog.h).

#include "hbthreaddialog.h"
#include <qapplication.h>
#include <qframe.h>
#include <qlabel.h>
#include <qpushbutton.h>
#include <qlayout.h>
#include <qtimer.h>
#include <unistd.h>
#include <pthread.h>
#include "hbpublic.h"

static bool s_running;              // the worker thread runs while set
static bool s_finished = true;      // no worker thread

void HBThreadDialog::stop()
{
    s_running = false;
    close();
}

void HBThreadDialog::customEvent(QCustomEvent *e)
{
    if (e->type() == 1001)
        m_waitLabel->setText(m_info);
}

void HBThreadDialog::updateInfo()
{
    m_infoLabel->setText(m_info);
    m_timer->start(50, true);
}

static void *threadFunc(void *arg);

void HBThreadDialog::startThread()
{
    if (s_finished) {
        m_timer->start(50, true);
        s_running = true;
        pthread_t thread = 0;
        pthread_create(&thread, 0, threadFunc, this);
    }
}

HBThreadDialog::HBThreadDialog(QWidget *parent, const char *name)
    : NK2Dialog(parent, name, 0, true, 0)
{
    m_frame = new QFrame(this, 0, 0, true);
    setCentralWidget(m_frame);
    m_waitLabel = new QLabel(tr("Waiting please."), m_frame, 0, 0);
    m_infoLabel = new QLabel(m_frame, 0, 0);
    m_cancel = new QPushButton(tr("&Cancel"), m_frame, 0);
    m_cancel->setFixedWidth(60);
    m_waitLayout = new QHBoxLayout(-1, 0);
    m_waitLayout->addSpacing(20);
    m_waitLayout->setAlignment(AlignLeft);
    m_waitLayout->addWidget(m_waitLabel);
    m_infoLayout = new QHBoxLayout(-1, 0);
    m_infoLayout->addSpacing(20);
    m_infoLayout->setAlignment(AlignLeft);
    m_infoLayout->addWidget(m_infoLabel);
    m_buttonLayout = new QHBoxLayout(-1, 0);
    m_buttonLayout->setAlignment(AlignRight);
    m_buttonLayout->addWidget(m_cancel);
    m_layout = new QVBoxLayout(m_frame, 4, 4, 0);
    m_layout->setAlignment(AlignTop);
    m_layout->addSpacing(2);
    m_layout->addLayout(m_waitLayout);
    m_layout->addSpacing(2);
    m_layout->addLayout(m_infoLayout);
    m_layout->addStretch(10);
    m_layout->addLayout(m_buttonLayout);
    connect(m_cancel, SIGNAL(clicked()), this, SLOT(reject()));
    m_dots = 0;
    s_running = false;
    m_timer = new QTimer(this, 0);
    connect(m_timer, SIGNAL(timeout()), this, SLOT(updateInfo()));
}

void HBThreadDialog::run()
{
    // RE: vendor: a busy loop
    while (s_running) {
        if (++m_dots > 3)
            m_dots = 1;
        m_info = tr("Searching");
        for (int i = 0; i < m_dots; i++)
            m_info += QString(".");
    }
}

static void *threadFunc(void *arg)
{
    s_finished = false;
    usleep(1000);
    if (arg)
        ((HBThreadDialog *)arg)->run();
    QApplication::sendEvent((HBThreadDialog *)arg, new QCloseEvent);   // RE: vendor: never deleted
    s_finished = true;
    pthread_exit(0);
}

HBThreadDialog::~HBThreadDialog()
{
    s_running = false;
    while (!s_finished)
        usleep(1000);
    if (m_infoLabel) {
        delete m_infoLabel;
        m_infoLabel = 0;
    }
    if (m_cancel) {
        delete m_cancel;
        m_cancel = 0;
    }
    if (m_layout) {
        delete m_layout;
        m_layout = 0;
    }
    if (m_frame) {
        delete m_frame;
        m_frame = 0;
    }
    if (m_timer) {
        delete m_timer;
        m_timer = 0;
    }
}
