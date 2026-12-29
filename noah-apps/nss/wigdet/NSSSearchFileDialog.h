#ifndef NSSSEARCHFILEDIALOG_H
#define NSSSEARCHFILEDIALOG_H

#include <pthread.h>
#include <vector>
#include <qdialog.h>
#include <qstring.h>
#include <qstringlist.h>

class QLabel;
class QVBoxLayout;

// Looks for files on a thread of its own, with "find", and shows the directory it is in.
class NSSSearchFileDialog : public QDialog
{
    Q_OBJECT
public:
    NSSSearchFileDialog( QWidget *parent = 0, const char *name = 0 );
    ~NSSSearchFileDialog();

    int exec();
    void start( const QStringList &dirs, const QString &pattern, bool subDirs );
    void run();
    QStringList getFindedFiles();

signals:
    void oneFileHaveFound( const QString & );

public slots:
    void stop();

protected:
    virtual void customEvent( QCustomEvent *e );
    virtual void keyPressEvent( QKeyEvent *e );
    virtual void closeEvent( QCloseEvent *e );
    virtual void timerEvent( QTimerEvent *e );

private slots:
    void showMessgae();
    void closeWin();

private:
    void initUI();
    QString getShortPathInfo( const QString &path );
    std::vector<const char *> getlist( const char *file );
    void searchDir( const char *dir );
    void clearNSSStringList( std::vector<const char *> &list );
    QStringList NSSStringListToQStribglist( std::vector<const char *> &list );
    std::vector<const char *> QStribglistToNSSStringList( const QStringList &list );

    QString                   m_text;
    int                       m_reserved;
    QLabel                   *m_pLabel;
    QVBoxLayout              *m_pLayout;
    std::vector<const char *> m_files;
    std::vector<const char *> m_dirs;
    char                     *m_pPattern;
    int                       m_textTimer;
    int                       m_endTimer;
    bool                      m_bNoSubDirs;
    bool                      m_bStop;
    pthread_mutex_t           m_mutex;
    char                      m_current[256];   // the directory being searched
};

#endif
