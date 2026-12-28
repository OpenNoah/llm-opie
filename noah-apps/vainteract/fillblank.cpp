/*
 * fillblank.cpp: fillBlank, the exercise with a word left out of a sentence.
 */
#include <qfontmetrics.h>
#include <qlineedit.h>
#include <iostream>
#include <stdlib.h>
#include <qtextcodec.h>
#include <qpe/qcopenvelope_qws.h>
#include "fillblank.h"
#include <qpe/qpeapplication.h>
#include "hintwnd.h"
#include <qwindowsystem_qws.h>
#include "mainwnd.h"
#include <qpainter.h>
#include <qpe/noahresize.h>
#include <qlabel.h>             // not needed; with it the compiler makes the same code as the vendor's

fillBlank::fillBlank(QWidget *parent, const char *name, WFlags f)
    : NMQWidget(parent, name, f), m_string(""), m_answer(""), m_rect(1, 7, 318, 214)
{
#ifdef NOAH_HOST_RESIZE
    noahOwnLayout(this);
#else
    setFixedSize(320, 214);
#endif
    m_edit = 0;
    setCaption(tr("fillblank"));
    setName("fillblank");
    clearWFlags(WStyle_Minimize);
    SetCustomButtons(1);
}

void fillBlank::paintEvent(QPaintEvent *e)
{
    QWidget::paintEvent(e);
    if (m_string.length()) {
        QPainter p(this);
        p.setPen(black);
        QTextCodec *codec = QTextCodec::codecForName("gbk");
        p.drawText(m_rect, AlignLeft | WordBreak, codec->toUnicode(m_string.latin1()));
    }
}

void fillBlank::closeEvent(QCloseEvent *e)
{
    mainWnd *wnd = (mainWnd *)qApp->mainWidget();
    if (m_edit) {
        QCopChannel::send("QPE/TaskBar", "hideInputMethod()");
        QCopChannel::send("QPE/IME", "imeUnableShow()");
        delete m_edit;
        m_edit = 0;
    }
    wnd->study = 0;
    wnd->grabKeyboard();
    wnd->show();
    e->accept();
}

fillBlank::~fillBlank()
{
    if (m_edit) {
        QCopChannel::send("QPE/TaskBar", "hideInputMethod()");
        delete m_edit;
        m_edit = 0;
    }
}

QString fillBlank::GetButtonTip(WindowDecorationInterface::Button b)
{
    static const QString tip[] = { tr("submit") };

    if (b == WindowDecorationInterface::ExtraA)
        return tip[b - WindowDecorationInterface::ExtraA];
    return NMTitleButtonsInterface::GetButtonTip(b);
}

void fillBlank::ButtonClicked(WindowDecorationInterface::Button b)
{
    if (b == WindowDecorationInterface::ExtraA)
        submitAnswer();
}

