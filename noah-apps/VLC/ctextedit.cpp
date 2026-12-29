

#include "ctextedit.h"
#include <qmime.h>        /* QMimeSourceFactory — mimeSourceFactory */
#include <qtimer.h>       /* QTimer — the init() resize machinery */
#include <qcursor.h>
#include <qsize.h>
#include <qregexp.h>
#include <qapplication.h>
#include <qclipboard.h>
#include <qdragobject.h>
#include <qstylesheet.h>  /* QStyleSheet — styleSheet/setText sources */
#include <string.h>
#include <qiconview.h>

CTextEdit::CTextEdit(QWidget* parent, const char* name)
    : QScrollView(parent, name, 0x800000)
{

    init();
}

/* Nobody calls it. Qt's QTextView. */
CTextEdit::CTextEdit(const QString& text, const QString& context,
                     QWidget* parent, const char* name)
    : QScrollView(parent, name, 0x800000)
{
    init();
    setText( text, context );
}

void CTextEdit::init()
{
    /* Qt 2.3's QTextView::init (qtextview.cpp) with QT_NO_DRAGANDDROP (no dragTimer). d = m_engine:
     * sheet_ m_styleSheet, doc_ m_richText, factory_ m_factory, txt m_q16, mypapcolgrp m_cg24,
     * papcolgrp m_paper, mylinkcol m_color40, paplinkcol m_color48, linkunderline m_flag56,
     * textformat m_format, fcresize m_formatter72; m_flag120 bits: selection 1, dirty 2,
     * dragselection 4, ownpalette 8. */
    m_engine = new CRichTextEngine;
    m_engine->m_cg24 = palette().active();
    m_engine->m_paper = m_engine->m_cg24;
    m_engine->m_color40 = blue;
    m_engine->m_color48 = m_engine->m_color40;
    m_engine->m_flag56 = TRUE;
    m_engine->m_formatter72 = 0;

    setKeyCompression( TRUE );
    setVScrollBarMode( QScrollView::Auto );
    setHScrollBarMode( QScrollView::Auto );

    m_engine->m_richText = 0;
    m_engine->m_styleSheet = 0;
    m_engine->m_factory = 0;
    m_engine->m_q16 = QString::fromLatin1("<p></p>");
    m_engine->m_format = AutoText;
    m_engine->dirty = TRUE;          /* dirty = TRUE */
    m_engine->selection = FALSE;         /* selection = FALSE */
    m_engine->dragselection = FALSE;         /* dragselection = FALSE */
    m_engine->ownpalette = FALSE;         /* ownpalette = FALSE */

    viewport()->setBackgroundMode( PaletteBase );
    viewport()->setFocusProxy( this );
    viewport()->setFocusPolicy( WheelFocus );

    m_engine->m_timer60 = new QTimer( this, "qt_resizetimer" );
    connect( m_engine->m_timer60, SIGNAL( timeout() ), this, SLOT( doResize() ));
    m_engine->m_timer64 = new QTimer( this );
    connect( m_engine->m_timer64, SIGNAL( timeout() ), this, SLOT( doAutoScroll() ));
}

CTextEdit::~CTextEdit()
{
    /* vendor ~CTextEdit / — Qt 2.3's ~QTextView (qtextview.cpp:200): the formatter, then the rich
     * text with its format dict taken first (neither destructor owns the dict), then the engine
     * (its implicit dtor: the two QColorGroups and three QStrings). */
    delete m_engine->m_formatter72;
    CTextFormatCollection* formats =
        m_engine->m_richText ? m_engine->m_richText->m_dict4 : 0;
    delete m_engine->m_richText;
    delete formats;
    delete m_engine;
}

void CTextEdit::setText(const QString& text)
{

    setText(text, QString::null);
}

