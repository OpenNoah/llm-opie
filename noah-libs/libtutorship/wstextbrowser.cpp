// WSTextBrowser (see wstextbrowser.h): an other version of the file in ../../noah-apps/desktopsearch. The function order is the one that makes gcc 4.1
// emit the functions in the vendor's order (found by search); it is not the vendor's.

#include "wstextbrowser.h"
#include <qtextcodec.h>
#include <qregexp.h>
#include <qstylesheet.h>
#include <string.h>

// qrichtext.cpp (not in qrichtext_p.h).
bool isBreakable(const QChar *c, bool checkNext = FALSE);

bool WSTextBrowser::IsChineseAlpha(const unsigned char *gbk)
{
    return gbk[0] == 0xA3 && ((gbk[1] >= 0xC1 && gbk[1] <= 0xDA) ||
                              (gbk[1] >= 0xE1 && gbk[1] <= 0xFA));
}

void WSTextBrowser::viewportMousePressEvent(QMouseEvent *e)
{
    qDebug("WSTextBrowser::viewportMousePressEvent");
    if (!e)
        return;
    m_noMove = true;
    NK2QTextBrowser::viewportMousePressEvent(e);
    if (!m_highlighted.isEmpty())
        return;

    QPoint pos = QPoint(contentsX(), contentsY()) + e->pos();
    QRichTextIterator it(richText());
    it.goTo(pos);
    QChar c = it.text()[it.position().c];
    char l = c.latin1();
    if ((l >= 'A' && l <= 'Z') || (l >= 'a' && l <= 'z') || IsChinese(&c)) {
        if (!it.text().isNull() && !it.text().stripWhiteSpace().isEmpty()) {
            clearSelection();

            // Select the word at pos: from the start of its text item to the item's last
            // character or, for a letter or Chinese character that may not end a line, one
            // character on.
            QRichTextIterator from(richText());
            QRichTextIterator to(richText());
            from.goTo(pos);
            to.goTo(pos);
            from.goTo(QtTriple(from.position().a, from.position().b, 0));
            if (from.text().length() < 2) {
                to.right(TRUE);
            } else {
                QChar last = from.text()[(int)from.text().length() - 1];
                char ll = last.latin1();
                if (((ll >= 'A' && ll <= 'Z') || (ll >= 'a' && ll <= 'z') || IsChinese(&last)) &&
                    !isBreakable(&last))
                    to.right(TRUE);
                else
                    to.goTo(QtTriple(from.position().a, from.position().b, from.text().length() - 1));
            }
            selectText(from.position(), to.position());
        } else
            clearSelection();
    }
}

void WSTextBrowser::viewportMouseReleaseEvent(QMouseEvent *e)
{
    if (!m_highlighted.isEmpty())
        emit linkClicked(m_highlighted);
    else if (selectedText().simplifyWhiteSpace() != "") {
        QRect r(e->globalX(), e->globalY(), 0, 0);
        emit clickedTextSelected(selectedText(), r, e->globalPos(), m_noMove);
    }
    NK2QTextBrowser::viewportMouseReleaseEvent(e);
}

QString WSTextBrowser::getFirstLineOfCurPage()
{
    int step = QFontMetrics(font()).height() / 2;
    QRichTextIterator it(richText());
    QString line("");
    QtTriple end, start;
    bool atEnd = FALSE;
    QPoint right(width(), contentsY() + 8);
    QPoint left(12, contentsY() + 8);
    do {
        it.goTo(right);
        end = it.position();
        it.goTo(left);
        start = it.position();
        line = getMidText(start, end, &atEnd);
        line.replace(QRegExp("\t"), "");
        line.replace(QRegExp("\n"), "");
        line = line.stripWhiteSpace();
        right.ry() += step;
        left.ry() += step;
    } while (line.isEmpty() && !atEnd);
    return line;
}

bool WSTextBrowser::findFirstString(const QString &str)
{
    return findString(QtTriple(0, 0, 0), str);
}

bool WSTextBrowser::findNextString(const QString &str)
{
    return findString(m_findPos, str);
}

// 。．？；］“”（）
static const unsigned short s_otherSymbols[] = {
    0xA1A3, 0xA3AE, 0xA3BF, 0xA3BB, 0xA3DD, 0xA1B0, 0xA1B1, 0xA3A8, 0xA3A9
};

