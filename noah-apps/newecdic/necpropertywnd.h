/*
 * necpropertywnd.h: NECPropertyWnd, the attribute list window (the
 * attribute kinds that are lists of words) or attribute text window.
 *
 * Reconstructed from the vendor binary. Member offsets are the vendor's
 * (sizeof 220); names are ours.
 */
#ifndef NECPROPERTYWND_H
#define NECPROPERTYWND_H

#include <nmqwidget.h>
#include "nmgui.h"
#include "necfont.h"

class QLabel;
class QListBox;
class QListBoxItem;

class NECPropertyWnd : public NMQWidget
{
    Q_OBJECT
public:
    NECPropertyWnd(QWidget *parent = 0, const char *name = 0, WFlags f = 0, bool hasTaskBar = FALSE);
    ~NECPropertyWnd();
    void initWordList();
    void initTextView();
    void magButtonClicked();
    void procTtsPressed();

    virtual QImage GetButtonImage(WindowDecorationInterface::Button b, int state) const;
    virtual void ButtonClicked(WindowDecorationInterface::Button b);

protected:
    bool event(QEvent *e);
    void closeEvent(QCloseEvent *e);

protected slots:
    void procWordListClicked(QListBoxItem *item);

public:
    NMQTextView *m_pView;           /* +0xc8 */
    QLabel *m_pLabel;               /* +0xcc */
    QListBox *m_pList;              /* +0xd0 */
    short m_fontSize;               /* +0xd4 */
    unsigned char *m_pAttr;         /* +0xd8 the attribute: count byte, then 4-byte entry indexes - 1 */
};

extern NECPropertyWnd *necPropertyWnd;

#endif