void CTextEdit::setText(const QString& text, const QString& context)
{
    /* Qt 2.3's QTextView::setText (qtextview.cpp) */
    CTextFormatCollection* formats = m_engine->m_richText?m_engine->m_richText->m_dict4:0;
    delete m_engine->m_richText;
    delete formats; //#### fix inheritance structure in rich text
    m_engine->m_richText = 0;
    m_engine->selection = FALSE;         /* selection = FALSE */

    m_engine->m_text = text;
    m_engine->m_context = context;

    if ( text.isEmpty() )
        m_engine->m_q16 = QString::fromLatin1("<p></p>");
    else if ( m_engine->m_format == AutoText ) {
        if ( QStyleSheet::mightBeRichText( text ) )
            m_engine->m_q16 = text;
        else
            m_engine->m_q16 = QStyleSheet::convertFromPlainText( text );
    }
    else if ( m_engine->m_format == PlainText )
        m_engine->m_q16 = QStyleSheet::convertFromPlainText( text );
    else // rich text
        m_engine->m_q16 = text;

    setContentsPos( 0, 0 );
    richText()->invalidateLayout();
    richText()->flow()->initialize( visibleWidth() );
    updateLayout();
    viewport()->update();
}

/* Nobody calls it. Qt's QTextView::append. */
void CTextEdit::append(const QString& text)
{
#ifdef NK2_RTX
    bool scrollBar = verticalScrollBar()->isVisible();
#endif
    richText()->append( text,  mimeSourceFactory(), styleSheet() );
    if ( isVisible() ) {
        int y = contentsHeight();
        int h = richText()->lastChild()->bottomMargin();
        if ( m_engine->m_formatter72 ) {
            m_engine->m_formatter72->updateLayout();
            doResize();
        } else
            updateLayout();
        updateContents( contentsX(), y-h, visibleWidth(), h );
    }
    m_engine->m_text += text;
#ifdef NK2_RTX
    // The scroll bar has come: the width is another one
    if ( !scrollBar && verticalScrollBar()->isVisible() ) {
        int y = contentsHeight();
        int h = richText()->lastChild()->bottomMargin();
        updateLayout();
        updateContents( contentsX(), y-h, visibleWidth(), h );
    }
#endif
}

QString CTextEdit::text() const
{

    return m_engine->m_text;
}

QString CTextEdit::context() const
{

    return m_engine->m_context;
}

void CTextEdit::createRichText()
{

    if (m_engine->m_cg24 != m_engine->m_paper)
        viewport()->setBackgroundColor(m_engine->m_cg24.base());
    m_engine->m_paper = m_engine->m_cg24;
    m_engine->m_color48 = m_engine->m_color40;

    int offset = 8;
    if (width() < 240)
        offset = 4;
    m_engine->m_richText = new CRichText(m_engine->m_q16, viewport()->font(),
                                         m_engine->m_context, offset,
                                         mimeSourceFactory(), styleSheet());
    if (m_engine->m_richText->attributes().contains("bgcolor")) {
        QColor col(m_engine->m_richText->attributes()["bgcolor"].latin1());
        if (col.isValid()) {
            m_engine->m_paper.setColor(QColorGroup::Base, col);
            viewport()->setBackgroundColor(col);
        }
    }
    if (m_engine->m_richText->attributes().contains("link")) {
        QColor col(m_engine->m_richText->attributes()["link"].latin1());
        if (col.isValid())
            m_engine->m_color48 = col;
    }
    if (m_engine->m_richText->attributes().contains("text")) {
        QColor col(m_engine->m_richText->attributes()["text"].latin1());
        if (col.isValid())
            m_engine->m_paper.setColor(QColorGroup::Text, col);
    }
    if (m_engine->m_richText->attributes().contains("background")) {
        QString imageName = m_engine->m_richText->attributes()["background"];
        QPixmap pm;
        const QMimeSource* m =
            context().isNull()
                ? mimeSourceFactory()->data(imageName)
                : mimeSourceFactory()->data(imageName, context());
        if (m) {
            if (!QImageDrag::decode(m, pm)) {
                qWarning("CTextImage: cannot load %s", imageName.latin1());
            }
        }
        if (!pm.isNull())
            m_engine->m_paper.setBrush(QColorGroup::Base,
                                       QBrush(m_engine->m_paper.base(), pm));
    }
    m_engine->m_cachePt76 = QPoint(0, 0);
}

