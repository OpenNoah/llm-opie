/*
 * necpropertywnd.cpp: NECPropertyWnd (see necpropertywnd.h), an entry
 * attribute window opened from NECDetailWnd's footer (iFlag tells which):
 * a list of entries (phrases, derivatives, compounds, synonyms, antonyms;
 * word building with its head line on top) or a text (examples,
 * discrimination, classification). Its parent is the NECDetailWnd that
 * opened it: choosing an entry shows it there.
 *
 * Reconstructed from the vendor binary.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <qfont.h>
#include <qlabel.h>
#include <qlistbox.h>
#include <qregexp.h>
#include <qpalette.h>
#include <qscrollbar.h>
#include <qtextcodec.h>
#include <qapplication.h>
#include <qpe/config.h>
#include <qpe/qcopenvelope_qws.h>
#include <qpe/qpeapplication.h>
#include "necpropertywnd.h"
#ifdef NOAH_HOST_RESIZE
#include <qpe/noahpage.h>
#endif
#ifdef NOAH_HOST_PORT
#include <qpe/noahfileops.h>
#endif
#include "necdetailwnd.h"
#include "nmcommonwidget.h"
#include "dictengine.h"
#include "dictdataparser.h"
#include "dictsetup.h"
#include "tts.h"

/* The text attribute (initTextView), kept for magButtonClicked. */
static char s_attr[0x800];

void NECPropertyWnd::ButtonClicked(WindowDecorationInterface::Button b)
{
    switch (b) {
    case WindowDecorationInterface::ExtraA:
        TTS_PlayStop();
        magButtonClicked();
        break;
    case WindowDecorationInterface::ExtraB:
        procTtsPressed();
        break;
    default:
        break;
    }
}

/* The chosen entry in the parent's entry window. The loop walks the
   indexes up to the chosen one; the debug line prints the one after it
   (vendor).
   Identical since dictquery.h's E_NM_DICTNAME was extended (ids 12..20);
   before, one addu had its operands swapped (base + 4n vs 4n + base). */
void NECPropertyWnd::procWordListClicked(QListBoxItem *item)
{
    if (item == 0 || m_pList->index(item) == -1)
        return;
    g_isListWndFlag = FALSE;
    hide();
    NECDetailWnd *detail = (NECDetailWnd *)parentWidget();
    unsigned int *entry = (unsigned int *)(m_pAttr + 1);
    int n = m_pList->currentItem() + 1;
    for (int i = 0; i < n; i++)
        detail->m_index = *entry++ + 1;
    qDebug("*****%d******\n", *entry);
    detail->initTextView();
    detail->show();
}

void NECPropertyWnd::closeEvent(QCloseEvent *e)
{
    NECDetailWnd *detail = (NECDetailWnd *)parentWidget();
    detail->m_index = detail->m_savedIndex;
    isListWnd = FALSE;
    isEntryByList = FALSE;
    detail->initTextView();
    detail->show();
    isEntryByList = TRUE;
    free(m_pAttr);
    m_pAttr = 0;
    qDebug("222");
    QWidget::closeEvent(e);
}

/* Zoom: the next font size (12, 16, 24, 12, ...), saved in the setup. */
void NECPropertyWnd::magButtonClicked()
{
    CDictSetup setup;
    E_DICTSETUP_FONTSIZE size;      /* not set for another m_fontSize (vendor) */
#ifndef __mips__
    size = FONTSIZE_SMALL;
#endif
    if (m_fontSize == 12) {
        size = FONTSIZE_MEDIUM;
        m_fontSize = 16;
    } else if (m_fontSize == 16) {
        size = FONTSIZE_LARGE;
        m_fontSize = 24;
    } else if (m_fontSize == 24) {
        size = FONTSIZE_SMALL;
        m_fontSize = 12;
    }
    setup.SetFontSize(size);
    QFont font;
    font.setPointSize(m_fontSize);
    m_pView->setFont(font);
    QString text;
    NECEntryParser parser(QString::null, 16);
    text = parser.NecParseAttribute(s_attr);
    m_pView->setText(text);
}

