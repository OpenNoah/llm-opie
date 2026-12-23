/* ctextedit.cpp: the rich text editor widget over crichtext, a scroll view
 * modelled on Qt 2.3's QTextView with a cursor and editing added. */
#include "ctextedit.h"
#include "crichtext.h"
#include "qapplication.h"
#include "qlayout.h"
#include "qpainter.h"
#include "qstack.h"
#include <stdio.h>
#include "qfile.h"
#include "qtextstream.h"
#include "qlayout.h"
#include "qbitmap.h"
#include "qtimer.h"
#include "qimage.h"
#include "qmime.h"
#include "qdragobject.h"
#include "qclipboard.h"
#include "qcursor.h"
#include "qregexp.h"

struct CRichTextEngine
{
    /* no user ctor — Qt's QTextViewData has none; init() sets every
     * field (2026-12-18: the "+0/+4/+8 left uninitialized" reading
     * was wrong — init() zeroes doc_/sheet_/factory_). */
    QStyleSheet*        m_styleSheet; /* +0 — styleSheet() @0x4e5954
                                       * reads it (?: defaultSheet);
                                       * init zeroes it @0x4e60ec */
    CRichText*          m_richText;   /* +4  (lazy — createRichText) */
    QMimeSourceFactory* m_factory;    /* +8 */
    QString             m_text;       /* +12 */
    QString             m_q16;        /* +16 — the parse SOURCE; init
                                       * sets it '<p></p>' @0x4e6118 */
    QString             m_context;    /* +20 */
    QColorGroup         m_cg24;       /* +24 (8 B) */
    QColorGroup         m_paper;      /* +32 (8 B) — paperColorGroup */
    QColor              m_color40;    /* +40 (8 B) — init: Qt::blue
                                       * (@0x4e6050-0x4e6064) */
    QColor              m_color48;    /* +48 (8 B) — init: = m_color40
                                       * (@0x4e606c-0x4e607c) */
    bool                m_flag56;     /* +56 — Qt's linkunderline (bool, not char: a
                                       * char store aliases d) */
    QTimer*             m_timer60;    /* +60 — the 'qt_resizetimer'
                                       * (init @0x4e6280 stores it) */
    QTimer*             m_timer64;    /* +64 — the autoscroll timer
                                       * (init @0x4e62e4 stores it) */
    Qt::TextFormat      m_format;     /* +68 — setTextFormat @0x4e5374
                                       * stores it; setText @0x4ed704
                                       * reads it (0=plain, 1=rich,
                                       * 2=auto/sniff). init() DEFAULTS
                                       * IT TO 2 (@0x4e616c) */
    CRichTextFormatter* m_formatter72;
    QPoint              m_cachePt76;
    CQtTriple           m_anchorA84;
    CQtTriple           m_anchorB96;  /* +96..107 — **anchor B** (the
                                       * position() != B gate
                                       * @0x4e98f8-4e990c (a1 =
                                       * engine+96) + the position save
                                       * @0x4e9a9c-4e9aa0). */
    CQtTriple           m_anchorC108; /* +108..119 — **anchor C** (the
                                       * position() != C gate
                                       * @0x4e9a10-24 (a1 =
                                       * engine+108) + the A → C copy
                                       * @0x4e9aa4-98). The former
                                       * m_sent84[9]. */
    /* +120: Qt's QTextViewData bitfields (2026-12-18) */
    uint selection :1;
    uint dirty :1;
    uint dragselection :1;
    uint ownpalette : 1;
                                      /* (was int m_flag120) the flag word: init's
                                       * choreography |= 2, &= ~1,
                                       * &= ~5, &= ~9 (@0x4e6170-
                                       * 0x4e61c0); setText clears
                                       * bit 0 (@0x4ed6ac); showEvent
                                       * gates on bit 1; paletteChange
                                       * gates on bit 3 */
};                                  /* sizeof == 124 */


CTextEdit::CTextEdit(QWidget* parent, const char* name)
    : QScrollView(parent, name, 0x800000)
{
    init();
}