QStyleSheet* CTextEdit::styleSheet() const
{

    return m_engine->m_styleSheet ? m_engine->m_styleSheet
                                  : QStyleSheet::defaultSheet();
}

/* Nobody calls it. Qt's QTextView::setStyleSheet. */
void CTextEdit::setStyleSheet(QStyleSheet* styleSheet)
{
    m_engine->m_styleSheet = styleSheet;
    viewport()->update();
}

QMimeSourceFactory* CTextEdit::mimeSourceFactory() const
{

    return m_engine->m_factory ? m_engine->m_factory
                               : QMimeSourceFactory::defaultFactory();
}

void CTextEdit::setMimeSourceFactory(QMimeSourceFactory* f)
{

    m_engine->m_factory = f;
    viewport()->update();
}

void CTextEdit::setPaper(const QBrush& b)
{

    m_engine->m_cg24.setBrush(QColorGroup::Base, b);
    m_engine->m_paper.setBrush(QColorGroup::Base, b);
    m_engine->ownpalette = TRUE;
    viewport()->setBackgroundColor(b.color());
    viewport()->update();
}

/* Nobody calls it. Qt's QTextView::setPaperColorGroup. */
void CTextEdit::setPaperColorGroup(const QColorGroup& colgrp)
{
    m_engine->m_cg24 = colgrp;
    m_engine->m_paper = colgrp;
    m_engine->ownpalette = TRUE;
    viewport()->setBackgroundColor( colgrp.base() );
    viewport()->update();
}

const QColorGroup& CTextEdit::paperColorGroup() const
{

    return m_engine->m_paper;
}

/* Nobody calls it. Qt's QTextView::setLinkColor. */
void CTextEdit::setLinkColor(const QColor& col)
{
    m_engine->m_color40 = col;
    m_engine->m_color48 = col;
}

const QColor& CTextEdit::linkColor() const
{
    return m_engine->m_color48;
}

void CTextEdit::setLinkUnderline(bool u)
{
    m_engine->m_flag56 = u;
}

bool CTextEdit::linkUnderline() const
{
    return m_engine->m_flag56;
}

QString CTextEdit::documentTitle() const
{
    return richText()->attributes()["title"];
}

int CTextEdit::heightForWidth(int width) const
{

    CRichText rt(m_engine->m_q16, viewport()->font(), m_engine->m_context,
                 8, mimeSourceFactory(), styleSheet());
    rt.doLayout(0, width);
    return rt.m_height100;
}

CRichText* CTextEdit::richText() const
{

    if (!m_engine->m_richText)
        const_cast<CTextEdit*>(this)->createRichText();
    return m_engine->m_richText;
}

const QBrush& CTextEdit::paper()
{

    return m_engine->m_paper.brush(QColorGroup::Base);
}

/* Nobody calls it. Qt's QTextView::paper. */
const QBrush& CTextEdit::paper() const
{
    return m_engine->m_paper.brush(QColorGroup::Base);
}

