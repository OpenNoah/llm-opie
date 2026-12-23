/*
 * cbasewnd.h: CBaseWnd, the base of graphicdic's list windows and its notice:
 * a white NMQWidget with title buttons of the application's own widths.
 *
 * Reconstructed from the vendor binary. Member offsets are the vendor's
 * (sizeof 208); names are ours.
 */
#ifndef CBASEWND_H
#define CBASEWND_H

#include <nmqwidget.h>

class CBaseWnd : public NMQWidget
{
    Q_OBJECT
public:
    CBaseWnd(QWidget *parent = 0, const char *name = 0, WFlags f = 0, bool hasTaskBar = FALSE);
    ~CBaseWnd();

    virtual QImage GetButtonImage(WindowDecorationInterface::Button b, int state) const;
    virtual void ButtonClicked(WindowDecorationInterface::Button b);
    virtual int GetButtonWidth(WindowDecorationInterface::Button b);
    virtual int GetButtonIntervalWidth(WindowDecorationInterface::Button b);

protected:
    bool event(QEvent *e);
    void paintEvent(QPaintEvent *e);
    void closeEvent(QCloseEvent *e);

private:
    QString m_basePicDir;           /* +0xc8 never used (vendor) */
    int m_unused;                   /* +0xcc never used (vendor) */
};

#endif
