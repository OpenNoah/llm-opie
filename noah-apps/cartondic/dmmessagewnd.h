/*
 * dmmessagewnd.h: DMMessageWnd, the notice cartondic shows instead of the
 * dictionary when it finds no data file.
 *
 * Reconstructed from the vendor binary. Member offsets are the vendor's
 * (sizeof 212); names are ours.
 */
#ifndef DMMESSAGEWND_H
#define DMMESSAGEWND_H

#include <nmqwidget.h>

class QLabel;

class DMMessageWnd : public NMQWidget
{
    Q_OBJECT
public:
    DMMessageWnd(QWidget *parent = 0, const char *name = 0, WFlags f = 0);
    ~DMMessageWnd();

    void show(QString text);
    void close();

protected:
    void paintEvent(QPaintEvent *e);
    void closeEvent(QCloseEvent *e);

private:
    QLabel *m_pLabel;               /* +0xc8 */
    QString m_picDir;               /* +0xcc never read (vendor) */
    QString m_text;                 /* +0xd0 never read (vendor) */
};

#endif