void CTextEdit::drawContentsOffset(QPainter* p, int ox, int oy,
                                   int cx, int cy, int cw, int ch)
{

    if ( !m_engine->ownpalette && m_engine->m_cg24 == m_engine->m_paper ) {
        m_engine->m_cg24 = colorGroup();
        m_engine->m_paper = m_engine->m_cg24;
    }
    CTextOptions to(&paper(), m_engine->m_color48, m_engine->m_flag56 );
    to.offsetx = ox;
    to.offsety = oy;
    if ( m_engine->selection ) {
        to.selstart = m_engine->m_anchorB96;
        to.selend = m_engine->m_anchorC108;
    }

    QRegion r(cx-ox, cy-oy, cw, ch);

    CRichTextFormatter tc( *richText() );
    tc.gotoParagraph( p, richText()->getParBefore( cy ) );
    CTextParagraph* b = tc.m_rt0;

    QFontMetrics fm( p->fontMetrics() );
    while ( b && tc.y() <= cy + ch ) {

        if ( b && b->m_flag104 ) //ensure the paragraph is laid out
            tc.updateLayout( p, cy + ch );

        tc.gotoParagraph( p, b );

        if ( tc.y() + tc.m_rt0->m_height100 > cy ) {
            do {
                tc.makeLineLayout( p );
                QRect geom( tc.lineGeometry() );
                if ( geom.bottom() > cy && geom.top() < cy+ch )
                    tc.drawLine( p, ox, oy, cx, cy, cw, ch, r, paperColorGroup(), to );
            }
            while ( tc.gotoNextLine( p ) );
        }
        b = b->nextInDocument();
    }

    to.selstart = CQtTriple();
    to.selstart = to.selend;
    richText()->flow()->drawFloatingItems( p, ox, oy, cx, cy, cw, ch, r, paperColorGroup(), to );

    p->setClipRegion(r);

    if ( paper().pixmap() )
        p->drawTiledPixmap(0, 0, visibleWidth(), visibleHeight(),
                           *paper().pixmap(), ox, oy);
    else
        p->fillRect(0, 0, visibleWidth(), visibleHeight(), paper() );

    p->setClipping( FALSE );
}

void CTextEdit::viewportResizeEvent(QResizeEvent*)
{
    /* Qt's (empty) — out of line, at Qt's position, as in the vendor */
}

void CTextEdit::doResize()
{
    /* Qt 2.3's QTextView::doResize (qtextview.cpp) */
    if ( !m_engine->m_formatter72->updateLayout( 0, m_engine->m_formatter72->y() + m_engine->m_formatter72->m_rt0->m_height100 + 1000 ) )
        m_engine->m_timer60->start( 0, TRUE );
    CTextFlow* flow = richText()->flow();
    resizeContents( QMAX( flow->m_x4-1, visibleWidth() ), flow->m_x8 );
}

void CTextEdit::resizeEvent(QResizeEvent* e)
{
    /* Qt 2.3's QTextView::resizeEvent (qtextview.cpp) */
    if ( e->size().width() == e->oldSize().width() ) {
        int vw = visibleWidth();
        QScrollView::resizeEvent( e );
        if ( vw == visibleWidth() )
            return;
    } else {
        setUpdatesEnabled( FALSE );
        QScrollView::resizeEvent( e );
        setUpdatesEnabled( TRUE);
    }
    richText()->invalidateLayout();
    richText()->flow()->initialize( visibleWidth() );
    updateLayout();
}

void CTextEdit::viewportMousePressEvent(QMouseEvent* e)
{
    /* Qt 2.3's QTextView::viewportMousePressEvent (qtextview.cpp) */
    if ( e->button() != LeftButton )
        return;
    m_engine->m_cachePt76 = e->pos() + QPoint( contentsX(), contentsY() );
    CRichTextIterator it( *richText() );
    bool within = it.goTo( m_engine->m_cachePt76 );
    bool sel = m_engine->selection && it.position() >= m_engine->m_anchorB96 && it.position() < m_engine->m_anchorC108;
    if ( !sel || !within ) {
        clearSelection();
        m_engine->m_anchorA84 = it.position();
        m_engine->m_anchorB96 = m_engine->m_anchorA84;
        m_engine->m_anchorC108 = m_engine->m_anchorB96;
        m_engine->dragselection = TRUE;      /* d->dragselection = TRUE */
    }
}

void CTextEdit::viewportMouseReleaseEvent(QMouseEvent* ev)
{
    if (ev->button() != Qt::LeftButton)
        return;                         /* [ev+28] = b — the +28 layout */
    m_engine->m_timer64->stop();        /* the autoscroll stop */
    if (m_engine->dragselection) {
        m_engine->dragselection = FALSE;      /* the press-suppressor consumed */
        return;                         /* — the selection PRESERVED */
    }
    clearSelection();
}

