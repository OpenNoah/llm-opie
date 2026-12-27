// YccTishiMassageBox: a hint that closes by itself.

#ifndef YCCTISHIMASSAGEBOX_H
#define YCCTISHIMASSAGEBOX_H

#include <qdialog.h>

class QLabel;

class YccTishiMassageBox : public QDialog
{
    Q_OBJECT
public:
    YccTishiMassageBox(QWidget *parent = 0, const char *name = 0);
    ~YccTishiMassageBox();

    /* Shows text for msec, but at least 3 seconds */
    void autoTiShi(QString text, int msec);
    /* The same with the picture for a wrong answer */
    void autoWrongTiShi(QString text, int msec);

private:
    QLabel *m_icon;                 // +168
    QLabel *m_label;                // +172
};

#endif
