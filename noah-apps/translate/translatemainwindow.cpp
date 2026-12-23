/*
 * translatemainwindow.cpp: TranslateMainWindow (see translatemainwindow.h).
 *
 * Reconstructed from the vendor binary.
 */
#include <stdlib.h>
#include <string.h>
#include <qcombobox.h>
#include <qimage.h>
#include <qlabel.h>
#include <qmultilineedit.h>
#include <qsound.h>     /* not used: stands for a header of the vendor (gcc's
                           declaration numbers decide the block order of
                           checkForSound) */
#include <qtextcodec.h>
#include <qpe/global.h>
#include <qpe/qpeapplication.h>
#include "formtextdefin.h"
#include "myqfiledialog.h"
#include "mytts.h"
#include "transengine.h"
#include "translatemainwindow.h"
#ifdef NOAH_HOST_RESIZE
#include <qpe/noahpage.h>
#endif

#define PICS "pics/np1000/translate/"

TranslateMainWindow::TranslateMainWindow(int mode, QWidget *parent, const char *name, bool modal,
                                         WFlags f, bool hasTaskBar)
    : NMQDialog(parent, name, modal, f, hasTaskBar)
{
    m_pmBack.convertFromImage(QImage(QPEApplication::qpeDir() + PICS + "Form2.png"));

    formTextDefin text(1);
    setCaption(text.title);
    clearWFlags(WStyle_Minimize);
    QFont font;
    font.setPointSize(16);
    setFixedSize(320, 240);
    SetCustomButtons(4);
    m_codec = QTextCodec::codecForName("GBK");

    QLabel *back = new QLabel(this);
    back->setGeometry(0, 0, m_pmBack.width(), m_pmBack.height());
    back->setPixmap(m_pmBack);

    m_direction = new QComboBox(back);
    m_direction->insertItem(text.e2c);
    m_direction->insertItem(text.c2e);
    m_direction->setCurrentItem(mode - 1);
    m_direction->setGeometry(240, 0, m_pmBack.width() - 250, 20);
    connect(m_direction, SIGNAL(activated(int)), this, SLOT(setInputMethod(int)));

    QLabel *label = new QLabel(back);
    label->setGeometry(10, m_pmBack.height() / 9 - 20, 40, 18);
    label->setBackgroundOrigin(ParentOrigin);
    label->setBackgroundPixmap(*back->pixmap());
    label->setText(text.original);
#ifdef NOAH_HOST_RESIZE
    m_back = back;
    m_labels[0] = label;
#endif
    m_source = new QMultiLineEdit(back);
    m_source->setGeometry(10, m_pmBack.height() / 9, m_pmBack.width() - 16, m_pmBack.height() / 3 + 8);
    m_source->setFrameStyle(0);
    m_source->setFocus();
    m_source->setText("");
    m_source->setFont(font);
    m_source->setWordWrap(QMultiLineEdit::WidgetWidth);
    m_source->setWrapPolicy(QMultiLineEdit::Anywhere);
    if (mode == 1)
        m_source->setDefInputMethods(29, 1);
    else
        m_source->setDefInputMethods(29, 8);
    /* Vendor bug: there is no slot stopsound, the connection fails. */
    connect(m_source, SIGNAL(textChanged ()), this, SLOT(stopsound()));

    label = new QLabel(back);
    label->setGeometry(10, m_pmBack.height() / 2 - 2, 40, 18);
    label->setBackgroundOrigin(ParentOrigin);
    label->setBackgroundPixmap(*back->pixmap());
    label->setText(text.translation);
#ifdef NOAH_HOST_RESIZE
    m_labels[1] = label;
#endif
    m_result = new QMultiLineEdit(back);
    m_result->setGeometry(10, m_pmBack.height() / 2 + 18, m_pmBack.width() - 16, m_pmBack.height() / 3 + 12);
    m_result->setFrameStyle(0);
    m_result->setReadOnly(TRUE);
    m_result->setText("");
    m_result->setFont(font);
    m_result->setWordWrap(QMultiLineEdit::WidgetWidth);
    m_result->setWrapPolicy(QMultiLineEdit::Anywhere);
    m_result->setInputMethodEnable(FALSE);
    QPalette pal = m_result->palette();
    pal.setColor(QColorGroup::Highlight, m_result->colorGroup().base());
    pal.setColor(QColorGroup::HighlightedText, m_result->colorGroup().text());
    m_result->setPalette(pal);

    qt_vendor_reserved = TRUE;
    m_tts = new nkMyTTS;
    m_speech = 0;
    m_tts->soundStop();
    m_fileDialog = 0;
#ifdef NOAH_HOST_RESIZE
    new NoahPage(this, QSize(320, 214));        /* laid out in resizeEvent */
#endif
}

