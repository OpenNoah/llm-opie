// YccFileBrowse: the texts of an exercise, one after the other.

#ifndef YCCFILEBROWSE_H
#define YCCFILEBROWSE_H

#include <iostream>
#include <qstring.h>
#include <qpixmap.h>
#include <nmqdialog.h>
#include <nmqtextview.h>

class QHBoxLayout;
class QVBoxLayout;
class QLabel;
class QComboBox;
class yccButton;
class nkMyTTS;

class YccFileBrowse : public NMQDialog
{
    Q_OBJECT
public:
    YccFileBrowse(unsigned int index, QWidget *parent = 0, QString title = QString::null, bool modal = FALSE, WFlags f = 0,
                  bool hasTaskBar = FALSE);
    ~YccFileBrowse();

public slots:
    virtual QImage GetButtonImage(WindowDecorationInterface::Button b, int state) const;
    virtual void ButtonClicked(WindowDecorationInterface::Button b);
    virtual int GetButtonWidth(WindowDecorationInterface::Button b);
    virtual int GetButtonIntervalWidth(WindowDecorationInterface::Button b);
    void showTau();                     // enables the buttons for the text before and after
    void lastButClk();
    void nextButClk();
    void comboxClk(int index);
    void selectTextToTranslate(const QString &text, const QRect &rect, const QPoint &pos, NMQTextView::TextSelectionMethod method);

signals:
    void sendPutinSignals();

protected:
    void closeEvent(QCloseEvent *e);
    void keyPressEvent(QKeyEvent *e);

private:
    int readAndShow(int file);
    void clickToQnswer();               // to the questions
    void changeFontSize();              // sets the font of fontSize and the text
    void checkToTTS();                  // starts or stops reading aloud

    QVBoxLayout *m_layout;          // +212
    QHBoxLayout *m_barLayout;       // +216
    NMQTextView *m_view;            // +220
    nkMyTTS *m_tts;                 // +224
    QLabel *m_bar;                  // +228
    QLabel *m_number;               // +232 "第n篇"
    QLabel *m_total;                // +236 "共n篇"
    QLabel *m_jump;                 // +240
    QLabel *m_pian;                 // +244
    yccButton *m_last;              // +248
    yccButton *m_next;              // +252
    QComboBox *m_combo;             // +256
    int m_unused;                   // +260
    int m_unused2[2];               // +264 RE: never used
};

#endif