void CTextEdit::init()
{
    /* Qt 2.3's QTextView::init (qtextview.cpp), 2026-12-18, with
     * QT_NO_DRAGANDDROP (no dragTimer). d = m_engine: sheet_
     * m_styleSheet, doc_ m_richText, factory_ m_factory, txt m_q16,
     * mypapcolgrp m_cg24, papcolgrp m_paper, mylinkcol m_color40,
     * paplinkcol m_color48, linkunderline m_flag56, textformat
     * m_format, fcresize m_formatter72; m_flag120 bits: selection 1,
     * dirty 2, dragselection 4, ownpalette 8. */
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
    /* vendor ~CTextEdit @0x4e5b04 (1016 B) / @0x4e8180 (1036 B),
     * completed 2026-12-18 — Qt 2.3's ~QTextView (qtextview.cpp:200):
     * the formatter, then the rich text with its format dict taken
     * first (neither destructor owns the dict), then the engine (its
     * implicit dtor: the two QColorGroups and three QStrings). */
    delete m_engine->m_formatter72;
    CTextFormatCollection* formats =
        m_engine->m_richText ? m_engine->m_richText->m_dict4 : 0;
    delete m_engine->m_richText;
    delete formats;
    delete m_engine;
}

void CTextEdit::setText(const QString& text)
{
    /* vendor @0x4e52e0 (36 B): the TAIL of the virtual
     * setText(text, QString::null) via [vptr+540] = slot 135 — the
     * context arg = [0x6451bc] = &QString::null (a GOT slot,
     * runtime-verified via the gdb probe to resolve to libqte VA
     * 0x5432d4 = QString::null — the file value 0 is just the static
     * content; the loader fills it). */
    setText(text, QString::null);
}

