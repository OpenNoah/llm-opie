#include "nk2pub.h"
#include "filetransferdlg.h"

#include <qfont.h>
#include <qpainter.h>
#include <qpen.h>
#include <stdio.h>
#include <string.h>

#include <nmsavefiledialog.h>

#include "nk2messagebox.h"
#include "nk2skinbutton.h"

QList<FileTransferNode> g_fileTransferList;
QList<T_FileProgress> g_progressList;
pthread_mutex_t g_fileTransferListMutex;
pthread_mutex_t g_progressMutex;

enum { CommandConfirm, CommandCancel };         // sigCommand()

FileTransferItem::FileTransferItem(QWidget *parent, const char *name)
    : QWidget(parent, name)
{
    m_finished = FALSE;
    resize(320, 100);
    m_fid.host = 0;
    m_fid.no = 0;
    m_title = new QLabel(tr("传输对象"), this);
    m_file = new QLabel(tr("文件名称"), this);
    m_size = new QLabel(tr("大小"), this);
    m_done = new QLabel(tr("已传输大小"), this);
    QPixmap pm;
    m_confirm = new NK2SkinButton(this, pm, pm, pm, tr("确定"));
    m_cancel = new NK2SkinButton(this, pm, pm, pm, tr("取消"));
    m_confirm->setTextColor(Qt::blue);
    m_confirm->setTextUnderLine(TRUE);
    m_cancel->setTextColor(Qt::blue);
    m_cancel->setTextUnderLine(TRUE);
    m_progress = new QProgressBar(this);
    m_progress->setBackgroundColor(QColor(0xd6dff7));
    m_progress->setTotalSteps(100);
    m_progress->setProgress(0);
    connect(m_confirm, SIGNAL(clicked()), this, SLOT(slotConfirm()));
    connect(m_cancel, SIGNAL(clicked()), this, SLOT(slotCancel()));
    doLayout();
    show();
}

FileTransferItem::~FileTransferItem()
{
}

void FileTransferItem::doLayout()
{
    m_title->setGeometry(10, 2, 288, 20);
    m_file->setGeometry(10, 26, 192, 20);
    m_size->setGeometry(202, 26, 96, 20);
    m_progress->setGeometry(10, 50, 288, 20);
    m_done->setGeometry(10, 74, 192, 20);
    layoutButton();
}

void FileTransferItem::layoutButton()
{
    if (!m_cancel->isVisible() && m_confirm->isVisible()) {
        m_confirm->setGeometry(250, 74, 48, 20);
        m_cancel->setGeometry(250, 74, 48, 20);
    } else {
        m_confirm->setGeometry(202, 74, 48, 20);
        m_cancel->setGeometry(250, 74, 48, 20);
    }
}

void FileTransferItem::setFileProperty(FileTransferNode *node)
{
    if (!node)
        return;
    QString user = node->user;
    QString size = tr("大小:") + FileSizeToStr(node->size);
    QString done = tr("已传输:") + FileSizeToStr(node->done);
    // vendor: with an empty file this divides by 0
#ifdef NOAH_HOST_PORT
    int percent = node->size > 0 ? (int)((double)node->done / (double)node->size * 100.0) : 0;
#else
    int percent = (int)((double)node->done / (double)node->size * 100.0);
#endif
    if (percent != m_progress->progress())
        m_progress->setProgress(percent);
    if (m_fid.host == 0 && m_fid.no == 0) {
        m_fid = node->fid;
    } else if (m_fid.host != node->fid.host || m_fid.no != node->fid.no) {
        puts("setFileProperty node not current ");
        return;
    }
    if (node->send)
        m_title->setText(tr("你发送文件给 ") + user);
    else
        m_title->setText(user + tr(" 发送文件给你"));
    switch (node->state) {
    case 0:
        break;
    case FileTransferNode::Waiting:
        if (node->send) {
            m_confirm->hide();
            m_done->setText(tr("正在等待收件人..."));
        } else {
            m_confirm->setText(tr("另存为"));
            m_done->setText(tr("点击【另存为】接收"));
        }
        m_file->setText(node->file);
        m_size->setText(size);
        m_cancel->show();
        break;
    case FileTransferNode::Transferring:
        m_file->setText(node->file);
        m_size->setText(size);
        m_done->setText(done);
        m_cancel->show();
        m_confirm->hide();
        break;
    case FileTransferNode::Error:
        m_done->setText(tr("文件传输失败"));
        m_file->setText(node->file);
        m_size->setText(size);
        m_confirm->setText(tr("关闭"));
        m_confirm->show();
        m_cancel->hide();
        m_finished = TRUE;
        break;
    case FileTransferNode::Complete:
        m_progress->setProgress(100);
        m_done->setText(tr("文件传输成功"));
        m_file->setText(node->file);
        m_size->setText(size);
        m_confirm->setText(tr("关闭"));
        m_confirm->show();
        m_cancel->hide();
        m_finished = TRUE;
        break;
    case FileTransferNode::OtherCancelled:
        if (node->send)
            m_done->setText(tr("对方已取消接收文件"));
        else
            m_done->setText(tr("对方已取消发送文件"));
        m_file->setText(node->file);
        m_size->setText(size);
        m_confirm->setText(tr("关闭"));
        m_confirm->show();
        m_cancel->hide();
        m_finished = TRUE;
        break;
    case FileTransferNode::SelfCancelled:
        if (node->send)
            m_done->setText(tr("你已取消发送文件"));
        else
            m_done->setText(tr("你已取消接收文件"));
        m_file->setText(node->file);
        m_size->setText(size);
        m_confirm->setText(tr("关闭"));
        m_confirm->show();
        m_cancel->hide();
        m_finished = TRUE;
        break;
    default:
        puts("have no this node->state");
        break;
    }
    layoutButton();
}

