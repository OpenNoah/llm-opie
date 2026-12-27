// YccAnswerMainForm: the questions of a text, one after the other, answered with A to D.

#ifndef YCCANSWERMAINFORM_H
#define YCCANSWERMAINFORM_H

#include <iostream>
#include <qstring.h>
#include <qpixmap.h>
#include <qbuttongroup.h>
#include <nmqdialog.h>
#include <nmqtextview.h>

class QVBoxLayout;
class QLabel;
class QCheckBox;
class yccButton;

class YccAnswerMainForm : public NMQDialog
{
    Q_OBJECT
public:
    /* keep: go on with the answers given before */
    YccAnswerMainForm(QWidget *parent = 0, bool keep = FALSE, QString title = QString::null, bool modal = FALSE, WFlags f = 0,
                      bool hasTaskBar = FALSE);
    ~YccAnswerMainForm();

    bool getReturn();                   // the user handed the exam in
    bool isLookFile();                  // the user wants to see the text

public slots:
    virtual QImage GetButtonImage(WindowDecorationInterface::Button b, int state) const;
    virtual int GetButtonWidth(WindowDecorationInterface::Button b);
    virtual int GetButtonIntervalWidth(WindowDecorationInterface::Button b);
    virtual void ButtonClicked(WindowDecorationInterface::Button b);
    void click_look();
    void click_tijiao();
    void changeTitle();
    void changeCaption();
    void readAndShowOneQuestion();
    void accpeAnswerAndGotoNext(int answer);
    void changeFontSize();
    void selectTextToTranslate(const QString &text, const QRect &rect, const QPoint &pos, NMQTextView::TextSelectionMethod method);

signals:
    void oneTestOver(int file);

private:
    bool m_asked;                   // +210 the question at the end was shown
    QString m_str1;                 // +212
    QString m_str2;                 // +216
    QPixmap m_back;                 // +220
    QPixmap m_lookPix;              // +236
    QPixmap m_lookClkPix;           // +252
    QPixmap m_pix4;                 // +268
    int m_unused;                   // +284
    QVBoxLayout *m_layout;          // +288
    NMQTextView *m_view;            // +292
    QButtonGroup m_group;           // +296
    QLabel *m_bar;                  // +540
    QLabel *m_label;                // +544 "请选择:"
    QLabel *m_labA;                 // +548
    QLabel *m_labB;                 // +552
    QLabel *m_labC;                 // +556
    QLabel *m_labD;                 // +560
    yccButton *m_look;              // +564
    QCheckBox *m_boxA;              // +568
    QCheckBox *m_boxB;              // +572
    QCheckBox *m_boxC;              // +576
    QCheckBox *m_boxD;              // +580
    bool m_return;                  // +584
    bool m_lookFile;                // +585
};

#endif