/* The title-bar buttons of a text attribute: zoom and TTS. */
QImage NECPropertyWnd::GetButtonImage(WindowDecorationInterface::Button b, int state) const
{
    QString path;
    if ((state & 1) && (state & 2)) {
        if (b == WindowDecorationInterface::ExtraA) {
            if (iFlag == 0 || iFlag == 7 || iFlag == 9) {
                if (m_fontSize != 24)
                    path += QString("/pics/np1000/dict/zoomin_clk.png");
                else
                    path += QString("/pics/np1000/dict/zoomout_clk.png");
            }
        } else if (b == WindowDecorationInterface::ExtraB && (iFlag == 0 || iFlag == 7 || iFlag == 9)) {
            path += QString("/pics/np1000/dict/tts_clk.png");
        }
    } else {
        if (b == WindowDecorationInterface::ExtraA) {
            if (iFlag == 0 || iFlag == 7 || iFlag == 9) {
                if (m_fontSize != 24)
                    path += QString("/pics/np1000/dict/zoomin.png");
                else
                    path += QString("/pics/np1000/dict/zoomout.png");
            }
        } else if (b == WindowDecorationInterface::ExtraB && (iFlag == 0 || iFlag == 7 || iFlag == 9)) {
            path += QString("/pics/np1000/dict/tts.png");
        }
    }
    return QImage(Dict_qembed_findData(path.ascii()));
}

/* The list attributes: phrases (iFlag 1), derivatives (2), compounds (4),
   synonyms (5), antonyms (6), word building (8, with its head line). A
   parser is produced (and leaked) per row (vendor). The indexes are read
   with plain word loads at odd addresses (vendor; the kernel's
   unaligned-access fix-up makes this work on the device). */
void NECPropertyWnd::initWordList()
{
    m_pAttr = (unsigned char *)malloc(513);
    if (iFlag == 1) {
        memset(m_pAttr, 0, 513);
        NEC_GetPhraseAttr(dwOffset, (char *)m_pAttr);
    }
    if (iFlag == 2) {
        memset(m_pAttr, 0, 513);
        NEC_GetDerivativeAttr(dwOffset, (char *)m_pAttr);
    }
    if (iFlag == 4) {
        memset(m_pAttr, 0, 513);
        NEC_GetCompoundAttr(dwOffset, (char *)m_pAttr);
    }
    if (iFlag == 5) {
        memset(m_pAttr, 0, 513);
        NEC_GetSynonymAttr(dwOffset, (char *)m_pAttr);
    }
    if (iFlag == 6) {
        memset(m_pAttr, 0, 513);
        NEC_GetAntonymAttr(dwOffset, (char *)m_pAttr);
    }
    if (iFlag == 8) {
        char head[128];
        memset(head, 0, 128);
        memset(m_pAttr, 0, 513);
        NEC_GetWordBuildingAttr(dwOffset, 128, head, (char *)m_pAttr);
        QString text;
        NECEntryParser parser(QString::null, 16);
        text = parser.NecParseAttribute(head);
        text.replace(QRegExp(QString("<br>"), TRUE, FALSE), QString(" "));
        text.replace(QRegExp(QString("\n"), TRUE, FALSE), QString(" "));
        m_pLabel->setText(text);
    }
    char word[80];
    memset(word, 0, 80);
    int count = m_pAttr[0];
    unsigned int *entry = (unsigned int *)(m_pAttr + 1);
    for (int i = 0; i < count; i++) {
        unsigned int index = *entry + 1;
        if (index < totalNum)
            NEC_GetHeadwordByIndex(index, 80, word);
        else if (index < NEC_GetDuplicatedEntryCount() + totalNum)
            NEC_GetDuplicatedHeadwordByIndex(*entry + 1, 80, word);
        m_pList->insertItem(ParseFactory::Produce(DICT_NEC)->ParseHeadword(word), -1);
        entry++;
        memset(word, 0, 80);
    }
}

NECPropertyWnd::~NECPropertyWnd()
{
}

/* The text attributes: examples (iFlag 0), discrimination (7),
   classification (9). */
