/* crichtext.cpp: VLE's private copy of Qt 2.3's rich text engine
 * (qrichtext.cpp with the classes renamed QText* -> CText*, QRichText* ->
 * CRichText*). Differences from Qt are marked VENDOR CHANGE. */
#include <qapplication.h>
#include "crichtext.h"
#include "qpainter.h"
#include "qfile.h"
#include "qtextstream.h"
#include "qtimer.h"
#include "qimage.h"
#include "qdragobject.h"
#include "qdrawutil.h"
#include "qpaintdevicemetrics.h"
#include <stdio.h>
#include <limits.h>

class CTextTable: public CTextCustomItem
{
public:
    CTextTable(const QMap<QString, QString> &attr);
    ~CTextTable();
    void realize( QPainter* );
    void verticalBreak( int  y, CTextFlow* flow );
    void draw(QPainter* p, int x, int y,
              int ox, int oy, int cx, int cy, int cw, int ch,
              QRegion& backgroundRegion, const QColorGroup& cg, const CTextOptions& to );

    bool noErase() const { return TRUE; };
    bool expandsHorizontally() const { return TRUE; }
    Placement placement() const { return m_placement96; }
    bool isTable() const { return TRUE; }
    void resize( QPainter*, int nwidth );
    QString anchorAt( QPainter* p, int x, int y );

public:
    QGridLayout* m_grid24;
    QList<CTextTableCell> m_cells28;

    friend class CTextTableCell;
    friend class CRichTextIterator;
    void addCell( CTextTableCell* cell );
    QPainter* m_painter60;
    int m_x64;
    int m_x68;
    int m_margin72;
    int m_cellspacing76;
    int m_border80;
    int m_x84;
    int m_x88;
    int m_x92;

    Placement m_placement96;

    void adjustCells( int y , int shift );
};


/* Qt's static helper (qrichtext.cpp:119; vendor local function @0x4ef550,
 * 40 B: return v / 96.0). Not inlined by the vendor's GCC (static, called
 * from five functions), so the printer scale paths call it. Added
 * 2026-12-18; the inline divisions it replaces had the same value. */
static int s_paragraphId;

static double scale_factor( double v )
{
    return v/96;
}

bool CRichText::eat(const QString& doc, int& pos, QChar c)
{
    /* Qt 2.3's QRichText::eat (qrichtext.cpp), 2026-12-18 */
    m_flag124 = m_flag124 && (bool) ((doc.unicode())[pos] == c);
    if (m_flag124)
        pos++;
    return m_flag124;
}

bool CRichText::lookAhead(const QString& doc, int& pos, QChar c)
{
    /* Qt 2.3's QRichText::lookAhead (qrichtext.cpp), 2026-12-18 */
    return ((doc.unicode())[pos] == c);
}

bool CRichText::hasPrefix(const QString& source, int pos, QChar c)
{
    /* Qt's form (2026-12-18) */
    if (pos >= (int)source.length())
        return FALSE;
    return m_flag124 && (source.unicode())[pos] == c;
}

bool CRichText::hasPrefix(const QString& source, int pos, const QString& s)
{
    /* Qt's form (2026-12-18) */
    if (pos + s.length() >= source.length())
        return FALSE;
    for (int i = 0; i < int(s.length()); i++) {
        if ((source.unicode())[pos + i] != s[i])
            return FALSE;
    }
    return TRUE;
}


bool operator!=( const CQtTriple &t1, const CQtTriple &t2 )
{
    return (t1.m_a != t2.m_a) || (t1.m_b != t2.m_b) || (t1.m_c != t2.m_c);
}

bool operator<( const CQtTriple &t1, const CQtTriple &t2 )
{
    /* the vendor qrichtext.cpp:1387-1396 — lexicographic a→b→c —
     * the machine @0x4ef7ec (76 B) */
    if ( t1.m_a != t2.m_a )
        return t1.m_a < t2.m_a;
    else if ( t1.m_b != t2.m_b )
        return t1.m_b < t2.m_b;
    else if ( t1.m_c != t2.m_c )
        return t1.m_c < t2.m_c;
    return false;
}

bool operator>=( const CQtTriple &t1, const CQtTriple &t2 )
{
    /* the vendor qrichtext.cpp:1398-1408 — lexicographic a→b→c —
     * the machine @0x4ef838 (76 B) */
    if ( t1.m_a != t2.m_a )
        return t1.m_a > t2.m_a;
    else if ( t1.m_b != t2.m_b )
        return t1.m_b > t2.m_b;
    else if ( t1.m_c != t2.m_c )
        return t1.m_c > t2.m_c;
    return true;
}

bool CTextOptions::inSelection( const CQtTriple& pos ) const
{
    CQtTriple t = selstart; t.m_c = 0;
    return (pos >= t )  && (pos < selend);
}

/* ---- the image cache (qrichtext.cpp:144-151): the vendor's file
 * static is the .bss word 0x647ef0 (no symbol), read by ~CTextImage
 * and the inlined image ctors. QPixmapInt is the vendor's name (the
 * QMapPrivate<QString, QPixmapInt> instantiations). */
struct QPixmapInt
{
    QPixmapInt() : ref( 0 ) {}
    QPixmap pm;
    int     ref;
};

static QMap<QString, QPixmapInt> *pixmap_map = 0;

CTextImage::CTextImage(const QMap<QString, QString> &attr, const QString& context,
                       const QMimeSourceFactory &factory)
{
    m_w16 = m_h20 = 0;
    if ( attr.contains("width") )
        m_w16 = attr["width"].toInt();
    if ( attr.contains("height") )
        m_h20 = attr["height"].toInt();

    m_reg24 = 0;
    QString imageName = attr["src"];

    if (!imageName)
        imageName = attr["source"];

    if ( !imageName.isEmpty() ) {
        m_src52 = QString( "%1,%2,%3" ).arg( imageName ).arg( m_w16 ).arg( m_h20 );
        if ( !pixmap_map )
            pixmap_map = new QMap<QString, QPixmapInt>;
        if ( pixmap_map->contains( m_src52 ) ) {
            QPixmapInt& pmi = pixmap_map->operator[](m_src52);
            m_pixmap28 = pmi.pm;
            pmi.ref++;
            m_w16 = m_pixmap28.width();
            m_h20 = m_pixmap28.height();
        } else {
            QImage img;
            const QMimeSource* m =
                factory.data( imageName, context );
            if ( !m ) {
                qWarning("CTextImage: no mimesource for %s", imageName.latin1() );
            }
            else {
                if ( !QImageDrag::decode( m, img ) ) {
                    qWarning("CTextImage: cannot decode %s", imageName.latin1() );
                }
            }

            if ( !img.isNull() ) {
                if ( m_w16 == 0 ) {
                    m_w16 = img.width();
                    if ( m_h20 != 0 ) {
                        m_w16 = img.width() * m_h20 / img.height();
                    }
                }
                if ( m_h20 == 0 ) {
                    m_h20 = img.height();
                    if ( m_w16 != img.width() ) {
                        m_h20 = img.height() * m_w16 / img.width();
                    }
                }

                if ( img.width() != m_w16 || img.height() != m_h20 ){
                    img = img.smoothScale(m_w16, m_h20);
                    m_w16 = img.width();
                    m_h20 = img.height();
                }
                m_pixmap28.convertFromImage( img );
            }
            if ( !m_pixmap28.isNull() ) {
                QPixmapInt& pmi = pixmap_map->operator[](m_src52);
                pmi.pm = m_pixmap28;
                pmi.ref++;
            }
        }
        if ( m_pixmap28.mask() ) {
            QRegion mask( *m_pixmap28.mask() );
            QRegion all( 0, 0, m_pixmap28.width(), m_pixmap28.height() );
            m_reg24 = new QRegion( all.subtract( mask ) );
        }
    }

    if ( m_pixmap28.isNull() && (m_w16*m_h20)==0 )
        m_w16 = m_h20 = 50;

    m_placement44 = PlaceInline;
    if ( attr["align"] == "left" )
        m_placement44 = PlaceLeft;
    else if ( attr["align"] == "right" )
        m_placement44 = PlaceRight;

    m_w48 = m_w16;
    m_w16 = -1; // force realize
}

CTextCharFormat* CRichTextIterator::format() const
{
    const CRichTextFormatter& f = m_stack120.getLast()?m_stack120.getLast()->fc:m_fc8;
    return f.format();
}

void CTextParagraph::invalidateLayout()
{
    /* vendor @0x4ef954 (104 B) — Qt's QTextParagraph::invalidateLayout
     * (qrichtext.cpp; implemented 2026-12-18): dirty (+104) on this and
     * every child, recursively. */
    m_flag104 = TRUE;
    CTextParagraph* b = m_firstChild84;
    while (b) {
        b->m_flag104 = TRUE;
        b->invalidateLayout();
        b = b->m_nextSibling92;
    }
}

CTextParagraph* CTextParagraph::nextInDocument() const
{
    CTextParagraph* v0 = m_nextSibling92;
    if (v0 != 0) {
        while (v0->m_firstChild84 != 0)
            v0 = v0->m_firstChild84;
        return v0;
    }
    if (m_parent0 != 0)
        return m_parent0->nextInDocument();
    return 0;
}

CTextParagraph* CTextParagraph::prevInDocument() const
{
    /* Qt 2.3's QTextParagraph::prevInDocument (2026-12-18) */
    if ( m_prevSibling88 ){
        CTextParagraph* b = m_prevSibling88;
        while ( b->m_firstChild84 ) {
            b = b->m_firstChild84;
            while ( b->m_nextSibling92 )
                b = b->m_nextSibling92;
        }
        return b;
    }
    if ( m_parent0 ) {
        return m_parent0->prevInDocument();
    }
    return 0;
}

CTextParagraph* CRichText::getParBefore(int y) const
{
    /* Qt's QRichText::getParBefore (qrichtext.cpp:1361), 2026-12-18:
     * the cache (+152) is written on every path (ours skipped it when
     * no move was needed); prev/nextInDocument are evaluated twice per
     * step as in Qt. */
    CTextParagraph* b = m_flag104 ? 0 : m_exit152;
    if (!b) {
        b = (CTextParagraph*)this;
        while (b->m_firstChild84)
            b = b->m_firstChild84;
    }
    while (b->m_origin96 > y && b->prevInDocument())
        b = b->prevInDocument();
    while (b->m_origin96 + b->m_height100 < y && b->nextInDocument())
        b = b->nextInDocument();
    ((CRichText*)this)->m_exit152 = b;
    return b;
}

bool operator==( const CQtTriple &t1, const CQtTriple &t2 )
{
    return (t1.m_a == t2.m_a) && (t1.m_b == t2.m_b) && (t1.m_c == t2.m_c);
}

CTextParagraph* CTextParagraph::lastChild() const
{
    CTextParagraph* a0 = m_firstChild84;
    if (a0 == 0)
        return (CTextParagraph*)this;
    while (a0->m_nextSibling92 != 0)
        a0 = a0->m_nextSibling92;
    return a0->lastChild();
}

CTextFlow* CTextParagraph::flow() const { return m_flow120; }

/* totalLabelMargin(): inline in crichtext.h (Qt form, 2026-12-18) */

/* totalMargin(): inline in crichtext.h (Qt form, 2026-12-18) */

/* bottomMargin(): inline in crichtext.h (Qt form, 2026-12-18) */

/* topMargin(): inline in crichtext.h (Qt form, 2026-12-18) */


CTextRichString::CTextRichString(CTextFormatCollection* coll)
{ m_array0 = 0; m_len8 = 0; m_coll = coll; m_cap4 = 0; }


CTextRichString::CTextRichString( const CTextRichString &other )
{
    m_coll = other.m_coll;
    m_len8 = other.m_len8;
    m_array0 = 0;
    m_cap4 = 0;
    if ( m_len8 ) {
        m_cap4 = QMAX( m_len8, 40 );
        m_array0 = new Item[ m_cap4 ];
        for (int i = 0; i < m_len8; ++i ) {
            m_array0[i] = other.m_array0[i];
            m_array0[i].format->ref();
        }
    }
}

CRichTextFormatter::CRichTextFormatter(CRichText& document)
{
    /* Qt 2.3's QRichTextFormatter::QRichTextFormatter (qrichtext.cpp), 2026-12-18 */
    m_rt80 = &document;
    m_rt0 = m_rt80;
    m_x8 = m_yQuery84 = m_x40 = m_x44 = m_x48 = m_x52 = m_x56 = 0;
    m_x12 = m_x8 - 1;
    m_x16 = m_x20 = m_x32 = m_x36 = 0;
    m_leftMargin60 = m_rightMargin64 = 0;
    m_leftBase68 = m_rightBase72 = 0;
    m_ascent24  = m_descent28 = 0;
    m_format88 = 0;
    m_scale96 = m_x104 = 1;
}

CRichTextFormatter::~CRichTextFormatter()
{
}

bool CRichTextFormatter::atEnd() const
{
    return m_rt0->m_rich60.m_len8 - 2 < m_x16;
}

bool CRichTextFormatter::pastEnd() const
{
    return m_rt0->m_rich60.m_len8 - 1 < m_x16;
}

bool CRichTextFormatter::pastEndOfLine() const
{
    return m_x16 > m_x12;   /* Qt: current > last */
}

QRect CRichTextFormatter::lineGeometry() const
{
    /* Qt's form (2026-12-18): QRect(0, y, max(width, widthUsed),
     * height) — the inline QRect(x,y,w,h) ctor */
    int realWidth = QMAX(m_x40, m_x44);
    return QRect(0, m_yQuery84, realWidth, m_x48);
}

CQtTriple CRichTextFormatter::position() const
{
    /* Qt 2.3's QRichTextFormatter::position (qrichtext.cpp), 2026-12-18 */
    return CQtTriple( m_rt0->m_id108, m_x16, m_x32 );
}

CQtTriple CRichTextIterator::position() const
{
    return (m_stack120.getLast()?m_stack120.getLast()->fc: m_fc8).position();
}

void CTextFlow::adjustFlow(int& yp, int w, int h, bool pages)
{
    /* Qt 2.3's QTextFlow::adjustFlow (qrichtext.cpp), 2026-12-18 */
    if ( w > m_x4 )
        m_x4 = w;


    if ( pages && m_x12 > 0 ) { // check pages
        int ty = yp;
        int yinpage = ty % m_x12;
        if ( yinpage <= 2 )
            yp += 2 - yinpage;
        else
            if ( yinpage + h > m_x12 - 2 )
            yp += ( m_x12 - yinpage ) + 2;
    }

    if ( yp + h > m_x8 )
        m_x8 = yp + h;

}

QSizePolicy::ExpandData CTextTableCell::expanding() const
{
    /* vendor @0x4effa4 (8 B, const): `jr ra; li v0,3` — **3 =
     * QSizePolicy::BothDirections** (qsizepolicy.h:58-61:
     * BothDirections = Horizontal|Vertical = 1|2). */
    return QSizePolicy::BothDirections;
}

bool CTextTableCell::isEmpty() const
{
    /* vendor @0x4effac (8 B, const): `jr ra; move v0,zero` — false.
     * The vendor NEVER reports a cell empty. */
    return false;
}

QRect CTextTableCell::geometry() const
{
    /* vendor @0x4effb4 (40 B, const): the raw 4-word copy — [sret+0..
     * 12] = [this+8..20] (@0x4effb8-d8 — t0/v1/a2/a3) — the cell's
     * quad IS the QRect at +8 (the member order x1/y1/x2/y2 matches
     * qrect.h:128-133) → == returning m_rect8. */
    return m_rect8;
}

bool CTextTableCell::hasHeightForWidth() const
{
    /* vendor @0x4effdc (8 B, const): `jr ra; li v0,1` — true. */
    return true;
}

QPainter* CTextTableCell::painter() const
{
    /* vendor @0x4effe4 (20 B, const, NON-virtual — not a vtable slot):
     * `lw v1,24(a0)` (the table back-ptr) + `lw v0,60(v1)` — return
     * [table+60] = m_table24->m_painter60 (the table's current painter
     * — set during the draw pass). */
    return m_table24->m_painter60;
}

void CTextFlow::initialize(int w)
{
    /* Qt 2.3's QTextFlow::initialize (2026-12-18) */
    m_x8 = 0;
    m_width0 = w;
    m_x4 = 0;

    m_items16.clear();
    m_items48.clear();
}

void CTextTable::addCell(CTextTableCell* cell)
{
    m_cells28.append(cell);
    m_grid24->addMultiCell(cell,
                           cell->m_row36,
                           cell->m_row36 + cell->m_rowSpan44 - 1,
                           cell->m_col40,
                           cell->m_col40 + cell->m_colSpan48 - 1,
                           0);
}

