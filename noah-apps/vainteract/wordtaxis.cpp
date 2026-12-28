/*
 * wordtaxis.cpp: wordTaxis, the exercise with words to put in order.
 */
#include <iostream>
#include <qpe/qpeapplication.h>
#include <qfontmetrics.h>
#include <qlabel.h>
#include <qpainter.h>
#include <qtextcodec.h>
#include <qwindowsystem_qws.h>
#include <stdio.h>
#include <stdlib.h>
#include "hintwnd.h"
#include "mainwnd.h"
#include "wordtaxis.h"
#include <qpe/noahresize.h>

wordTaxis::wordTaxis(QWidget *parent, const char *name, WFlags f)
    : NMQWidget(parent, name, f), m_string(""), m_color(50, 150, 50), m_frame("")
{
    resize(320, 214);
    m_count = 0;
    m_submitted = FALSE;
    for (int i = 0; i < WT_WORDS; i++) {
        m_word[i] = 0;
        m_chosen[i] = 0;
    }
    QString file = ((mainWnd *)qApp->mainWidget())->skinPath + "frame.png";
    setCaption(tr("wordTaxis"));
    setName("wordTaxis");
    clearWFlags(WStyle_Minimize);
    SetCustomButtons(3);
    m_frame.convertFromImage(QImage(file));
#ifdef NOAH_HOST_RESIZE
    noahOwnLayout(this);
    m_vendorFrame = m_frame;
#endif
    show();
}

void wordTaxis::ButtonClicked(WindowDecorationInterface::Button b)
{
    int i;

    switch (b) {
    case WindowDecorationInterface::ExtraA:
        if (!m_submitted)
            submitAnswer();
        break;
    case WindowDecorationInterface::ExtraB:     /* the last word back */
        if (!m_submitted && m_chosen[0]) {
            i = 0;
            while (m_chosen[i])
                i++;
            i--;
            if (i >= 0) {
                m_word[atoi(m_chosen[i]->name())] = m_chosen[i];
                m_chosen[i] = 0;
                repaint();
            }
        }
        break;
    case WindowDecorationInterface::ExtraC:     /* all words back */
        if (!m_submitted) {
            for (i = 0; m_chosen[i]; i++) {
                m_word[atoi(m_chosen[i]->name())] = m_chosen[i];
                m_chosen[i] = 0;
            }
            repaint();
        }
        break;
    }
}

void wordTaxis::keyReleaseEvent(QKeyEvent *e)
{
    mainWnd *wnd = (mainWnd *)qApp->mainWidget();
    switch (e->key()) {
    case Key_Escape:
        gettimeofday(&wnd->lastTime, 0);
        close();
        break;
    case Key_Return:
    case Key_Enter:
        submitAnswer();
        break;
    }
}

void wordTaxis::submitAnswer()
{
    int i;

    if (m_submitted)
        return;
    QString s;
    if (m_submitted)
        return;
    for (i = 0; m_chosen[i]; i++)
        s += m_chosen[i]->text() + ' ';
    s = s.stripWhiteSpace();
    if (s == m_string) {
        hintWnd w(this, tr("right"), 3000, "dialogbg.png", "right.gif");
        w.exec();
        m_submitted = TRUE;
        for (i = 0; m_chosen[i]; i++) {
            delete m_chosen[i];
            m_chosen[i] = 0;
        }
        close();
    } else {
        for (i = 0; m_chosen[i]; i++) {
            m_word[atoi(m_chosen[i]->name())] = m_chosen[i];
            m_chosen[i] = 0;
        }
        hintWnd w(this, tr("wrong"), 2000, "dialogbg.png", "wrong.gif");
        w.exec();
        m_submitted = TRUE;
        /* the title bar: its buttons change */
        QApplication::postEvent(topData()->qwsManager, new QPaintEvent(QRect(0, -24, width(), 24), FALSE));
        m_count = 0;
        m_string = m_result;
        for (i = 0; m_word[i]; i++) {
            delete m_word[i];
            m_word[i] = 0;
        }
        repaint();
    }
}

wordTaxis::~wordTaxis()
{
}

#ifdef NOAH_HOST_RESIZE
void wordTaxis::resizeEvent(QResizeEvent *)
{
    if (!m_vendorFrame.isNull())
        m_frame.convertFromImage(m_vendorFrame.convertToImage().smoothScale(width(), height()));
}
#endif

void wordTaxis::paintEvent(QPaintEvent *e)
{
#ifdef NOAH_HOST_RESIZE
    const QRect chosenRect(6 * width() / 320, 5 * height() / 214, 307 * width() / 320, 95 * height() / 214);
    const QRect wordRect(6 * width() / 320, 111 * height() / 214, 307 * width() / 320, 95 * height() / 214);
#else
    static QRect chosenRect(6, 5, 307, 95);
    static QRect wordRect(6, 111, 307, 95);
#endif
    QPainter p(this);

    p.setPen(black);
    int x1 = chosenRect.x();
    int y1 = chosenRect.y();
    int x2 = wordRect.x();
    int y2 = wordRect.y();
    QTextCodec *codec = QTextCodec::codecForName("gbk");
    QWidget::paintEvent(e);
    p.drawPixmap(0, 0, m_frame);
    if (m_submitted)
        p.drawText(chosenRect, AlignLeft | WordBreak, codec->toUnicode(m_string.latin1()));
    else
        for (int i = 0; i < m_count; i++) {
            if (m_chosen[i]) {
                if (x1 + m_chosen[i]->width() > chosenRect.right()) {
                    x1 = chosenRect.x();
                    y1 += m_chosen[i]->height() + 2;
                }
                m_chosen[i]->move(x1, y1);
                m_chosen[i]->show();
                x1 += m_chosen[i]->width() + 4;
            }
            if (m_word[i]) {
                if (x2 + m_word[i]->width() > wordRect.right()) {
                    x2 = wordRect.x();
                    y2 += m_word[i]->height() + 2;
                }
                m_word[i]->move(x2, y2);
                m_word[i]->show();
                x2 += m_word[i]->width() + 4;
            }
        }
}

