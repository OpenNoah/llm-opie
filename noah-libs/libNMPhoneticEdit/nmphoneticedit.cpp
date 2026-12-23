/*
 * nmphoneticedit.cpp: the input line for phonetics and its on-screen keyboard
 * (libNMPhoneticEdit).
 *
 * A phonetic sign has three forms: the key's number on the keyboard (1..46; 47
 * and 48 are backspace and delete), the byte in the dictionary files (33..78,
 * the key's number + 32) and the character on the screen. Most characters are
 * GBK codes 0xA643..0xA684: a user-defined area, which the codec maps to U+E6A9..
 * U+E6E9 and of the firmware's fonts only "noah" contains (table in notes 53).
 */
#include "nmphoneticedit.h"

#include <stdlib.h>
#include <string.h>
#include <qlist.h>
#include <qpainter.h>
#include <qpixmap.h>
#include <qtextcodec.h>
#include <qpe/global.h>

QString Dict_qembed_findData(const char *path);

#define PHONETIC_COUNT      46
#define KEY_BACKSPACE       47
#define KEY_DELETE          48

/* Never used. */
static QString s_unused;

/* In the keys' order, two strings each: the byte in the dictionary and the
 * character on the screen. */
#define PHONETIC_BYTE(i)    s_phonetics[(i) << 1]
#define PHONETIC_GBK(i)     s_phonetics[((i) << 1) + 1]
static const char s_phonetics[PHONETIC_COUNT * 2][3] = {
    "!", "\xa6\x57", "\"", "\xa6\x6a", "#", "\xa6\x52",
    "$", "\xa6\x51", "%", "\xa6\x7a", "&", "\xa6\x59",
    "'", "\xa6\x5a", "(", "\xa6\x5f", ")", "\xa6\x5d",
    "*", "\xa6\x5e", "+", "\xa6\x50", ",", "\xa6\x6b",
    "-", "\xa6\x53", ".", "\xa6\x6d", "/", "\xa6\x6e",
    "0", "\xa6\x6f", "1", "\xa6\x70", "2", "\xa6\x71",
    "3", "\xa6\x72", "4", "\xa6\x73", "5", "\xa6\x74",
    "6", "\xa6\x75", "7", "\xa6\x76", "8", "\xa6\x77",
    "9", "\xa6\x79", ":", "\xa6\x5b", ";", "\xa6\x7b",
    "<", "\xa6\x7c", "=", "\xa6\x7d", ">", "\xa6\x7e",
    "?", "\xa6\x80", "@", "\xa6\x81", "A", "\xa6\x82",
    "B", "\xa6\x4e", "C", "\xa6\x5c", "D", "\xa6\x84",
    "E", "\xa6\x55", "F", "\xa6\x56", "G", "\xa6\x58",
    "H", "\xa6\x4f", "I", ",", "J", "\xa6\x69",
    "K", "[", "L", "]", "M", "\xa6\x43",
    "N", " ",
};

#ifdef NOAH_HOST_PORT
/* The keys' signs in Unicode. */
static const unsigned short s_unicode[PHONETIC_COUNT] = {
    0x00e6, 'a',    0x0254, 0x0259, 0x028c, 0x0252, 0x025b, 0x014b, 0x0283, 0x0292, 0x0251, 'b',
    0,      'd',    'e',    'f',    'g',    'h',    'i',    'j',    'k',    'l',    'm',    'n',
    'p',    0x03b8, 'r',    's',    't',    'u',    'v',    'w',    'x',    0x026a, 0x00f0, 'z',
    0x025a, 0x025d, 0x028a, 0x025c, ',',    0x02c8, '[',    ']',    0x02d0, ' ',
};

/* The key (1..46) for a character of the text or one typed on a keyboard; 0:
   none. */
static int phoneticKey(QChar c)
{
    if (c == '\'')
        c = QChar((ushort)0x02c8);
    else if (c == ':')
        c = QChar((ushort)0x02d0);
    QTextCodec *gbk = QTextCodec::codecForName("gbk");
    for (int j = 0; j < PHONETIC_COUNT; j++)
        if (c.unicode() == s_unicode[j] || c == gbk->toUnicode(PHONETIC_GBK(j)).at(0))
            return j + 1;
    return 0;
}
#endif

NMPhoneticInput::NMPhoneticInput(QWidget *parent, const char *name)
    : QLineEdit(parent, name)
{
    memset(m_phonetics, 0, sizeof(m_phonetics));
}

NMPhoneticInput::~NMPhoneticInput()
{
}

bool NMPhoneticInput::event(QEvent *e)
{
    if (e->type() == QEvent::FocusOut)
        emit loseFocus();
    else if (e->type() == QEvent::FocusIn)
        emit getFocus();
#ifdef NOAH_HOST_PORT
    /* A keyboard's letters are signs; what is no sign is not taken. */
    if (e->type() == QEvent::KeyPress) {
        QKeyEvent *ke = (QKeyEvent *)e;
        const QString s = ke->text();
        if (s.length() == 1 && s.at(0).unicode() >= 0x20 && s.at(0).unicode() != 0x7f
            && !(ke->state() & (ControlButton | AltButton))) {
            const int key = phoneticKey(s.at(0));
            if (key)
                receiveMessage(key);
            ke->accept();
            return true;
        }
    }
#endif
    return QLineEdit::event(e);
}

