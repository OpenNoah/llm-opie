// ProgressDialog: searches the packages (*.ssl) in a thread and shows where it is.

#ifndef PROGRESSDIALOG_H
#define PROGRESSDIALOG_H

#include <nmqdialog.h>
#include <qstringlist.h>
#include "askpublic.h"

class QFrame;
class QHBoxLayout;
class QLabel;
class QVBoxLayout;

enum T_THREAD_STATE { SEARCH_IDLE = 0, SEARCH_RUN = 1, SEARCH_DONE = 2, SEARCH_STOP = 3 };

class ProgressDialog : public NMQDialog
{
    Q_OBJECT
public:
    ProgressDialog(QWidget *parent = 0, const char *name = 0, bool hasTaskBar = false);
    ~ProgressDialog();

    void setInfo(QString text);
    void SearchFilesStart();
    void SearchFilesRun(const char *path);
    static bool SearchSpecifPath(const char *path, QStringList *files);

signals:
    void OneFileHaveFound(QString file);

public slots:
    void UpdateInfo();

protected:
    virtual void customEvent(QCustomEvent *e);
    virtual void timerEvent(QTimerEvent *e);

private:
    QLabel *m_title;
    QLabel *m_info;                 // the disk that is searched
    int m_unused1;                  // RE: never used
    QHBoxLayout *m_titleBox;
    QHBoxLayout *m_infoBox;
    int m_unused2;                  // RE: never used
    QVBoxLayout *m_box;
    QFrame *m_frame;
    QString m_text;                 // set by the thread
    QString m_shown;                // shown
    int m_infoTimer;
    int m_endTimer;
};

#endif
