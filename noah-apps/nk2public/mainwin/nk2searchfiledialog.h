// NK2SearchFileDialog: a dialog that searches directories for the files with one extension on
// a thread of its own and shows the path being searched. The first state of the class: it
// walks the directories itself (the later ones call the system's find).

#ifndef NK2SEARCHFILEDIALOG_H
#define NK2SEARCHFILEDIALOG_H

#include "nk2dialog.h"
#include <qstring.h>
#include <qstringlist.h>

class QLabel;
class QFrame;
class QTimer;
class QPushButton;
class QHBoxLayout;
class QVBoxLayout;

class NK2SearchFileDialog : public NK2Dialog
{
    Q_OBJECT
public:
    NK2SearchFileDialog(QWidget *parent, const char *name = 0);
    ~NK2SearchFileDialog();

    // Starts searching the directories in paths on a new thread (no-op while one runs).
    void start(const QStringList &paths, const QString &ext);
    // The thread body: searches the queued directories until done or stopped.
    void run();

public slots:
    void updateInfo();
    void stop();

signals:
    void oneFileHaveFound(const QString &);

protected:
    void customEvent(QCustomEvent *e);

private:
    void searchDir(const QString &dir);

    QLabel      *m_titleLabel;
    QLabel      *m_infoLabel;
    QPushButton *m_cancel;
    QHBoxLayout *m_titleRow;
    QHBoxLayout *m_infoRow;
    QHBoxLayout *m_buttonRow;
    QVBoxLayout *m_layout;
    QFrame      *m_frame;
    QTimer      *m_timer;
    QString      m_info;            // the path being searched, written by the thread
    QStringList  m_paths;           // directories still to search
    QString      m_ext;
};

#endif // NK2SEARCHFILEDIALOG_H
