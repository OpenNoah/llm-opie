/*
 * uddisplay.cpp: UDDisplay (see uddisplay.h).
 *
 * Reconstructed from the vendor binary.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <qfontmetrics.h>
#include <qtextcodec.h>
#include <qapplication.h>
#include <qwsmanager_qws.h>
#include "uddisplay.h"
#include "udglobal.h"
#include "usrengine.h"
#include "nmgui.h"
#include "nmcommonwidget.h"
#include "dictsetup.h"

/* The word's height for one, two and three lines, by font size. */
static const int s_headHeight[3][3] = {
    { 22, 26, 36 },
    { 43, 52, 70 },
    { 64, 76, 96 },
};

int UDDisplay::GetButtonIntervalWidth(WindowDecorationInterface::Button)
{
    return 2;
}

int UDDisplay::GetButtonWidth(WindowDecorationInterface::Button)
{
    return 21;
}

void UDDisplay::paintEvent(QPaintEvent *)
{
}

void UDDisplay::showEvent(QShowEvent *)
{
}

/* Nobody calls this, so its name is not in the binary (vendor). */
void UDDisplay::unused()
{
}

void UDDisplay::procSound()
{
}

void UDDisplay::procPrev()
{
}

void UDDisplay::procNext()
{
}

void UDDisplay::procFollow()
{
}

void UDDisplay::procRepeat()
{
}

QImage UDDisplay::GetButtonImage(WindowDecorationInterface::Button b, int state) const
{
    QString path;
    path += QString("/pics/np1000/dict/");
    if ((state & 1) && (state & 2)) {
        switch (b) {
        case WindowDecorationInterface::ExtraA:
            if (g_UD_dwWordIndex == g_UD_DICT_WORD_NUM - 1)
                path += QString("pgdn_gry.png");
            else
                path += QString("pgdn_clk.png");
            break;
        case WindowDecorationInterface::ExtraB:
            if (g_UD_dwWordIndex == 0)
                path += QString("pgup_gry.png");
            else
                path += QString("pgup_clk.png");
            break;
        case WindowDecorationInterface::ExtraC:
            if (m_fontSize == 24)
                path += QString("zoomout_clk.png");
            else
                path += QString("zoomin_clk.png");
            break;
        }
    } else {
        switch (b) {
        case WindowDecorationInterface::ExtraA:
            if (g_UD_dwWordIndex == g_UD_DICT_WORD_NUM - 1)
                path += QString("pgdn_gry.png");
            else
                path += QString("pgdn.png");
            break;
        case WindowDecorationInterface::ExtraB:
            if (g_UD_dwWordIndex == 0)
                path += QString("pgup_gry.png");
            else
                path += QString("pgup.png");
            break;
        case WindowDecorationInterface::ExtraC:
            if (m_fontSize == 24)
                path += QString("zoomout.png");
            else
                path += QString("zoomin.png");
            break;
        }
    }
    return QImage(Dict_qembed_findData(path.ascii()));
}

QString UDDisplay::GetButtonTip(WindowDecorationInterface::Button b)
{
    QString tip("");
    switch (b) {
    case WindowDecorationInterface::ExtraA:
        tip = tr("Click to show next word");
        break;
    case WindowDecorationInterface::ExtraB:
        tip = tr("Click to show previous word");
        break;
    case WindowDecorationInterface::ExtraC:
        tip = tr("Click to zoom in/out");
        break;
    default:
        tip = NMTitleButtonsInterface::GetButtonTip(b);
        break;
    }
    return tip;
}

void UDDisplay::ButtonClicked(WindowDecorationInterface::Button b)
{
    switch (b) {
    case WindowDecorationInterface::ExtraA:
        procPageDown();
        break;
    case WindowDecorationInterface::ExtraB:
        procPageUp();
        break;
    case WindowDecorationInterface::ExtraC:
        procZoom();
        break;
    }
}

