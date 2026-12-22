/*
 * studydisplaytext.cpp: see studydisplaytext.h. Reconstructed from the vendor
 * library (NP1501, g++ 4.1.2).
 */
#include <qapplication.h>
#include "studydisplaytext.h"
#ifdef NOAH_HOST_RESIZE
#include <qpe/noahpage.h>
#endif
#include "mynmqtextview.h"

void StudyDisplayText::createWidget()
{
    m_view = new MyNMQTextView(this);
    m_view->setGeometry(0, 0, 320, 214);
    m_view->setTextFormat(RichText);
    m_view->setBackgroundColor(white);
    m_view->setHScrollBarMode(QScrollView::AlwaysOff);
    m_view->setVScrollBarMode(QScrollView::Auto);
    setFocusProxy(m_view);
    m_view->setText(m_text);
#ifdef NOAH_HOST_RESIZE
    (new NoahPage(this))->add(m_view, 0, 0, NoahPage::End, NoahPage::End);
#endif
    show();
}

StudyDisplayText::~StudyDisplayText()
{
    if (m_view) {
        delete m_view;
        m_view = 0;
    }
}

StudyDisplayText::StudyDisplayText(QString text, QWidget *parent, const char *name,
                                   bool modal, WFlags f, bool hasTaskBar)
    : NMQDialog(parent, name, modal, f, hasTaskBar)
{
    setCaption(QObject::tr("entend study"));     /* Vendor bug: for "extend study" */
    qt_vendor_reserved = TRUE;
    setBackgroundColor(white);
    clearWFlags(WStyle_Minimize);
    m_text = text;
    createWidget();
}

bool StudyDisplayText::event(QEvent *e)
{
    if (e->type() == QEvent::Accel) {
        QKeyEvent *key = (QKeyEvent *)e;
        QKeyEvent *ev;
        switch (key->key()) {
        case Key_Escape:
            close();
            break;
        case Key_Left:
        case Key_F9:
            ev = new QKeyEvent(QEvent::KeyPress, Key_Prior, key->ascii(), key->state());
            QApplication::postEvent(m_view, ev);
            return TRUE;
        case Key_Right:
        case Key_F10:
            ev = new QKeyEvent(QEvent::KeyPress, Key_Next, key->ascii(), key->state());
            QApplication::postEvent(m_view, ev);
            return TRUE;
        }
    }
    return NMQDialog::event(e);
}