void CTextFlow::drawFloatingItems(QPainter* p, int i2, int i3, int i4,
                                  int i5, int i6, int i7, QRegion& r,
                                  QColorGroup const& cg,
                                  CTextOptions const& opts)
{
    CTextCustomItem* item;
    for (item = m_items16.first(); item != 0; item = m_items16.next())
        item->draw(p, item->m_x8, item->m_y12, i2, i3, i4, i5, i6, i7,
                   r, cg, opts);
    for (item = m_items48.first(); item != 0; item = m_items48.next())
        item->draw(p, item->m_x8, item->m_y12, i2, i3, i4, i5, i6, i7,
                   r, cg, opts);
}

int CTextFlow::adjustRMargin(int y, int margin, int extra)
{
    for (CTextCustomItem* item = m_items48.first(); item != 0;
         item = m_items48.next()) {
        if (y < item->m_y12)
            continue;
        if (y >= item->m_y12 + item->m_h20)
            continue;
        int v = m_width0 - item->m_x8 - extra;
        if (margin < v)
            margin = v;
    }
    return margin;
}
int CTextFlow::adjustLMargin(int y, int margin, int extra)
{
    for (CTextCustomItem* item = m_items16.first(); item != 0;
         item = m_items16.next()) {
        if (y < item->m_y12)
            continue;
        if (y >= item->m_y12 + item->m_h20)
            continue;
        int v = item->m_x8 + item->m_w16 + extra;
        if (margin < v)
            margin = v;
    }
    return margin;
}

int CRichTextFormatter::adjustHorizontalMargins(CTextCustomItem::Clear clear)
{
    /* Qt 2.3's QRichTextFormatter::adjustHorizontalMargins (qrichtext.cpp), 2026-12-18 */
    int m = 0;
    m_leftMargin60 = m_flow4->adjustLMargin( m_yQuery84 + m, m_leftBase68, int(4*m_scale96) );
    if ( clear == CTextCustomItem::ClearLeft ||
         clear == CTextCustomItem::ClearBoth ) {
        while ( m_leftMargin60 > m_leftBase68 ) {
            m += int( QMAX( m_scale96, 1 ) );
            m_leftMargin60 = m_flow4->adjustLMargin( m_yQuery84 + m, m_leftBase68, int(4*m_scale96) );
        }
    }
    m_leftMargin60 += m_leftIndent76;
    m_rightMargin64 = m_flow4->adjustRMargin( m_yQuery84 + m, m_rightBase72, int(4*m_scale96) );
    if ( clear == CTextCustomItem::ClearRight ||
         clear == CTextCustomItem::ClearBoth ) {
        while ( m_rightMargin64 > m_rightBase72 ) {
            m += int( QMAX( m_scale96, 1 ) );
            m_rightMargin64 = m_flow4->adjustRMargin( m_yQuery84 + m, m_rightBase72, int(4*m_scale96) );
        }
    }
    return m;
}

void CTextTable::adjustCells(int y, int shift)
{
    /* Qt's form (2026-12-18): a QListIterator over the cells */
    QListIterator<CTextTableCell> it(m_cells28);
    CTextTableCell* cell;
    bool enlarge = FALSE;
    while ((cell = it.current())) {
        ++it;
        QRect r = cell->geometry();
        if (y <= r.top()) {
            r.moveBy(0, shift);
            cell->setGeometry(r);
            enlarge = TRUE;
        } else if (y <= r.bottom()) {
            r.rBottom() += shift;
            cell->setGeometry(r);
            enlarge = TRUE;
        }
    }
    if (enlarge)
        m_h20 += shift;
}

void CTextTable::verticalBreak(int yt, CTextFlow* flow)
{
    /* Qt's form (2026-12-18; void — the vendor sets no return value) */
    if (flow->m_x12 <= 0)
        return;
    QListIterator<CTextTableCell> it(m_cells28);
    CTextTableCell* cell;
    while ((cell = it.current())) {
        ++it;
        int y = yt + m_x84 + cell->geometry().y();
        int oldy = y;
        flow->adjustFlow(y, m_w16, cell->m_rich28->flow()->m_x8 + 2*m_cellspacing76, true);
        int shift = y - oldy;
        adjustCells(oldy - m_x84 - yt, shift);
    }
}

void CTextFlow::registerFloatingItem(CTextCustomItem* item, bool right)
{
    /* Qt's form (2026-12-18): two append sites */
    if (right) {
        if (!m_items48.contains(item))
            m_items48.append(item);
    }
    else if (!m_items16.contains(item))
        m_items16.append(item);
}

bool CRichText::eatSpace(const QString& source, int& pos, bool b)
{
    int old_pos = pos;
    while (pos < int(source.length()) && (source.unicode())[pos].isSpace()
           && (b || (source.unicode())[pos] != QChar(0x00a0U)))
        pos++;
    return old_pos < pos;
}

void CTextOptions::erase( QPainter* p, const QRect& r ) const
{
    if ( !paper )
        return;
    QPaintDevice* dev = p->device();
    if (dev->devType() == QInternal::Printer)
        return;
    if ( paper->pixmap() )
        p->drawTiledPixmap( r, *paper->pixmap(),
                            QPoint(r.x()+offsetx, r.y()+offsety) );
    else
        p->fillRect(r, *paper );
}

/* The vendor's word-break helper — a FREE function (the GLOBAL symbol
 * _Z11isBreakablePK5QCharb). Callers: CRichText::parsePlainText
 * (@0x4f835c) + CRichTextFormatter::makeLineLayout (TWO sites
 * @0x4ffd54/0x500078) — the line-wrap logic. Non-static here to match
 * the vendor's external linkage. */
bool isBreakable( const QChar *c, bool checkNext = FALSE )
{
    /* Qt 2.3's qrichtext.cpp isBreakable, verbatim (2026-12-18). Ghidra's
     * decompile of @0x4f0e90 is this function, and it compiles
     * identically. The hand decode it replaces read the raw QChar bytes
     * and returned FALSE for ' ' (only '\n' broke a line), a behaviour
     * bug. Note: using the QChar inlines here perturbs GCC's unit-wide
     * state; atEndOfLine (2 lines), makeLineLayout (4) and the
     * QMap<QString,QString>::operator[] instance (58) then differ by
     * scheduling/register choice only (accepted). */
    char ch = c->latin1();
    if ( ! ch ) {
        // not latin1, need to do more sophisticated checks for asian fonts
        uchar row = c->row();
        if ( row < 0x11 ) // no asian font
            return FALSE;
        if ( row > 0x2d && row < 0xfb || row == 0x11 ) {
            if ( !checkNext )
                return TRUE;
            else
                return !(c+1)->isPunct();
        }
    } else {
        if ( ch == ' ' || ch == '\n' )
            return TRUE;
    }
    return FALSE;
}

void CTextImage::realize(QPainter* p)
{
    /* Qt 2.3's QTextImage::realize (qrichtext.cpp), 2026-12-18 */
    m_w16 = m_w48;
    if ( !p || p->device()->devType() != QInternal::Printer )
        return;
    QPaintDeviceMetrics metrics(p->device());
    m_w16 = int( m_w16 * scale_factor( metrics.logicalDpiX() ) );
    m_h20 = int( m_h20 * scale_factor( metrics.logicalDpiY() ) );
}

QSize CTextTableCell::minimumSize() const
{
    /* Qt 2.3's QTextTableCell::minimumSize (qrichtext.cpp), 2026-12-18 */
    if ( m_pct52 )
        return QSize( QMAX( m_w60, m_table24->m_w16 * m_pct52 / 100 - 2*m_table24->m_cellspacing76), 0);
    return QSize(m_w60,0);
}

QSize CTextTableCell::sizeHint() const
{
    /* Qt 2.3's QTextTableCell::sizeHint (qrichtext.cpp), 2026-12-18 */
    //### see QLabel::sizeHint()
    return QSize(m_w56,0).expandedTo( minimumSize() );
}

QSize CTextTableCell::maximumSize() const
{
    /* vendor @0x4f1248 (20 B, const) — IMPLEMENTED: `li v1,32767` +
     * the two stores ([sret+4] in the delay @0x4f1250, [sret+0]
     * @0x4f1258) — QSize(32767, 32767). */
    return QSize(32767, 32767);
}

void CTextHorizontalLine::draw(QPainter* p, int x, int y,
                               int ox, int oy, int, int, int, int,
                               QRegion&, const QColorGroup& cg,
                               const CTextOptions& to)
{
    QRect r( x-ox, y-oy, m_w16, m_h20);
    to.erase( p, r );
    QPaintDevice* devH = p->device();
    if (devH->devType() == QInternal::Printer) {
        QPen oldPen = p->pen();
        p->setPen( QPen( cg.text(), m_h20/8 ) );
        p->drawLine( r.left()-1, y-oy+m_h20/2, r.right()+1, y-oy+m_h20/2 );
        p->setPen( oldPen );
    } else {
        qDrawShadeLine( p, r.left()-1, y-oy+m_h20/2, r.right()+1, y-oy+m_h20/2, cg, true, m_h20/8 );
    }
}

void CTextTable::resize(QPainter* p, int nwidth)
{
    if ( nwidth == m_x64 )   /* cachewidth */
        return;
    m_x64 = nwidth;
    m_painter60 = p;   /* painter */

    if ( m_x88 )   /* stretch */
        nwidth = nwidth * m_x88 / 100;

    m_w16 = nwidth + 2*m_x84;   /* width */
    m_grid24->invalidate();   /* layout */
    int shw = m_grid24->sizeHint().width() + 2*m_x84;
    int mw = m_grid24->minimumSize().width() + 2*m_x84;
    if ( m_x88 )
        m_w16 = QMAX( mw, nwidth );
    else
        m_w16 = QMAX( mw, QMIN( nwidth, shw ) );

    if ( m_x68 )   /* fixwidth */
        m_w16 = m_x68;

    // play it again, Sam, to fix the stretches
    m_grid24->invalidate();
    mw = m_grid24->minimumSize().width() + 2*m_x84;
    m_w16 = QMAX( m_w16, mw );

    int h = m_grid24->heightForWidth( m_w16-2*m_x84 );
    m_grid24->setGeometry( QRect(0, 0, m_w16-2*m_x84, h) );
    m_h20 = m_grid24->geometry().height()+2*m_x84;   /* height */
}

void CTextFormatCollection::unregisterFormat(const CTextCharFormat& format)
{
    /* Qt 2.3's QTextFormatCollection::unregisterFormat (qrichtext.cpp), 2026-12-18 */
    CTextCharFormat* f;

    if ( format.isAnchor() ) {
        // fancy speed optimization: do _not_ share any anchors to keep the map smaller
        // see registerFormat()
        f = (CTextCharFormat*)&format;
        if ( f->deref() ) {
            if ( f == m_current28 )
                m_current28 = 0;
            delete f;
        }
        return;
    }

    if ( format.m_backptr40 == this )
        f = ( CTextCharFormat*)&format;
    else
        f = m_dict[ format.m_key20 ];

    if ( f ) {
        if ( f->deref() ) {
            if ( f == m_current28 )
                m_current28 = 0;
            m_dict.remove( format.m_key20 );
            delete f;
        }
    }
}


CTextFormatCollection::CTextFormatCollection()
    : m_dict(199, TRUE)
{
    m_current28 = 0;   /* `sw zero,28(s0)` @0x4f19a8 */
}

void CTextHorizontalLine::realize(QPainter* p)
{
    /* Qt 2.3's QTextHorizontalLine::realize (qrichtext.cpp), 2026-12-18 */
    if ( !p || p->device()->devType() != QInternal::Printer )
        return;
    QPaintDeviceMetrics metrics(p->device());
    m_h20 = int( m_h20 * scale_factor( metrics.logicalDpiY() ) );
}

CTextHorizontalLine::CTextHorizontalLine()
{
    m_h20 = 8;
}


void CTextImage::draw(QPainter* p, int x, int y, int ox, int oy,
                      int, int, int, int,
                      QRegion& backgroundRegion, const QColorGroup& cg,
                      const CTextOptions&)
{
    if ( m_pixmap28.isNull() ) {
        p->fillRect( x-ox , y-oy, m_w16, m_h20,  cg.dark() );
        return;
    }

    QPaintDevice* devI = p->device();
    if (devI->devType() == QInternal::Printer) {
#ifndef QT_NO_TRANSFORMATIONS
        p->saveWorldMatrix();
        QPaintDeviceMetrics metrics(p->device());
        p->translate( x-ox, y-oy );
        p->scale( scale_factor(metrics.logicalDpiY()),
                  scale_factor(metrics.logicalDpiY()) );
        p->drawPixmap( 0, 0, m_pixmap28 );
        p->restoreWorldMatrix();
#else
        p->drawPixmap( x-ox, y-oy, m_pixmap28 );
#endif
        return;
    }

    QRect r( x-ox, y-oy, m_pixmap28.width(), m_pixmap28.height() );
    backgroundRegion = backgroundRegion.subtract( r );

    QRegion* reg = m_reg24;
    if ( reg ){
        QRegion tmp( *reg );
        tmp.translate( x-ox, y-oy );
        backgroundRegion = backgroundRegion.unite( tmp );
    }
    p->drawPixmap( x-ox , y-oy, m_pixmap28 );
}

void CRichTextFormatter::updateCharFormat(QPainter* p)
{
    /* Qt 2.3's QRichTextFormatter::updateCharFormat (qrichtext.cpp), 2026-12-18 */
    if ( pastEnd() )
        return;
    CTextCharFormat* fmt = format();
    QFontMetrics fm( fmt->font() );
    if ( p ) {
        p->setFont( fmt->font() );
        fm = p->fontMetrics();
    }
    m_ascent24 = fm.ascent();
    m_descent28 = fm.descent();
    CTextCustomItem* custom = fmt->customItem();
    if ( custom ) {
        if ( custom->m_w16 < 0 ) {
            custom->realize( p );
        }
        if ( m_x40 >= 0 && custom->expandsHorizontally() ) {
            custom->resize( p, m_x40 - m_leftMargin60 - m_rightMargin64 - fm.width(' ' ) );
        }
        if ( custom->placeInline() )
            m_ascent24 = custom->m_h20;
    }
    m_format88 = fmt;
}


void CRichTextFormatter::gotoLineStart(QPainter* p)
{
    /* Qt 2.3's QRichTextFormatter::gotoLineStart (2026-12-18) */
    m_x16 = m_x8;
    m_x32 = m_x36 = 0;
    m_x20 = m_leftMargin60 + m_x56;
    updateCharFormat( p );
}

QString CRichTextIterator::text() const
{
    const CRichTextFormatter& f = m_stack120.getLast()?m_stack120.getLast()->fc:m_fc8;
    if ( f.m_x16 < f.m_rt0->m_rich60.length() )
        return f.m_rt0->m_rich60.charAt( f.m_x16 );
    return QString::null;
}

/* Out of line in the vendor (exported GLOBAL; the vendor emits them
 * right after CRichTextIterator::text): CTextLineBreak D1 @0x4f23a4 /
 * D0 @0x4f2444, CTextHorizontalLine D0 @0x4f23e4 / D1 @0x4f2404. Empty
 * bodies; only the vptr reset to the base. Defined here (after text())
 * this TU also compiles makeLineLayout identically. */
CTextLineBreak::~CTextLineBreak()
{
}

CTextHorizontalLine::~CTextHorizontalLine()
{
}

bool CRichTextFormatter::gotoNextLine(QPainter* p)
{
    /* Qt 2.3's QRichTextFormatter::gotoNextLine (qrichtext.cpp), 2026-12-18 */
    m_x16 = m_x12;
    if ( atEnd() ) {
        m_x16++;
        m_yQuery84 += m_x48 + 1; // first pixel below us
        int m = m_rt0->bottomMargin();
        CTextParagraph* nid = m_rt0->nextInDocument();
        if ( nid )
            m -= nid->topMargin();
        if ( m > 0 ) {
            m_flow4->adjustFlow( m_yQuery84, m_x44, m ) ;
            m_yQuery84 += m;
        }
        m_x40 = m_flow4->m_width0;
        m_leftMargin60 = m_flow4->adjustLMargin( m_yQuery84, m_leftBase68, int(4*m_scale96) );
        m_leftMargin60 += m_leftIndent76;
        m_rightMargin64 = m_flow4->adjustRMargin( m_yQuery84, m_rightBase72, int(4*m_scale96) );
        m_rt0->m_height100 = y() - m_rt0->m_origin96; //####
        m_rt0->m_flag104 = FALSE;
        return FALSE;
    }
    m_yQuery84 += m_x48 + 1;
    m_x40 = m_flow4->m_width0;
    m_leftMargin60 = m_flow4->adjustLMargin( m_yQuery84, m_leftBase68, int(4*m_scale96) );
    m_leftMargin60 += m_leftIndent76;
    m_rightMargin64 = m_flow4->adjustRMargin( m_yQuery84, m_rightBase72, int(4*m_scale96) );
    m_x16++;
    m_x20 = m_leftMargin60;

    m_x48 = 0;
    updateCharFormat( p );
    return TRUE;
}