void NECPropertyWnd::initTextView()
{
    if (iFlag == 0) {
        memset(s_attr, 0, 0x800);
        char example[800];
        memset(example, 0, 800);
        int count = NEC_GetExampleCount(dwOffset);
        for (int i = 0; i < count; ) {
            memset(example, 0, 800);
            i++;
            NEC_GetExample(dwOffset, i, 800, example);
            strcat(s_attr, example);
            strcat(s_attr, "<br>");
        }
    }
    if (iFlag == 7) {
        memset(s_attr, 0, 0x800);
        NEC_GetDiscrimination(dwOffset, 0x800, s_attr);
    }
    if (iFlag == 9) {
        memset(s_attr, 0, 0x800);
        NEC_GetClassification(dwOffset, 0x800, s_attr);
        qDebug("*********%s*************\n", s_attr);
    }
    if (m_pView) {
        QString text;
        NECEntryParser parser(QString::null, 16);
        text = parser.NecParseAttribute(s_attr);
        m_pView->setText(text);
    }
}

/* Keys: Left/F9 and Right/F10 page the list, Enter shows the current
   entry in the parent window, Esc closes, F5 reads a text attribute. The
   key events for the list are new'd and never deleted (sendEvent; vendor). */
bool NECPropertyWnd::event(QEvent *e)
{
    if (e->type() == QEvent::Accel) {
        QKeyEvent *ke = (QKeyEvent *)e;
        if (ke->key() == Key_Left || ke->key() == Key_F9) {
            QKeyEvent *ev = new QKeyEvent(QEvent::KeyPress, Key_PageUp, ke->ascii(), ke->state());
            QApplication::sendEvent(m_pList, ev);
            return TRUE;
        } else if (ke->key() == Key_Right || ke->key() == Key_F10) {
            QKeyEvent *ev = new QKeyEvent(QEvent::KeyPress, Key_PageDown, ke->ascii(), ke->state());
            QApplication::sendEvent(m_pList, ev);
            return TRUE;
        } else if (ke->key() == Key_Enter) {
            g_isListWndFlag = FALSE;
            hide();
            NECDetailWnd *detail = (NECDetailWnd *)parentWidget();
            unsigned int *entry = (unsigned int *)(m_pAttr + 1);
            int n = m_pList->currentItem() + 1;
            for (int i = 0; i < n; i++)
                detail->m_index = *entry++ + 1;
            detail->initTextView();
#ifdef NOAH_HOST_RESIZE
            noahShowPage(detail);
#else
            detail->showMaximized();
#endif
            return TRUE;
        } else if (ke->key() == Key_Escape) {
            close(FALSE);
            return TRUE;
        } else if (ke->key() == Key_F5) {
            if (iFlag == 0 || iFlag == 7 || iFlag == 9)
                procTtsPressed();
            return TRUE;
        }
    }
    return NMQWidget::event(e);
}