void FileTransferItem::slotConfirm()
{
    puts("receive confirm btn");
    emit sigCommand(CommandConfirm, m_fid);
}

void FileTransferItem::slotCancel()
{
    puts("receive cancel btn");
    emit sigCommand(CommandCancel, m_fid);
}

void FileTransferItem::paintEvent(QPaintEvent *e)
{
    QWidget::paintEvent(e);
    QPainter p(this);
    QPen pen = p.pen();
    pen.setColor(Qt::red);
    p.setPen(pen);
    p.drawLine(0, height() - 1, width(), height() - 1);
}

FileTransferDlg::FileTransferDlg(QWidget *parent, const char *name, bool modal, uint f, bool scroll)
    : QWidget(parent, name)
{
    clearWFlags(WStyle_ContextHelp);
    setFont(QFont("noah", 12));
    setCaption(tr("文件传输进度"));
    m_items.setAutoDelete(TRUE);
    m_items.clear();
    m_saveDlg = 0;
    m_empty = new QLabel(tr("无任何文件传输记录"), this);
    m_empty->setAlignment(AlignCenter);
    m_empty->setGeometry(0, 0, 320, 216);
    m_empty->hide();
    m_saveDlg = new NMSaveFileDialog(parentWidget(), tr("另存文件"), TRUE);
    m_saveDlg->setDir(DEFAULT_DIR);
    m_scrollBar = new QScrollBar(this);
    m_scrollBar->setLineStep(1);
    m_scrollBar->setMinValue(1);
    connect(m_scrollBar, SIGNAL(valueChanged(int)), this, SLOT(procPage(int)));
    m_perPage = 2;
    m_scroll = 0;
    m_current = 0;
    initWidgetList();
    m_changed = FALSE;
#ifndef NOAH_HOST_RESIZE
    setFixedSize(320, 214);
#endif
    m_progressTimer = new QTimer(this);
    connect(m_progressTimer, SIGNAL(timeout()), this, SLOT(fileProgress()));
    m_progressTimer->start(200);
    m_layoutTimer = new QTimer(this);
    connect(m_layoutTimer, SIGNAL(timeout()), this, SLOT(startLayout()));
    m_layoutTimer->start(200);
}

FileTransferDlg::~FileTransferDlg()
{
    m_items.clear();
}

// Nothing calls it, the name is ours
void FileTransferDlg::startTimer()
{
    m_progressTimer->start(100);
}

void FileTransferDlg::initWidgetList()
{
    pthread_mutex_lock(&g_fileTransferListMutex);
    for (uint i = 0; i < g_fileTransferList.count(); i++) {
        FileTransferNode *node = g_fileTransferList.at(i);
        if (node) {
            FileTransferItem *item = new FileTransferItem(this);
            item->setFileProperty(node);
            m_items.append(item);
            connect(item, SIGNAL(sigCommand(int, UI_IdTag)), this, SLOT(slotProComm(int, UI_IdTag)));
        }
    }
    pthread_mutex_unlock(&g_fileTransferListMutex);
}