#ifdef NOAH_HOST_RESIZE
/* Form2.png at another size: the insides of its two boxes grow, by repeating
   parts of the picture. */
static QPixmap growForm(const QPixmap &form, int w, int h)
{
    const QImage src = form.convertToImage().convertDepth(32);
    const int dw = w - src.width(), dh = h - src.height(), dt = dh / 2;
    QImage img(w, h, 32);
    for (int y = 0; y < h; y++) {
        int ys = y;
        if (y >= 90 && y < 90 + dt)
            ys = 30 + (y - 90) % 60;
        else if (y >= 90 + dt) {
            ys = y - dt;
            if (ys >= 200)
                ys = ys < 200 + dh - dt ? 130 + (ys - 200) % 70 : ys - (dh - dt);
        }
        const QRgb *s = (const QRgb *)src.scanLine(ys);
        QRgb *d = (QRgb *)img.scanLine(y);
        for (int x = 0; x < w; x++)
            d[x] = s[x < 300 ? x : x < 300 + dw ? 20 + (x - 300) % 280 : x - dw];
    }
    QPixmap pm;
    pm.convertFromImage(img);
    return pm;
}

/* Both texts get wider and share the extra height. */
void TranslateMainWindow::resizeEvent(QResizeEvent *e)
{
    NMQDialog::resizeEvent(e);
    const int bw = m_pmBack.width(), bh = m_pmBack.height();
    const bool large = width() > 324 || height() > 245;
    const int dw = large ? QMAX(width() - bw, 0) : 0;
    const int dh = large ? QMAX(height() - bh, 0) : 0;
    if (m_back->width() == bw + dw && m_back->height() == bh + dh)
        return;
    const QPixmap pm = dw || dh ? growForm(m_pmBack, bw + dw, bh + dh) : m_pmBack;
    m_back->setGeometry(0, 0, bw + dw, bh + dh);
    m_back->setPixmap(pm);
    m_labels[0]->setBackgroundPixmap(pm);
    m_labels[1]->setBackgroundPixmap(pm);
    m_labels[1]->move(10, bh / 2 - 2 + dh / 2);
    m_direction->move(240 + dw, 0);
    m_source->setGeometry(10, bh / 9, bw - 16 + dw, bh / 3 + 8 + dh / 2);
    m_result->setGeometry(10, bh / 2 + 18 + dh / 2, bw - 16 + dw, bh / 3 + 12 + dh - dh / 2);
}
#endif

#ifdef NOAH_HOST_PORT
void TranslateMainWindow::setDirection(int direction)
{
    m_direction->setCurrentItem(direction);
    setInputMethod(direction);
}

/* The length of the first part of text for the Chinese engine, which takes one
   sentence (of several it mixes the words) and cuts it at 128 bytes: up to the
   end of a line or a sentence, or the last comma that fits. */
static int firstPart(const unsigned char *text)
{
    const int max = 120;
    int comma = 0, i = 0;
    while (text[i]) {
        if (i >= max)
            return comma ? comma : i;
        const int c = text[i];
        if (c > 0x80 && text[i + 1]) {
            const int c2 = c << 8 | text[i + 1];
            i += 2;
            /* 。！？； and ，、： */
            if (c2 == 0xa1a3 || c2 == 0xa3a1 || c2 == 0xa3bf || c2 == 0xa3bb)
                return i;
            if (c2 == 0xa3ac || c2 == 0xa1a2 || c2 == 0xa3ba)
                comma = i;
            continue;
        }
        i++;
        if (c == '\n' || c == '!' || c == '?' || c == ';')
            return i;
        if (c == ',' || c == ' ')
            comma = i;
    }
    return i;
}
#endif

TranslateMainWindow::~TranslateMainWindow()
{
    m_tts->soundStop();
    if (m_speech) {
        delete [] m_speech;
        m_speech = 0;
    }
    if (m_tts)
        delete m_tts;
    m_tts = 0;
}

void TranslateMainWindow::closeEvent(QCloseEvent *e)
{
    Global::hideInputMethod();
    m_tts->soundStop();
    QDialog::closeEvent(e);
}