/* residual: two registers are exchanged (start, the address of a temporary); start is set to 0 once, not twice */
bool fillBlank::setString(QString &s)
{
    m_submitted = FALSE;
    m_string = s;
    m_string = m_string.stripWhiteSpace();
    if (m_string.length() == 0)
        return FALSE;

    /* a word at random is the answer */
    int count = 0;
    int i = 0;
    while ((i = m_string.find(' ', i + 1)) != -1)
        count++;
    int n = rand() % (count + 1);
    int start = 0;
    int from = 1;
    for (i = 0; i != n; i++) {
        int pos = m_string.find(' ', from);
        if (pos == -1)
            break;
        from = start = pos + 1;
    }
    int end = m_string.find(' ', start);
    int len;
    if (end == -1)
        len = m_string.length() - start;
    else
        len = end - start;
    m_answer = m_string.mid(start, len);
    QString line;
    line.fill('_', len);
    m_string.replace(start, len, line);
    m_string.insert(start, '(');
    m_string.insert(start + len + 1, ')');

    if (!m_edit) {
        QCopChannel::send("QPE/IME", "imeEnableShow()");
        m_edit = new QLineEdit(this);
        m_edit->setDefInputMethods(21, 1);
    }
#ifdef NOAH_HOST_RESIZE
    placeEdit(start);
#else
    /* the place of the word, if the text is broken as drawText() does */
    QPainter p(this);
    QFontMetrics fm(p.font());
    QRect &r = m_rect;
    QString left = m_string.left(start + len + 1) + " ";
    int y = 0;
    int pos = 0;
    while (fm.width(left) > r.width()) {
        while (fm.width(left, pos) < r.width()) {
            pos = left.find(' ', pos + 1);
            if (pos == -1)
                break;
        }
        if (pos == -1)
            break;
        pos = left.findRev(' ', pos - 1);
        left.remove(0, pos + 1);
        y += fm.height();
    }
    int x = r.x() + fm.width(left, left.find('_'));
    m_edit->setGeometry(x, y + 7, len * fm.width('_'), fm.lineSpacing());
#endif
    m_edit->setMaxLength(m_answer.length());
    m_edit->setFrame(FALSE);
    QImage bg = backgroundPixmap()->convertToImage();
    QPixmap pm;
    pm.convertFromImage(bg.copy(0, 0, m_edit->width(), m_edit->height()));
    m_edit->setBackgroundPixmap(pm);
    m_edit->show();
    m_edit->setFocus();
    return TRUE;
}

#ifdef NOAH_HOST_RESIZE
void fillBlank::placeEdit(int start)
{
    const int len = m_answer.length();
    /* the place of the word, if the text is broken as drawText() does */
    QPainter p(this);
    QFontMetrics fm(p.font());
    QRect &r = m_rect;
    QString left = m_string.left(start + len + 1) + " ";
    int y = 0;
    int pos = 0;
    while (fm.width(left) > r.width()) {
        while (fm.width(left, pos) < r.width()) {
            pos = left.find(' ', pos + 1);
            if (pos == -1)
                break;
        }
        if (pos == -1)
            break;
        pos = left.findRev(' ', pos - 1);
        left.remove(0, pos + 1);
        y += fm.height();
    }
    int x = r.x() + fm.width(left, left.find('_'));
    m_edit->setGeometry(x, y + 7, len * fm.width('_'), fm.lineSpacing());
}

void fillBlank::resizeEvent(QResizeEvent *)
{
    m_rect = QRect(1, 7, width() - 2, height());
    if (m_edit)
        placeEdit(m_string.find("(_"));
}
#endif

void fillBlank::submitAnswer()
{
    if (m_submitted)
        return;
    QString s = m_edit->text();
    QCopChannel::send("QPE/TaskBar", "hideInputMethod()");
    if (s == m_answer) {
        hintWnd w(this, tr("right"), 5000, "dialogbg.png", "right.gif");
        w.exec();
        m_submitted = TRUE;
        close();
    } else {
        hintWnd w(this, tr("wrong"), 1000, "dialogbg.png", "wrong.gif");
        w.exec();
        m_submitted = TRUE;
        /* the title bar: its button changes */
        QApplication::postEvent(topData()->qwsManager, new QPaintEvent(QRect(0, -24, width(), 24), FALSE));
        if (m_edit) {
            delete m_edit;
            m_edit = 0;
        }
        m_string = m_result;
        repaint();
    }
}

void fillBlank::setResult(QString &s)
{
    m_result = s;
}

void fillBlank::keyReleaseEvent(QKeyEvent *e)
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

QImage fillBlank::GetButtonImage(WindowDecorationInterface::Button b, int state) const
{
    QString file;
    mainWnd *wnd = (mainWnd *)qApp->mainWidget();
    bool down = (state & QWSButton::MouseOver) && (state & QWSButton::Clicked);

    if (m_submitted)
        return QImage(file = wnd->skinPath + "submit_gry.png");
    file = wnd->skinPath + (down ? "submit_clk.png" : "submit.png");
    return QImage(file);
}
