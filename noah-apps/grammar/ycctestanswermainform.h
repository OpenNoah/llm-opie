// YccTestAnswerMainForm: the questions of a mock exam, with the clock.

#ifndef YCCTESTANSWERMAINFORM_H
#define YCCTESTANSWERMAINFORM_H

#include <qstring.h>
#include <qpixmap.h>
#include <qbuttongroup.h>
#include <nmqdialog.h>

class QVBoxLayout;
class QLabel;
class QCheckBox;
class QTextView;

class YccTestAnswerMainForm : public NMQDialog
{
    Q_OBJECT
public:
    YccTestAnswerMainForm(int test, QWidget *parent = 0, QString title = QString::null, bool modal = FALSE, WFlags f = 0,
                          bool hasTaskBar = FALSE);
    ~YccTestAnswerMainForm();

public slots:
    virtual QImage GetButtonImage(WindowDecorationInterface::Button b, int state) const;
    virtual int GetButtonWidth(WindowDecorationInterface::Button b);
    virtual int GetButtonIntervalWidth(WindowDecorationInterface::Button b);
    virtual void ButtonClicked(WindowDecorationInterface::Button b);
    void click_tijiao();                // hands in
    void changeFontSize();
    void changeCaption();
    void readAndShowOneQuestion();
    void accpeAnswerAndGotoNext(int answer);
    bool getReturn();                   // the user handed in
    void timeOutSlots();                // every minute

protected:
    void closeEvent(QCloseEvent *e);
    void keyPressEvent(QKeyEvent *e);

private:
    QPixmap m_back;                 // +212
    QPixmap m_pix2;                 // +228
    QPixmap m_pix3;                 // +244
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
    QCheckBox *m_boxA;              // +552
    QCheckBox *m_boxB;              // +556
    QCheckBox *m_boxC;              // +560
    QCheckBox *m_boxD;              // +564
    bool m_return;                  // +568
    bool m_asked;                   // +569 the question at the end of the time was shown
    bool m_mayClose;                // +570
};

#endif