/* The engine wants a closed sentence: a full-width mark at the end becomes the
   ASCII one, and a text without a mark gets a full stop. text has room for it.
   Vendor bug: an empty text would read text[-1]; no caller passes one. */
void TranslateMainWindow::changeEndSingle(unsigned char *text)
{
    int last = strlen((char *)text) - 1;
#ifndef __mips__
    if (last < 0)
        return;
#endif
    if (text[last] > 0x7f) {
        if (text[last - 1] == 0xa1 && text[last] == 0xa3) {              /* 。 */
            text[last - 1] = '.';
            text[last] = 0;
        } else if (text[last - 1] == 0xa3 && text[last] == 0xa4) {       /* ￥ */
            text[last - 1] = ',';
            text[last] = 0;
        } else if (text[last - 1] == 0xa3 && text[last] == 0xbb) {       /* ； */
            text[last - 1] = ';';
            text[last] = 0;
        } else if (text[last - 1] == 0xa3 && text[last] == 0xa1) {       /* ！ */
            text[last - 1] = '!';
            text[last] = 0;
        } else if (text[last - 1] == 0xa3 && text[last] == 0xbf) {       /* ？ */
            text[last - 1] = '?';
            text[last] = 0;
        } else {
            text[last + 1] = '.';
        }
    } else if (text[last] != ',' && text[last] != '.' && text[last] != '?' && text[last] != '!' && text[last] != ';') {
        text[last + 1] = '.';
    }
}

void TranslateMainWindow::translate_c2e()
{
    m_text = m_source->text();
    if (m_text.length() == 0)
        return;
    char path[256];
    strcpy(path, getenv("OPIEDIR"));
    if (path[0] && path[strlen(path) - 1] != '/')
        strcat(path, "/");
    strcat(path, "data/sxfy/dict/");
    if (MulTranInit(1, path) < 0)
        return;
    unsigned int n = m_text.length();
    unsigned int len = n * 4 + 10;
    unsigned char *src = new unsigned char[len];
    memset(src, 0, len);
    unsigned int size = n * 8 + 2560;
    char *dst = new char[size];
    memset(dst, 0, size);
    strcpy((char *)src, m_codec->fromUnicode(m_text));
#ifdef NOAH_HOST_PORT
    if (src[firstPart(src)]) {  /* more than one */
        QCString all;
        for (unsigned char *s = src; *s;) {
            unsigned char part[160];
            const int l = firstPart(s);
            memset(part, 0, sizeof(part));
            memcpy(part, s, l);
            s += l;
            int end = l;
            while (end && (part[end - 1] == '\n' || part[end - 1] == '\r' || part[end - 1] == ' '))
                part[--end] = 0;
            if (end) {
                changeEndSingle(part);
                memset(dst, 0, size);
                if (MulTranStr((char *)part, dst, 1, 0) >= 0)
                    all += dst;
            }
            all += s[-1] == '\n' ? "\n" : " ";
        }
        m_result->setText(m_codec->toUnicode(all));
        MulTranExit();
        delete [] src;
        delete [] dst;
        return;
    }
#endif
    changeEndSingle(src);
    if (MulTranStr((char *)src, dst, 1, 0) < 0)
        m_result->setText(m_codec->toUnicode(QString("").latin1()));
    else
        m_result->setText(m_codec->toUnicode(QString(dst).latin1()));
    MulTranExit();
    if (src)
        delete [] src;
    if (dst)
        delete [] dst;
}

/* Vendor quirk: an empty text returns without FreeTTranstarEC. */
void TranslateMainWindow::translate_e2c()
{
#ifdef NOAH_HOST_PORT
    if (m_source->text().isEmpty())
        return;
#endif
    char path[256];
    strcpy(path, getenv("OPIEDIR"));
    if (path[0] && path[strlen(path) - 1] != '/')
        strcat(path, "/");
    strcat(path, "data/sxfy/dict/");
    if (IniTTranstarEC(path) != 0)
        return;
    m_text = m_source->text();
    unsigned int n = m_text.length();
    if (n == 0)
        return;
    unsigned int len = n * 2 + 10;
    unsigned char *src = new unsigned char[len];
    memset(src, 0, len);
    unsigned int size = n * 4 + 2560;
#ifdef NOAH_HOST_PORT
    char *dst = new char[size + 4]; /* it ends the text with two zeros */
#else
    char *dst = new char[size];
#endif
    memset(dst, 0, size);
    strcpy((char *)src, m_codec->fromUnicode(m_text));
    changeEndSingle(src);
    if (TranEtoCTextFlow((char *)src, dst, size, 13989))
        m_result->setText(m_codec->toUnicode(QString(dst).latin1()));
    else
        m_result->setText(m_codec->toUnicode(QString("").latin1()));
    FreeTTranstarEC();
    if (src)
        delete [] src;
    if (dst)
        delete [] dst;
}