CTextTable::~CTextTable()
{
    /* vendor D1 @0x4f2b10 (340 B) — the sequence:
     *   1. the vptr = _ZTV10CTextTable+8 (@0x4f2b34-48 — automatic);
     *   2. a0 = [this+24] (the grid); if (a0): the **virtual D0** call
     *      (the vtable+4 slot @0x4f2b4c-5c — the deleting dtor) ==
     *      `delete m_grid24` (the COMPLETE type via qlayout.h — the
     *      incomplete-type delete would skip the dtor);
     *   3. the +28 list teardown (@0x4f2b6c-a4: the vptr →
     *      _ZTV5QListI14CTextTableCellE+8 + the loader-filled slot
     *      (gp 0x644d9c) + QGList::D2 — == ~QList() { clear(); } +
     *      ~QGList — the member's automatic destruction; the list
     *      OWNS the cells via the del_item gate —
     *      QList<CTextTableCell>::deleteItem @0x518164);
     *   4. the base vptr reset (@0x4f2bac-b8 — automatic).
     * D0 @0x4f29bc (340 B) = the deleting variant (the same + the
     * operator delete tail). */
    if (m_grid24 != 0)
        delete m_grid24;
}

CTextFlow::~CTextFlow() {}

CTextFlow::CTextFlow()
{
    /* Qt 2.3's QTextFlow ctor (2026-12-18) */
    m_width0 = m_x4 = m_x8 = m_x12 = 0;
}


static QMap<QCString, QChar> *html_map = 0;   /* the vendor @0x647EEC (.bss) */

static void qt_cleanup_html_map()
{
    delete html_map;
    html_map = 0;
}

/* "Avoid bloat from excessive inlining." — the vendor comment
 * @qrichtext.cpp:819. */
static void map_insert(QMap<QCString, QChar>* map, const char* str, const QChar& ch)
{
    map->insert(str,ch);
}

QMap<QCString, QChar> *htmlMap();

// static ####################   (the vendor comment — kept)
QMap<QCString, QChar> *htmlMap()
{
    if ( !html_map ){
        html_map = new QMap<QCString, QChar>;
        qAddPostRoutine( qt_cleanup_html_map );

        map_insert( html_map,  "AElig", 0x00c6 );
        map_insert( html_map,  "Aacute", 0x00c1 );
        map_insert( html_map,  "Acirc", 0x00c2 );
        map_insert( html_map,  "Agrave", 0x00c0 );
        map_insert( html_map,  "Alpha", 0x0391 );
        map_insert( html_map,  "AMP", 38 );
        map_insert( html_map,  "Aring", 0x00c5 );
        map_insert( html_map,  "Atilde", 0x00c3 );
        map_insert( html_map,  "Auml", 0x00c4 );
        map_insert( html_map,  "Beta", 0x0392 );
        map_insert( html_map,  "Ccedil", 0x00c7 );
        map_insert( html_map,  "Chi", 0x03a7 );
        map_insert( html_map,  "Dagger", 0x2021 );
        map_insert( html_map,  "Delta", 0x0394 );
        map_insert( html_map,  "ETH", 0x00d0 );
        map_insert( html_map,  "Eacute", 0x00c9 );
        map_insert( html_map,  "Ecirc", 0x00ca );
        map_insert( html_map,  "Egrave", 0x00c8 );
        map_insert( html_map,  "Epsilon", 0x0395 );
        map_insert( html_map,  "Eta", 0x0397 );
        map_insert( html_map,  "Euml", 0x00cb );
        map_insert( html_map,  "Gamma", 0x0393 );
        map_insert( html_map,  "GT", 62 );
        map_insert( html_map,  "Iacute", 0x00cd );
        map_insert( html_map,  "Icirc", 0x00ce );
        map_insert( html_map,  "Igrave", 0x00cc );
        map_insert( html_map,  "Iota", 0x0399 );
        map_insert( html_map,  "Iuml", 0x00cf );
        map_insert( html_map,  "Kappa", 0x039a );
        map_insert( html_map,  "Lambda", 0x039b );
        map_insert( html_map,  "LT", 60 );
        map_insert( html_map,  "Mu", 0x039c );
        map_insert( html_map,  "Ntilde", 0x00d1 );
        map_insert( html_map,  "Nu", 0x039d );
        map_insert( html_map,  "OElig", 0x0152 );
        map_insert( html_map,  "Oacute", 0x00d3 );
        map_insert( html_map,  "Ocirc", 0x00d4 );
        map_insert( html_map,  "Ograve", 0x00d2 );
        map_insert( html_map,  "Omega", 0x03a9 );
        map_insert( html_map,  "Omicron", 0x039f );
        map_insert( html_map,  "Oslash", 0x00d8 );
        map_insert( html_map,  "Otilde", 0x00d5 );
        map_insert( html_map,  "Ouml", 0x00d6 );
        map_insert( html_map,  "Phi", 0x03a6 );
        map_insert( html_map,  "Pi", 0x03a0 );
        map_insert( html_map,  "Prime", 0x2033 );
        map_insert( html_map,  "Psi", 0x03a8 );
        map_insert( html_map,  "QUOT", 34 );
        map_insert( html_map,  "Rho", 0x03a1 );
        map_insert( html_map,  "Scaron", 0x0160 );
        map_insert( html_map,  "Sigma", 0x03a3 );
        map_insert( html_map,  "THORN", 0x00de );
        map_insert( html_map,  "Tau", 0x03a4 );
        map_insert( html_map,  "Theta", 0x0398 );
        map_insert( html_map,  "Uacute", 0x00da );
        map_insert( html_map,  "Ucirc", 0x00db );
        map_insert( html_map,  "Ugrave", 0x00d9 );
        map_insert( html_map,  "Upsilon", 0x03a5 );
        map_insert( html_map,  "Uuml", 0x00dc );
        map_insert( html_map,  "Xi", 0x039e );
        map_insert( html_map,  "Yacute", 0x00dd );
        map_insert( html_map,  "Yuml", 0x0178 );
        map_insert( html_map,  "Zeta", 0x0396 );
        map_insert( html_map,  "aacute", 0x00e1 );
        map_insert( html_map,  "acirc", 0x00e2 );
        map_insert( html_map,  "acute", 0x00b4 );
        map_insert( html_map,  "aelig", 0x00e6 );
        map_insert( html_map,  "agrave", 0x00e0 );
        map_insert( html_map,  "alefsym", 0x2135 );
        map_insert( html_map,  "alpha", 0x03b1 );
        map_insert( html_map,  "amp", 38 );
        map_insert( html_map,  "and", 0x22a5 );
        map_insert( html_map,  "ang", 0x2220 );
        map_insert( html_map,  "apos", 0x0027 );
        map_insert( html_map,  "aring", 0x00e5 );
        map_insert( html_map,  "asymp", 0x2248 );
        map_insert( html_map,  "atilde", 0x00e3 );
        map_insert( html_map,  "auml", 0x00e4 );
        map_insert( html_map,  "bdquo", 0x201e );
        map_insert( html_map,  "beta", 0x03b2 );
        map_insert( html_map,  "brvbar", 0x00a6 );
        map_insert( html_map,  "bull", 0x2022 );
        map_insert( html_map,  "cap", 0x2229 );
        map_insert( html_map,  "ccedil", 0x00e7 );
        map_insert( html_map,  "cedil", 0x00b8 );
        map_insert( html_map,  "cent", 0x00a2 );
        map_insert( html_map,  "chi", 0x03c7 );
        map_insert( html_map,  "circ", 0x02c6 );
        map_insert( html_map,  "clubs", 0x2663 );
        map_insert( html_map,  "cong", 0x2245 );
        map_insert( html_map,  "copy", 0x00a9 );
        map_insert( html_map,  "crarr", 0x21b5 );
        map_insert( html_map,  "cup", 0x222a );
        map_insert( html_map,  "curren", 0x00a4 );
        map_insert( html_map,  "dArr", 0x21d3 );
        map_insert( html_map,  "dagger", 0x2020 );
        map_insert( html_map,  "darr", 0x2193 );
        map_insert( html_map,  "deg", 0x00b0 );
        map_insert( html_map,  "delta", 0x03b4 );
        map_insert( html_map,  "diams", 0x2666 );
        map_insert( html_map,  "divide", 0x00f7 );
        map_insert( html_map,  "eacute", 0x00e9 );
        map_insert( html_map,  "ecirc", 0x00ea );
        map_insert( html_map,  "egrave", 0x00e8 );
        map_insert( html_map,  "empty", 0x2205 );
        map_insert( html_map,  "emsp", 0x2003 );
        map_insert( html_map,  "ensp", 0x2002 );
        map_insert( html_map,  "epsilon", 0x03b5 );
        map_insert( html_map,  "equiv", 0x2261 );
        map_insert( html_map,  "eta", 0x03b7 );
        map_insert( html_map,  "eth", 0x00f0 );
        map_insert( html_map,  "euml", 0x00eb );
        map_insert( html_map,  "euro", 0x20ac );
        map_insert( html_map,  "exist", 0x2203 );
        map_insert( html_map,  "fnof", 0x0192 );
        map_insert( html_map,  "forall", 0x2200 );
        map_insert( html_map,  "frac12", 0x00bd );
        map_insert( html_map,  "frac14", 0x00bc );
        map_insert( html_map,  "frac34", 0x00be );
        map_insert( html_map,  "frasl", 0x2044 );
        map_insert( html_map,  "gamma", 0x03b3 );
        map_insert( html_map,  "ge", 0x2265 );
        map_insert( html_map,  "gt", 62 );
        map_insert( html_map,  "hArr", 0x21d4 );
        map_insert( html_map,  "harr", 0x2194 );
        map_insert( html_map,  "hearts", 0x2665 );
        map_insert( html_map,  "hellip", 0x2026 );
        map_insert( html_map,  "iacute", 0x00ed );
        map_insert( html_map,  "icirc", 0x00ee );
        map_insert( html_map,  "iexcl", 0x00a1 );
        map_insert( html_map,  "igrave", 0x00ec );
        map_insert( html_map,  "image", 0x2111 );
        map_insert( html_map,  "infin", 0x221e );
        map_insert( html_map,  "int", 0x222b );
        map_insert( html_map,  "iota", 0x03b9 );
        map_insert( html_map,  "iquest", 0x00bf );
        map_insert( html_map,  "isin", 0x2208 );
        map_insert( html_map,  "iuml", 0x00ef );
        map_insert( html_map,  "kappa", 0x03ba );
        map_insert( html_map,  "lArr", 0x21d0 );
        map_insert( html_map,  "lambda", 0x03bb );
        map_insert( html_map,  "lang", 0x2329 );
        map_insert( html_map,  "laquo", 0x00ab );
        map_insert( html_map,  "larr", 0x2190 );
        map_insert( html_map,  "lceil", 0x2308 );
        map_insert( html_map,  "ldquo", 0x201c );
        map_insert( html_map,  "le", 0x2264 );
        map_insert( html_map,  "lfloor", 0x230a );
        map_insert( html_map,  "lowast", 0x2217 );
        map_insert( html_map,  "loz", 0x25ca );
        map_insert( html_map,  "lrm", 0x200e );
        map_insert( html_map,  "lsaquo", 0x2039 );
        map_insert( html_map,  "lsquo", 0x2018 );
        map_insert( html_map,  "lt", 60 );
        map_insert( html_map,  "macr", 0x00af );
        map_insert( html_map,  "mdash", 0x2014 );
        map_insert( html_map,  "micro", 0x00b5 );
        map_insert( html_map,  "middot", 0x00b7 );
        map_insert( html_map,  "minus", 0x2212 );
        map_insert( html_map,  "mu", 0x03bc );
        map_insert( html_map,  "nabla", 0x2207 );
        map_insert( html_map,  "nbsp", 0x00a0 );
        map_insert( html_map,  "ndash", 0x2013 );
        map_insert( html_map,  "ne", 0x2260 );
        map_insert( html_map,  "ni", 0x220b );
        map_insert( html_map,  "not", 0x00ac );
        map_insert( html_map,  "notin", 0x2209 );
        map_insert( html_map,  "nsub", 0x2284 );
        map_insert( html_map,  "ntilde", 0x00f1 );
        map_insert( html_map,  "nu", 0x03bd );
        map_insert( html_map,  "oacute", 0x00f3 );
        map_insert( html_map,  "ocirc", 0x00f4 );
        map_insert( html_map,  "oelig", 0x0153 );
        map_insert( html_map,  "ograve", 0x00f2 );
        map_insert( html_map,  "oline", 0x203e );
        map_insert( html_map,  "omega", 0x03c9 );
        map_insert( html_map,  "omicron", 0x03bf );
        map_insert( html_map,  "oplus", 0x2295 );
        map_insert( html_map,  "or", 0x22a6 );
        map_insert( html_map,  "ordf", 0x00aa );
        map_insert( html_map,  "ordm", 0x00ba );
        map_insert( html_map,  "oslash", 0x00f8 );
        map_insert( html_map,  "otilde", 0x00f5 );
        map_insert( html_map,  "otimes", 0x2297 );
        map_insert( html_map,  "ouml", 0x00f6 );
        map_insert( html_map,  "para", 0x00b6 );
        map_insert( html_map,  "part", 0x2202 );
        map_insert( html_map,  "percnt", 0x0025 );
        map_insert( html_map,  "permil", 0x2030 );
        map_insert( html_map,  "perp", 0x22a5 );
        map_insert( html_map,  "phi", 0x03c6 );
        map_insert( html_map,  "pi", 0x03c0 );
        map_insert( html_map,  "piv", 0x03d6 );
        map_insert( html_map,  "plusmn", 0x00b1 );
        map_insert( html_map,  "pound", 0x00a3 );
        map_insert( html_map,  "prime", 0x2032 );
        map_insert( html_map,  "prod", 0x220f );
        map_insert( html_map,  "prop", 0x221d );
        map_insert( html_map,  "psi", 0x03c8 );
        map_insert( html_map,  "quot", 34 );
        map_insert( html_map,  "rArr", 0x21d2 );
        map_insert( html_map,  "radic", 0x221a );
        map_insert( html_map,  "rang", 0x232a );
        map_insert( html_map,  "raquo", 0x00bb );
        map_insert( html_map,  "rarr", 0x2192 );
        map_insert( html_map,  "rceil", 0x2309 );
        map_insert( html_map,  "rdquo", 0x201d );
        map_insert( html_map,  "real", 0x211c );
        map_insert( html_map,  "reg", 0x00ae );
        map_insert( html_map,  "rfloor", 0x230b );
        map_insert( html_map,  "rho", 0x03c1 );
        map_insert( html_map,  "rlm", 0x200f );
        map_insert( html_map,  "rsaquo", 0x203a );
        map_insert( html_map,  "rsquo", 0x2019 );
        map_insert( html_map,  "sbquo", 0x201a );
        map_insert( html_map,  "scaron", 0x0161 );
        map_insert( html_map,  "sdot", 0x22c5 );
        map_insert( html_map,  "sect", 0x00a7 );
        map_insert( html_map,  "shy", 0x00ad );
        map_insert( html_map,  "sigma", 0x03c3 );
        map_insert( html_map,  "sigmaf", 0x03c2 );
        map_insert( html_map,  "sim", 0x223c );
        map_insert( html_map,  "spades", 0x2660 );
        map_insert( html_map,  "sub", 0x2282 );
        map_insert( html_map,  "sube", 0x2286 );
        map_insert( html_map,  "sum", 0x2211 );
        map_insert( html_map,  "sup1", 0x00b9 );
        map_insert( html_map,  "sup2", 0x00b2 );
        map_insert( html_map,  "sup3", 0x00b3 );
        map_insert( html_map,  "sup", 0x2283 );
        map_insert( html_map,  "supe", 0x2287 );
        map_insert( html_map,  "szlig", 0x00df );
        map_insert( html_map,  "tau", 0x03c4 );
        map_insert( html_map,  "there4", 0x2234 );
        map_insert( html_map,  "theta", 0x03b8 );
        map_insert( html_map,  "thetasym", 0x03d1 );
        map_insert( html_map,  "thinsp", 0x2009 );
        map_insert( html_map,  "thorn", 0x00fe );
        map_insert( html_map,  "tilde", 0x02dc );
        map_insert( html_map,  "times", 0x00d7 );
        map_insert( html_map,  "trade", 0x2122 );
        map_insert( html_map,  "uArr", 0x21d1 );
        map_insert( html_map,  "uacute", 0x00fa );
        map_insert( html_map,  "uarr", 0x2191 );
        map_insert( html_map,  "ucirc", 0x00fb );
        map_insert( html_map,  "ugrave", 0x00f9 );
        map_insert( html_map,  "uml", 0x00a8 );
        map_insert( html_map,  "upsih", 0x03d2 );
        map_insert( html_map,  "upsilon", 0x03c5 );
        map_insert( html_map,  "uuml", 0x00fc );
        map_insert( html_map,  "weierp", 0x2118 );
        map_insert( html_map,  "xi", 0x03be );
        map_insert( html_map,  "yacute", 0x00fd );
        map_insert( html_map,  "yen", 0x00a5 );
        map_insert( html_map,  "yuml", 0x00ff );
        map_insert( html_map,  "zeta", 0x03b6 );
        map_insert( html_map,  "zwj", 0x200d );
        map_insert( html_map,  "zwnj", 0x200c );
    }
    return html_map;
}

