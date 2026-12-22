/*
 * nmtimermsgbox.h: a small message box (icon and text on a background
 * picture) closed by a 2-second timer, 180 bytes.
 */
#ifndef NMTIMERMSGBOX_H
#define NMTIMERMSGBOX_H

#include <qdialog.h>

class QTimer;

class NMTimerMsgBox : public QDialog
{
    Q_OBJECT
public:
    /* Vendor quirk: modal, f and the last flag are not used; the dialog is
       always modal with WStyle_Customize. */
    NMTimerMsgBox(QString background, QString icon, QString caption, QString text,
                  QWidget *parent = 0, const char *name = 0, bool modal = FALSE,
                  WFlags f = WStyle_StaysOnTop, bool autoClose = TRUE);
    ~NMTimerMsgBox();
    static int information(QString background, QString icon, QString caption, QString text);

public slots:
    void procTimeout();

protected:
    void paintEvent(QPaintEvent *);

private:
    QTimer *m_timer;                    /* +0xa8 */
    QString m_icon;                     /* +0xac */
    QString m_text;                     /* +0xb0 */
    static NMTimerMsgBox *m_spMesssageBox;  /* the last box shown */
};

#endif
