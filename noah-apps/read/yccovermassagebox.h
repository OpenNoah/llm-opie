// YccOverMassageBox: a question with two buttons over the whole screen.

#ifndef YCCOVERMASSAGEBOX_H
#define YCCOVERMASSAGEBOX_H

#include <qpixmap.h>
#include <nmqdialog.h>

class QLabel;
class QVBoxLayout;
class QHBoxLayout;
class yccButton;

class YccOverMassageBox : public NMQDialog
{
    Q_OBJECT
public:
    /* buttons 1: 是 and 否, 2: 提交 and 继续 */
    YccOverMassageBox(QString text, int buttons, QWidget *parent = 0, QString caption = QString::null, bool modal = FALSE, WFlags f = 0,
                      bool hasTaskBar = FALSE);
    ~YccOverMassageBox();

    int getReturn();                // 1: the first button

signals:
    void clickOk();
    void clickCancel();

public slots:
    void clickBut1();
    void clickBut2();

private:
    QPixmap m_iconPix;              // +212
    QPixmap m_normal;               // +228
    QPixmap m_pressed;              // +244
    QPixmap m_pix4;                 // +260
    QPixmap m_pix5;                 // +276
    QPixmap m_pix6;                 // +292
    QVBoxLayout *m_layout;          // +308
    QHBoxLayout *m_layout2;         // +312
    QHBoxLayout *m_layout3;         // +316
    QLabel *m_icon;                 // +320
    QLabel *m_top;                  // +324
    QLabel *m_bottom;               // +328
    QLabel *m_label;                // +332
    yccButton *m_but1;              // +336
    yccButton *m_but2;              // +340
    int m_return;                   // +344
};

#endif