QChar CRichText::parseHTMLSpecialChar(const QString& doc, int& pos)
{
    QCString s;
    pos++;
    int recoverpos = pos;
    while ( pos < int(doc.length()) && (doc.unicode())[pos] != ';' &&
            !(doc.unicode())[pos].isSpace() && pos < recoverpos + 6) {
        s += (doc.unicode())[pos];
        pos++;
    }
    if ((doc.unicode())[pos] != ';' && !(doc.unicode())[pos].isSpace()) {
        pos = recoverpos;
        return '&';
    }
    pos++;

    if ( s.length() > 1 && s[0] == '#') {
        int num = s.mid(1).toInt();
        if ( num == 151 ) // ### hack for designer manual
            return '-';
        return num;
    }

    QMap<QCString, QChar>::Iterator it = htmlMap()->find(s);
    if ( it != htmlMap()->end() ) {
        return *it;
    }

    pos = recoverpos;
    return '&';
}


CTextLineBreak::CTextLineBreak(const QMap<QString, QString>& attr)
{

    m_clear24 = ClearNone;
    if ( attr.contains("clear") ) {
        QString s = attr["clear"].lower();
        if ( s  == "left" )
            m_clear24 = ClearLeft;
        else if ( s == "right" )
            m_clear24 = ClearRight;
        else if ( s == "both" || s == "all")
            m_clear24 = ClearBoth;
    }
}

void CTextRichString::setLength(int l)
{
    /* Qt 2.3's QTextRichString::setLength (qrichtext.cpp), 2026-12-18 */
    if ( l <= m_cap4 ) {
        m_len8 = l; // TODO shrinking
        return;
    } else {
        m_cap4 = QMAX( l*2, 40 );
        CTextRichString::Item* newitems = new CTextRichString::Item[m_cap4];
        for (int i = 0; i < m_len8; ++i )
            newitems[i] = m_array0[i];
        if ( m_array0 )
            delete [] m_array0;
        m_array0 = newitems;
        m_len8 = l;
    }
}

void CTextRichString::clear()
{
    /* Qt 2.3's QTextRichString::clear (qrichtext.cpp), 2026-12-18 */
    for (int i = 0; i < m_len8; ++i )
        m_coll->unregisterFormat( *m_array0[i].format );
    if ( m_array0 )
        delete [] m_array0;
    m_array0 = 0;
    m_len8 = 0;
    m_cap4 = 0;
}

void CTextRichString::remove( int index, int lgth )
{
    for (int i = 0; i < lgth; ++i )
        m_coll->unregisterFormat( *formatAt( index + i ) );

    int olen = length();
    if ( index + lgth >= olen ) {               // range problems
        if ( index < olen ) {                   // index ok
            setLength( index );
        }
    } else if ( lgth != 0 ) {
//      memmove( m_array0+index, m_array0+index+lgth,
//               sizeof(Item)*(olen-index-lgth) );
        for (int i = index; i < olen-lgth; ++i)
            m_array0[i] = m_array0[i+lgth];
        setLength( olen-lgth );
    }
}

CTextRichString& CTextRichString::operator=(const CTextRichString& other)
{
    /* Qt 2.3's QTextRichString::operator= (qrichtext.cpp), 2026-12-18 */
    clear();
    m_coll = other.m_coll;
    m_len8 = other.m_len8;
    m_array0 = 0;
    m_cap4 = 0;
    if ( m_len8 ) {
        m_array0 = new CTextRichString::Item[ m_len8 ];
        m_cap4 = m_len8;
        for (int i = 0; i < m_len8; ++i ) {
            m_array0[i] = other.m_array0[i];
            m_array0[i].format->ref();
        }
    }
    return *this;
}

CTextRichString::~CTextRichString() { clear(); }

/* alignment(): inline in crichtext.h (Qt form, 2026-12-18) */

int CTextParagraph::labelMargin() const
{
    /* Qt's form (2026-12-18): format.font() returns a copy */
    if (m_item76->displayMode() != QStyleSheetItem::DisplayListItem)
        return 0;
    QFontMetrics fm(m_fmt8.font());
    return fm.width(QString::fromLatin1("123. "));
}

QString CRichText::parsePlainText(const QString& doc, int& pos,
                                  QStyleSheetItem::WhiteSpaceMode wsm, bool justOneWord)
{
    /* Qt 2.3's QRichText::parsePlainText verbatim (qrichtext.cpp:1159),
     * 2026-12-18. isBreakable gets a pointer INTO the string (ours
     * passed a local copy, so the CJK next-character check read past
     * it). */
    QString s;
    while( pos < int(doc.length()) &&
           (doc.unicode())[pos] != '<' ) {
        if (isBreakable( doc.unicode() + pos, pos < int(doc.length()-1) ) && (doc.unicode())[pos] != QChar(0x00a0U) ){

            if ( wsm == QStyleSheetItem::WhiteSpacePre ) {
                if ( (doc.unicode())[pos] == ' ' )
                    s += QChar(0x00a0U);
                else
                    s += (doc.unicode())[pos];
            }
            else { // non-pre mode: collapse whitespace except nbsp
                if( (doc.unicode())[pos].isSpace() ) {
                    while ( pos+1 < int(doc.length() ) &&
                            (doc.unicode())[pos+1].isSpace()  && (doc.unicode())[pos+1] != QChar(0x00a0U) )
                        pos++;
                    if ( wsm == QStyleSheetItem::WhiteSpaceNoWrap )
                        s += QChar(0x00a0U);
                    else
                        s += ' ';
                } else {
                    s += (doc.unicode())[pos];
                }
            }
            pos++;
            if ( justOneWord )
                return s;
        }
        else if ( (doc.unicode())[pos] == '&')
                s += parseHTMLSpecialChar( doc, pos );
        else {
            s += (doc.unicode())[pos];
            pos++;
        }
    }
    m_flag124 = m_flag124 && pos <= int(doc.length());
    return s;
}

QString CRichText::parseWord(const QString& doc, int& pos, bool insideTag, bool lower)
{
    /* Qt 2.3's QRichText::parseWord verbatim (qrichtext.cpp:1124),
     * 2026-12-18 — doc.unicode() at each use, the "/>" static inside
     * the else branch. */
    QString s;

    if ((doc.unicode())[pos] == '"') {
        pos++;
        while ( pos < int(doc.length()) && (doc.unicode())[pos] != '"' ) {
            s += (doc.unicode())[pos];
            pos++;
        }
        eat(doc, pos, '"');
    }
    else {
        static QString term = QString::fromLatin1("/>");
        while( pos < int(doc.length()) &&
               ( !insideTag || ((doc.unicode())[pos] != '>' && !hasPrefix( doc, pos, term)) )
               && (doc.unicode())[pos] != '<'
               && (doc.unicode())[pos] != '='
               && !(doc.unicode())[pos].isSpace())
        {
            if ( (doc.unicode())[pos] == '&')
                s += parseHTMLSpecialChar( doc, pos );
            else {
                s += (doc.unicode())[pos];
                pos++;
            }
        }
        if (lower)
            s = s.lower();
    }
    m_flag124 = m_flag124 && pos <= int(doc.length());

    return s;
}

QString CRichText::parseCloseTag(const QString& source, int& pos)
{
    pos += 2;
    QString ret = parseWord(source, pos, true, true);
    eatSpace(source, pos, true);
    eat(source, pos, QChar('>'));
    return ret;
}

bool CRichText::eatCloseTag(const QString& doc, int& pos, const QString& open)
{
    /* Qt 2.3's QRichText::eatCloseTag (qrichtext.cpp), 2026-12-18 */
    QString tag = parseCloseTag( doc, pos );
    if (!m_flag124) {
        QString msg;
        msg.sprintf( "QText Warning: Document not valid ( '%s' not closing #%d)", open.ascii(), pos);
        m_ss136->error( msg );
        m_flag124 = TRUE;
    }
    m_flag124 = m_flag124 && tag == open;
    if (!m_flag124) {
        QString msg;
        msg.sprintf( "QText Warning: Document not valid ( '%s' not closed before '%s' #%d)",
                     open.ascii(), tag.ascii(), pos);
        m_ss136->error( msg );
    }
    return m_flag124;
}

void CTextCharFormat::createKey()
{
    /* Qt 2.3's QTextCharFormat::createKey (qrichtext.cpp), 2026-12-18 */
    QTextOStream ts( &m_key20 );
    ts
        << m_font8.pointSize() << "_"
        << m_font8.weight() << "_"
        << (int)m_font8.underline()
        << (int) m_font8.italic()
        << m_str32 << "_"
        << m_str36 << "_"
        << m_color12.pixel()
        << m_font8.family() << "_"
        <<(ulong) m_item44;
}

CTextCharFormat &CTextCharFormat::operator=( const CTextCharFormat &fmt )
{
    m_font8 = fmt.m_font8;
    m_color12 = fmt.m_color12;
    m_key20 = fmt.m_key20;
    m_field24 = fmt.m_field24;
    m_pointSize28 = fmt.m_pointSize28;
    m_str32 = fmt.m_str32;
    m_str36 = fmt.m_str36;
    m_item44 = fmt.m_item44;
    linkColor = fmt.linkColor;
    if ( m_item44 )
        m_item44->ref();
    return *this;
}

bool CTextCharFormat::operator==( const CTextCharFormat &format )
{
    return format.m_key20 == m_key20;
}

CTextCharFormat::~CTextCharFormat()
{
    if (m_item44 && m_item44->deref()) {
        delete m_item44;
        m_item44 = 0;
    }
}

CTextCharFormat::CTextCharFormat(const QFont& f, const QColor& c)
    : m_font8( f ), m_color12( c ), m_field24( 3 ), m_pointSize28( f.pointSize() ),
      m_backptr40(0), m_item44( 0 ), linkColor( TRUE )
{
    /* Qt 2.3's QTextCharFormat(font, color) (qrichtext.cpp), 2026-12-18 */
    createKey();
}

CTextCharFormat::CTextCharFormat()
    : m_field24( 3 ), m_pointSize28( 12 ),
      m_item44( 0 ), linkColor( TRUE )
{
    /* Qt 2.3's QTextCharFormat() (qrichtext.cpp), 2026-12-18. The
     * vendor exports it (no caller in VLE). Like Qt it leaves parent
     * (+40) unset. */
}


CTextCharFormat* CTextFormatCollection::registerFormat(const CTextCharFormat& format)
{
    /* Qt 2.3's QTextFormatCollection::registerFormat (qrichtext.cpp), 2026-12-18 */
    if ( format.m_backptr40 == this ) {
        CTextCharFormat* f = ( CTextCharFormat*) &format;
        f->ref();
        m_current28 = f;
        return f;
    }

    if ( m_current28 ) {
        if ( format.m_key20 == m_current28->m_key20 ) {
            m_current28->ref();
            return m_current28;
        }
    }

    if ( format.isAnchor() ) {
        // fancy speed optimization: do _not_ share any anchors to keep the map smaller
        // see unregisterFormat()
        m_current28 =  new CTextCharFormat( format );
        return m_current28;
    }

    CTextCharFormat *fc = m_dict[ format.m_key20 ];
    if ( fc ) {
        fc->ref();
        m_current28 = fc;
        return fc;
    } else {
        CTextCharFormat *f = new CTextCharFormat( format );
        f->m_backptr40 = this;
        m_dict.insert( f->m_key20, f );
        m_current28 = f;
        return f;
    }
}

void CTextRichString::insert(int index, const QString& c,
                             const CTextCharFormat& form)
{
    /* Qt 2.3's QTextRichString::insert (qrichtext.cpp), 2026-12-18 */
    CTextCharFormat* f = m_coll->registerFormat( form );

    if ( index >= m_len8 ) {                    // insert after end
        setLength( index+1 );
    } else {                                    // normal insert
        int nlen = m_len8 + 1;
        setLength( nlen );
        for (int i = m_len8-1; i > index; --i)
            m_array0[i] = m_array0[i-1];
    }

    m_array0[index].c = c;
    m_array0[index].format = f;
    m_array0[index].width = -1;
}

QString& CTextRichString::getCharAt( int index )
{
    m_array0[index].width = -1;
    return m_array0[index].c;
}

void CRichTextFormatter::gotoParagraph(QPainter* p, CTextParagraph* b)
{
    /* Qt 2.3's QRichTextFormatter::gotoParagraph (qrichtext.cpp), 2026-12-18 */
    if ( !m_format88 ) { // ### a bit hacky
        if ( p && p->device()->devType() == QInternal::Printer ) {
            QPaintDeviceMetrics metrics(p->device());
            m_scale96 = scale_factor( metrics.logicalDpiX() );
            m_x104 = scale_factor( metrics.logicalDpiY() );
        }
    }

    if ( !b )
        return;
    while ( b->m_firstChild84 ) {
        b = b->m_firstChild84;
    }

    m_rt0 = b;
    m_flow4 = m_rt0->flow();
    if ( m_rt0->m_rich60.isEmpty() )
        m_rt0->m_rich60.append( " ", m_rt0->m_fmt8 );

    m_x8 = m_yQuery84 = m_x40 = m_x44 = m_x48 = m_x52 = m_x56 = 0;
    m_x12 = m_x8 - 1;


    m_yQuery84 =  b->m_origin96;
    int m =  int(b->topMargin() * m_x104);
    m_flow4->adjustFlow( m_yQuery84, m_x44, m ) ;

    m_yQuery84 += m;

    m_leftBase68 = int(m_rt0->totalMargin( QStyleSheetItem::MarginLeft ) * m_scale96);
    m_rightBase72 = int(m_rt0->totalMargin( QStyleSheetItem::MarginRight ) * m_scale96);
    m_leftIndent76 = int(m_rt0->totalLabelMargin() * m_scale96);

    m_align92 = m_rt0->alignment();

    m_x40 = m_flow4->m_width0;

    int mm = adjustHorizontalMargins( m_rt0->m_clear112 );
    if ( mm ) {
        m_flow4->adjustFlow( m_yQuery84, m_x44, mm + m ) ;
        m_yQuery84 += mm + m;
    }

    m_x16 = 0;

    m_x20 = m_leftMargin60;
    m_x32 = 0;
    m_x36 = 0;
    updateCharFormat( p );

}

bool CRichTextFormatter::lazyRightOneItem()
{
    /* Qt 2.3's QRichTextFormatter::lazyRightOneItem (2026-12-18) */
    if ( atEnd() ) {
        CTextParagraph* next = m_rt0->nextInDocument();
        if ( next )
            gotoParagraph( 0, next );
        else
            return FALSE;
    }
    else if ( !pastEnd() ) {
        m_x16++;
        m_x32 = m_x36 = 0;
    }
    return TRUE;
}

void CRichTextFormatter::initParagraph(QPainter* p, CTextParagraph* b)
{
    /* Qt 2.3's QRichTextFormatter::initParagraph (qrichtext.cpp), 2026-12-18 */
        b->m_origin96 = m_yQuery84;
        b->m_height100 = 0;
        while ( b->m_firstChild84  ) {
            b->m_firstChild84->m_origin96 = b->m_origin96;
            b = b->m_firstChild84;
        }
        gotoParagraph( p, b );
}


CRichTextIterator::CRichTextIterator(CRichText& document)
    : m_doc0(document), m_fc8(document)
{
    /* vendor @0x4fb264 (the ctor dump): the doc reference store
     * (`sw a1,0(s0)` @0x4fb2a4) + the formatter ctor call (a0 =
     * this+8 @0x4fb29c-2a8) + the QGList ctor + the _ZTV...4ItemEE+8
     * vtable store @0x4fb2d0-dc + `li s2,1` / `sb s2,124(s0)` (the
     * **del_item** BYTE store @0x4fb2d4 — the INLINED setAutoDelete
     * (QCollection::setAutoDelete → del_item at QList+4) + the
     * gotoParagraph(0, &document) call (a0 = this+8, a1 = zero, a2 =
     * &doc @0x4fb2e0-f0) + **`sb s2,152(s0)` @0x4fb2fc (the dirty=
     * TRUE BYTE store — AFTER gotoParagraph, at the epilogue)**.
     * The source: : doc(document), fc(document) { stack.setAuto
     * Delete(TRUE); fc.gotoParagraph(0, &document); dirty = TRUE; } */
    m_stack120.setAutoDelete( TRUE );
    m_fc8.gotoParagraph( 0, &document );
    m_dirty152 = TRUE;
}


