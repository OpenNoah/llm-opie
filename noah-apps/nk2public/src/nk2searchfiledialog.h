// NK2SearchFileDialog: a small popup that searches directories for book files on a
// worker thread (pthread + "find") and shows the path being searched.
//
// Reconstructed from the HandBookcase binary. The VLE app has an older revision of this
// class (no thread); this one is a rewrite.

#ifndef NK2SEARCHFILEDIALOG_H
#define NK2SEARCHFILEDIALOG_H

#include <qdialog.h>
#include <qstring.h>
#include <qstringlist.h>

class QLabel;
class QVBoxLayout;

class NK2SearchFileDialog : public QDialog
{
    Q_OBJECT
public:
    NK2SearchFileDialog(QWidget *parent, const char *name = 0);
    ~NK2SearchFileDialog();

    // Starts searching the directories in paths on a new thread (no-op while running).
    void start(const QStringList &paths, const QString &ext);
    void getSearchResult(QStringList &result);
    // The thread body: searches the queued directories until done or stopped.
    void run();

public slots:
    void updateInfo();
    void stop();

signals:
    void oneFileHaveFound(const QString &);

protected:
    void timerEvent(QTimerEvent *e);
    void closeEvent(QCloseEvent *e);
    void keyPressEvent(QKeyEvent *e);

private:
    void initUI();
    QString getShortPathInfo(const QString &path);
    void searchDir(const QString &dir);

    QLabel *m_titleLabel;
    QLabel *m_infoLabel;
    QVBoxLayout *m_layout;
    QString m_info;             // the path being searched (guarded by a mutex)
    QString m_shownInfo;        // m_info as last shown in m_infoLabel
    QStringList m_paths;        // directories still to search
    QString m_ext;              // set by start(), unused
    QStringList m_result;       // the files found
    int m_updateTimer;
    int m_finishTimer;
};

#endif // NK2SEARCHFILEDIALOG_H