bool UDDisplay::event(QEvent *e)
{
    if (e->type() == QEvent::Accel) {
        switch (((QKeyEvent *)e)->key()) {
        case Key_Escape:
            close(FALSE);
            break;
        case Key_Right:
            procPageDown();
            break;
        case Key_Left:
            procPageUp();
            break;
        case Key_Next:
            procPageDown();
            break;
        case Key_Prior:
        case Key_F9:
            procPageUp();
            break;
        case Key_F10:
            procPageDown();
            break;
        }
    }
    return NMQWidget::event(e);
}

void UDDisplay::procPageUp()
{
    if (g_UD_dwWordIndex > 0) {
        g_UD_dwWordIndex--;
        /* repaint the title bar strip (its buttons) */
        QApplication::postEvent(topData()->qwsManager,
                                new QPaintEvent(QRect(0, -24, width(), 24), FALSE));
        display();
    }
}

void UDDisplay::procPageDown()
{
    if (g_UD_dwWordIndex < g_UD_DICT_WORD_NUM - 1) {
        g_UD_dwWordIndex++;
        QApplication::postEvent(topData()->qwsManager,
                                new QPaintEvent(QRect(0, -24, width(), 24), FALSE));
        display();
    }
}

void UDDisplay::procZoom()
{
    QFont font;                 /* not used (vendor) */
    if (m_fontSize == 16) {
        m_fontSize = 24;
        m_pSetup->SetFontSize(FONTSIZE_LARGE);
        m_fontIndex = 2;
    } else if (m_fontSize == 24) {
        m_fontSize = 12;
        m_pSetup->SetFontSize(FONTSIZE_SMALL);
        m_fontIndex = 0;
    } else if (m_fontSize == 12) {
        m_fontSize = 16;
        m_pSetup->SetFontSize(FONTSIZE_MEDIUM);
        m_fontIndex = 1;
    }
    display();
    QApplication::postEvent(topData()->qwsManager,
                            new QPaintEvent(QRect(0, -24, width(), 24), FALSE));
}

/* Shows word g_UD_dwWordIndex. The word and the explanation go into rich text
   as they are: "<" starts a tag, line ends in the explanation are lost
   (vendor; also in the main window). */
void UDDisplay::display()
{
    QString text;
    QString head;
    char headColor[7] = "000000";
    char color[7] = "000000";
    UsrWord *word = (UsrWord *)malloc(sizeof(UsrWord));
    memset(word, 0, sizeof(UsrWord));
    if (Usr_GetContent(g_UD_dwWordIndex, word) == 0) {
        QFont font;
        font.setPointSize(m_fontSize);
        QString s = markEllipsis(QTextCodec::codecForName("gbk")->toUnicode(word->word), font);
        m_pHead->setGeometry(0, 0, 320, m_headHeight);
        m_pHead->setFixedSize(320, m_headHeight);
        m_pText->setGeometry(0, m_headHeight, 320, 194 - m_headHeight);
        m_pText->setFixedSize(320, 194 - m_headHeight);
        /* updates of the views' frames stay off; their viewports still
           paint (vendor) */
        m_pHead->setUpdatesEnabled(FALSE);
        m_pText->setUpdatesEnabled(FALSE);
        m_pText->setFont(font);
        m_pHead->setFont(font);
        sprintf(headColor, "%06x", 0xff7319);
        head = QString("<font color=#%1>").arg(QString(headColor));
        head += udRich(s);
        head += QString("</font>");
        m_pHead->setText(head);
        if (word->phonetics[0] != 0) {
            sprintf(color, "%06x", 0xde4200);
            text = QString("<font color=#%1>").arg(QString(color)).append(proChangePhonetic(word->phonetics)).append(QString("</font>"));
            text += QString("<br>");
        }
        text += udRich(QTextCodec::codecForName("gbk")->toUnicode(word->text));
        m_pText->setText(text);
    } else {
        printf("======Usr_GetContent failed=\n");
    }
    free(word);
}