/* A key of the keyboard. */
void NMPhoneticInput::receiveMessage(int key)
{
    int pos = cursorPosition();

    if (key == KEY_BACKSPACE) {
        backspace();
    } else if (key == KEY_DELETE) {
        del();
    } else {
        int len = text().length();
#ifdef NOAH_HOST_PORT
        if (len >= maxLength() && !hasMarkedText())
#else
        if (len >= maxLength())
#endif
            return;
        /* Vendor bug: pos is the cursor before the marked text is deleted. If
         * the mark was left of it, the sign goes too far to the right, and
         * past the end insert() fills up with spaces. */
        if (hasMarkedText())
            del();
#ifdef NOAH_HOST_PORT
        pos = cursorPosition();
#endif
        m_text = text();
        m_text.insert(pos, QTextCodec::codecForName("gbk")->toUnicode(PHONETIC_GBK(key - 1)));
        setText(m_text);
        setCursorPosition(pos + 1);
    }
}

/* The text as the dictionary's bytes. */
QString NMPhoneticInput::getText()
{
    char buf[256];
    int len = text().length();

    /* Vendor bug: with 256 signs there is no room for the NUL. */
#ifdef __mips__
    if (len > sizeof(buf))
        len = sizeof(buf);
#else
    if (len > (int)sizeof(buf) - 1)
        len = sizeof(buf) - 1;
#endif
    memset(buf, 0, sizeof(buf));
#ifdef NOAH_HOST_PORT
    int n = 0;
    for (int k = 0; k < len && n < (int)sizeof(buf) - 1; k++) {
        const int key = phoneticKey(text().at(k));
        if (key)
            buf[n++] = PHONETIC_BYTE(key - 1)[0];
    }
    return QString(buf);
#endif
    for (int i = 0; i < len; i++) {
        /* Vendor bug: a character that is not in the table leaves a NUL, so
         * the text ends there. */
        for (int j = 0; j < PHONETIC_COUNT; j++) {
            QString s = QTextCodec::codecForName("gbk")->toUnicode(PHONETIC_GBK(j));
            if (text().at(i) == s.at(0)) {
                buf[i] = PHONETIC_BYTE(j)[0];
                break;
            }
        }
    }
    return QString(buf);
}

/* Does not change the text shown. */
void NMPhoneticInput::initContent(const char *phonetics)
{
    memset(m_phonetics, 0, sizeof(m_phonetics));
    strcpy(m_phonetics, phonetics);
}

void NMPhoneticInput::delChar(int pos)
{
    int len = strlen(m_phonetics);
    int i;

    for (i = pos; i < len; i++)
        m_phonetics[i] = m_phonetics[i + 1];
    m_phonetics[i] = 0;
}

NMPhoneDsp::NMPhoneDsp(QWidget *parent, const char *name)
    : QWidget(parent, name, 0)
{
    setBackgroundColor(QColor(Qt::white));
    setGeometry(2, 134, 316, 82);
    m_bPressed = false;
    m_key = 0;
}

NMPhoneDsp::~NMPhoneDsp()
{
}

bool NMPhoneDsp::event(QEvent *e)
{
    Global::hideInputMethod();
    switch (e->type()) {
    case QEvent::Paint:
        paintEvent(0);
        return true;
    case QEvent::Resize:
    case QEvent::Show:
    case QEvent::WindowActivate:
    case QEvent::CaptionChange:
    case QEvent::ParentPaletteChange:
        return true;
    default:
        break;
    }
    return QWidget::event(e);
}

void NMPhoneDsp::showEvent(QShowEvent *)
{
    Global::hideInputMethod();
}

void NMPhoneDsp::paintEvent(QPaintEvent *)
{
    QPainter p;
    QString dir(getenv("OPIEDIR"));     /* not used */

    p.begin(this);
    p.drawPixmap(0, 0, QPixmap(Dict_qembed_findData(QString("/pics/np1000/dict/deco_Input.png").ascii())));
    /* The whole picture with all keys pressed; the area repainted cuts out one. */
    if (m_key && m_bPressed)
        p.drawPixmap(0, 0, QPixmap(Dict_qembed_findData(QString("/pics/np1000/dict/deco_Input_On.png").ascii())));
    p.end();
}

void NMPhoneDsp::mousePressEvent(QMouseEvent *e)
{
    QPoint p(e->x(), e->y());

    m_key = position(p.x(), p.y());
    m_bPressed = true;
    repaint(getRect(m_key));
    QWidget::mousePressEvent(e);
}

/* The key under the pen at the release counts, not the one pressed. */
void NMPhoneDsp::mouseReleaseEvent(QMouseEvent *e)
{
    m_lastKey = m_key;
    QPoint p(e->x(), e->y());
    m_key = position(p.x(), p.y());
    m_bPressed = false;
    repaint(getRect(m_lastKey));
    repaint(getRect(m_key));
    if (m_key > 0)
        emit sendMessage(m_key);
    QWidget::mouseReleaseEvent(e);
}

/* The key's area; for a number that is no key the last one asked for. */
QRect &NMPhoneDsp::getRect(int key)
{
    if (key > 0 && key <= 48) {
        m_rect.setLeft((key - 1) % 12 * 26 + 3);
        m_rect.setTop((key - 1) / 12 * 19 + 4);
        m_rect.setWidth(25);
        m_rect.setHeight(18);
    }
    return m_rect;
}

/* The key at (x, y), 0 for none: 26 x 19 per key, one pixel of it the gap. */
int NMPhoneDsp::position(int x, int y)
{
    if (x < 3 || y < 4)
        return 0;
    int x1 = (short)(x - 3);
    int y1 = (short)(y - 4);
    int col = x1 / 26;
    int row = y1 / 19;
    if (col * 26 == x1 - 25 || row * 19 == y1 - 18)
        return 0;
    if (col >= 12 || row >= 4)
        return 0;
    return row * 12 + col + 1;
}
