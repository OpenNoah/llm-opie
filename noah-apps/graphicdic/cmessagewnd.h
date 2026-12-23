/*
 * cmessagewnd.h: CMessageWnd, the notice graphicdic shows instead of the
 * dictionary when it finds no data file.
 *
 * Reconstructed from the vendor binary. Member offsets are the vendor's
 * (sizeof 220); names are ours.
 */
#ifndef CMESSAGEWND_H
#define CMESSAGEWND_H

#include "cbasewnd.h"

class QLabel;

class CMessageWnd : public CBaseWnd
{
    Q_OBJECT
public:
    CMessageWnd(QWidget *parent = 0, const char *name = 0, WFlags f = 0);
    ~CMessageWnd();

    void show(QString text);
    void close();

protected:
    void paintEvent(QPaintEvent *e);
    void closeEvent(QCloseEvent *e);

private:
    QLabel *m_pLabel;               /* +0xd0 */
    QString m_picDir;               /* +0xd4 never read (vendor) */
    QString m_text;                 /* +0xd8 never read (vendor) */
};

#endif
