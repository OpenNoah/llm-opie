// YccAnswerMainForm: the exercises, one after the other, answered with A to D.

#ifndef YCCANSWERMAINFORM_H
#define YCCANSWERMAINFORM_H

#include <qstring.h>
#include <qpixmap.h>
#include <qbuttongroup.h>
#include <nmqdialog.h>

class QVBoxLayout;
class QLabel;
class QCheckBox;
class QTextView;
class yccButton;

class YccAnswerMainForm : public NMQDialog
{
    Q_OBJECT
public:
    YccAnswerMainForm(QWidget *parent = 0, QString title = QString::null, bool modal = FALSE, WFlags f = 0, bool hasTaskBar = FALSE);
    ~YccAnswerMainForm();

public slots:
    virtual QImage GetButtonImage(WindowDecorationInterface::Button b, int state) const;
    virtual int GetButtonWidth(WindowDecorationInterface::Button b);
    virtual int GetButtonIntervalWidth(WindowDecorationInterface::Button b);
    virtual void ButtonClicked(WindowDecorationInterface::Button b);
    void click_look();                  // takes the answer
    void changeCaption();
    void readAndShowOneQuestion();
    void accpeAnswerAndGotoNext(int answer);
    void changeFontSize();
    void resizeEvent(QResizeEvent *e);

signals:
    void oneTestOver(int file);

private:
    QPixmap m_back;                 // +212
    QPixmap m_okPix;                // +228
    QPixmap m_okClkPix;             // +244
    QPixmap m_pix4;                 // +260
    QVBoxLayout *m_layout;          // +276
    QTextView *m_view;              // +280
    QButtonGroup m_group;           // +284
    QLabel *m_bar;                  // +528
    QLabel *m_label;                // +532 "请选择:"
    QLabel *m_labA;                 // +536
    QLabel *m_labB;                 // +540
    QLabel *m_labC;                 // +544
    QLabel *m_labD;                 // +548
    yccButton *m_ok;                // +552
    QCheckBox *m_boxA;              // +556
    QCheckBox *m_boxB;              // +560
    QCheckBox *m_boxC;              // +564
    QCheckBox *m_boxD;              // +568
};

#endif
