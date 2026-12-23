/*
 * cmessagewnd.h: CMessageWnd, a notice of half a second in the middle of the
 * screen.
 *
 * Reconstructed from the vendor binary. Member offsets are the vendor's
 * (sizeof 168); names are ours.
 */
#ifndef CMESSAGEWND_H
#define CMESSAGEWND_H

#include <qwidget.h>

class QTimer;

class CMessageWnd : public QWidget
{
    Q_OBJECT
public:
    CMessageWnd(QWidget *parent = 0, const char *name = 0, WFlags f = 0);
    ~CMessageWnd();

public slots:
    void ShowTimeLen();
    void ShowMessage(QString text);
    virtual void close();

protected:
    void paintEvent(QPaintEvent *e);

private:
    QTimer *m_pTimer;               /* +0x9c 500 ms: ShowTimeLen */
    QString m_picDir;               /* +0xa0 never read (vendor) */
    QString m_text;                 /* +0xa4 */
};

#endif
