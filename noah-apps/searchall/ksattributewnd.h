/*
 * ksattributewnd.h: KSAttributeWnd, the window with one text: the example
 * sentences of the word, or the entry chosen in KSAttrListWnd (204 bytes).
 */
#ifndef KSATTRIBUTEWND_H
#define KSATTRIBUTEWND_H

#include <nmqwidget.h>
#include "ksglobal.h"
#include "lmddengine.h"

class NMQTextView;

class KSAttributeWnd : public NMQWidget
{
    Q_OBJECT
public:
    KSAttributeWnd(QWidget *parent = 0, const char *name = 0, WFlags f = 0,
                   bool hasTaskBar = FALSE);
    ~KSAttributeWnd();

    void init(unsigned int index);          /* the sentences; index is not used */
    void init(tagIndexMode *mode);          /* the entry */

    void ShowSentenceData();
    void ShowPhraseData(tagIndexMode *mode);
    void ShowSameData(unsigned int index);
    void ShowReverseData(tagIndexMode *mode);

    /* Entries as HTML. */
    QString GetTextFrmLongMan(unsigned int index);
    QString GetTextFrmNewNEC(unsigned int index);
    QString GetTextFrmXH(unsigned int index);
    /* Example sentences as HTML. index is not used. */
    QString GetExampleDataFrmNewNEC(unsigned int index, unsigned int addr);
    QString GetExampleDataFrmLangWen(unsigned int index, tagLmddWord *entry);

protected:
    virtual bool event(QEvent *e);
    virtual void closeEvent(QCloseEvent *e);
    virtual void paintEvent(QPaintEvent *e);

private:
    NMQTextView *m_view;                /* +0xc8 */
};

#endif
