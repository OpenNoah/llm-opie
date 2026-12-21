/*
 * attrdisplay.cpp: GCAttrDisplay, the attribute window (see attrdisplay.h).
 *
 * Reconstructed from the vendor binary.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <qfont.h>
#include <qtextcodec.h>
#include <qwsmanager_qws.h>
#include <qapplication.h>
#include "attrdisplay.h"
#include "translatecanceler_v2.h"
#include "captureword.h"
#include "dictquery.h"
#include "dictengine.h"
#include "dictdataparser.h"

/* One attribute's text (GCGetAttrContent). */
static char s_attrBuf[1200];

int GCAttrDisplay::GetButtonIntervalWidth(WindowDecorationInterface::Button)
{
    return 1;
}

int GCAttrDisplay::GetButtonWidth(WindowDecorationInterface::Button)
{
    return 21;
}

/* Attribute index (1-based) of the entry's attributes, or all of them
   (0), numbered when there are more than one. The parser is never
   deleted (vendor); each branch sets the view itself (the form that
   compiles to the vendor code). The bold tag is closed with "<\b>" (a
   backspace, vendor). */
void GCAttrDisplay::display(unsigned short index)
{
    unsigned short num = 0;
    QString dir = g_GC_opiepath + "/pics/np1000/dict/";
    GCParser *parser = new GCParser(dir, m_fontSize);
    int ok = GCGetAttrNum(g_GC_lAttrAddr, &num);
    if (ok == 0 || num < index)
        return;
    if (index == 0) {
        QString text;
        for (int i = 1; i <= num; i++) {
            if (num != 1)
                text += QString("%1%2%3%4%5").arg(QString("&nbsp;&nbsp;")).arg(QString("<b>")).arg(i)
                            .arg(QString("<\b>")).arg(QString("."));
            else
                text += QString("%1").arg(QString("&nbsp;&nbsp;"));
            GCGetAttrContent(g_GC_lAttrAddr, i, s_attrBuf, 1200);
            delSomechar(s_attrBuf);
            text += QTextCodec::codecForName("gbk")->toUnicode(s_attrBuf) + "<br>";
        }
        m_pView->setText(parser->ylBufferParse(text));
    } else {
        QString text;
        GCGetAttrContent(g_GC_lAttrAddr, index, s_attrBuf, 1200);
        delSomechar(s_attrBuf);
        text += QString("%1").arg(QString("&nbsp;&nbsp;")) + QTextCodec::codecForName("gbk")->toUnicode(s_attrBuf)
                + "<br>";
        m_pView->setText(parser->ylBufferParse(text));
    }
}

QString GCAttrDisplay::GetButtonTip(WindowDecorationInterface::Button b)
{
    QString tip("");
    if (b == WindowDecorationInterface::ExtraA)
        tip = QObject::tr("Click to zoom in/out.");
    else
        tip = NMTitleButtonsInterface::GetButtonTip(b);
    return tip;
}

void GCAttrDisplay::closeEvent(QCloseEvent *e)
{
    m_pCanceler->m_bReported = TRUE;
    QWidget::closeEvent(e);
}

/* Left/Right and F9/F10 page the view. */
bool GCAttrDisplay::event(QEvent *e)
{
    if (e->type() == QEvent::Accel) {
        QKeyEvent *ke = (QKeyEvent *)e;
        switch (ke->key()) {
        case Key_Escape:
            close(FALSE);
            break;
        case Key_Left:
        case Key_F9: {
            QKeyEvent *ev = new QKeyEvent(QEvent::KeyPress, Key_Prior, ke->ascii(), ke->state());
            QApplication::postEvent(m_pView, ev);
            break;
        }
        case Key_Right:
        case Key_F10: {
            QKeyEvent *ev = new QKeyEvent(QEvent::KeyPress, Key_Next, ke->ascii(), ke->state());
            QApplication::postEvent(m_pView, ev);
            break;
        }
        }
    }
    return NMQWidget::event(e);
}

/* Never called (vendor); unexported in the binary. The name is ours. */
QString GCAttrDisplay::buttonTip(WindowDecorationInterface::Button b, const QString &tip)
{
    QString s;
    if (b == WindowDecorationInterface::ExtraA)
        s = tip;
    return s;
}