CTextCharFormat CTextCharFormat::makeTextFormat( const QStyleSheetItem *style,
                                                   const QMap<QString,QString>& attr,
                                                   CTextCustomItem*  item ) const
{
    /* Qt 2.3's QTextCharFormat::makeTextFormat (qrichtext.cpp),
     * 2026-12-18. Field map: custom m_item44, color_ m_color12, font_
     * m_font8, logicalFontSize m_field24, stdPointSize m_pointSize28,
     * anchor_href/name m_str32/m_str36. */
    CTextCharFormat format(*this);
    format.m_item44 = item;
    bool changed = FALSE;
    if ( style ) {
        if ( style->name() == "font") {

            if ( attr.contains("color") ) {
                format.m_color12.setNamedColor( attr["color"] );
                format.linkColor = FALSE;
            }
            if ( attr.contains("size") ) {
                QString a = attr["size"];
                int n = a.toInt();
                if ( a[0] == '+' || a[0] == '-' )
                    n += format.m_field24;
                format.m_field24 = n;
                format.m_font8.setPointSize( format.m_pointSize28 );
                style->styleSheet()->scaleFont( format.m_font8, format.m_field24 );
            }
            if ( attr.contains("face") ) {
                QString a = attr["face"];
                if ( a.contains(',') )
                    a = a.left( a.find(',') );
                format.m_font8.setFamily( a );
            }
        } else {

            if ( style->isAnchor() ) {
                format.m_str32 = attr["href"];
                format.m_str36 = attr["name"];
                changed = TRUE;
            }

            if ( style->fontWeight() != QStyleSheetItem::Undefined )
                format.m_font8.setWeight( style->fontWeight() );
            if ( style->fontSize() != QStyleSheetItem::Undefined )
                format.m_font8.setPointSize( style->fontSize() );
            else if ( style->logicalFontSize() != QStyleSheetItem::Undefined ) {
                format.m_field24 = style->logicalFontSize();
                format.m_font8.setPointSize( format.m_pointSize28 );
                style->styleSheet()->scaleFont( format.m_font8, format.m_field24 );
            }
            else if ( style->logicalFontSizeStep() ) {
                format.m_field24 += style->logicalFontSizeStep();
                format.m_font8.setPointSize( format.m_pointSize28 );
                style->styleSheet()->scaleFont( format.m_font8, format.m_field24 );
            }
            if ( !style->fontFamily().isEmpty() )
                format.m_font8.setFamily( style->fontFamily() );
            if ( style->color().isValid() )
                format.m_color12 = style->color();
            if ( style->definesFontItalic() )
                format.m_font8.setItalic( style->fontItalic() );
            if ( style->definesFontUnderline() )
                format.m_font8.setUnderline( style->fontUnderline() );
        }
    }

    if ( item || m_font8 != format.m_font8 || changed || m_color12 != format.m_color12) // slight performance improvement
        format.createKey();
    return format;
}

CTextCharFormat CTextCharFormat::formatWithoutCustom()
{
    CTextCharFormat fm( *this );
    fm.m_item44 = 0;
    fm.createKey();
    return fm;
}

CTextCharFormat::CTextCharFormat(const CTextCharFormat& format)
    : m_font8( format.m_font8 ), m_color12( format.m_color12 ),
      m_key20( format.m_key20 ),
      m_field24( format.m_field24 ),
      m_pointSize28( format.m_pointSize28 ),
      m_str32( format.m_str32 ),
      m_str36( format.m_str36 ),
      m_backptr40(0), m_item44( format.m_item44 ),
      linkColor( format.linkColor )
{
    /* Qt 2.3's QTextCharFormat copy ctor (qrichtext.cpp), 2026-12-18 */
    if ( m_item44 )
        m_item44->ref();
}

CTextTable::CTextTable(const QMap<QString, QString>& attr)
{
    /* (2026-12-18) No member-init list, as in Qt and the vendor: the
     * painter (+60) stays unset until draw(). */

    /* ---- the source transcription (qrichtext.cpp:2817-2856) ---- */
    m_cellspacing76 = 2;
    if ( attr.contains("cellspacing") )
        m_cellspacing76 = attr["cellspacing"].toInt();
    m_margin72 = 1;
    if ( attr.contains("cellpadding") )
        m_margin72 = attr["cellpadding"].toInt();
    m_border80 = 0;
    m_x92 = 1;
    if ( attr.contains("border" ) ) {
        QString s( attr["border"] );
        if ( s == "true" )
            m_border80 = 1;
        else
            m_border80 = attr["border"].toInt();
    }

    if ( m_border80 )
        m_cellspacing76 += 2;
    m_x84 = m_cellspacing76 + m_border80;
    m_grid24 = new QGridLayout( 1, 1, m_cellspacing76 );

    m_x68 = 0;
    m_x88 = 0;
    if ( attr.contains("width") ) {
        bool b;
        QString s( attr["width"] );
        int w = s.toInt( &b );
        if ( b ) {
            m_x68 = w;
        } else {
            s = s.stripWhiteSpace();
            if ( s.length() > 1 && s[ (int)s.length()-1 ] == '%' )
                m_x88 = s.left( s.length()-1).toInt();
        }
    }

    m_placement96 = PlaceInline;
    if ( attr["align"] == "left" )
        m_placement96 = PlaceLeft;
    else if ( attr["align"] == "right" )
        m_placement96 = PlaceRight;
    m_x64 = 0;
}

void CRichTextFormatter::gotoNextItem(QPainter* p)
{
    /* Qt 2.3's QRichTextFormatter::gotoNextItem (qrichtext.cpp), 2026-12-18 */
    if ( pastEnd() )
        return;
    // tabulators belong here
    CTextRichString::Item* item = &m_rt0->m_rich60.m_array0[m_x16];
    CTextCustomItem* custom = item->format->customItem();
    if ( format() != m_format88 ) // the document may have changed
        updateCharFormat( p );
    if ( custom ) {
        if ( custom->placeInline() )
            m_x20 += custom->m_w16;
    }
    else {
        QString c = item->c;
        QFontMetrics fm( m_format88->font() );
        if ( p )
            fm = p->fontMetrics();
        if ( item->width < 0 )
            item->width = fm.width( c );
        m_x20 += item->width;
    }
    m_x16++;
    m_x32 = m_x36 = 0;

    if ( m_x16 < m_rt0->m_rich60.length() && !m_rt0->m_rich60.haveSameFormat( m_x16-1, m_x16 ) )
        updateCharFormat( p );
}

void CRichTextFormatter::makeLineLayout(QPainter* p)
{
    /* Qt 2.3's QRichTextFormatter::makeLineLayout transcribed
     * (qrichtext.cpp:2529), 2026-12-18; replaces the goto-structured
     * hand decode. Field map: paragraph m_rt0, flow m_flow4, first m_x8,
     * last m_x12, current m_x16, currentx m_x20, currentasc/desc
     * m_ascent24/m_descent28, width m_x40, widthUsed m_x44, height
     * m_x48, base m_x52, fill m_x56, lmargin/rmargin m_leftMargin60/
     * m_rightMargin64, y_ m_yQuery84, alignment m_align92. Item::c is
     * the QString at element+12. */
    m_x8 = m_x16;

    if ( pastEnd() )
        return;

    m_x12 = m_x8;
    int rh = 0;
    int rasc = 0;
    int rdesc = 0;

    // do word wrap
    int lastSpace = m_x16;
    int lastHeight = rh;
    int lastWidth = m_x20;
    int lastAsc = rasc;
    int lastDesc = rdesc;
    bool noSpaceFound = TRUE;

    CTextCharFormat* fmt = format();
    int fmt_current = m_x16;
    QFontMetrics fm( fmt->font() );
    if ( p ) {
        p->setFont( fmt->font() );
        fm = p->fontMetrics();
    }
    int leading = fm.leading();

    m_x44 = 0;

    QList<CTextCustomItem> floatingItems;

    bool isTableRow = FALSE;
    CTextCustomItem::Clear clear = CTextCustomItem::ClearNone;
    while ( !pastEnd() ) {

        if ( !m_rt0->m_rich60.haveSameFormat( fmt_current, m_x16 ) ) {
            fmt = format();
            fmt_current = m_x16;
            if ( p )
                p->setFont( fmt->font() );
            else
                fm = QFontMetrics( fmt->font() );
            if ( fm.leading() > leading )
                leading = fm.leading();
        }

        QChar lastc;
        CTextRichString::Item* item = &m_rt0->m_rich60.m_array0[m_x16];
        CTextCustomItem* custom = item->format->customItem();

        if ( custom ) {
            if (!custom->placeInline() )
                floatingItems.append( custom );
            else if ( m_x16 == m_x8 && custom->isTable() ) {
                isTableRow = TRUE;
                ( (CTextTable*)custom)->verticalBreak( m_yQuery84, m_flow4 );
                m_ascent24 = custom->m_h20;
            }
        } else if ( !item->c.isEmpty() ) {
            lastc = item->c[ (int) item->c.length()-1];
        }

        bool custombreak = custom && custom->ownLine() && custom->placeInline();

        if ( custombreak && m_x16 > m_x8 ) {
            // break _before_ a custom expander
            noSpaceFound = TRUE;
            lastc = '\n'; // fake newline
        } else {
            if ( m_ascent24 + m_descent28 > rh )
                rh = m_ascent24 + m_descent28;
            if ( m_ascent24 > rasc )
                rasc = m_ascent24;
            if ( m_descent28 > rdesc )
                rdesc = m_descent28;

            gotoNextItem( p );
            if ( custombreak || (custom && custom->breakLine() ) ) {
                // also break _behind_ a custom expander
                ++m_x16;
                lastc = '\n';
                clear = custom->clearBehind();
            }
        }
        if ( m_x20 > m_x40 - m_rightMargin64 && !noSpaceFound && lastc != '\n' ) {
            break;
        }

        if ( noSpaceFound || isBreakable(&lastc) || lastc == '\n' || m_x16 == m_rt0->m_rich60.length() ){
            lastSpace = m_x16 - 1;
            lastHeight = rh;
            lastAsc = rasc;
            lastDesc = rdesc;
            lastWidth = m_x20;
            if ( isBreakable(&lastc) )
                noSpaceFound = FALSE;
        }
        if ( lastc == '\n' )
            break;
    }

    m_x12 = lastSpace;
    rh = lastHeight;
    rasc = lastAsc + leading/2;
    rdesc = lastDesc + leading/2;

    m_x48 = QMAX(rh, rasc+rdesc+1);
    m_x52 = rasc;

    m_x56 = 0;
    switch ( m_align92 ) {
    case Qt::AlignLeft:
        m_x56 = 0;
        break;
    case Qt::AlignCenter:
        m_x56 = (m_x40 - m_rightMargin64 - lastWidth) / 2;
        break;
    case Qt::AlignRight:
        m_x56 = m_x40 - m_rightMargin64 - lastWidth;
        break;
    }

    m_x16 = lastSpace;
    int min = lastWidth ;
    if ( min + m_rightMargin64 > m_x44 )
        m_x44 = min + m_rightMargin64;
    if ( m_x44 > m_x40 )
        m_x56 = 0; // fall back to left alignment if there isn't sufficient space

    if ( clear != CTextCustomItem::ClearNone ) {
        int lm = m_leftMargin60;
        int rm = m_rightMargin64;
        m_x48 = QMAX( m_x48, adjustHorizontalMargins( clear ) );
        m_leftMargin60 = lm;
        m_rightMargin64 = rm;
    }

    m_flow4->adjustFlow( m_yQuery84, m_x44, m_x48, !isTableRow ) ;

    int fl = m_leftMargin60;
    int fr = m_x40 - m_rightMargin64;
    for ( CTextCustomItem* item = floatingItems.first(); item; item = floatingItems.next() ) {
        item->m_y12 = m_yQuery84 + m_x48 + 1;
        if ( item->isTable() )
            ( (CTextTable*)item)->verticalBreak( item->m_y12, m_flow4 );
        m_flow4->adjustFlow( item->m_y12, item->m_w16, item->m_h20,
                             !item->isTable() );
        if ( item->placement() == CTextCustomItem::PlaceRight ) {
            fr -= item->m_w16;
            item->m_x8 = fr;
        } else {
            item->m_x8 = fl;
            fl += item->m_w16;
        }
        m_flow4->registerFloatingItem( item, item->placement() == CTextCustomItem::PlaceRight );
    }
}

bool CRichTextFormatter::updateLayout(QPainter* p, int ymax)
{
    /* Qt 2.3's QRichTextFormatter::updateLayout (qrichtext.cpp), 2026-12-18 */
    CTextParagraph* b = m_rt0;
    gotoParagraph( p, b );
    while ( b && ( ymax < 0 || m_yQuery84 <= ymax ) ) {

        if ( !b->m_flag104 )
            m_yQuery84 = b->m_origin96 + b->m_height100;
        else do {
                makeLineLayout( p );
        } while ( gotoNextLine( p ) );

        b = b->nextInDocument();
        if ( b ) {
            if ( b->m_flag104 ) {
                initParagraph( p, b );
            } else {
                gotoParagraph( p, b );
            }
        }
    }
    return b == 0;
}

void CRichText::doLayout(QPainter* p, int width)
{
    /* Qt's form (2026-12-18): flow()->initialize */
    CRichTextFormatter fmt(*this);
    invalidateLayout();
    flow()->initialize(width);
    fmt.initParagraph(p, this);
    fmt.updateLayout(p, -1);
}

QString CRichText::anchorAt( const QPoint& pos ) const
{
    CRichTextIterator it( *((CRichText*)this) );
    it.goTo( pos );
    return it.format()->anchorHref();
}

void CTextTableCell::realize()
{
    /* Qt 2.3's QTextTableCell::realize (2026-12-18) */

    if ( m_flag64 )
        return;

    m_rich28->doLayout(painter(), QWIDGETSIZE_MAX );
    m_w56 = m_rich28->flow()->m_x4 + 6;
    m_rich28->doLayout(painter(), 0 );
    m_w60 = m_rich28->flow()->m_x4;
}

void CTextTable::realize(QPainter* p)
{
    /* Qt 2.3's QTextTable::realize (2026-12-18). The painter is
     * stored even when p is null (ours stored it only for non-null).
     * Qt scales on NON-printer devices (sic), as does the vendor. */
    m_painter60 = p;
    if ( p && p->device()->devType() != QInternal::Printer ) {
        QPaintDeviceMetrics metrics(p->device());
        double xscale = scale_factor( metrics.logicalDpiX() );
        m_cellspacing76 = int(m_cellspacing76 * xscale);
        m_border80 = int(m_border80 * xscale);
        m_x92 = int(m_x92 * xscale);
        m_x84 = int(m_x84 * xscale);
    }
    for (CTextTableCell* cell = m_cells28.first(); cell; cell = m_cells28.next() )
        cell->realize();

    m_w16 = 0;
}

int CTextTableCell::heightForWidth(int w) const
{
    /* Qt's form (2026-12-18): flow() is re-read after the layout */
    w = QMAX(m_w60, w);
    if (m_rich28->flow()->m_width0 != w)
        m_rich28->doLayout(painter(), w);
    return m_rich28->flow()->m_x8;
}

void CTextTableCell::setGeometry(const QRect& r)
{
    int width = r.right() - r.left() + 1;
    CRichText* cr = m_rich28;
    CTextFlow* flow = cr->flow();
    if (flow->m_width0 != width)
        cr->doLayout(painter(), width);
    m_rect8 = r;
}

bool CRichTextFormatter::rightOneItem(QPainter* p)
{
    /* Qt 2.3's QRichTextFormatter::rightOneItem (2026-12-18) */
    /* The old decode had the two branches swapped (gotoNextLine when
     * current < last, gotoNextItem + a new line layout otherwise). */
    if ( atEnd() ) {
        CTextParagraph* next = m_rt0->nextInDocument();
        if ( next ) {
            if ( next->m_flag104 )
                updateLayout( p );
            gotoParagraph( p, next );
            makeLineLayout( p );
            gotoLineStart( p );
        } else
            return FALSE;
    }
    else if ( m_x16 >= m_x12 ) {
        (void) gotoNextLine( p );
        makeLineLayout( p );
        gotoLineStart( p );
    }
    else
        gotoNextItem( p );
    return TRUE;
}

void CRichTextFormatter::left(QPainter* p)
{
    /* Qt's QRichTextFormatter::left (2026-12-18; ours never set the
     * painter's font) */
    if (m_x32 > 0) {
        QString c = m_rt0->m_rich60.charAt(m_x16);
        CTextCharFormat* fmt = format();
        QFontMetrics fm(fmt->font());
        if (p) {
            p->setFont(fmt->font());
            fm = p->fontMetrics();
        }
        m_x32--;
        m_x36 = fm.width(c, m_x32);
    }
    else if (m_x16 == 0) {
        if (m_rt0->prevInDocument()) {
            gotoParagraph(p, m_rt0->prevInDocument());
            makeLineLayout(p);
            gotoLineStart(p);
            while (!atEnd())
                (void) rightOneItem(p);
        }
    }
    else {
        int i = m_x16;
        if (m_x16 == m_x8) {
            gotoParagraph(p, m_rt0);
            makeLineLayout(p);
        }
        gotoLineStart(p);
        while (m_x16 < i - 1)
            (void) rightOneItem(p);
        QString c = m_rt0->m_rich60.charAt(m_x16);
        if (c.length() > 1) {
            m_x32 = c.length() - 1;
            CTextCharFormat* fmt = format();
            QFontMetrics fm(fmt->font());
            if (p) {
                p->setFont(fmt->font());
                fm = p->fontMetrics();
            }
            m_x36 = fm.width(c, m_x32);
        }
    }
}