bool WSTextBrowser::IsChineseComma(const unsigned char *gbk)
{
    return gbk[0] == 0xA3 && gbk[1] == 0xAC;    // ，
}

bool WSTextBrowser::findString(const QtTriple &pos, const QString &str)
{
    if (str.isEmpty())
        return FALSE;
    QRichTextIterator it(richText());
    it.goTo(pos);
    QtTriple start, end;
    int col = pos.c;
    QString key = str.lower();
    QString match("");
    QString s = it.text().mid(col);
    int column = 0;
    bool matching = false;
    for (;;) {
        s = s.lower();
        int len = s.length();
        for (int i = 0; i < len; i++) {
            match += s.mid(i, 1);
            if (key.startsWith(match)) {
                if (!matching) {
                    matching = true;
                    start = it.position();
                    start.c = i + col;
                }
                if (match == key) {
                    end = it.position();
                    end.c = col + i + 1;
                    selectText(start, end);
                    m_findPos = end;
                    return TRUE;
                }
            } else {
                match = "";
                matching = false;
            }
        }
        // (selectedText()'s column count, with s for its result string)
        if (!s.isEmpty()) {
            if (s.length() + column > 79 &&
                it.outmostParagraph()->style->whiteSpaceMode() == QStyleSheetItem::WhiteSpaceNormal) {
                s = "\n";   // RE: vendor quirk: replaces the text (selectedText() appends)
                column = 0;
            }
            if (s[(int)s.length() - 1] == '\n')
                column = 0;
            column += s.length();
        }
        int oldpar = it.position().a;
        if (!it.right(FALSE))
            return FALSE;
        if (it.position().a != oldpar) {
            s = "\n";       // RE: vendor quirk, as above
            column = 0;
        }
        s = it.text();
        col = 0;
    }
}

QString WSTextBrowser::getCurPageText()
{
    QPoint p1 = QPoint(contentsX(), contentsY()) + QPoint(8, 12);
    QPoint p2 = QPoint(visibleWidth(), visibleHeight() - 12) + QPoint(contentsX(), contentsY());
    m_page = p2;
    QRichTextIterator from(richText());
    from.goTo(p1);
    QRichTextIterator to(richText());
    to.goTo(p2);
    return getMidText(from.position(), to.position(), 0);
}

QString WSTextBrowser::getNextPageText()
{
    QPoint p1 = m_page;
    int h = visibleHeight();
    m_page.ry() += h;
    QPoint p2 = m_page;
    QRichTextIterator from(richText());
    from.goTo(p1);
    QRichTextIterator to(richText());
    to.goTo(p2);
    return getMidText(from.position(), to.position(), 0);
}

QString WSTextBrowser::pureText(int page)
{
    QtTriple start(0, 0, 0);
    QtTriple end(0x7fffffff, 0x7fffffff, 0x7fffffff);
    if (page >= 0) {
        int w = width();
        int h = height();
        // the end of the last page asked for: the next page starts there
        static int s_lastPage;
        static QPoint s_lastEnd;
        QPoint p1(0, page * h);
        QPoint p2(w, 0);
        QRichTextIterator it(richText());
        if (page == s_lastPage + 1)
            p1 = s_lastEnd;
        p2.ry() = h + p1.y();
        s_lastPage = page;
        s_lastEnd = p2;
        it.goTo(p2);
        end = it.position();
        it.goTo(p1);
        start = it.position();
    }
    return getMidText(start, end, 0);
}

QString WSTextBrowser::getMidText(const QtTriple &start, const QtTriple &end, bool *atEnd)
{
    QRichTextIterator it(richText());
    QString txt("");
    QString s;
    it.goTo(start);
    s = it.text().mid(start.c);
    int column = 0;
    if (atEnd)
        *atEnd = FALSE;
    while (it.position() < end) {
        if (!s.isEmpty()) {
            if (column + s.length() > 79 &&
                it.outmostParagraph()->style->whiteSpaceMode() == QStyleSheetItem::WhiteSpaceNormal) {
                txt += '\n';
                column = 0;
            }
            if (s[(int)s.length() - 1] == '\n')
                column = 0;
            txt += s;
            column += s.length();
        }
        int oldpar = it.position().a;
        if (!it.right(FALSE)) {
            if (atEnd)
                *atEnd = TRUE;
            break;
        }
        if (it.position().a != oldpar) {
            txt += '\n';
            column = 0;
        }
        s = it.text();
        if (it.position().a == end.a && it.position().b == end.b)
            s = s.left(end.c);
    }
    return txt;
}

