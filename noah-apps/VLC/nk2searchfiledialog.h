#ifndef NK2SEARCHFILEDIALOG_H
#define NK2SEARCHFILEDIALOG_H

#include <qdialog.h>
#include <qstringlist.h>
#include <qvaluelist.h>   /* QValueList — the +188 dir queue
                           * (QStringList : public QValueList<QString>,
                           * qstringlist.h:51. QValueList::operator[]
                           * DETACHes — qvaluelist.h:383 — the
                           * vendor's per-iteration churn; the
                           * 'i <= nodes' assert @qvaluelist.h:284) */

class NK2SearchFileDialog : public QDialog
{
    Q_OBJECT
public:
    NK2SearchFileDialog(QWidget* parent, const char* name = 0);

    ~NK2SearchFileDialog();

    void start(const QStringList& paths, const QString& ext);

public slots:
    void updateInfo();

    void stop();

    void run();

signals:
    void oneFileHaveFound(const QString&);
        /* vendor signal — the found-file emitter */

protected:
    void timerEvent(QTimerEvent*);

    void showEvent(QShowEvent*);

    void closeEvent(QCloseEvent*);

    void keyPressEvent(QKeyEvent*);

private:
    void searchDir(const QString& dir);

    QString getShortPathInfo(const QString& path);

    void initUI();

    class QLabel*   m_label168;
    class QLabel*   m_label172;
    class QVBoxLayout* m_layout176;
    QString         m_info180;
    QString         m_shown184;
    QValueList<QString> m_list188;
    QString         m_ext192;
    int             m_timer196;   /* +196 — timer id #1 (60 ms — start's startTimer(60) → updateInfo) */
    int             m_timer200;   /* +200 — timer id #2 (100 ms — start's startTimer(100) → the state/killTimers/accept path) */
    int             m_state204;   /* +204 — the search state (0/1/2/3 —
                                   * the stop()/timerEvent machine) */
};

#endif /* NK2SEARCHFILEDIALOG_H */