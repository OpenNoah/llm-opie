// NK2SearchFileDialog (see nk2searchfiledialog.h).
//
// Vendor: the state of the thread is in two file statics without a lock, and m_info is shared
// with the thread.

#include "nk2searchfiledialog.h"
#include <qmessagebox.h>         // not needed; with it the compiler makes the same code as the vendor's
#include <qapplication.h>
#include <pthread.h>
#include <qlayout.h>
#include <qfileinfo.h>
#include <qpushbutton.h>
#include <qtimer.h>
#include <qmap.h>                // not needed; with it the compiler makes the same code as the vendor's
#include <qlabel.h>
#include <qdir.h>
#include <unistd.h>

static bool s_run = FALSE;          // cleared to stop the thread
static bool s_finished = TRUE;      // no thread runs

static void *searchThread(void *arg)
{
    s_finished = FALSE;
    usleep(1000);
    NK2SearchFileDialog *dlg = (NK2SearchFileDialog *)arg;
    if (dlg)
        dlg->run();
    // Vendor: closes the dialog from the thread; the event is not deleted.
    QCloseEvent *e = new QCloseEvent;
    qApp->notify(dlg, e);
    s_finished = TRUE;
    pthread_exit(0);
}

NK2SearchFileDialog::NK2SearchFileDialog(QWidget *parent, const char *name)
    : NK2Dialog(parent, name, 0, TRUE)
{
    m_paths.clear();
    setCaption(tr("Search"));
    m_frame = new QFrame(this, 0, 0, TRUE);
    setCentralWidget(m_frame);
    m_titleLabel = new QLabel(tr("Searching..."), m_frame);
    m_infoLabel = new QLabel(m_frame);
    m_cancel = new QPushButton(tr("&Cancel"), m_frame);
    m_cancel->setFixedWidth(60);
    m_titleRow = new QHBoxLayout;
    m_titleRow->addSpacing(20);
    m_titleRow->setAlignment(AlignLeft);
    m_titleRow->addWidget(m_titleLabel);
    m_infoRow = new QHBoxLayout;
    m_infoRow->addSpacing(20);
    m_infoRow->setAlignment(AlignLeft);
    m_infoRow->addWidget(m_infoLabel);
    m_buttonRow = new QHBoxLayout;
    m_buttonRow->setAlignment(AlignRight);
    m_buttonRow->addWidget(m_cancel);
    m_layout = new QVBoxLayout(m_frame, 4, 4);
    m_layout->setAlignment(AlignTop);
    m_layout->addSpacing(2);
    m_layout->addLayout(m_titleRow);
    m_layout->addSpacing(2);
    m_layout->addLayout(m_infoRow);
    m_layout->addStretch(10);
    m_layout->addLayout(m_buttonRow);
    connect(m_cancel, SIGNAL(clicked()), this, SLOT(reject()));
    s_run = FALSE;
    m_timer = new QTimer(this);
    connect(m_timer, SIGNAL(timeout()), this, SLOT(updateInfo()));
}

NK2SearchFileDialog::~NK2SearchFileDialog()
{
    s_run = FALSE;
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

void NK2SearchFileDialog::start(const QStringList &paths, const QString &ext)
{
    if (!s_finished)
        return;
    m_paths = paths;
    m_ext = ext;
    m_timer->start(50, TRUE);
    s_run = TRUE;
    pthread_t thread = 0;
    pthread_create(&thread, 0, searchThread, this);
}

void NK2SearchFileDialog::run()
{
    while (s_run && m_paths.count() != 0) {
        searchDir(m_paths.first());
        m_paths.remove(m_paths.first());
    }
}

void NK2SearchFileDialog::searchDir(const QString &dir)
{
    QDir d(dir, QString::null, QDir::Name | QDir::IgnoreCase,
           QDir::Dirs | QDir::Files | QDir::Drives);
    QString path = d.absPath();
    if (path.length() > 20)
        path = path.left(10) + "..." + path.right(10);
    m_info = path;
    const QFileInfoList *list = d.entryInfoList();
    QFileInfoListIterator it(*list);
    QFileInfo *fi;
    while ((fi = it.current())) {
        if (!s_run)
            break;
        if (fi->isSymLink()) {
        } else if (fi->isFile()) {
            if (fi->fileName().right(m_ext.length()).contains(m_ext, FALSE) == 1)
                emit oneFileHaveFound(fi->absFilePath());
        } else if (fi->isDir()) {
            if (fi->fileName() != "." && fi->fileName() != "..") {
                QDir sub(d);
                if (sub.cd(fi->fileName(), FALSE))
                    searchDir(sub.path());
            }
        }
        ++it;
    }
}

void NK2SearchFileDialog::updateInfo()
{
    m_infoLabel->setText(m_info);
    m_timer->start(50, TRUE);
}

void NK2SearchFileDialog::customEvent(QCustomEvent *e)
{
    if (e->type() == 1001)
        m_titleLabel->setText(m_info);
}

void NK2SearchFileDialog::stop()
{
    s_run = FALSE;
    close();
}
