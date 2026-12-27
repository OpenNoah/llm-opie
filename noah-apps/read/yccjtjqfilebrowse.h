// YccJtjqFileBrowse: a text about how to solve questions.

#ifndef YCCJTJQFILEBROWSE_H
#define YCCJTJQFILEBROWSE_H

#include <iostream>
#include <qstring.h>
#include <qpixmap.h>
#include <nmqdialog.h>
#include <nmqtextview.h>

class QHBoxLayout;
class QVBoxLayout;
class nkMyTTS;

class YccJtjqFileBrowse : public NMQDialog
{
    Q_OBJECT
public:
    YccJtjqFileBrowse(unsigned int index, QWidget *parent = 0, QString title = QString::null, bool modal = FALSE, WFlags f = 0,
                      bool hasTaskBar = FALSE);
    ~YccJtjqFileBrowse();

public slots:
    virtual QImage GetButtonImage(WindowDecorationInterface::Button b, int state) const;
    virtual void ButtonClicked(WindowDecorationInterface::Button b);
    virtual int GetButtonIntervalWidth(WindowDecorationInterface::Button b);
    void lastButClk();
    void nextButClk();
    void selectTextToTranslate(const QString &text, const QRect &rect, const QPoint &pos, NMQTextView::TextSelectionMethod method);

protected:
    void closeEvent(QCloseEvent *e);
    void keyPressEvent(QKeyEvent *e);

private:
    void changeFontSize();              // sets the font of fontSize and the text
    void checkToTTS();                  // starts or stops reading aloud

    QVBoxLayout *m_layout;          // +212
    QHBoxLayout *m_layout2;         // +216
    NMQTextView *m_view;            // +220
    nkMyTTS *m_tts;                 // +224
    int m_unused[3];                // +228
};

#endif