QImage wordTaxis::GetButtonImage(WindowDecorationInterface::Button b, int state) const
{
    static const char *const normal[] = { "submit.png", "undo.png", "clear.png" };
    static const char *const clicked[] = { "submit_clk.png", "undo_clk.png", "clear_clk.png" };
    static const char *const grey[] = { "submit_gry.png", "undo_gry.png", "clear_gry.png" };
    QString file;
    mainWnd *wnd = (mainWnd *)qApp->mainWidget();
    bool down = (state & QWSButton::MouseOver) && (state & QWSButton::Clicked);

    if (m_submitted)
        return QImage(file = wnd->skinPath + grey[b - WindowDecorationInterface::ExtraA]);
    file = wnd->skinPath + (down ? clicked : normal)[b - WindowDecorationInterface::ExtraA];
    return QImage(file);
}

bool wordTaxis::setString(QString &s)
{
    QString word;

    m_submitted = FALSE;
    QTextCodec *codec = QTextCodec::codecForName("gbk");
    m_string = s;
    m_string = m_string.stripWhiteSpace();
    if (m_string.length() == 0)
        return FALSE;
    int i = 0;
    while ((i = m_string.find(' ', i + 1)) != -1)
        m_count++;
    m_count++;
#ifdef NOAH_HOST_PORT           // Vendor bug: more words than places
    if (m_count >= WT_WORDS) {
        m_count = 0;
        m_submitted = TRUE;     // shown, without the exercise
        repaint();
        return FALSE;
    }
#endif
#ifndef __mips__
    if (m_count >= WT_WORDS)            /* the loops stop at an empty place */
        m_count = WT_WORDS - 1;
    int placed = 0;
#endif
    QPainter p(this);
    QFontMetrics fm(p.font());
    fm.width(m_string);
    int start = 0;
    int from = 1;
    int end;
    while ((end = m_string.find(' ', from))) {
#ifndef __mips__
        if (++placed == m_count)        /* the last place takes the rest */
            end = -1;
#endif
        word = m_string.mid(start, end == -1 ? m_string.length() - start : end - start);
        /* a free place at random */
        int n;
        do {
            n = rand() % m_count;
        } while (m_word[n]);
        char buf[3] = { 0 };
        sprintf(buf, "%d", n);
        m_word[n] = new QLabel(this, buf);
        m_word[n]->setBackgroundColor(m_color);
        m_word[n]->setText(codec->toUnicode(word.latin1()));
        m_word[n]->adjustSize();
        m_word[n]->setFocusPolicy(StrongFocus);
        m_word[n]->installEventFilter(this);
        start = from = end + 1;
        if (end == -1)
            break;
    }
    return TRUE;
}

/* A click on a word moves it to the other table. */
bool wordTaxis::eventFilter(QObject *o, QEvent *e)
{
    if (!strcmp("QLabel", o->className()) && e->type() == QEvent::MouseButtonRelease) {
        int i;
        for (i = 0; i < m_count; i++) {
            if (!m_chosen[i])
                break;
            if (o == m_chosen[i]) {
                m_word[atoi(o->name())] = m_chosen[i];
                for (; m_chosen[i]; i++)
                    m_chosen[i] = m_chosen[i + 1];
                repaint();
                return QObject::eventFilter(o, e);
            }
        }
        m_chosen[i] = (QLabel *)o;
        m_word[atoi(o->name())] = 0;
        repaint();
        std::cout << ((QLabel *)o)->text().ascii() << std::endl;
    }
    return QObject::eventFilter(o, e);
}

QString wordTaxis::GetButtonTip(WindowDecorationInterface::Button b)
{
    static const QString tip[] = { tr("submit"), tr("undo"), tr("clear") };

    switch (b) {
    case WindowDecorationInterface::ExtraA:
    case WindowDecorationInterface::ExtraB:
    case WindowDecorationInterface::ExtraC:
        return tip[b - WindowDecorationInterface::ExtraA];
    }
    return NMTitleButtonsInterface::GetButtonTip(b);
}

void wordTaxis::setResult(QString &s)
{
    m_result = s;
}

void wordTaxis::closeEvent(QCloseEvent *e)
{
    mainWnd *wnd = (mainWnd *)qApp->mainWidget();
    int i;

    for (i = 0; m_chosen[i]; i++) {
        delete m_chosen[i];
        m_chosen[i] = 0;
    }
    for (i = 0; m_word[i]; i++) {
        delete m_word[i];
        m_word[i] = 0;
    }
    m_count = 0;
    m_submitted = FALSE;
    m_string = "";
    wnd->study = 0;
    wnd->grabKeyboard();
    wnd->show();
    e->accept();
}
