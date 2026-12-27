// YccOverMassageBox: a message with a picture that closes by itself.

#ifndef YCCOVERMASSAGEBOX_H
#define YCCOVERMASSAGEBOX_H

#include <qdialog.h>
#include <qstring.h>

class QLabel;

class YccOverMassageBox : public QDialog
{
    Q_OBJECT
public:
    YccOverMassageBox(QWidget *parent = 0, const char *name = 0);
    ~YccOverMassageBox();

    /* msec 0: three seconds */
    void autoTiShi(QString text, int msec);         // right
    void autoTiShiError(QString text, int msec);    // wrong

private:
    QLabel *m_icon;                 // +168
    QLabel *m_label;                // +172
};

#endif