void CRichTextFormatter::right(QPainter* p)
{
    /* Qt's QRichTextFormatter::right (2026-12-18). Ours had the
     * pastEnd test inverted (it jumped to the next item while still
     * inside one) and never set the painter's font. */
    if (!pastEnd() && !pastEndOfLine()) {
        QString c = m_rt0->m_rich60.charAt(m_x16);
        if (m_x32 < int(c.length()) - 1) {
            CTextCharFormat* fmt = format();
            QFontMetrics fm(fmt->font());
            if (p) {
                p->setFont(fmt->font());
                fm = p->fontMetrics();
            }
            m_x32++;
            m_x36 = fm.width(c, m_x32);
            return;
        }
    }
    (void) rightOneItem(p);
}

void CRichTextFormatter::update(QPainter* p)
{
    /* Qt 2.3's QRichTextFormatter::update (qrichtext.cpp), 2026-12-18 */
    int i = m_x16;
    int io = m_x32;
    gotoParagraph( p, m_rt0 );
    makeLineLayout( p );
    gotoLineStart( p );
    while ( m_x16 < i  && rightOneItem( p ) ) { }
    while ( m_x32 < io )
        right( p );
}

void CRichTextIterator::update()
{
    m_fc8.update();
    for ( Item* i = m_stack120.first(); i; i = m_stack120.next() )
        i->fc.update();
    m_dirty152 = FALSE;
}

QRect CRichTextIterator::lineGeometry() const
{
    if ( m_dirty152 ) {
        CRichTextIterator* that = (CRichTextIterator*) this;
        that->update();
    }
    QRect geom( m_fc8.lineGeometry() );
    const CRichTextFormatter* f = &m_fc8;
    QListIterator<Item> it( m_stack120 );
    while ( it.current() ) {
        Item* item = it.current();
        ++it;
        CTextTable* table = (CTextTable*)f->format()->customItem();
        CTextTableCell* cell = item->it.current();
        QRect r( item->fc.lineGeometry() );
        geom.setRect( geom.x() + f->m_x20 + table->m_x84 + r.x() + cell->geometry().x(),
                      geom.y() + f->m_x52 - table->m_h20 + table->m_x84 + r.y() + cell->geometry().y(),
                      r.width(), r.height() );
        f = &item->fc;
    }
    return geom;
}

bool CRichTextIterator::right(bool doFormat)
{
    if ( !doFormat )
        m_dirty152 = TRUE;
    else if ( m_dirty152 )
        update();
    CRichTextFormatter* f = m_stack120.getLast()?&m_stack120.getLast()->fc: &m_fc8;

    CTextCustomItem* c = f->format()->customItem();
    if ( c && c->isTable() && c->placeInline() ) {
        CTextTable* table = (CTextTable*) c;
        if ( !table->m_cells28.isEmpty() ) {
            Item* item = new Item( *f, table->m_cells28 );
            m_stack120.append( item );
            CTextTableCell* cell = item->it.current();
            item->fc = CRichTextFormatter( *cell->m_rich28 );
            item->fc.gotoParagraph( 0, cell->m_rich28 );
            return TRUE;
        }
    }
    bool ok = doFormat?f->rightOneItem():f->lazyRightOneItem();
    while ( !ok && !m_stack120.isEmpty() ) {
        Item* item = m_stack120.getLast();
        ++item->it;
        if ( item->it.current() ) {
            CTextTableCell* cell = item->it.current();
            item->fc = CRichTextFormatter( *cell->m_rich28 );
            item->fc.gotoParagraph( 0, cell->m_rich28 );
            ok = TRUE;
            break;
        }
        m_stack120.removeLast();
        f = m_stack120.getLast()?&m_stack120.getLast()->fc: &m_fc8;
        ok = doFormat?f->rightOneItem():f->lazyRightOneItem();
    }
    return ok;
}

bool CRichTextIterator::goTo(const QPoint& pos)
{
    m_dirty152 = FALSE;
    m_stack120.clear();
    int x = pos.x();
    int y = pos.y();
    bool within = m_fc8.goTo( 0, x, y );
    CRichTextFormatter* f = &m_fc8;
    CTextCustomItem* c = f->format()->customItem();
    while ( c && c->isTable() && c->placeInline() ) {
        CTextTable* table = (CTextTable*) c;
        if ( table->m_cells28.isEmpty() )
            return FALSE;
        QRect geom( f->lineGeometry() );
        x -= geom.x() + f->m_x20;
        y -= geom.y() + f->m_x52 - table->m_h20;
        Item* item = new Item( *f, table->m_cells28 );
        m_stack120.append( item );
        while ( !item->it.atLast() ) {
            QPoint p( x - table->m_x84, y - table->m_x84 );
            QRect r( item->it.current()->geometry() );
            if ( r.contains( p ) )
                break;
            ++item->it;
        }
        CTextTableCell* cell = item->it.current();
        item->fc = CRichTextFormatter( *cell->m_rich28 );
        x -= table->m_x84 + cell->geometry().x();
        y -= table->m_x84 + cell->geometry().y();
        within = item->fc.goTo( 0, x, y );
        f = &item->fc;
        c = f->format()->customItem();
    }
    return within;
}


bool CRichTextFormatter::atEndOfLine() const
{
    /* Qt's form (2026-12-18): charAt returns a QString copy, which
     * is the vendor's copy-and-release. m_x16 = current, m_x12 = last,
     * m_x32 = currentoffset. */
    return m_x16 > m_x12 || (m_x16 == m_x12 &&
        m_x32 >= int(m_rt0->m_rich60.charAt(m_x16).length()) - 1);
}

bool CRichTextFormatter::goTo(QPainter* p, int xpos, int ypos)
{
    /* Qt 2.3's QRichTextFormatter::goTo (qrichtext.cpp), 2026-12-18 */

    CTextParagraph* b = m_rt80->getParBefore( ypos );
    while ( b ) {
        gotoParagraph( p, b );
        b = m_rt0;
        b = b->nextInDocument();
        //??? update dirty stuff here?
        if ( !b || y() + m_rt0->m_height100  > ypos ) {
            do {
                makeLineLayout( p );
                QRect geom( lineGeometry() );
                if ( ypos <= geom.bottom()  ) {
                    gotoLineStart( p );
                    bool within = geom.contains(QPoint(xpos,ypos));
                    if ( ypos >= geom.top() ) {
                        while ( !atEndOfLine() && geom.left() + x() < xpos )
                            right( p );
                        if ( geom.left() + x() > xpos )
                            left( p ); //####necesssary? TODO
                        else
                            within = FALSE;
                    }
                    return within;
                }
            }
            while ( gotoNextLine( p ) );
        }
    }
    left( p );
    return FALSE;
}

void CRichTextIterator::goTo(const CQtTriple& pos)
{
    CQtTriple rawpos = pos; rawpos.m_c = 0;
    m_stack120.clear();
    m_fc8.gotoParagraph( 0, &m_doc0 );
    while ( position() < rawpos && right( FALSE ) ) { }
    CRichTextFormatter& f = m_stack120.getLast()?m_stack120.getLast()->fc: m_fc8;
    f.m_x32 = pos.m_c;
}

CTextParagraph::~CTextParagraph()
{
    /* the machine's D1 leg 1 (@0x502ac0-502b08): the child teardown
     * loop — the recursive tree deletion (the source qrichtext.cpp
     * :1656-1662: while (child) { tmp = child; child = child->next;
     * delete tmp; } — the machine: s0 = [this+84]; loop { v0 =
     * [s0+92]; [this+84] = v0; ~D1(s0); operator delete(s0) }).
     * Legs 2/3/5 (m_attr80/m_rich60/m_context128) = the automatic
     * member dtors; leg 4 (fmt+8 — opaque) — the documented gap. */
    while (m_firstChild84) {
        CTextParagraph* tmp = m_firstChild84;
        m_firstChild84 = tmp->m_nextSibling92;
        delete tmp;
    }
}

CRichText::~CRichText()
{
    /* Qt's ~QRichText (qrichtext.cpp:456), 2026-12-18: the vendor
     * reads +132 (base), not +76 (the same pointer after the ctors);
     * then the +128 context and ~CTextParagraph run automatically */
    delete m_item132;
    delete m_flow120;
}

/* The functions of Qt's qrichtext.cpp that nothing in VLE references:
 * they have no symbol in the vendor binary, but their code is there
 * (gaps between the exported functions). */
void CRichText::dump()
{
}

bool CRichText::isValid() const
{
    return m_flag124;
}

QString CRichText::context() const
{
    return m_context128;
}

CTextTableCell::~CTextTableCell()
{
    delete m_brush32;
    m_brush32 = 0;
    CTextFormatCollection* formats = m_rich28 ? m_rich28->m_dict4 : 0;
    delete m_rich28;
    delete formats;
}


/* D1 @0x5089ac (3064 B) — Qt's ~QTextImage (qrichtext.cpp:238). */
CTextImage::~CTextImage()
{
    if ( pixmap_map && pixmap_map->contains( m_src52 ) ) {
        QPixmapInt& pmi = pixmap_map->operator[](m_src52);
        pmi.ref--;
        if ( !pmi.ref ) {
            pixmap_map->remove( m_src52 );
            if ( pixmap_map->isEmpty() ) {
                delete pixmap_map;
                pixmap_map = 0;
            }
        }
    }
}

QString CRichText::parseOpenTag(const QString& source, int& pos,
                                QMap<QString, QString>& attrs, bool& b)
{
    b = FALSE;
    pos++;
    if ( hasPrefix(source, pos, '!') ) {
        if ( hasPrefix( source, pos+1, "--")) {
            pos += 3;
            // eat comments
            QString pref = QString::fromLatin1("-->");
            while ( m_flag124 && !hasPrefix(source, pos, pref )
                        && pos < int(source.length()) )
                pos++;
            if ( m_flag124 && hasPrefix(source, pos, pref ) ) {
                pos += 3;
                eatSpace(source, pos, TRUE);
            }
            else
                m_flag124 = FALSE;
            b = TRUE;
            return QString::null;
        }
        else {
            // eat strange internal tags
            while ( m_flag124 && !hasPrefix(source, pos, QChar('>')) && pos < int(source.length()) )
                pos++;
            if ( m_flag124 && hasPrefix(source, pos, QChar('>')) ) {
                pos++;
                eatSpace(source, pos, TRUE);
            }
            else
                m_flag124 = FALSE;
            return QString::null;
        }
    }

    QString tag = parseWord(source, pos, TRUE, TRUE);
    eatSpace(source, pos, TRUE);
    static QString term = QString::fromLatin1("/>");
    static QString s_true = QString::fromLatin1("true");

    while (m_flag124 && !lookAhead(source, pos, '>')
            && ! (b = hasPrefix(source, pos, term) ))
    {
        QString key = parseWord(source, pos, TRUE, TRUE);
        eatSpace(source, pos, TRUE);
        if ( key.isEmpty()) {
            // error recovery
            while ( pos < int(source.length()) && !lookAhead(source, pos, '>'))
                pos++;
            break;
        }
        QString value;
        if (hasPrefix(source, pos, QChar('=')) ){
            pos++;
            eatSpace(source, pos);
            value = parseWord(source, pos, TRUE, FALSE);
        }
        else
            value = s_true;
        attrs.insert(key, value );
        eatSpace(source, pos, TRUE);
    }

    if (b) {
        eat(source, pos, '/');
        eat(source, pos, '>');
    }
    else
        eat(source, pos, '>');

    return tag;
}

/* The vendor's global paragraph counter — the .bss word @0x647EAC
 * (accessed via the [0x6446FC] data.rel.ro base slot + 32452 —
 * @0x50a2e8-0x50a300). */

void CTextParagraph::init()
{
    m_id108 = s_paragraphId++;
    m_flag104 = 1;
    m_prevSibling88 = 0;
    m_nextSibling92 = 0;
    m_firstChild84 = 0;
    m_origin96 = 0;
    m_height100 = 0;
    m_flag105 = 0;
    m_flow120 = 0;
    if (m_parent0)
        m_flow120 = m_parent0->flow();
    m_align116 = -1;                   /* QStyleSheetItem::Undefined */

    if (m_attr80.contains("align")) {
        QString s = m_attr80["align"].lower();
        if (s == "center")
            m_align116 = Qt::AlignCenter;
        else if (s == "right")
            m_align116 = Qt::AlignRight;
        else
            m_align116 = Qt::AlignLeft;
    }

    m_clear112 = CTextCustomItem::ClearNone;
    if (m_attr80.contains("clear")) {
        QString s = m_attr80["clear"].lower();
        if (s == "left")
            m_clear112 = CTextCustomItem::ClearLeft;
        else if (s == "right")
            m_clear112 = CTextCustomItem::ClearRight;
        else if (s == "both" || s == "all")
            m_clear112 = CTextCustomItem::ClearBoth;
    }
}

CTextParagraph::CTextParagraph(CTextParagraph* parent,
                               CTextFormatCollection* coll,
                               const CTextCharFormat& fmt,
                               const QStyleSheetItem* item)
    : m_parent0(parent), m_dict4(coll), m_fmt8(fmt), m_rich60(m_dict4),
      m_item76(const_cast<QStyleSheetItem*>(item))
{
    init();
}

CTextParagraph::CTextParagraph(CTextParagraph* parent,
                               CTextFormatCollection* coll,
                               const CTextCharFormat& fmt,
                               const QStyleSheetItem* item,
                               const QMap<QString, QString>& attr)
    : m_parent0(parent), m_dict4(coll), m_fmt8(fmt), m_rich60(coll),
      m_item76(const_cast<QStyleSheetItem*>(item)), m_attr80(attr)
{
    /* 2026-12-18: Qt's initializer list (qrichtext.cpp:1604) —
     * attributes_(attr) is a shared copy; ours default-constructed the
     * map (two allocations) and then assigned it. */
    init();
}

int CTextParagraph::numberOfSubParagraph(CTextParagraph* subparagraph, bool onlyListItems)
{
    CTextParagraph* it = m_firstChild84;   /* child */
    int i = 1;
    if ( m_attr80.contains( "start" ) )   /* attributes_ */
        i = m_attr80["start"].toInt();

    while ( it && it != subparagraph ) {
        if ( !onlyListItems || it->m_item76->displayMode() == QStyleSheetItem::DisplayListItem )
            ++i;
        it = it->m_nextSibling92;   /* next */
    }
    return i;
}

QStyleSheetItem::ListStyle CTextParagraph::listStyle()
{
    QString s =  attributes()["type"];

    if ( !s )
        return m_item76->listStyle();   /* style */
    else {
        QCString sl = s.latin1();
        if ( sl == "1" )
            return QStyleSheetItem::ListDecimal;
        else if ( sl == "a" )
            return QStyleSheetItem::ListLowerAlpha;
        else if ( sl == "A" )
            return QStyleSheetItem::ListUpperAlpha;
        sl = sl.lower();
        if ( sl == "square" )
            return QStyleSheetItem::ListSquare;
        else if ( sl == "disc" )
                return QStyleSheetItem::ListDisc;
        else if ( sl == "circle" )
            return QStyleSheetItem::ListCircle;
    }
    return m_item76->listStyle();   /* style */
}

void CRichTextFormatter::drawLabel(QPainter* p, CTextParagraph* par, int x, int y,
                                   int w, int h, int ox, int oy,
                                   QRegion& backgroundRegion,
                                   const QColorGroup& cg, const CTextOptions& to)
{
    if ( !par->m_parent0 )   /* parent */
        return;
    if ( par->m_item76->displayMode() != QStyleSheetItem::DisplayListItem )
        return;

    QRect r (x - ox, y-oy, w, h ); ///#### label width?
    to.erase( p, r );
    backgroundRegion = backgroundRegion.subtract( r );
    QStyleSheetItem::ListStyle s = par->m_parent0->listStyle();

    QFont font = p->font();
    p->setFont( par->m_parent0->m_fmt8.font() );
    QFontMetrics fm( p->fontMetrics() );
    int size = fm.lineSpacing() / 3;
    if ( size > 12 * m_scale96 )
        size = int(12 * m_scale96);

    switch ( s ) {
    case QStyleSheetItem::ListDecimal:
    case QStyleSheetItem::ListLowerAlpha:
    case QStyleSheetItem::ListUpperAlpha:
        {
            int n = par->m_parent0->numberOfSubParagraph( par, true );
            QString l;
            switch ( s ) {
            case QStyleSheetItem::ListLowerAlpha:
                if ( n < 27 ) {
                    l = QChar( ('a' + (char) (n-1)));
                    break;
                }
            case QStyleSheetItem::ListUpperAlpha:
                if ( n < 27 ) {
                    l = QChar( ('A' + (char) (n-1)));
                    break;
                }
                break;
            default:  //QStyleSheetItem::ListDecimal:
                l.setNum( n );
                break;
            }
            l += QString::fromLatin1(". ");
            p->drawText( r.right() - fm.width( l ), r.top() + m_x52, l );
        }
        break;
    case QStyleSheetItem::ListSquare:
        {
            QRect er( r.right() - size * 2, r.top() + fm.height() / 2 - size / 2, size, size );
            p->fillRect( er , cg.brush( QColorGroup::Foreground ) );
        }
        break;
    case QStyleSheetItem::ListCircle:
        {
            QRect er( r.right()-size*2, r.top() + fm.height() / 2 - size / 2, size, size);
            p->drawEllipse( er );
        }
        break;
    case QStyleSheetItem::ListDisc:
    default:
        {
            p->setBrush( cg.brush( QColorGroup::Foreground ));
            QRect er( r.right()-size*2, r.top() + fm.height() / 2 - size / 2, size, size);
            p->drawEllipse( er );
            p->setBrush( Qt::NoBrush );
        }
        break;
    }

    p->setFont( font );
}

