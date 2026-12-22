/*
 * studydisplay.h: StudyDisplay, the window with the texts of one attribute of
 * an entry (0x510c bytes).
 */
#ifndef STUDYDISPLAY_H
#define STUDYDISPLAY_H

#include <qrect.h>
#include <qpoint.h>
#include <nmqwidget.h>
#include <nmqtextview.h>
#include "studydata.h"

class QLabel;
class QPopupMenu;

class StudyDisplay : public NMQWidget
{
    Q_OBJECT
public:
    /* text: the attribute's first text as HTML. attr: its index.
       hasTaskBar is not used. */
    StudyDisplay(QString text, int attr, QWidget *parent = 0, const char *name = 0,
                 WFlags f = 0, bool hasTaskBar = FALSE);
    ~StudyDisplay();

    /* Title-bar buttons 4 (next text) and 5 (previous text). */
    virtual QImage GetButtonImage(WindowDecorationInterface::Button b, int state) const;
    virtual void ButtonClicked(WindowDecorationInterface::Button b);
    virtual int GetButtonIntervalWidth(WindowDecorationInterface::Button b);
    virtual QString GetButtonTip(WindowDecorationInterface::Button b);
    virtual int GetButtonWidth(WindowDecorationInterface::Button b);

    void display(QString &text);
    QString displayContent(unsigned int index);
    void soundTTS(QString text, unsigned char flag);    /* flag is not used */

signals:
    void AttrIndexChanged();

public slots:
    void procPrev();
    void procNext();
    QString parseString(const QString s, const QChar mark);
    bool isFirstAttrFlag() const;
    bool isLastAttrFlag() const;
    void handleTextSelected(const QString &text, const QRect &rect, const QPoint &pos,
                            NMQTextView::TextSelectionMethod method);
    void procCaptureWord();
    void proSelTextTTS();
    void procPopupMenu();
    void procPopupMenuHide();
    void procTranslate();
    void Study_TTSSetMode(const char *text);

protected:
    virtual bool event(QEvent *e);
    virtual void closeEvent(QCloseEvent *e);

private:
    QPopupMenu *m_menu;             /* +0xc8 */
    NMQTextView *m_view;            /* +0xcc */
    QString m_text;                 /* +0xd0 the first text */
    int m_count;                    /* +0xd4 number of texts */
    int m_current;                  /* +0xd8 */
    int m_attr;                     /* +0xdc */
    QString m_title;                /* +0xe0 */
    QString m_content;              /* +0xe4 the text shown */
    QLabel *m_label;                /* +0xe8 */
    char m_buf[CB_TEXT_SIZE];       /* +0xec */
    QString m_string;               /* +0x50ec */
    QString m_selected;             /* +0x50f0 */
    QRect m_selRect;                /* +0x50f4 */
    QPoint m_selPos;                /* +0x5104 */
};

#endif