bool WSTextBrowser::IsChinese(const QChar *c)
{
    QString s(*c);
    char gbk[3] = "";
    strcpy(gbk, QTextCodec::codecForName("gbk")->fromUnicode(s));
    bool ret = false;
    if (!IsChineseComma((const unsigned char *)gbk) &&
        !IsChineseOtherSymbol((const unsigned char *)gbk) &&
        !IsChineseAlpha((const unsigned char *)gbk) &&
        !IsChineseNumeral((const unsigned char *)gbk)) {
        unsigned char b = gbk[0];
        if (b >= 0x81 && b <= 0xA0)
            ret = true;
        else
            ret = b >= 0xAA && b <= 0xFE;
    }
    return ret;
}

void WSTextBrowser::setContent(QString text, QString context)
{
    m_longText = text;
    m_longContext = context;
    m_longPos = 0;
    setText(getOneSizeText(), QString::null);
    startTimer(100);
}

void WSTextBrowser::resetContent()
{
    killTimers();
    m_longPos = 0;
    setText(getOneSizeText(), QString::null);
    startTimer(100);
}

void WSTextBrowser::timerEvent(QTimerEvent *)
{
    QString s = getOneSizeText();
    if (s != QString::null)
        append(s);
    else
        killTimers();
}

// The next piece of the long text: up to the first line break after 1024 characters.
QString WSTextBrowser::getOneSizeText()
{
    QString s = QString::null;
    if (m_longPos + 1 < m_longText.length()) {
        if (m_longText.length() < m_longPos + 1024 + 1) {
            // vendor: the last character is lost
            s = m_longText.mid(m_longPos, m_longText.length() - m_longPos - 1);
            m_longPos = m_longText.length() - 1;
        } else {
            int end = m_longText.find("<br/>", m_longPos + 1024);
            if (end != -1) {
                s = m_longText.mid(m_longPos, end - m_longPos);
                m_longPos = end + QString("<br/>").length();
            } else {
                s = m_longText.mid(m_longPos, m_longText.length() - m_longPos - 1);
                m_longPos = m_longText.length() - 1;
            }
        }
    }
    if (s != QString::null && m_longContext != QString::null)
        ;       // vendor: nothing follows
    return s;
}

WSTextBrowser::~WSTextBrowser()
{
}

WSTextBrowser::WSTextBrowser(QWidget *parent, const char *name)
    : NK2QTextBrowser(parent, name)
{
    m_longText = QString::null;
    m_longContext = QString::null;
    m_longPos = 0;
    m_findPos = QtTriple(0, 0, 0);
    m_page = QPoint(0, 0);
    connect(this, SIGNAL(highlighted(const QString &)),
            this, SLOT(procHighlighted(const QString &)));
}

void WSTextBrowser::viewportMouseMoveEvent(QMouseEvent *e)
{
    m_noMove = false;
    NK2QTextBrowser::viewportMouseMoveEvent(e);
}

void WSTextBrowser::keyPressEvent(QKeyEvent *e)
{
    if (!e)
        return;
    NK2QTextBrowser::keyPressEvent(e);
}

void WSTextBrowser::resetHighlightedText()
{
    m_highlighted = QString::null;
    NK2QTextBrowser::resetHighlightedText();
}

void WSTextBrowser::procHighlighted(const QString &link)
{
    m_highlighted = link;
}

bool WSTextBrowser::IsChineseNumeral(const unsigned char *gbk)
{
    return gbk[0] == 0xA3 && gbk[1] >= 0xB0 && gbk[1] <= 0xB9;
}

int WSTextBrowser::IsChineseOtherSymbol(const unsigned char *gbk)
{
    for (int i = 0; i < 9; i++) {
        if (((gbk[0] << 8) | gbk[1]) == s_otherSymbols[i])
            return -1;      // RE: vendor: -1 for yes
    }
    return 0;
}