/* CRichTextFormatter::format(): inline in crichtext.h (Qt's inline; the
 * vendor has no out-of-line copy) — 2026-12-18 */

void CRichTextFormatter::drawLine(QPainter* p, int ox, int oy,
                                  int cx, int cy, int cw, int ch,
                                  QRegion& backgroundRegion,
                                  const QColorGroup& cg, const CTextOptions& to)
{
    gotoLineStart( p );
    if ( pastEndOfLine() )
        return;

    int gx = 0;
    int gy = y();
    int realWidth = QMAX( m_x40, m_x44 );
    QRect r(gx-ox+m_leftMargin60, gy-oy, realWidth-m_leftMargin60-m_rightMargin64, m_x48);
    bool clipMode = format()->customItem() && format()->customItem()->noErase();

    bool isPrint = p->device()->devType() == QInternal::Printer;

    if (!clipMode )
        to.erase( p, r );

    if ( m_x8 == 0 ) {   /* first == 0 */
        //#### TODO cache existence of label
        CTextParagraph* it = m_rt0;   /* paragraph */
        int m = 0;
        while ( it &&
                ( it->m_item76->displayMode() == QStyleSheetItem::DisplayListItem
                  || it->m_prevSibling88 == 0 ) ) {
            int itm = it->labelMargin();
            m += itm;
            drawLabel( p, it, gx+m_leftMargin60-m, gy, itm, m_x48, ox, oy, backgroundRegion, cg, to );
            m += it->margin( QStyleSheetItem::MarginLeft );
            if ( it->m_item76->displayMode() == QStyleSheetItem::DisplayListItem && it->m_prevSibling88 )
                it = 0;
            else
                it = it->m_parent0;
        }
    }

    QString c;
    QString printString;
    int printX = 0;
    int printY = 0;
    CTextCharFormat *fmt  = 0;
    bool forceHighLight = false;
    while ( m_x16 <= m_x12 && ( fmt = format() ) ) {   /* current <= last */
#ifdef QT_KEYPAD_MODE
        forceHighLight = false;
#endif
	if ( !fmt->anchorHref().isEmpty() && fmt->useLinkColor() ) {
	    if ( QPaintDeviceMetrics(p->device()).depth() > 1 ||
                 p->device()->devType() == QInternal::Printer)
                p->setPen( to.linkColor );
            else
                p->setPen( cg.text() );
#ifdef QT_KEYPAD_MODE
	    if ( m_rt80->selectedAnchorStartPos() ... )
	        forceHighLight = true;
#endif
            if ( to.linkUnderline ) {
                QFont f = fmt->font();
                f.setUnderline( true );
                p->setFont( f );
            }
        } else {
            if ( fmt->color().isValid() && ( QPaintDeviceMetrics(p->device()).depth() > 1 ||
                p->device()->devType() == QInternal::Printer ) )
                p->setPen( fmt->color() );
            else
                p->setPen( cg.text() );
        }
        bool selected = !clipMode && to.inSelection( position() );
        QRect highlight;
        bool only_partially_highlighted = false;
        CTextCustomItem* custom = fmt->customItem();
        if ( selected || forceHighLight ) {
            CQtTriple pos = position();
            int offsetx = 0;
            int w = m_rt0->m_rich60.m_array0[m_x16].width;
            if ( to.selstart.m_c && to.selstart.m_a == pos.m_a && to.selstart.m_b == pos.m_b ) {
                QFontMetrics fm( p->fontMetrics() );
                c = m_rt0->m_rich60.charAt( m_x16 );
                offsetx = fm.width( c.left( to.selstart.m_c ) );
                only_partially_highlighted = true;
            }
            if ( to.selend.m_c && to.selend.m_a == pos.m_a && to.selend.m_b == pos.m_b ) {
                QFontMetrics fm( p->fontMetrics() );
                c = m_rt0->m_rich60.charAt( m_x16 );
                w -= fm.width( c.mid( to.selend.m_c ) );
                only_partially_highlighted = true;
            }
	    if ( custom && custom->placeInline() ) {
		if ( custom->m_w16 < 0 )
		    custom->realize( p );
		w = custom->m_w16;
	    }
            highlight.setRect( gx-ox+m_x20+offsetx, gy-oy+1, w- offsetx, m_x48 );
            p->fillRect( highlight, cg.highlight() );
            if ( !only_partially_highlighted )
                p->setPen( cg.highlightedText() );
        }

        if ( custom ) {
            int h = custom->m_h20;
            if ( custom->placeInline() ) {
                custom->m_x8 = gx + m_x20;
                /* VENDOR CHANGE (0x50db58-0x50db80, 2026-12-18): the
                 * item is centred on the baseline (gy + (base-h)/2)
                 * instead of Qt's sitting on it (gy + base - h) */
                custom->m_y12 = gy + (m_x52 - h)/2;
                custom->draw(p, custom->m_x8, custom->m_y12, ox, oy,
                             cx, cy, cw, ch, backgroundRegion, cg, to );
            }
        } else {
            c = m_rt0->m_rich60.charAt( m_x16 );
            int l = c.length();
            while ( l>0 && ( c[l-1]=='\n' || c[l-1]=='\r' ) )
                --l;

#ifdef _WS_X11_
            //### workaround for broken courier fonts on X11
            for ( int i2 = 0; i2 < l; i2++ ) {
                if ( c[i2] == QChar(0x00a0U) )
                    c[i2] = ' ';
            }
#endif
#ifdef _WS_WIN32_
            //### workaround for black squares
            for ( int i = 0; i < l; i++ ) {
                if ( c[i] == '\n' || c[i] == '\r' )
                    c[i] = ' ';
            }
#endif
            if ( l ) {
                if ( isPrint ) {
                    if ( printString.isEmpty() ) {
                        printString = c;
                        printX = gx + m_x20 - ox;
                        printY = gy-oy+m_x52;
                    }  else {
                        printString += c.left(l);
                    }
                } else {
                    /* VENDOR CHANGE (0x50dd74-0x50ddf0, 2026-12-18): the
                     * text is centred on the font height and raised 2 px
                     * instead of Qt's baseline y (gy-oy+base) */
                    int fh = p->fontMetrics().height();
                    p->drawText(gx+m_x20-ox, gy-oy+fh+(m_x52-fh)/2-2, c, l );
                }
            }
            if ( only_partially_highlighted ) {
		QRegion rg = highlight;
#ifndef QT_NO_TRANSFORMATIONS
		QWMatrix wm = p->worldMatrix();
		rg.translate( int(wm.dx()), int(wm.dy()) );
#endif
                p->setClipRegion( rg );
                p->setPen( cg.highlightedText() );
                /* VENDOR CHANGE (0x50d740-0x50d7c4): the same centring,
                 * without the 2 px raise; the height is read before the
                 * length test */
                int fh = p->fontMetrics().height();
                if ( l )
                    p->drawText(gx+m_x20-ox, gy-oy+fh+(m_x52-fh)/2, c, l );
                p->setClipping( false );
            }

        }
        if ( selected )
            p->setPen( ( isPrint || QPaintDeviceMetrics(p->device()).depth() > 1) ? fmt->color() : cg.text() );

        if ( isPrint && !printString.isEmpty() && !m_rt0->m_rich60.haveSameFormat( m_x16, m_x16 + 1) ) {
            p->drawText( printX, printY, printString );
            printString = QString::null;
        }
        gotoNextItem( p );
        gy = y();
    }
    if ( isPrint && !printString.isEmpty() ) {
        p->drawText( printX, printY, printString );
        printString = QString::null;
    }

    if (clipMode && !isPrint ) {
	QRegion rg = backgroundRegion;
#ifndef QT_NO_TRANSFORMATIONS
	QWMatrix wm = p->worldMatrix();
	rg.translate( int(wm.dx()), int(wm.dy()) );
#endif
        p->setClipRegion( rg );
        to.erase( p, r);
        p->setClipping( false );
    }
    backgroundRegion = backgroundRegion.subtract(r);
}

void CRichText::draw(QPainter* p, int x, int y,
                     int ox, int oy, int cx, int cy, int cw, int ch,
                     QRegion& backgroundRegion, const QColorGroup& cg,
                     const CTextOptions& to)
{
    CRichTextFormatter tc( *this );
    CTextParagraph* b = this;
    while ( b ) {
        tc.gotoParagraph( p, b );
        do {
            tc.makeLineLayout( p );
            QRect geom( tc.lineGeometry() );
            if ( geom.bottom()+y > cy && geom.top()+y < cy+ch )
                tc.drawLine( p, ox-x, oy-y, cx-x, cy-y, cw, ch, backgroundRegion, cg, to );
        }
        while ( tc.gotoNextLine( p ) );
        b = tc.m_rt0->nextInDocument();
    }
    flow()->drawFloatingItems( p, ox-x, oy-y, cx-x, cy-y, cw, ch, backgroundRegion, cg, to );
}

void CTextTableCell::draw(int x, int y, int ox, int oy, int cx, int cy,
                          int cw, int ch,
                          QRegion& backgroundRegion, const QColorGroup& cg,
                          const CTextOptions& to)
{
    if ( m_rich28->flow()->m_width0 != m_rect8.width() )
        m_rich28->doLayout(painter(), m_rect8.width());

    CTextOptions o(to);
    if ( m_brush32 )
        o.paper = m_brush32;

    QRect r(x-ox+m_rect8.x(), y-oy+m_rect8.y(), m_rect8.width(), m_rect8.height());
    m_rich28->draw(painter(), x+m_rect8.x(), y+m_rect8.y(), ox, oy, cx, cy, cw, ch, backgroundRegion, cg, o );

    QPaintDevice* devC = painter()->device();
    if (devC->devType() != QInternal::Printer) {
        QRegion rg = backgroundRegion;
#ifndef QT_NO_TRANSFORMATIONS
        QWMatrix wm = painter()->worldMatrix();
        rg.translate( int(wm.dx()), int(wm.dy()) );
#endif
        painter()->setClipRegion( rg );
        o.erase( painter(), r );
    }
    backgroundRegion = backgroundRegion.subtract( r );
}

void CTextTable::draw(QPainter* p, int x, int y,
                      int ox, int oy, int cx, int cy, int cw, int ch,
                      QRegion& backgroundRegion, const QColorGroup& cg,
                      const CTextOptions& to)
{
    m_painter60 = p;
    for (CTextTableCell* cell = m_cells28.first(); cell; cell = m_cells28.next() ) {
	if ( y + m_x84 + cell->geometry().top() - m_cellspacing76 < cy+ch
	     && y + m_x84 + 2*m_cellspacing76 + cell->geometry().bottom() >= cy ) {
	    cell->draw( x+m_x84, y+m_x84, ox, oy, cx, cy, cw, ch, backgroundRegion, cg, to );
	    if ( m_border80 ) {
		QRect r( x+m_x84+cell->geometry().x()-m_x92-ox,
			 y+m_x84+cell->geometry().y()-m_x92-oy,
			 cell->geometry().width()+2*m_x92,
			 cell->geometry().height()+2*m_x92);
		if ( p->device()->devType() == QInternal::Printer ) {
		    qDrawPlainRect( p, r, cg.text(), m_x92 );
		} else {
		    int s = QMAX( m_cellspacing76-2*m_x92, 0);
		    if ( s ) {
			p->fillRect( r.left()-s, r.top(), s+1, r.height(), cg.button() );
			p->fillRect( r.right(), r.top(), s+1, r.height(), cg.button() );
			p->fillRect( r.left()-s, r.top()-s, r.width()+2*s, s, cg.button() );
			p->fillRect( r.left()-s, r.bottom(), r.width()+2*s, s, cg.button() );
		    }
		    qDrawShadePanel( p, r, cg, TRUE, m_x92 );
		}
	    }
	}
    }
    if ( m_border80 ) {
	QRect r ( x-ox, y-oy, m_w16, m_h20 );
	if ( p->device()->devType() == QInternal::Printer ) {
	    qDrawPlainRect( p, QRect(r.x()+1, r.y()+1, r.width()-2, r.height()-2), cg.text(), m_border80 );
	} else {
	    int s = m_border80+QMAX( m_cellspacing76-2*m_x92, 0);
	    if ( s ) {
		p->fillRect( r.left(), r.top(), s, r.height(), cg.button() );
		p->fillRect( r.right()-s, r.top(), s, r.height(), cg.button() );
		p->fillRect( r.left(), r.top(), r.width(), s, cg.button() );
		p->fillRect( r.left(), r.bottom()-s, r.width(), s, cg.button() );
	    }
	    qDrawShadePanel( p, r, cg, FALSE, m_border80 );
	}
	backgroundRegion = backgroundRegion.subtract( r );
    }
}


static bool qt_is_cell_in_use( QList<CTextTableCell>& cells, int row, int col )
{
    for ( CTextTableCell* c = cells.first(); c; c = cells.next() ) {
        if ( row >= c->row() && row < c->row() + c->rowspan()
             && col >= c->column() && col < c->column() + c->colspan() )
            return TRUE;
    }
    return FALSE;
}

CTextCustomItem* CRichText::parseTable(const QMap<QString, QString>& attr,
                                       const CTextCharFormat& fmt,
                                       const QString& source, int& pos)
{
    CTextTable* table = new CTextTable( attr );
    int row = -1;
    int col = -1;

    QString rowbgcolor;
    QString rowalign;
    QString tablebgcolor = attr["bgcolor"];

    QList<CTextTableCell> multicells;

    QString tagname;
    (void) eatSpace(source, pos);
    while ( m_flag124 && pos < int(source.length()) ) {
        int beforePos = pos;
        if (hasPrefix(source, pos, QChar('<')) ){
            if (hasPrefix(source, pos+1, QChar('/'))) {
                tagname = parseCloseTag( source, pos );
                if ( tagname == "table" ) {
                    pos = beforePos;
                    return table;
                }
            } else {
                QMap<QString, QString> attr2;
                bool b = FALSE;
                tagname = parseOpenTag( source, pos, attr2, b );
                if ( tagname == "tr" ) {
                    rowbgcolor = attr2["bgcolor"];
                    rowalign = attr2["align"];
                    row++;
                    col = -1;
                }
                else if ( tagname == "td" || tagname == "th" ) {
                    col++;
                    while ( qt_is_cell_in_use( multicells, row, col ) ) {
                        col++;
                    }

                    if ( row >= 0 && col >= 0 ) {
                        const QStyleSheetItem* s =
                            m_ss136->item(tagname);
                        if ( !attr2.contains("bgcolor") ) {
                            if (!rowbgcolor.isEmpty() )
                                attr2["bgcolor"] = rowbgcolor;
                            else if (!tablebgcolor.isEmpty() )
                                attr2["bgcolor"] = tablebgcolor;
                        }
                        if ( !attr2.contains("align") ) {
                            if (!rowalign.isEmpty() )
                                attr2["align"] = rowalign;
                        }
                        CTextTableCell* cell  = new CTextTableCell( table, row, col,
                              attr2, s,
                              fmt.makeTextFormat( s, attr2, 0 ),
                              m_context128, *m_factory140, m_ss136, source, pos );
                        if ( cell->colspan() > 1 || cell->rowspan() > 1 )
                            multicells.append( cell );
                        col += cell->colspan()-1;
                    }
                }
            }

        } else {
            ++pos;
        }
    }
    return table;
}