void TranslateMainWindow::translateMainProg()
{
    Global::hideInputMethod();
    m_tts->soundStop();
    switch (m_direction->currentItem()) {
    case 0:
        translate_e2c();
        break;
    case 1:
        translate_c2e();
        break;
    }
}

void TranslateMainWindow::clearScr()
{
    m_tts->soundStop();
    m_source->setText("");
    m_result->setText("");
}

void TranslateMainWindow::checkForSound()
{
    if (!m_tts->m_playing) {
        QString src, dst;
        m_tts->soundStop();
        if (m_speech) {
            delete [] m_speech;
            m_speech = 0;
        }
        src = m_source->text();
        dst = m_result->text();
        if (src.length() + dst.length() == 0)
            return;
        int len = (src.length() + dst.length()) * 3 + 10;
        m_speech = new char[len];
        memset(m_speech, 0, len);
        if (src.length()) {
            strcpy(m_speech, m_codec->fromUnicode(src));
            strcat(m_speech, " ");
        }
        if (dst.length())
            strcat(m_speech, m_codec->fromUnicode(dst));
        m_tts->soundStart(m_speech);
    } else
        m_tts->soundStop();
}

void TranslateMainWindow::setInputMethod(int direction)
{
    if (direction == 0)
        m_source->setDefInputMethods(29, 1);
    else if (direction == 1)
        m_source->setDefInputMethods(29, 8);
}

void TranslateMainWindow::keyPressEvent(QKeyEvent *e)
{
    switch (e->key()) {
    case 0x104e:                /* the device's read aloud key */
        checkForSound();
        break;
    case Key_Escape:
        m_tts->soundStop();
        close();
        break;
    default:
        QDialog::keyPressEvent(e);
        break;
    }
}

void TranslateMainWindow::translateFullFile()
{
    m_tts->soundStop();
    if (m_fileDialog) {
        delete m_fileDialog;
        m_fileDialog = 0;
    }
    m_fileDialog = new MyQfileDialog(this, "SelectType", FALSE,
                                     WType_TopLevel | WStyle_NoBorderEx, TRUE);
    m_fileDialog->show();
}

/* The four buttons of SetCustomButtons(4) have the numbers 4 to 7. */
void TranslateMainWindow::ButtonClicked(WindowDecorationInterface::Button b)
{
    switch ((int)b) {
    case 4:
        translateFullFile();
        break;
    case 5:
        translateMainProg();
        break;
    case 6:
        clearScr();
        break;
    case 7:
        checkForSound();
        break;
    }
}

QImage TranslateMainWindow::GetButtonImage(WindowDecorationInterface::Button b, int state) const
{
    QString file;
    bool clicked = (state & QWSButton::MouseOver) && (state & QWSButton::Clicked);
    switch ((int)b) {
    case 4:
        file += QString(clicked ? "Trans_Full_.png" : "Trans_Full.png");
        break;
    case 5:
        file += QString(clicked ? "Trans_Confirm_.png" : "Trans_Confirm.png");
        break;
    case 6:
        file += QString(clicked ? "Trans_Clear_.png" : "Trans_Clear.png");
        break;
    case 7:
        file += QString(clicked ? "tts_clk.png" : "tts.png");
        break;
    }
    return QImage(QPEApplication::qpeDir() + PICS + file);
}

void TranslateMainWindow::query(const QString &text)
{
    QString s;
    m_source->setText(text);
    QPEApplication::setInputMethodHint(this, QPEApplication::AlwaysOff);
    s = m_codec->fromUnicode(m_source->text());
    char first[3];
    memset(first, 0, sizeof(first));
    strcpy(first, s.left(2).latin1());
    /* a GBK lead byte is negative; signed char on purpose (vendor: MIPS char) */
    if ((signed char)first[0] > 0)
        m_direction->setCurrentItem(0);
    else
        m_direction->setCurrentItem(1);
    translateMainProg();
}

bool TranslateMainWindow::event(QEvent *e)
{
    if (e->type() == QEvent::WindowDeactivate)
        m_tts->soundStop();
    else
        NMQDialog::event(e);
    return TRUE;
}