/* Nobody calls it. Qt's QTextView::hasSelectedText. */
bool CTextEdit::hasSelectedText() const
{
    return m_engine->selection;
}

QString CTextEdit::selectedText() const
{
    /* Qt 2.3's QTextView::selectedText (qtextview.cpp) */
    if ( !m_engine->selection )
        return QString::null;

    CRichTextIterator it( *richText() );
    it.goTo( m_engine->m_anchorB96 );

    if ( m_engine->m_anchorB96.m_a == m_engine->m_anchorC108.m_a && m_engine->m_anchorB96.m_b == m_engine->m_anchorC108.m_b )
        return it.text().mid( m_engine->m_anchorB96.m_c, m_engine->m_anchorC108.m_c - m_engine->m_anchorB96.m_c );

    int column = 0;
    QString txt;
    QString s = it.text().mid( m_engine->m_anchorB96.m_c );
    while ( it.position() < m_engine->m_anchorC108 ) {
        if ( !s.isEmpty() ) {
            if ( column + s.length() > 79 &&
                it.outmostParagraph()->m_item76->whiteSpaceMode() == QStyleSheetItem::WhiteSpaceNormal ) {
                txt += '\n';
                column = 0;
            }
            if ( s[(int)s.length()-1]== '\n' )
                column = 0;
            txt += s;
            column += s.length();
        }
        int oldpar = it.position().m_a;
        if ( !it.right( FALSE ) )
            break;
        if ( it.position().m_a != oldpar ) {
            txt += '\n';
            column = 0;
        }
        s = it.text();
        if ( it.position().m_a == m_engine->m_anchorC108.m_a && it.position().m_b == m_engine->m_anchorC108.m_b )
            s = s.left( m_engine->m_anchorC108.m_c );
    }
    return txt;
}

/* Nobody calls it. */
static int logicalFontSize( QStyleSheet* style, QFont base, int pt )
{
    for (int i=0; i<10; i++) {
        QFont b = base;
        style->scaleFont(b,i);
        if ( b.pointSize() >= pt )
            return i;
    }
    return 1; // else what?
}

static QString formatDiff(const CTextEdit* view, CTextCharFormat* pfmt, CTextCharFormat* nfmt)
{
    QString txt;
    QFont basefont = view->font();
    if ( pfmt != nfmt ) {
        QString t,pre,post;
        if ( pfmt->color() != nfmt->color() ) {
            QString c;
            t += c.sprintf("color=#%06x ", nfmt->color().rgb());
        }
        if ( pfmt->font() != nfmt->font() ) {
            int plsz = logicalFontSize( view->styleSheet(), basefont, pfmt->font().pointSize() );
            int nlsz = logicalFontSize( view->styleSheet(), basefont, nfmt->font().pointSize() );
            if ( nlsz != plsz ) {
                QString f;
                t += f.sprintf("size=%d ",nlsz-plsz);
            }
            if ( pfmt->font().family() != nfmt->font().family() ) {
                t += "face=";
                t += nfmt->font().family();
                t += " ";
            }
            if ( pfmt->font().italic() != nfmt->font().italic() ) {
                bool on = nfmt->font().italic();
                if ( on )
                    post = post + "<i>";
                else
                    pre = "</i>" + pre;
            }
            if ( pfmt->font().weight() != nfmt->font().weight() ) {
                bool on = nfmt->font().weight() > 50;
                if ( on )
                    post = post + "<b>";
                else
                    pre = "</b>" + pre;
            }
        }
        txt += pre;
        if ( !t.isEmpty() ) {
            t.truncate(t.length()-1); // chop space
            txt += "<font " + t + ">";
        }
        txt += post;
    }
    return txt;
}

