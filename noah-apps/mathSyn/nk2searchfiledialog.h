#ifndef NK2SEARCHFILEDIALOG_H
#define NK2SEARCHFILEDIALOG_H

#include <qdialog.h>
#include <qstring.h>
#include <qstringlist.h>

class QCloseEvent;
class QKeyEvent;
class QLabel;
class QTimerEvent;
class QVBoxLayout;
class QWidget;

class NK2SearchFileDialog : public QDialog
{
    Q_OBJECT
public:
    NK2SearchFileDialog(QWidget *parent = 0, const char *name = 0);
    ~NK2SearchFileDialog();
    virtual void closeEvent(QCloseEvent *);
    virtual void keyPressEvent(QKeyEvent *);
    virtual void timerEvent(QTimerEvent *);
    void initUI();
    QString getShortPathInfo(const QString &);
    void searchDir(const QString &);
    void run();
    void start(const QStringList &, const QString &);

public slots:
    void updateInfo();
    void stop();

signals:
    void oneFileHaveFound(const QString &);

public:
    QLabel *m_titleLabel;
    QLabel *m_infoLabel;
    QVBoxLayout *m_layout;
    QString m_info;
    QString m_shownInfo;
    QStringList m_paths;
    QString m_ext;
    int m_updateTimer;
    int m_finishTimer;
};

#endif