GCAttrDisplay::GCAttrDisplay(QWidget *parent, const char *name, WFlags f, bool hasTaskBar)
    : NMQWidget(parent, name, f, hasTaskBar)
{
    setCaption(QObject::tr("ancientchi"));
    clearWFlags(WStyle_Minimize);
    m_pCanceler = new TranslateCanceler(this);

    m_pView = new NMQTextView(this, 0);
    m_pView->setGeometry(0, 0, 320, 196);
    m_pView->setTextFormat(Qt::RichText);
    m_pView->setHScrollBarMode(QScrollView::AlwaysOff);
    m_pView->setFrameStyle(QFrame::NoFrame);
    m_pView->viewport()->installEventFilter(m_pCanceler);

    m_pFooter = new NMWndFooter(this, 0, 0);
    m_pFooter->setGeometry(0, 196, 320, 25);

    int size = GCGetFontSize();
    m_fontSize = size;
    if (size == 12)
        m_fontSize = 16;
    QFont font(g_gcFontFamily, m_fontSize, 50, FALSE);
    m_pView->setFont(font);
    display(g_GC_imageIndex);
    connect(m_pView, SIGNAL(textSelected(const QString&,const QRect&,const QPoint&,NMQTextView::TextSelectionMethod)),
            this, SLOT(handleTextSelected(const QString& , const QRect& , const QPoint& ,NMQTextView::TextSelectionMethod )));
    /* libqte's np1500 QWidget field: the Close button's tip becomes
       "Click to back to the prev window." */
    qt_vendor_reserved = TRUE;
    setFocusProxy(m_pView);
    SetCustomButtons(1);
    setFixedSize(320, 214);
    move(-1, -1);
    show();
}

/* Turns the inline pinyin of s (\b ... \b, two bytes per syllable
   character) into 0xff-prefixed triples. */
void GCAttrDisplay::delSomechar(char *s)
{
    int i = 0;
    int j = 0;
    if (s == 0)
        return;
    char src[1200] = { 0 };
    char dst[1200] = { 0 };
    if (*s == '\0')
        return;
    strcpy(src, s);
    for (i = 0; src[i] != '\0'; i++) {
        if (src[i] == '\b') {
            dst[j++] = (char)0xff;
            dst[j++] = src[++i];
            dst[j++] = src[++i];
            i++;
            while (src[i] != '\b') {
                dst[j] = (char)0xff;
                dst[j + 1] = src[i];
                dst[j + 2] = src[i + 1];
                j += 3;
                i += 2;
            }
        } else {
            dst[j++] = src[i];
        }
    }
    memset(s, 0, strlen(s));
    strcpy(s, dst);
}

/* The selected text is not kept (vendor: m_selText is cleared, so
   procTranslate queries an empty string). */
void GCAttrDisplay::handleTextSelected(const QString &text, const QRect &rect, const QPoint &pos,
                                       NMQTextView::TextSelectionMethod method)
{
    m_selText = "";
    if (method == 0) {
        CaptureWord cw(text, rect, pos, this, "CaptureWord", TRUE, 0);
        cw.exec(FALSE);
        m_pView->clearSelection();
    }
}

QImage GCAttrDisplay::GetButtonImage(WindowDecorationInterface::Button b, int state) const
{
    QString path;
    bool pressed = (state & 1) && (state & 2);
    path += QString("/pics/np1000/dict/");
    if (pressed) {
        switch (b) {
        case WindowDecorationInterface::ExtraA:
            if (m_fontSize != 24)
                path += QString("zoomin_clk.png");
            else
                path += QString("zoomout_clk.png");
            break;
        default:
            break;
        }
    } else {
        switch (b) {
        case WindowDecorationInterface::ExtraA:
            if (m_fontSize != 24)
                path += QString("zoomin.png");
            else
                path += QString("zoomout.png");
            break;
        default:
            break;
        }
    }
    return QImage(Dict_qembed_findData(path.latin1()));
}

void GCAttrDisplay::procZoom()
{
    if (m_fontSize == 24)
        m_fontSize = 16;
    else
        m_fontSize = 24;
    QFont font(g_gcFontFamily, m_fontSize, 50, FALSE);
    m_pView->setFont(font);
    GCSetFontSize(m_fontSize);
    display(g_GC_imageIndex);
}

void GCAttrDisplay::ButtonClicked(WindowDecorationInterface::Button b)
{
    if (b == WindowDecorationInterface::ExtraA)
        procZoom();
    /* repaint the title bar strip (its buttons) */
    QApplication::postEvent(topData()->qwsManager,
                            new QPaintEvent(QRect(0, -24, width(), 24), FALSE));
}

GCAttrDisplay::~GCAttrDisplay()
{
}

void GCAttrDisplay::procTranslate()
{
    if (!m_pCanceler->m_bReported)
        DictQueryClient::Query(m_selText, DICT_TRANSLATE);
}