bool CRichText::parse(CTextParagraph* par, const QStyleSheetItem* item,
                      CTextParagraph* par2, CTextCharFormat fmt,
                      const QString& source, int& state,
                      QStyleSheetItem::WhiteSpaceMode wsm)
{
    if ( wsm != QStyleSheetItem::WhiteSpacePre && !space_ )
        space_ = !eatSpace(source, state);
    while ( m_flag124 && state < int(source.length()) ) {
        int beforePos = state;
        if (hasPrefix(source, state, QChar('<')) ){
            if (hasPrefix(source, state+1, QChar('/'))) {
                /* ENSURE_ENDTOKEN */
                if ( item->displayMode() == QStyleSheetItem::DisplayBlock
                     || item->displayMode() == QStyleSheetItem::DisplayListItem ){
                    (par2?par2:par)->m_rich60.append( "\n", fmt );
                }
                if ( item->isAnchor() ) {
                    /* PROVIDE_DUMMY */
                    if ( par->m_firstChild84 && !par2 ) {
                        par2 = new CTextParagraph( par, m_dict4, fmt, m_rootItem144 );
                        CTextParagraph* it = par->m_firstChild84;
                        while ( it->m_nextSibling92 )
                            it = it->m_nextSibling92;
                        it->m_nextSibling92 = par2;
                        par2->m_prevSibling88 = it;
                    }
                    (par2?par2:par)->m_rich60.append( "", fmt );
                }
                return true;
            }
            QMap<QString, QString> attr;
            bool b = false;
            QString tagname = parseOpenTag(source, state, attr, b);

            const QStyleSheetItem* nstyle =
                m_ss136->item(tagname);
            if ( nstyle && !nstyle->selfNesting() && ( tagname == item->name() ) ) {
                state = beforePos;
                /* ENSURE_ENDTOKEN */
                if ( item->displayMode() == QStyleSheetItem::DisplayBlock
                     || item->displayMode() == QStyleSheetItem::DisplayListItem ){
                    (par2?par2:par)->m_rich60.append( "\n", fmt );
                }
                return false;
            }
            if ( nstyle && !nstyle->allowedInContext( item ) ) {
                QString msg;
                msg.sprintf( "QText Warning: Document not valid ( '%s' not allowed in '%s' #%d)",
                         tagname.ascii(), par->m_item76->name().ascii(), state);
                m_ss136->error( msg );
                state = beforePos;
                /* ENSURE_ENDTOKEN */
                if ( item->displayMode() == QStyleSheetItem::DisplayBlock
                     || item->displayMode() == QStyleSheetItem::DisplayListItem ){
                    (par2?par2:par)->m_rich60.append( "\n", fmt );
                }
                return false;
            }
            if ( !nstyle ) {
                if ( b )
                    continue;
                nstyle = m_rootItem144;
            }

            CTextCustomItem* custom = (CTextCustomItem*)m_ss136->tag( tagname, attr, m_context128, *m_factory140, b );
            if ( custom || tagname == "br") {
                /* PROVIDE_DUMMY */
                if ( par->m_firstChild84 && !par2 ) {
                    par2 = new CTextParagraph( par, m_dict4, fmt, m_rootItem144 );
                    CTextParagraph* it = par->m_firstChild84;
                    while ( it->m_nextSibling92 )
                        it = it->m_nextSibling92;
                    it->m_nextSibling92 = par2;
                    par2->m_prevSibling88 = it;
                }
                if ( !custom && !attr.isEmpty() )
                    custom = new CTextLineBreak( attr );
                if ( custom ) {
                    (par2?par2:par)->m_rich60.append( "", fmt.makeTextFormat( nstyle, attr, custom ) );
                    if ( custom->ownLine() && custom->placeInline() ) {
                        (par2?par2:par)->m_rich60.append( "\n", fmt );
                        if ( wsm != QStyleSheetItem::WhiteSpacePre )
                            eatSpace(source, state);
                        space_ = false;
                    }
                } else { // br
                    (par2?par2:par)->m_rich60.append( "\n", fmt );
                    if ( wsm != QStyleSheetItem::WhiteSpacePre )
                        eatSpace(source, state);
                    space_ = false;
                }
            }
            else if ( tagname == "title" ) {
                QString title;
                while ( state < (int)source.length() ) {
                    if ( hasPrefix( source, state, QChar('<') ) &&
                         hasPrefix( source, state+1, QChar('/') ) &&
                         parseCloseTag( source, state ) == "title" )
                        break;
                    title += source[ state ];
                    ++state;
                }
                attr.replace( "title", title );
                m_attr80 = attr;
            }
            else if ( tagname == "table" ) {
                /* PROVIDE_DUMMY */
                if ( par->m_firstChild84 && !par2 ) {
                    par2 = new CTextParagraph( par, m_dict4, fmt, m_rootItem144 );
                    CTextParagraph* it = par->m_firstChild84;
                    while ( it->m_nextSibling92 )
                        it = it->m_nextSibling92;
                    it->m_nextSibling92 = par2;
                    par2->m_prevSibling88 = it;
                }
                int reserved_id = s_paragraphId++;
                CTextCharFormat nfmt( fmt.makeTextFormat( nstyle, attr ) );
                custom = parseTable( attr, nfmt, source, state );
                (par2?par2:par)->m_rich60.append( "", fmt.makeTextFormat( nstyle, attr, custom ) );
                (par2?par2:par)->m_rich60.append( "\n", fmt );
                if ( custom->placeInline() ) {
                    // inline tables need to be at the end of a paragraph for proper selection handling
                    if ( !par->m_rich60.isEmpty() ){
                        par2 = new CTextParagraph( par, m_dict4, fmt, m_rootItem144 );
                        par2->m_id108 = reserved_id;
                        par2->m_rich60 = par->m_rich60;
                        par->m_rich60.clear();
                        par->m_firstChild84 = par2;
                    }
                    par2 = 0;
                }
                /* CLOSE_TAG */
                (void) eatSpace(source, state);
                int recoverPos = state;
                m_flag124 = (hasPrefix(source, state, QChar('<'))
                         && hasPrefix(source, state+1, QChar('/'))
                         && eatCloseTag(source, state, tagname) );
                if (!m_flag124) {
                    state = recoverPos;
                    m_flag124 = true;
                    return true;
                }
                (void) eatSpace( source, state );
                space_ = false;
            }
            else if (nstyle->displayMode() == QStyleSheetItem::DisplayBlock
                || nstyle->displayMode() == QStyleSheetItem::DisplayListItem
                || nstyle->displayMode() == QStyleSheetItem::DisplayNone
                ) {

                if ( !par->m_rich60.isEmpty() ){
                    par2 = new CTextParagraph( par, m_dict4, fmt, m_rootItem144 );
                    par2->m_rich60 = par->m_rich60;
                    par2->m_rich60.append( "\n", fmt );
                    par->m_rich60.clear();
                    par->m_firstChild84 = par2;
                }

                CTextParagraph* subparagraph = new CTextParagraph( par, m_dict4, fmt.makeTextFormat(nstyle,attr), nstyle, attr );

                if ( par == this && !par->m_firstChild84 && m_rich60.isEmpty() )
                    m_attr80 = attr; // propagate attributes

                bool recover = false;
                space_ = false;
                if (parse( subparagraph, nstyle, 0, subparagraph->m_fmt8, source, state,
                           nstyle->whiteSpaceMode() != QStyleSheetItem::WhiteSpaceNormal?
                           nstyle->whiteSpaceMode() : wsm) ) {
                    (void) eatSpace(source, state);
                    int recoverPos = state;
                    m_flag124 = (hasPrefix(source, state, QChar('<'))
                             && hasPrefix(source, state+1, QChar('/'))
                             && eatCloseTag(source, state, tagname) );
                    // sloppy mode, warning was done in eatCloseTag
                    if (!m_flag124) {
                        state = recoverPos;
                        m_flag124 = true;
                        recover = true;
                    }
                }
                if ( subparagraph->m_item76->displayMode() == QStyleSheetItem::DisplayNone ) {
                    // delete invisible paragraphs
                    delete subparagraph;
                } else {
                    // connect visible paragraphs
                    if ( !par->m_firstChild84 )
                        par->m_firstChild84 = subparagraph;
                    else {
                        CTextParagraph* it = par->m_firstChild84;
                        while ( it->m_nextSibling92 )
                            it = it->m_nextSibling92;
                        it->m_nextSibling92 = subparagraph;
                        subparagraph->m_prevSibling88 = it;
                    }
                    par2 = 0;
                }

                if ( recover ) {
                    /* ENSURE_ENDTOKEN */
                    if ( item->displayMode() == QStyleSheetItem::DisplayBlock
                         || item->displayMode() == QStyleSheetItem::DisplayListItem ){
                        (par2?par2:par)->m_rich60.append( "\n", fmt );
                    }
                    return true; // sloppy, we could return false to abort
                }
                (void) eatSpace(source, state);
                space_ = false;
            }
            else { // containers and empty tags
                if ( parse( par, nstyle, par2, fmt.makeTextFormat(nstyle, attr), source, state,
                            nstyle->whiteSpaceMode() != QStyleSheetItem::WhiteSpaceNormal?
                            nstyle->whiteSpaceMode() : wsm) ) {
                    /* CLOSE_TAG */
                    (void) eatSpace(source, state);
                    int recoverPos = state;
                    m_flag124 = (hasPrefix(source, state, QChar('<'))
                             && hasPrefix(source, state+1, QChar('/'))
                             && eatCloseTag(source, state, tagname) );
                    if (!m_flag124) {
                        state = recoverPos;
                        m_flag124 = true;
                        return true;
                    }
                    if ( par->m_firstChild84 && par->lastChild()->m_item76 == m_rootItem144 )
                        par2 = par->lastChild();
                    else
                        par2 = 0;
                    if ( wsm != QStyleSheetItem::WhiteSpacePre && !space_ )
                        space_ = !eatSpace( source, state ); // start of line, eat space
                }
            }
        }
        else { // plain text
            if ( par->m_firstChild84 && !par2 ) {
                par2 = new CTextParagraph( par, m_dict4, fmt, m_rootItem144 );
                CTextParagraph* it = par->m_firstChild84;
                while ( it->m_nextSibling92 )
                    it = it->m_nextSibling92;
                it->m_nextSibling92 = par2;
                par2->m_prevSibling88 = it;
            }
            QString word = parsePlainText( source, state, wsm, true );
            if (m_flag124){
                (par2?par2:par)->m_rich60.append( word, fmt );
                space_ = word[(int)word.length()-1] != ' ';
            }
        }
    }
    /* ENSURE_ENDTOKEN */
    if ( item->displayMode() == QStyleSheetItem::DisplayBlock
         || item->displayMode() == QStyleSheetItem::DisplayListItem ){
        (par2?par2:par)->m_rich60.append( "\n", fmt );
    }
    return true;
}

bool CRichText::space_;   /* the vendor's static char @0x647ec0 (.bss) */

/* Qt 2.3's QRichText::append (qrichtext.cpp:505). Uncalled in VLE. */
void CRichText::append(const QString& txt, const QMimeSourceFactory* factory,
                       const QStyleSheet* sheet)
{
    // for access during parsing only
    m_factory140 = factory? factory : QMimeSourceFactory::defaultFactory();
    // for access during parsing only
    m_ss136 = sheet? sheet : (QStyleSheet*)QStyleSheet::defaultSheet();
    // for access during parsing only
    space_ = FALSE;
    int pos = 0;
    lastChild()->invalidateLayout(); // fix bottom border
    parse(this, m_item76, 0, m_fmt8, txt, pos);
    // clear references that are no longer needed
    m_factory140 = 0;
    m_ss136 = 0;
}

void CRichText::init(const QString& doc, int& pos)
{
    /* Qt 2.3's QRichText::init (qrichtext.cpp:422), 2026-12-18 */
    if ( !m_flow120 )
        m_flow120 = new CTextFlow();

    m_rootItem144 = m_ss136->item("");

    m_flag124 = TRUE;
    // for access during parsing only
    space_ = FALSE;
    if ( !m_flag148 )
        parse(this, m_item76, 0, m_fmt8, doc, pos);
    else  do {
        parse(this, m_item76, 0, m_fmt8, doc, pos);
        // missplaced close tags may kick us out of the parser (auto
        // recover failure), simply jump over the tag and continue
        // until the very end
        int oldpos = pos;
        if ( pos < (int) doc.length()-1
             && (hasPrefix(doc, pos, QChar('<')) ) ) {
            if ( hasPrefix(doc, pos+1, QChar('/')) )
                (void) parseCloseTag( doc, pos );
            else {
                QMap<QString, QString> attr;
                bool emptyTag = FALSE;
                (void) parseOpenTag( doc, pos, attr, emptyTag );
            }
        }
        if ( pos == oldpos )
            pos++;
    } while ( pos < (int) doc.length()-1 );
    m_exit152 = 0;
}


CRichText::CRichText(const QString& doc, const QFont& font,
                     const QString& context, int margin,
                     const QMimeSourceFactory* factory, const QStyleSheet* sheet)
    : CTextParagraph( 0, new CTextFormatCollection(),
                      CTextCharFormat( font, QColor() ), new QStyleSheetItem(0,"") )
{
    /* Qt 2.3's QRichText ctor (qrichtext.cpp:358), 2026-12-18 */
    m_item132 = (QStyleSheetItem*)m_item76;
    m_context128 = context;

    // for access during parsing only
    m_factory140 = factory? factory : QMimeSourceFactory::defaultFactory();
    // for access during parsing only
    m_ss136 = sheet? sheet : (QStyleSheet*)QStyleSheet::defaultSheet();

    int pos = 0;

    //set up base style

    m_item132->setDisplayMode(QStyleSheetItem::DisplayBlock);
    m_item132->setFontFamily( font.family() );
    m_item132->setFontItalic( font.italic() );
    m_item132->setFontUnderline( font.underline() );
    m_item132->setFontWeight( font.weight() );
    m_item132->setFontSize( font.pointSize() );
    m_item132->setLogicalFontSize( 3 );
    m_item132->setMargin( QStyleSheetItem::MarginAll, margin );

    m_flag148 = TRUE;
    init( doc, pos );

    // clear references that are no longer needed
    m_factory140 = 0;
    m_ss136 = 0;
}


CTextTableCell::CTextTableCell(CTextTable* table, int row, int column,
                               const QMap<QString, QString>& attr,
                               const QStyleSheetItem* style,
                               const CTextCharFormat& fmt,
                               const QString& context,
                               const QMimeSourceFactory& factory,
                               const QStyleSheet* sheet,
                               const QString& doc,
                               int& pos)
{
    /* Qt 2.3's QTextTableCell ctor (qrichtext.cpp), 2026-12-18. Field
     * map: maxw m_w56, minw m_w60, parent m_table24, row_/col_
     * m_row36/m_col40, stretch_ m_pct52, richtext m_rich28, rowspan_/
     * colspan_ m_rowSpan44/m_colSpan48, background m_brush32,
     * hasFixedWidth m_flag64. */
    m_w56 = QWIDGETSIZE_MAX;
    m_w60 = 0;

    m_table24 = table;
    m_row36 = row;
    m_col40 = column;
    m_pct52 = 0;
    m_rich28 = new CRichText( attr, doc, pos, style,
                              fmt, context, m_table24->m_margin72, &factory, sheet );
    m_rowSpan44 = 1;
    m_colSpan48 = 1;
    if ( attr.contains("colspan") )
        m_colSpan48 = attr["colspan"].toInt();
    if ( attr.contains("rowspan") )
        m_rowSpan44 = attr["rowspan"].toInt();

    m_brush32 = 0;
    if ( attr.contains("bgcolor") ) {
        m_brush32 = new QBrush(QColor( attr["bgcolor"] ));
    }

    m_flag64 = FALSE;
    if ( attr.contains("width") ) {
        bool b;
        QString s( attr["width"] );
        int w = s.toInt( &b );
        if ( b ) {
            m_w56 = w;
            m_w60 = m_w56;
            m_flag64 = TRUE;
        } else {
            s = s.stripWhiteSpace();
            if ( s.length() > 1 && s[ (int)s.length()-1 ] == '%' )
                m_pct52 = s.left( s.length()-1).toInt();
        }
    }

    m_table24->addCell( this );
}

CRichText::CRichText(const QMap<QString, QString>& attr, const QString& source,
                     int& pos, const QStyleSheetItem* basestyle,
                     const CTextCharFormat& fmt, const QString& context,
                     int margin, const QMimeSourceFactory* factory,
                     const QStyleSheet* sheet)
    : CTextParagraph(0, new CTextFormatCollection(),
                     CTextCharFormat(fmt), new QStyleSheetItem(*basestyle), attr)
{
    m_item132 = (QStyleSheetItem*)m_item76;           /* base = (QStyleSheetItem*)style */
    m_context128 = context;         /* contxt = context */

    // for access during parsing only
    m_factory140 = factory? factory : QMimeSourceFactory::defaultFactory();
    // for access during parsing only
    m_ss136 = sheet? sheet : (QStyleSheet*)QStyleSheet::defaultSheet();

    m_item132->setDisplayMode(QStyleSheetItem::DisplayBlock);
    m_item132->setMargin(QStyleSheetItem::MarginAll, margin);

    m_flag148 = FALSE;              /* keep_going = FALSE */
    init(source, pos);

    // clear references that are no longer needed
    m_factory140 = 0;
    m_ss136 = 0;
}