QString CTextEdit::selectedRichTextInternal() const
{
    if ( !m_engine->selection )
        return QString::null;

    CRichTextIterator it( *richText() );
    it.goTo( m_engine->m_anchorB96 );
    QString txt;
    QString s = it.text().mid( m_engine->m_anchorB96.m_c );
    CTextCharFormat ifmt;
    CTextCharFormat* pfmt = &ifmt;
    while ( it.position() < m_engine->m_anchorC108 ) {
        CTextCharFormat* nfmt = it.format();
        txt += formatDiff(this,pfmt,nfmt);
        pfmt = nfmt;
        txt += s;
        int oldpar = it.position().m_a;
        if ( !it.right( FALSE ) )
            break;
        if ( it.position().m_a != oldpar )
            txt += "</p><p>";
        s = it.text();
        if ( it.position().m_a == m_engine->m_anchorC108.m_a && it.position().m_b == m_engine->m_anchorC108.m_b )
            s = s.left( m_engine->m_anchorC108.m_c );
    }
    txt += formatDiff(this,pfmt,&ifmt);
    return txt;
}

void CTextEdit::copy()
{
    /* Qt 2.3's QTextView::copy (qtextview.cpp) */
    QString t = selectedText();
    QRegExp nbsp(QChar(0x00a0U));
    t.replace( nbsp, " " );
    QApplication::clipboard()->setText( t );
}

void CTextEdit::selectAll()
{
    CRichTextIterator it(*richText());
    m_engine->m_anchorB96 = it.position();   /* the doc START */
    while (it.right(FALSE)) { }              /* the walk to the END */
    m_engine->m_anchorC108 = it.position();  /* the doc END */
    viewport()->update();
    m_engine->selection = TRUE;                /* the selection-active bit */
}

void CTextEdit::viewportMouseMoveEvent(QMouseEvent*)
{

}

void CTextEdit::keyPressEvent(QKeyEvent* e)
{
    /* Qt 2.3's QTextView::keyPressEvent (qtextview.cpp) */
    int unknown = 0;
    switch (e->key()) {
    case Key_Right:
        scrollBy( 10, 0 );
        break;
    case Key_Left:
        scrollBy( -10, 0 );
        break;
    case Key_Up:
        scrollBy( 0, -10 );
        break;
    case Key_Down:
        scrollBy( 0, 10 );
        break;
    case Key_Home:
        setContentsPos(0,0);
        break;
    case Key_End:
        setContentsPos(0,contentsHeight()-visibleHeight());
        break;
    case Key_PageUp:
        scrollBy( 0, -visibleHeight() );
        break;
    case Key_PageDown:
        scrollBy( 0, visibleHeight() );
        break;
    case Key_F16: // Copy key on Sun keyboards
        copy();
        break;
    case Key_C:
        if ( e->state() & ControlButton )
            copy();
        break;
    default:
        unknown++;
    }
    if ( unknown )                              // unknown key
        e->ignore();
}

void CTextEdit::paletteChange(const QPalette& p)
{

    QWidget::paletteChange(p);
    if (!m_engine->ownpalette) {
        m_engine->m_cg24 = palette().active();
        m_engine->m_paper = m_engine->m_cg24;
    }
}

/* Nobody calls it. Qt's QTextView::textFormat. */
Qt::TextFormat CTextEdit::textFormat() const
{
    return (Qt::TextFormat)m_engine->m_format;
}

void CTextEdit::setTextFormat(Qt::TextFormat fmt)
{

    m_engine->m_format = fmt;
    setText(m_engine->m_text, m_engine->m_context);
}

