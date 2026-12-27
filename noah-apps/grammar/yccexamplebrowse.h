// YccExampleBrowse: the examples of a point of grammar, with the explanation on request.

#ifndef YCCEXAMPLEBROWSE_H
#define YCCEXAMPLEBROWSE_H

#include <qstring.h>
#include <qpixmap.h>
#include <nmqdialog.h>

class QLabel;
class QTextView;
class QVBoxLayout;
class yccButton;

class YccExampleBrowse : public NMQDialog
{
    Q_OBJECT
public:
    YccExampleBrowse(QWidget *parent = 0, QString title = QString::null, bool modal = FALSE, WFlags f = 0, bool hasTaskBar = FALSE);
    ~YccExampleBrowse();

public slots:
    virtual QImage GetButtonImage(WindowDecorationInterface::Button b, int state) const;
    virtual int GetButtonWidth(WindowDecorationInterface::Button b);
    virtual int GetButtonIntervalWidth(WindowDecorationInterface::Button b);
    virtual void ButtonClicked(WindowDecorationInterface::Button b);
    void click_look();                  // shows the explanation too
    void changeTitle();                 // the buttons for the question before and after
    void readAndShowOneQuestion();
    void changeFontSize();

protected:
    void keyPressEvent(QKeyEvent *e);

private:
    QPixmap m_back;                 // +212
    QPixmap m_lookPix;              // +228
    QPixmap m_lookClkPix;           // +244
    QPixmap m_pix4;                 // +260
    bool m_hasLast;                 // +276
    bool m_hasNext;                 // +277
    QVBoxLayout *m_layout;          // +280
    QTextView *m_view;              // +284
    QLabel *m_bar;                  // +288
    yccButton *m_look;              // +292
    bool m_parse;                   // +296 the explanation is shown
};

#endif
