/*
 * attrdisplay.h: GCAttrDisplay, the attribute window of an ancientchi
 * entry: one attribute (g_GC_imageIndex) or all of them, with zoom.
 *
 * Reconstructed from the vendor binary. Member offsets are the vendor's
 * (sizeof 220); names are ours.
 */
#ifndef ATTRDISPLAY_H
#define ATTRDISPLAY_H

#include <qrect.h>
#include <qpoint.h>
#include <nmqwidget.h>
#include "nmgui.h"
#include "nmcommonwidget.h"
#include "gcglobal.h"

class TranslateCanceler;

class GCAttrDisplay : public NMQWidget
{
    Q_OBJECT
public:
    GCAttrDisplay(QWidget *parent = 0, const char *name = 0, WFlags f = 0, bool hasTaskBar = FALSE);
    ~GCAttrDisplay();

    void display(unsigned short index);
    void delSomechar(char *s);
    QString buttonTip(WindowDecorationInterface::Button b, const QString &tip);

    virtual QImage GetButtonImage(WindowDecorationInterface::Button b, int state) const;
    virtual void ButtonClicked(WindowDecorationInterface::Button b);
    virtual int GetButtonIntervalWidth(WindowDecorationInterface::Button b);
    virtual int GetButtonWidth(WindowDecorationInterface::Button b);
    virtual QString GetButtonTip(WindowDecorationInterface::Button b);

protected:
    bool event(QEvent *e);
    void closeEvent(QCloseEvent *e);

public slots:
    void procZoom();
    void handleTextSelected(const QString &text, const QRect &rect, const QPoint &pos,
                            NMQTextView::TextSelectionMethod method);
    void procTranslate();

private:
    NMQTextView *m_pView;           /* +0xc8 */
    NMWndFooter *m_pFooter;         /* +0xcc */
    unsigned short m_fontSize;      /* +0xd0 16 or 24 */
    TranslateCanceler *m_pCanceler; /* +0xd4 */
    QString m_selText;              /* +0xd8 */
};

#endif