// With g_fileTransferListMutex held
void FileTransferDlg::addNode(FileTransferNode *node)
{
    puts(__PRETTY_FUNCTION__);
    if (!node)
        return;
    if (g_fileTransferList.find(node) == -1)
        return;
    FileTransferItem *item = new FileTransferItem(this);
    item->setFileProperty(node);
    connect(item, SIGNAL(sigCommand(int, UI_IdTag)), this, SLOT(slotProComm(int, UI_IdTag)));
    m_items.append(item);
    m_changed = TRUE;
}

void FileTransferDlg::freshNode(FileTransferNode *node)
{
    if (!node)
        return;
    if (g_fileTransferList.find(node) == -1)
        return;
    for (uint i = 0; i < m_items.count(); i++) {
        FileTransferItem *item = m_items.at(i);
        if (!item)
            break;
        if (node->fid.host == item->m_fid.host && node->fid.no == item->m_fid.no) {
            item->setFileProperty(node);
            break;
        }
    }
}

int FileTransferDlg::nodeCount()
{
    return m_items.count();
}

bool FileTransferDlg::allFinished()
{
    for (int i = 0; i < m_items.count(); i++) {
        if (!m_items.at(i)->m_finished)
            return FALSE;
    }
    return TRUE;
}

// A button of an item: receive or close, cancel
void FileTransferDlg::slotProComm(int cmd, UI_IdTag fid)
{
    QString text = "";
    FileTransferItem *item;     // vendor: not set
    FileTransferNode *node;
#ifndef __mips__
    item = 0;
    node = 0;
#endif
#ifdef NOAH_HOST_PORT           // the same thread may have it: a click inside its processEvents()
    if (pthread_mutex_trylock(&g_UI_Mutex) != 0)
        return;
#else
    pthread_mutex_lock(&g_UI_Mutex);
#endif
    pthread_mutex_lock(&g_fileTransferListMutex);
    uint i;
    for (i = 0; i < m_items.count(); i++) {
        item = m_items.at(i);
        if (!item)
            break;
        if (fid.host == item->m_fid.host && fid.no == item->m_fid.no)
            break;
    }
    if (!item || i == m_items.count()) {
        puts("send sig widget is null");
        pthread_mutex_unlock(&g_fileTransferListMutex);
        pthread_mutex_unlock(&g_UI_Mutex);
        return;
    }
    for (i = 0; i < g_fileTransferList.count(); i++) {
        node = g_fileTransferList.at(i);
        if (!node)
            break;
        if (fid.host == node->fid.host && fid.no == node->fid.no)
            break;
    }
    // Vendor bug: the count of the other list. The two have the same length.
    if (!node || i == m_items.count()) {
        puts("sig node is null");
        pthread_mutex_unlock(&g_fileTransferListMutex);
        pthread_mutex_unlock(&g_UI_Mutex);
        return;
    }
    if (node->send) {
        if (cmd == CommandCancel) {
            if (node->state == FileTransferNode::Waiting
                || node->state == FileTransferNode::Transferring) {
                node->state = FileTransferNode::SelfCancelled;
                item->setFileProperty(node);
                UI_FileTransfCtrl(UI_CtrlCancelSend, node->fid, 0);
            }
        } else if (cmd == CommandConfirm) {
            if (node->state >= FileTransferNode::Error
                && node->state <= FileTransferNode::SelfCancelled) {
                item->reparent(0, QPoint(0, 0), FALSE);
                m_items.remove(item);
                doLayout();
                g_fileTransferList.remove(node);
            }
        }
    } else {
        if (cmd == CommandConfirm) {
            if (node->state == FileTransferNode::Waiting) {
                // The dialog runs with both mutexes held: nothing is received meanwhile
                char path[256];
                memset(path, 0, 256);
                if (!m_saveDlg) {
                    m_saveDlg = new NMSaveFileDialog(parentWidget(), "", TRUE);
                    m_saveDlg->setDir(DEFAULT_DIR);
                }
                m_saveDlg->setFileName(node->file);
                m_saveDlg->showMaximized();
                if (m_saveDlg->exec(0) == QDialog::Accepted) {
                    QString file = m_saveDlg->GetSaveFileName();
                    if (!file.isNull() && !file.isEmpty()) {
                        // vendor: no check of the length
#ifdef __mips__
                        strcpy(path, GBK_CSTRING(file));
#else
                        strncpy(path, GBK_CSTRING(file), sizeof(path) - 1);
#endif
                        unsigned long free;
#ifdef NOAH_HOST_PORT           // the name the user chose, also a long one
                        QCString longPath = GBK_CSTRING(file);
                        const char *path = longPath.data();
#endif
                        if (file.find("/mnt/mmc") == -1)
                            free = GetDiskFreeSize("/mnt/UsrDisk");
                        else
                            free = GetDiskFreeSize("/mnt/mmc");
                        printf(">>>>^@^<<<<freesize=%ld, filesize=%ld\n", free, node->size);
                        if (node->size < free && CheckDiskFree(free - node->size)) {
                            if (UI_FileTransfCtrl(UI_CtrlAccept, node->fid, path) != 0)
                                node->state = FileTransferNode::Error;
                            else
                                node->state = FileTransferNode::Transferring;
                            item->setFileProperty(node);
                        } else {
                            text = tr("磁盘空间不足，请更换存储路径");
                        }
                    }
                }
            } else if (node->state >= FileTransferNode::Error
                       && node->state <= FileTransferNode::SelfCancelled) {
                item->reparent(0, QPoint(0, 0), FALSE);
                m_items.remove(item);
                doLayout();
                g_fileTransferList.remove(node);
            }
        } else if (cmd == CommandCancel) {
            if (node->state == FileTransferNode::Waiting
                || node->state == FileTransferNode::Transferring) {
                node->state = FileTransferNode::SelfCancelled;
                item->setFileProperty(node);
                UI_FileTransfCtrl(UI_CtrlReject, node->fid, 0);
            }
        }
    }
    pthread_mutex_unlock(&g_fileTransferListMutex);
    pthread_mutex_unlock(&g_UI_Mutex);
    if (text != "")
        NK2MessageBox::warning(this, "", text);
}