void CTextEdit::updateLayout()
{
    /* Qt 2.3's QTextView::updateLayout (qtextview.cpp) */
    if ( !isVisible() ) {
        m_engine->dirty = TRUE;      /* d->dirty = TRUE */
        return;
    }

    QSize cs( viewportSize( contentsWidth(), contentsHeight() ) );
    int ymax = contentsY() + cs.height() + 1;

    delete m_engine->m_formatter72;
    m_engine->m_formatter72 = new CRichTextFormatter( *richText() );
    m_engine->m_formatter72->initParagraph( 0, richText() );
    m_engine->m_formatter72->updateLayout( 0, ymax );

    CTextFlow* flow = richText()->flow();
    QSize vs( viewportSize( flow->m_x4, flow->m_x8 ) );

    flow->initialize( vs.width() );
    richText()->invalidateLayout();
    m_engine->m_formatter72->gotoParagraph( 0, richText() );
    m_engine->m_formatter72->updateLayout( 0, ymax );

    resizeContents( QMAX( flow->m_x4-1, vs.width() ), flow->m_x8 );
    m_engine->m_timer60->start( 0, TRUE );
    m_engine->dirty = FALSE;         /* d->dirty = FALSE */
}

void CTextEdit::showEvent(QShowEvent*)
{

    if (m_engine->dirty)
        updateLayout();
}

void CTextEdit::clearSelection()
{
    /* Qt 2.3's QTextView::clearSelection (qtextview.cpp) */
    if ( !m_engine->selection )
        return; // nothing to do
    m_engine->selection = FALSE;
    CRichTextIterator it( *richText() );
    it.goTo( m_engine->m_anchorC108 );
    int y = it.lineGeometry().bottom();
    it.goTo( m_engine->m_anchorB96 );
    if ( y - it.lineGeometry().top()  >= visibleHeight() )
        viewport()->update();
    else {
        QRect r = it.lineGeometry();
        while ( it.position() < m_engine->m_anchorC108 && it.right() ) {
            r = r.unite( it.lineGeometry() );
        }
        updateContents( r );
    }
}

void CTextEdit::doAutoScroll()
{
    /* Qt 2.3's QTextView::doAutoScroll (qtextview.cpp) */
    QPoint pos = viewport()->mapFromGlobal( QCursor::pos() );
    if ( pos.y() < 0 )
        scrollBy( 0, -32 );
    else if (pos.y() > visibleHeight() )
        scrollBy( 0, 32 );
    doSelection( pos );
}

void CTextEdit::doSelection(const QPoint& pos)
{

    QPoint to( pos + QPoint( contentsX(), contentsY()  ) );
    if ( to != m_engine->m_cachePt76 ) {
        CRichTextIterator it( *richText() );
        it.goTo( to );
        m_engine->selection = TRUE;
        if ( (it.position() != m_engine->m_anchorB96) && (it.position()  != m_engine->m_anchorC108) ) {
            if ( it.position() < m_engine->m_anchorA84 ) {
                m_engine->m_anchorB96 = it.position();
                m_engine->m_anchorC108 = m_engine->m_anchorA84;
            } else {
                m_engine->m_anchorB96 = m_engine->m_anchorA84;
                m_engine->m_anchorC108 = it.position();
            }
            CRichTextIterator it2( *richText() );
            it2.goTo( m_engine->m_cachePt76 );
            QRect r = it2.lineGeometry();
            r = r.unite( it.lineGeometry() );
            while ( it.position() < it2.position() && it.right( FALSE ) )
                r = r.unite( it.lineGeometry() );
            while ( it2.position() < it.position() && it2.right( FALSE ) )
                r = r.unite( it2.lineGeometry() );
            m_engine->m_cachePt76 = to;
            repaintContents( r, FALSE );
        }
    }

    if ( pos.y() < 0 || pos.y() > visibleHeight() )
        m_engine->m_timer64->start( 100, FALSE );
    else
        m_engine->m_timer64->stop();
}

void CTextEdit::clipboardChanged()
{
}

void CTextEdit::focusInEvent(QFocusEvent*)
{
    /* Qt 2.3's QTextView::focusInEvent (qtextview.cpp) */
    setMicroFocusHint(width()/2, 0, 1, height(), FALSE);
}

void CTextEdit::focusOutEvent(QFocusEvent*)
{
    /* Qt's (empty) */
}
