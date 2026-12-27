// YccFileBrowse: the text of a point of grammar; from here to its exercises and examples.

#ifndef YCCFILEBROWSE_H
#define YCCFILEBROWSE_H

#include <qstring.h>
#include <nmqdialog.h>
#include <nmqtextview.h>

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
    void clickToExplain();              // to the examples
    void clickToExe();                  // to the exercises
    void checkToTTS();                  // starts or stops reading aloud
    void closeEvent(QCloseEvent *e);
    void selectTextToTranslate(const QString &text, const QRect &rect, const QPoint &pos, NMQTextView::TextSelectionMethod method);

protected:
    void keyPressEvent(QKeyEvent *e);

private:
    int readAndShow(int file);
    /* num different numbers below max; size: of the array */
    int choiceQuestion(unsigned int max, unsigned int num, unsigned int *list, unsigned int size);
    void changeFontSize();              // sets the font of fontSize and the text

    NMQTextView *m_view;            // +212
    nkMyTTS *m_tts;                 // +216
    int m_unused;                   // +220
};

#endif
