/*
 * ksmainwindow.h: KSMainWindow, the start window: the word and what to search
 * (264 bytes). It owns the result windows.
 */
#ifndef KSMAINWINDOW_H
#define KSMAINWINDOW_H

#include <nmqwidget.h>
#include "ksglobal.h"

class QLineEdit;
class QRadioButton;
class KSSearchDict;
class KSSelectDict;
class KSAttributeWnd;
class KSAttrListWnd;
class KSWaiting;

class KSMainWindow : public NMQWidget
{
    Q_OBJECT
public:
    KSMainWindow(QWidget *parent = 0, const char *name = 0, WFlags f = 0,
                 bool hasTaskBar = FALSE);
    ~KSMainWindow();

    void setSubControlBG(QWidget *w);
    void procSearchByWord();
    void procEnterAttributeWnd();
    void procEnterAttrListWnd();
    /* Show and remove the "searching" picture. */
    void procSearchWating();
    void procSearchFinish();

public slots:
    /* A result window closed: the list window, if any, comes back. */
    void setFocusWnd();
    void procReleased();                /* search */
    void procSetBtnReleased();          /* the settings window */
    void procBoundGroupChange(int id);
    void ShowInputMethod();

protected:
    virtual bool event(QEvent *e);
    virtual void closeEvent(QCloseEvent *e);
    virtual void paintEvent(QPaintEvent *e);
#ifdef NOAH_HOST_RESIZE
    void resizeEvent(QResizeEvent *e);
    int m_dx;                               /* the content is centred */
#endif
    virtual void mousePressEvent(QMouseEvent *e);
    virtual void mouseReleaseEvent(QMouseEvent *e);

private:
    KSSearchDict *m_searchDict;         /* +0xc8 */
    KSSelectDict *m_selectDict;         /* +0xcc */
    KSAttributeWnd *m_attributeWnd;     /* +0xd0 */
    KSAttrListWnd *m_attrListWnd;       /* +0xd4 */
    QLineEdit *m_edit;                  /* +0xd8 */
    int m_unused[4];                    /* +0xdc never set */
    QRadioButton *m_kind[KS_KIND_COUNT];    /* +0xec */
    bool m_searchPressed;               /* +0x100 */
    bool m_setPressed;                  /* +0x101 */
    bool m_isList;                      /* +0x102 the list window was opened */
    bool m_isWaiting;                   /* +0x103 */
    KSWaiting *m_waiting;               /* +0x104 */
};

#endif