NECPropertyWnd::NECPropertyWnd(QWidget *parent, const char *name, WFlags f, bool hasTaskBar)
    : NMQWidget(parent, name, f, hasTaskBar)
{
    m_fontSize = 16;
    clearWFlags(WStyle_Minimize);
    /* libqte's np1500 QWidget field: the Close button's tip becomes
       "Click to back to the prev window." */
    qt_vendor_reserved = TRUE;
    setFixedSize(320, 214);
    if (iFlag == 1 || iFlag == 2 || iFlag == 4 || iFlag == 5 || iFlag == 6) {
        isListWnd = TRUE;
        m_pList = new QListBox(this, 0, 0);
        m_pList->setHScrollBarMode(QScrollView::AlwaysOff);
        m_pList->setGeometry(0, 0, 320, 214);
        m_pList->setFixedSize(320, 214);
        connect(m_pList, SIGNAL(pressed(QListBoxItem *)), this, SLOT(procWordListClicked(QListBoxItem *)));
        initWordList();
    }
    if (iFlag == 8) {
        isListWnd = TRUE;
        m_pLabel = new QLabel(this, 0, 0);
        m_pLabel->setGeometry(0, 0, 320, 20);
        m_pLabel->setTextFormat(Qt::RichText);
        m_pList = new QListBox(this, 0, 0);
        m_pList->setHScrollBarMode(QScrollView::AlwaysOff);
        m_pList->setGeometry(0, 20, 320, 194);
        m_pList->setFixedSize(320, 194);
        connect(m_pList, SIGNAL(pressed(QListBoxItem *)), this, SLOT(procWordListClicked(QListBoxItem *)));
        initWordList();
    }
    if (iFlag == 0 || iFlag == 7 || iFlag == 9) {
        m_pView = new NMQTextView(this, 0);
        m_pView->setGeometry(0, 0, 320, 214);
        m_pView->setFixedSize(320, 214);
        m_pView->setBackgroundMode(QWidget::PaletteBase);
        m_pView->setPalette(QPalette(QColor(255, 255, 255)));
        m_pView->setHScrollBarMode(QScrollView::AlwaysOff);
        m_pView->setTextFormat(Qt::RichText);
        CDictSetup setup;
        E_DICTSETUP_FONTSIZE size = setup.GetFontSize();
        if (size == FONTSIZE_SMALL)
            m_fontSize = 12;
        else if (size == FONTSIZE_MEDIUM)
            m_fontSize = 16;
        else if (size == FONTSIZE_LARGE)
            m_fontSize = 24;
        QFont font(g_necFontFamily, m_fontSize, 50, FALSE);
        m_pView->setUpdatesEnabled(FALSE);
        m_pView->setFont(font);
        m_pView->verticalScrollBar()->setLineStep(m_fontSize + 4);
        initTextView();
        SetCustomButtons(2);
    }
    QPEApplication::setInputMethodHint(this, QPEApplication::AlwaysOff);
#ifdef NOAH_HOST_RESIZE
    NoahPage *page = new NoahPage(this);
    if (iFlag == 8)
        page->add(m_pLabel, 0, 0, NoahPage::End, 20);
    if (isListWnd)
        page->add(m_pList, 0, iFlag == 8 ? 20 : 0, NoahPage::End, NoahPage::End);
    else
        page->add(m_pView, 0, 0, NoahPage::End, NoahPage::End);
    noahShowPage(this);
#else
    showMaximized();
#endif
}

/* Reads the visible text aloud (tags become "..."); pressed again while
   reading, stops. The GBK text is cut to 2 * length - 1 bytes (vendor). */
void NECPropertyWnd::procTtsPressed()
{
#ifdef NOAH_HOST_PORT       /* host builds: no speech engine */
    noahNotSupported();
    return;
#endif
    if (TTS_GetCurrentState() == 1) {
        TTS_PlayStop();
        return;
    }
    QString text("");
    text = m_pView->visibleText();
    text.replace(QRegExp(QString("<[^>]*>"), TRUE, FALSE), QString("..."));
    int len = text.length();
    printf(" length = %d \n ", len * 2);
    int size = len * 2 - 1;
#ifndef __mips__
    if (len)
        size += 2;      /* vendor: no room for the NUL */
#endif
    char *buf = (char *)malloc(size);
    if (buf) {
        memset(buf, 0, size);
        strncpy(buf, QTextCodec::codecForName("gbk")->fromUnicode(text).data(), size);
        TTSParam *param = (TTSParam *)malloc(sizeof(TTSParam));
        param->volume = 0;
        param->speed = 0;
        param->tone = 0;
        param->language = 0;
        param->role = 0;
        Config cfg(QString("tts"), Config::User);
        cfg.setGroup(QString("config"));
        param->volume = cfg.readNumEntry(QString("Volume"), 0);
        param->speed = cfg.readNumEntry(QString("VoiceSpeed"), 0);
        param->tone = cfg.readNumEntry(QString("VoiceTone"), 0);
        param->language = cfg.readNumEntry(QString("Language"), 2);
        param->role = cfg.readNumEntry(QString("Role"), 19);
        TTS_PlaySound(param, buf);
        free(param);
        free(buf);
    }
}
