// The box shown while the search thread works.

#ifndef WDJKWAITING_H
#define WDJKWAITING_H

#include <qdialog.h>
#include <qlabel.h>
#include <qtimer.h>

class WDJKWaiting : public QDialog
{
    Q_OBJECT
public:
    WDJKWaiting(QWidget *parent = 0, const char *name = 0);
    ~WDJKWaiting();
    void setKeyWord(char *keyword);
    void exec();
    static bool threadStop;             // set by the thread at its end
protected:
    void keyPressEvent(QKeyEvent *e);
private slots:
    void timeout();
private:
    friend void *SearchThread(void *arg);
    void initUI();

    int     m_reserved;                 // not used (vendor)
    char   *m_pKeyWord;
    char   *m_pDictPath;
    QTimer *m_pTimer;
    bool    m_notFound;
    QLabel *m_pLabel;
};

#endif // WDJKWAITING_H