void CTextEdit::setText(const QString& text, const QString& context)
{
    /* Qt 2.3's QTextView::setText (qtextview.cpp), 2026-12-18 */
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

QString CTextEdit::text() const
{
    /* vendor @0x4e5628 (72 B): returns engine->m_text (the +12
     * QString — the copy-ctor @0x4e5644 reads [this+192]+12). */
    return m_engine->m_text;
}

QString CTextEdit::context() const
{
    /* vendor @0x4e55e0 (72 B): returns engine->m_context (the +20
     * QString — the copy-ctor @0x4e55fc reads [this+192]+20). */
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
    /* vendor @0x4e5954 (52 B): v0 = [eng+0]; return v0 ? v0 :
     * QStyleSheet::defaultSheet() (the tail @0x4e5980 — the beqz
     * @0x4e5970). */
    return m_engine->m_styleSheet ? m_engine->m_styleSheet
                                  : QStyleSheet::defaultSheet();
}

QMimeSourceFactory* CTextEdit::mimeSourceFactory() const
{
    /* vendor @0x4e5920 (52 B): v0 = engine->m_factory (the +8);
     * return v0 ? v0 : QMimeSourceFactory::defaultFactory() (the
     * beqz @0x4e593c → the defaultFactory tail @0x4e594c). */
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

const QColorGroup& CTextEdit::paperColorGroup() const
{
    /* vendor @0x4e5304 (12 B): return engine+32 (the paper color
     * group — `lw v0,192(a0); addiu v0,v0,32; jr ra`). */
    return m_engine->m_paper;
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
    /* vendor @0x4e978c (108 B): v1 = eng; v0 = [eng+4]; if (v0)
     * return [eng+4] (the reload @0x4e97c0); else createRichText()
     * (@0x4e97d4) and return [eng+4] (@0x4e97dc-0x4e97e4). The
     * vendor's richText() is CONST (_ZNK...) while createRichText()
     * is not — the const_cast reproduces that (the vendor's source
     * must have done the same). */
    if (!m_engine->m_richText)
        const_cast<CTextEdit*>(this)->createRichText();
    return m_engine->m_richText;
}

const QBrush& CTextEdit::paper()
{
    /* vendor @0x4e57d4 (32 B): the TAIL (engine+32).brush(Base=9)
     * — the paper color group's Base brush. */
    return m_engine->m_paper.brush(QColorGroup::Base);
}


void CTextEdit::drawContentsOffset(QPainter* p, int ox, int oy,
                                   int cx, int cy, int cw, int ch)
{
    /* Qt 2.3's QTextView::drawContentsOffset (qtextview.cpp),
     * 2026-12-18. The old decode tested lineGeometry().height() > cy
     * where Qt and the vendor test bottom() > cy. */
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
    /* Qt 2.3's QTextView::doResize (qtextview.cpp), 2026-12-18 */
    if ( !m_engine->m_formatter72->updateLayout( 0, m_engine->m_formatter72->y() + m_engine->m_formatter72->m_rt0->m_height100 + 1000 ) )
        m_engine->m_timer60->start( 0, TRUE );
    CTextFlow* flow = richText()->flow();
    resizeContents( QMAX( flow->m_x4-1, visibleWidth() ), flow->m_x8 );
}

void CTextEdit::resizeEvent(QResizeEvent* e)
{
    /* Qt 2.3's QTextView::resizeEvent (qtextview.cpp), 2026-12-18 */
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
    /* Qt 2.3's QTextView::viewportMousePressEvent (qtextview.cpp), 2026-12-18 */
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
    clearSelection();                   /* the tail (jr t9) */
}

QString CTextEdit::selectedText() const
{
    /* Qt 2.3's QTextView::selectedText (qtextview.cpp), 2026-12-18 */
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

void CTextEdit::copy()
{
    /* Qt 2.3's QTextView::copy (qtextview.cpp), 2026-12-18 */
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
    /* VENDOR CHANGE: empty (8 B @0x4e5358). Qt's body drags the
     * selection (doSelection + ensureVisible while dragselection). */
}


void CTextEdit::keyPressEvent(QKeyEvent* e)
{
    /* Qt 2.3's QTextView::keyPressEvent (qtextview.cpp), 2026-12-18 */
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

void CTextEdit::setTextFormat(Qt::TextFormat fmt)
{
    m_engine->m_format = fmt;
    setText(m_engine->m_text, m_engine->m_context);
}

void CTextEdit::updateLayout()
{
    /* Qt 2.3's QTextView::updateLayout (qtextview.cpp), 2026-12-18 */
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
    /* vendor @0x4ea75c (56 B): v1 = eng; v0 = [eng+120] & 2; if
     * (v0) TAIL updateLayout() (@0x4ea8c `jr t9`), else return. The
     * QWidget::showEvent base is SUPPRESSED (no base call). */
    if (m_engine->dirty)
        updateLayout();
}

void CTextEdit::clearSelection()
{
    /* Qt 2.3's QTextView::clearSelection (qtextview.cpp), 2026-12-18 */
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
    /* Qt 2.3's QTextView::doAutoScroll (qtextview.cpp), 2026-12-18 */
    QPoint pos = viewport()->mapFromGlobal( QCursor::pos() );
    if ( pos.y() < 0 )
        scrollBy( 0, -32 );
    else if (pos.y() > visibleHeight() )
        scrollBy( 0, 32 );
    doSelection( pos );
}


void CTextEdit::doSelection(const QPoint& pos)
{
    /* Qt 2.3's QTextView::doSelection (qtextview.cpp:1144), 2026-12-18.
     * Replaces a hand decode that added contentsY() (not contentsX()) to
     * x, skipped selend's middle word, and restarted the scroll timer
     * on every call. d->cursor = m_cachePt76, selorigin/selstart/selend
     * = m_anchorA84/B96/C108, d->selection = bit 0 of m_flag120. */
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
    /* Qt 2.3's QTextView::focusInEvent (qtextview.cpp), 2026-12-18 */
    setMicroFocusHint(width()/2, 0, 1, height(), FALSE);
}

void CTextEdit::focusOutEvent(QFocusEvent*)
{
    /* Qt's (empty) */
}

#include "ctextedit.moc"
