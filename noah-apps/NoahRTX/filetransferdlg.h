// The files that are sent and received: one item for each file
#ifndef FILETRANSFERDLG_H
#define FILETRANSFERDLG_H

#include <qlabel.h>
#include <qlist.h>
#include <qprogressbar.h>
#include <qscrollbar.h>
#include <qtimer.h>
#include <qwidget.h>

#include "noahrtx.h"

class NK2SkinButton;
class NMSaveFileDialog;

class FileTransferItem : public QWidget
{
    Q_OBJECT
public:
    FileTransferItem(QWidget *parent = 0, const char *name = 0);
    ~FileTransferItem();

    void setFileProperty(FileTransferNode *node);

    UI_IdTag m_fid;

signals:
    void sigCommand(int cmd, UI_IdTag fid);
    void SIG_TransferFinished(QString file);

protected:
    void paintEvent(QPaintEvent *e);

protected slots:
    void slotConfirm();
    void slotCancel();

private:
    void doLayout();
    void layoutButton();

    QLabel *m_title;
    QLabel *m_file;
    QLabel *m_size;
    QLabel *m_done;
    NK2SkinButton *m_confirm;
    NK2SkinButton *m_cancel;
    QProgressBar *m_progress;

public:
    bool m_finished;
};

class FileTransferDlg : public QWidget
{
    Q_OBJECT
public:
    FileTransferDlg(QWidget *parent = 0, const char *name = 0, bool modal = FALSE, uint f = 0,
                    bool scroll = TRUE);
    ~FileTransferDlg();

    void addNode(FileTransferNode *node);
    void freshNode(FileTransferNode *node);
    int nodeCount();
    bool allFinished();

public slots:
    void startLayout();

protected:
    void paintEvent(QPaintEvent *e);
    void resizeEvent(QResizeEvent *e);

protected slots:
    void slotProComm(int cmd, UI_IdTag fid);
    void endOpenFile();
    void fileProgress();

private slots:
    void procPage(int page);
    void doLayout();

private:
    void startTimer();
    void initWidgetList();
    void showCurrentPage();

    QList<FileTransferItem> m_items;
    QScrollBar *m_scrollBar;
    int m_scroll;               // more than one page
    int m_current;              // first item of the page
    int m_perPage;
    int m_pages;
    bool m_changed;
    NMSaveFileDialog *m_saveDlg;
    QTimer *m_progressTimer;
    QTimer *m_layoutTimer;
    QLabel *m_empty;
};

#endif
