// YccLookFileDataForm: the text that belongs to the questions, opened from the answer windows.

#ifndef YCCLOOKFILEDATAFORM_H
#define YCCLOOKFILEDATAFORM_H

#include <iostream>
#include <qpixmap.h>
#include <qstring.h>
#include <nmqdialog.h>
#include <nmqtextview.h>

class QVBoxLayout;
class QLabel;
class yccButton;

class YccLookFileDataForm : public NMQDialog
{
    Q_OBJECT
public:
    /* kind 0: with the button to hand in; else only the font size */
    YccLookFileDataForm(int kind, QWidget *parent = 0, QString title = QString::null, bool modal = FALSE, WFlags f = 0,
                        bool hasTaskBar = FALSE);
    ~YccLookFileDataForm();

public slots:
    virtual QImage GetButtonImage(WindowDecorationInterface::Button b, int state) const;
    virtual int GetButtonWidth(WindowDecorationInterface::Button b);
    virtual int GetButtonIntervalWidth(WindowDecorationInterface::Button b);
    virtual void ButtonClicked(WindowDecorationInterface::Button b);
    void changeFontSize();
    int getReturn();                    // 1: the user handed the exam in
    void selectTextToTranslate(const QString &text, const QRect &rect, const QPoint &pos, NMQTextView::TextSelectionMethod method);

private:
    QVBoxLayout *m_layout;          // +212
    NMQTextView *m_view;            // +216
    QPixmap m_back;                 // +220
    QPixmap m_normal;               // +236
    QPixmap m_pressed;              // +252
    QLabel *m_bar;                  // +268
    yccButton *m_close;             // +272
    int m_return;                   // +276
};

#endif