/* The stored phonetics as text; empty if one of the bytes is not a sign. */
QString UDDisplay::proChangePhonetic(const char *phonetics)
{
    QString r;
    int len = strlen(phonetics);
    for (int i = 0; i < len; i++) {
        if (phonetics[i] < 33 || phonetics[i] > 78)
            return QString::null;
        r += QTextCodec::codecForName("gbk")->toUnicode(s_phonetics[phonetics[i] - 33][1]);
    }
    return r;
}

/* Sets the height of the word's view, cuts a word of more than three lines. */
QString UDDisplay::markEllipsis(const QString text, const QFont font)
{
    QString s(text);
    QFontMetrics fm(font);
    int width = fm.width(text);
    int max = m_pHead->width() * 3 - 30;
    if (width > max) {
        s.truncate((unsigned int)(s.length() * ((double)(max - fm.width(QString("..."))) / width) - 3));
        qDebug("***%s***\n", s.local8Bit().data());
        s += QString("...");
        /* Vendor bug, as in prodic: the indices are swapped
           ([2][m_fontIndex] would be three lines). */
#ifdef NOAH_HOST_PORT
        m_headHeight = s_headHeight[2][m_fontIndex];
#else
        m_headHeight = s_headHeight[m_fontIndex][2];
#endif
    } else {
        int lines = 0;
        while (m_pHead->width() * (lines + 1) - width - 10 * lines < 20)
            lines++;
        m_headHeight = s_headHeight[lines][m_fontIndex];
    }
    return s;
}

UDDisplay::UDDisplay(QWidget *parent, const char *name, WFlags f, bool hasTaskBar)
    : NMQWidget(parent, name, f, hasTaskBar), m_pText(0), m_pHead(0), m_pFooter(0)
{
    m_fontIndex = 1;
    m_bUnused = TRUE;
    m_pHead = new NMQTextView(this, 0);
    m_pHead->setGeometry(0, 0, 320, 30);
    m_pHead->setTextFormat(Qt::RichText);
    m_pHead->setHScrollBarMode(QScrollView::AlwaysOff);
    m_pHead->setVScrollBarMode(QScrollView::AlwaysOff);
    m_pHead->setFrameStyle(QFrame::NoFrame);
    m_pHead->setFocusPolicy(QWidget::NoFocus);
    m_pHead->viewport()->setEnabled(FALSE);
    m_pText = new NMQTextView(this, 0);
    m_pText->setGeometry(0, 30, 320, 184);
    m_pText->setTextFormat(Qt::RichText);
    m_pText->setHScrollBarMode(QScrollView::AlwaysOff);
    m_pText->setFrameStyle(QFrame::NoFrame);
    m_pText->viewport()->setEnabled(FALSE);
    m_pText->setPageKeyEnabled(FALSE);
    m_pFooter = new NMWndFooter(this, 0, 0);
    m_pFooter->setGeometry(0, 214, 320, 20);
    m_pSetup = new CDictSetup;
    switch (m_pSetup->GetFontSize()) {
    case FONTSIZE_SMALL:
        m_fontSize = 12;
        m_fontIndex = 0;
        break;
    case FONTSIZE_MEDIUM:
        m_fontSize = 16;
        m_fontIndex = 1;
        break;
    case FONTSIZE_LARGE:
        m_fontSize = 24;
        m_fontIndex = 2;
        break;
    }
    setCaption(tr("User dictionary"));
    clearWFlags(WStyle_Minimize);
    SetCustomButtons(3);
    qt_vendor_reserved = TRUE;
    showMaximized();
}

#define UD_DELETE(p) if (p) { delete p; p = 0; }

UDDisplay::~UDDisplay()
{
    UD_DELETE(m_pText);
    UD_DELETE(m_pHead);
    UD_DELETE(m_pFooter);
    UD_DELETE(m_pSetup);
}
