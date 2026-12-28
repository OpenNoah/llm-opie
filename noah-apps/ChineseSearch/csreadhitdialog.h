// CSReadHitDialog: asked when a book with bookmarks is opened: read from the beginning
// (reject) or pick a bookmark (accept). A row of '>' grows each second; after 20 seconds
// the dialog closes as "from the beginning".
//
// Reconstructed from the ChineseSearch binary. Function names are the vendor's (dynamic
// symbols); member and parameter names ours.

#ifndef CSREADHITDIALOG_H
#define CSREADHITDIALOG_H

#include "nk2dialog.h"
#include "cspublic.h"

class QFrame;
class QVBoxLayout;
class QPushButton;
class QLabel;
class QTimer;

class CSReadHitDialog : public NK2Dialog
{
    Q_OBJECT
public:
    CSReadHitDialog(QWidget *parent = 0, const char *name = 0);
    ~CSReadHitDialog();

private slots:
    void incProgress();

protected:
    virtual void keyPressEvent(QKeyEvent *e);

private:
    void initUI();

    QFrame *m_frame;
    QVBoxLayout *m_layout;
    QPushButton *m_btnBegin;
    QPushButton *m_btnBookmark;
    QLabel *m_progress;
    QTimer *m_timer;
    int m_ticks;
};

#endif