void FileTransferDlg::endOpenFile()
{
}

// Every 200 ms: what libipmsg has reported since the last time
void FileTransferDlg::fileProgress()
{
    if (pthread_mutex_trylock(&g_progressMutex) != 0)
        return;
    if (g_progressList.count() == 0) {
        pthread_mutex_unlock(&g_progressMutex);
        return;
    }
    QList<T_FileProgress> list;
    list.setAutoDelete(TRUE);
    for (int i = 0; i < g_progressList.count(); i++) {
        T_FileProgress *p = g_progressList.at(i);
        if (!p)
            break;
        T_FileProgress *copy = new T_FileProgress;
        *copy = *p;
        list.append(copy);
    }
    if (pthread_mutex_trylock(&g_fileTransferListMutex) != 0) {
        pthread_mutex_unlock(&g_progressMutex);
        return;
    }
    g_progressList.clear();
    pthread_mutex_unlock(&g_progressMutex);
    for (int i = 0; i < list.count(); i++) {
        T_FileProgress *p = list.at(i);
        if (!p)
            break;
        UI_FileCmd cmd = p->cmd;
        UI_IdTag fid = p->fid;
        int offset = p->offset;
        FileTransferNode *node = 0;
        uint j;
        for (j = 0; j < g_fileTransferList.count(); j++) {
            node = g_fileTransferList.at(j);
            if (!node)
                break;
            if (fid.host == node->fid.host && fid.no == node->fid.no)
                break;
        }
        if (!node || j == g_fileTransferList.count()) {
            puts("sig node is null");
            pthread_mutex_unlock(&g_fileTransferListMutex);
            return;
        }
        if (node->send) {
            switch (node->state) {
            case FileTransferNode::Waiting:
                switch (cmd) {
                case UI_FileAccept:
                    node->state = FileTransferNode::Transferring;
                    break;
                case UI_FileReject:
                    node->state = FileTransferNode::OtherCancelled;
                    break;
                default:
                    printf("TransWaitState1 receive error cmd %d\n", cmd);
                    break;
                }
                break;
            case FileTransferNode::Transferring:
                switch (cmd) {
                case UI_FileReject:
                    node->state = FileTransferNode::OtherCancelled;
                    node->done = offset;
                    break;
                case UI_FileError:
                    node->state = FileTransferNode::Error;
                    node->done = offset;
                    break;
                case UI_FileComplete:
                    node->state = FileTransferNode::Complete;
                    node->done = offset;
                    break;
                case UI_FileProgress:
                    node->state = FileTransferNode::Transferring;
                    node->done = offset;
                    break;
                default:
                    printf("TransProcState1 receive error cmd %d\n", cmd);
                    break;
                }
                break;
            default:
                printf("no need state1 cmd %d, %d\n", node->state, cmd);
                break;
            }
        } else {
            switch (node->state) {
            case FileTransferNode::Waiting:
                switch (cmd) {
                case UI_FileCancelSend:
                    node->state = FileTransferNode::OtherCancelled;
                    break;
                default:
                    printf("TransWaitState2 receive error cmd %d\n", cmd);
                    break;
                }
                break;
            case FileTransferNode::Transferring:
                switch (cmd) {
                case UI_FileCancelSend:
                    node->state = FileTransferNode::OtherCancelled;
                    node->done = offset;
                    break;
                case UI_FileError:
                    node->state = FileTransferNode::Error;
                    node->done = offset;
                    break;
                case UI_FileComplete:
                    node->state = FileTransferNode::Complete;
                    node->done = offset;
                    break;
                case UI_FileProgress:
                    node->state = FileTransferNode::Transferring;
                    node->done = offset;
                    break;
                default:
                    printf("TransProcState2 receive error cmd %d\n", cmd);
                    break;
                }
                break;
            default:
                printf("no need state2 cmd %d, %d\n", node->state, cmd);
                break;
            }
        }
        freshNode(node);
        if (isVisible())
            repaint();
    }
    list.clear();
    pthread_mutex_unlock(&g_fileTransferListMutex);
}

