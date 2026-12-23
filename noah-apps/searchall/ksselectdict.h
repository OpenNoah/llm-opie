/*
 * ksselectdict.h: KSSelectDict, the settings window: which dictionaries to
 * search (228 bytes).
 */
#ifndef KSSELECTDICT_H
#define KSSELECTDICT_H

#include <nmqwidget.h>
#include "ksglobal.h"

class QButtonGroup;
class QRadioButton;
class QScrollView;

typedef unsigned char UINT8;

class KSSelectDict : public NMQWidget
{
    Q_OBJECT
public:
    KSSelectDict(QWidget *parent = 0, const char *name = 0, WFlags f = 0,
                 bool hasTaskBar = FALSE);
    ~KSSelectDict();

    void setSubControlBG(QWidget *w);
    void insertItem();
    void RefreshDictList();             /* the check boxes -> the settings */

public slots:
    void procGroupChange();
    /* mode KS_MODE_SELECTED: the check boxes can be changed. */
    void ActiveDictListActive(UINT8 mode);

protected:
    virtual bool event(QEvent *e);
    virtual void closeEvent(QCloseEvent *e);
    virtual void paintEvent(QPaintEvent *e);
#ifdef NOAH_HOST_RESIZE
    void resizeEvent(QResizeEvent *e);
#endif

private:
    QScrollView *m_scroll;              /* +0xc8 */
    QButtonGroup *m_modeGroup;          /* +0xcc */
    QButtonGroup *m_dictGroup;          /* +0xd0 */
    unsigned short m_unused;            /* +0xd4 */
    QRadioButton *m_default;            /* +0xd8 */
    QRadioButton *m_all;                /* +0xdc */
    QRadioButton *m_selected;           /* +0xe0 */
};

#endif
