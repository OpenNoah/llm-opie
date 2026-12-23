/*
 * wbworddetailwnd.cpp: WBWordDetailWnd (see wbworddetailwnd.h).
 *
 * Reconstructed from the vendor binary.
 */
#include <qtextview.h>
#include <qpixmap.h>
#include <qevent.h>
#include "wbworddetailwnd.h"
#include "nmcommonwidget.h"

WBWordDetailWnd::WBWordDetailWnd(QWidget *parent, const char *name)
    : NMQWidget(parent, name, WType_TopLevel | WStyle_Dialog, FALSE)
{
    setCaption(tr("wordbook"));
    setBackgroundPixmap(QPixmap(Dict_qembed_findData(Dict_qembed_findData("/pics/np1000/dict/NP_WORDBOOK_BG.png").latin1())));
    m_view = new QTextView(this);
    m_view->setGeometry(0, 0, 320, 216);
    showMaximized();
}

void WBWordDetailWnd::keyPressEvent(QKeyEvent *e)
{
    if (e->key() == Key_Return)
        close();
    qDebug("======%x========\n", e->key());
}

WBWordDetailWnd::~WBWordDetailWnd()
{
}

void WBWordDetailWnd::refresh()
{
}