void FileTransferDlg::startLayout()
{
    if (m_changed) {
        doLayout();
        repaint();
    }
}

void FileTransferDlg::doLayout()
{
    puts(__PRETTY_FUNCTION__);
#ifdef NOAH_HOST_RESIZE
    m_perPage = QMAX(2, height() / 100);
    m_empty->setGeometry(rect());
#endif
    if (m_items.count() == 0) {
        m_scrollBar->hide();
        m_empty->show();
        return;
    }
    m_empty->hide();
    m_pages = m_items.count() / m_perPage;
    if (m_items.count() % m_perPage != 0)
        m_pages++;
    if (m_pages > 1) {
        m_scroll = 1;
        m_scrollBar->setGeometry(width() - 16, 0, 16, height());
        m_scrollBar->show();
        m_scrollBar->setMaxValue(m_pages);
    } else {
        m_scroll = 0;
        m_scrollBar->setMaxValue(1);
        m_scrollBar->hide();
    }
    if (m_changed) {
        m_changed = FALSE;
        procPage(m_pages);
        m_scrollBar->setValue(m_pages);
    } else {
        showCurrentPage();
    }
}

void FileTransferDlg::procPage(int page)
{
    m_current = m_perPage * (page - 1);
    showCurrentPage();
}

void FileTransferDlg::showCurrentPage()
{
    int count = m_items.count();
    if (count == 0)
        return;
    if (m_current < 0)
        m_current = 0;
    if (m_current >= count)
        m_current = count - 1;
    m_current = m_current / m_perPage * m_perPage;
    for (int i = 0; i < count; i++) {
        FileTransferItem *item = m_items.at(i);
        if (!item)
            break;
        if (i >= m_current && i - m_current < m_perPage) {
            int n = (i - m_current) % m_perPage;
#ifdef NOAH_HOST_RESIZE
            item->setGeometry(0, n * 100, width() - (m_scroll ? 20 : 0), 100);
#else
            if (!m_scroll)
                item->setGeometry(0, n * 100, 320, 100);
            else
                item->setGeometry(0, n * 100, 300, 100);
#endif
            item->show();
        } else {
            item->hide();
        }
    }
}

void FileTransferDlg::resizeEvent(QResizeEvent *e)
{
    QWidget::resizeEvent(e);
    doLayout();
}

void FileTransferDlg::paintEvent(QPaintEvent *e)
{
    QWidget::paintEvent(e);
}
