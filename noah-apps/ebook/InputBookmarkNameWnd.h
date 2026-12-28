/*
 * InputBookmarkNameWnd.h: InputBookmarkNameWnd, the input of a new name for a bookmark.
 *
 * Reconstructed from the vendor binary (220 bytes); member names are ours.
 */
#ifndef INPUTBOOKMARKNAMEWND_H
#define INPUTBOOKMARKNAMEWND_H

#include "AbstractWnd.h"
#include "commonfuncs.h"

class InputBookmarkNameWnd : public AbstractWnd
{
    Q_OBJECT
public:
    InputBookmarkNameWnd(QWidget *parent = 0, bool hasTaskBar = true);
    ~InputBookmarkNameWnd();
    E_WndFlag Flag();
    int Activate();
    int Unactivate();
    void SetBookmark(T_Bookmark *bookmark, char *name);

public slots:
    void procOk();
    void procBack();
    void SlotsTextChanged(const QString &text);

protected:
    bool eventFilter(QObject *o, QEvent *e);
    void keyPressEvent(QKeyEvent *e);
    void paintEvent(QPaintEvent *e);
    void closeEvent(QCloseEvent *e)
    {
        m_state = 1;
        m_deleted = FALSE;
        procBack();
        e->accept();
    }

private:
    NMLineEdit *m_edit;
    T_Bookmark *m_bookmark;
    int m_state;                        /* 1: empty, the back key closes; 2: it deletes */
    bool m_deleted;
    NMQPushButton *m_button;
};

#endif
