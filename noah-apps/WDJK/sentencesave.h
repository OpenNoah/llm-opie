// Saves sentences into a favourite, in a thread.

#ifndef SENTENCESAVE_H
#define SENTENCESAVE_H

#include <qdialog.h>
#include <qlabel.h>
#include <qstring.h>
#include <qtimer.h>
#include "clistview.h"

class CReName;

class SentenceSave : public QDialog
{
    Q_OBJECT
public:
    SentenceSave(QString sentences, CListView *listView, QWidget *parent = 0, const char *name = 0);
    ~SentenceSave();
    void exec();
    CListView *getPlistView();
    QString getString();
    static bool threadStop;             // set by the thread at its end
protected:
    void keyPressEvent(QKeyEvent *e);
private slots:
    void timeout();
private:
    void initUI();

    QTimer    *m_pTimer;
    bool       m_close;                 // stays false (vendor)
    QLabel    *m_pLabel;
    QString    m_sentences;
    CListView *m_pListView;
    CReName   *m_pRename;
};

#endif // SENTENCESAVE_H
