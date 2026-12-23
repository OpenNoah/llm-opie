/* crichtext.h: VLE's private copy of Qt 2.3's rich text engine.
 *
 * The vendor compiled Qt's qrichtext.cpp / qrichtext_p.h with the classes
 * renamed (QText* -> CText*, QRichText* -> CRichText*) and a few changes,
 * marked VENDOR CHANGE in crichtext.cpp. The declarations below keep Qt's
 * order and form: gcc 4.1's operand order and inlining depend on them.
 * Member names carry the vendor byte offset (m_x48 is at +48). */
#ifndef CRICHTEXT_H
#define CRICHTEXT_H

#include "qstylesheet.h"
#include "qstring.h"
#include "qpixmap.h"
#include "qmap.h"
#include "qapplication.h"
#include "qmime.h"
#include "qdict.h"
#include "qcolor.h"
#include "qfont.h"
#include "qlist.h"
#include "qlayout.h"

class CTextCustomItem;
class CTextFormatCollection;
class CRichText;
class CTextView;
class CTextFlow;
class CTextTable;

class CQtTriple
{
public:
    CQtTriple() : m_a(-1), m_b(-1), m_c(-1) {}
    CQtTriple(int a_, int b_, int c_):m_a(a_),m_b(b_),m_c(c_){};
    bool isNull() const { return m_a == -1 && m_b == -1 && m_c == -1; }
    int m_a,m_b,m_c;
};
bool operator==( const CQtTriple &t1, const CQtTriple &t2 );
bool operator!=( const CQtTriple &t1, const CQtTriple &t2 );
bool operator<( const CQtTriple &t1, const CQtTriple &t2 );
bool operator>( const CQtTriple &t1, const CQtTriple &t2 );
bool operator>=( const CQtTriple &t1, const CQtTriple &t2 );

class CTextCharFormat : public QShared
{
    friend class CTextFormatCollection;

public:
    CTextCharFormat();
    CTextCharFormat( const CTextCharFormat &format );
    CTextCharFormat( const QFont &f, const QColor &c );
    CTextCharFormat &operator=( const CTextCharFormat &fmt );
    bool operator==( const CTextCharFormat &format );
    virtual ~CTextCharFormat();

    CTextCharFormat makeTextFormat( const QStyleSheetItem *style, const QMap<QString,QString>& attr,
				     CTextCustomItem* item = 0) const;

    QColor color() const;
    QFont font() const;
    QString anchorHref() const;
    QString anchorName() const;
    bool useLinkColor() const { return linkColor; }

    bool isAnchor() const;

    CTextCharFormat formatWithoutCustom();

    CTextCustomItem *customItem() const;

public:
    QFont m_font8;
    QColor m_color12;
    QString m_key20;
    int m_field24;
    int m_pointSize28;
    QString m_str32;
    QString m_str36;
    void createKey();
    CTextFormatCollection* m_backptr40;
    CTextCustomItem* m_item44;
    uint linkColor : 1;
};

class CTextFormatCollection
{
    friend class CTextCharFormat;

public:
    CTextFormatCollection();

    CTextCharFormat*  registerFormat( const CTextCharFormat &format );
    void unregisterFormat( const CTextCharFormat &format  );

public:
    QDict<CTextCharFormat > m_dict;
    CTextCharFormat* m_current28;
};

class CTextOptions {
public:
    CTextOptions( const QBrush* p = 0, QColor lc = Qt::blue, bool lu = TRUE )
	:paper( p ), linkColor( lc ), linkUnderline( lu ), offsetx( 0 ), offsety( 0 )
    {
    };
    const QBrush* paper;
    QColor linkColor;
    bool linkUnderline;
    int offsetx;
    int offsety;
    void erase( QPainter* p, const QRect& r ) const;
    bool inSelection( const CQtTriple& ) const;
    CQtTriple selstart;
    CQtTriple selend;
};

class CTextCustomItem : public QShared
{
public:
    CTextCustomItem()
	: m_x8(0), m_y12(0), m_w16(-1), m_h20(0)
    {}
    virtual ~CTextCustomItem() {}
    virtual void draw(QPainter* p, int x, int y,
		      int ox, int oy, int cx, int cy, int cw, int ch,
		      QRegion& backgroundRegion, const QColorGroup& cg,
		      const CTextOptions& to ) = 0;

    virtual void realize( QPainter* ) { m_w16 = 0; }

    enum Placement { PlaceInline = 0, PlaceLeft, PlaceRight };
    virtual Placement placement() const { return PlaceInline; }
    bool placeInline() { return placement() == PlaceInline; }

    virtual bool breakLine() const { return ownLine(); }
    enum Clear { ClearNone, ClearLeft, ClearRight, ClearBoth }; //  move to QStyleSheetItem?
    virtual Clear clearBehind() const { return ClearNone; }

    virtual bool noErase() const { return FALSE; };
    virtual bool expandsHorizontally() const { return FALSE; }
    virtual bool ownLine() const { return expandsHorizontally(); };
    virtual void resize( QPainter*, int nwidth ){ m_w16 = nwidth; };

    virtual bool isTable() const { return FALSE; }

    int m_x8; // used for floating items
    int m_y12; // used for floating items
    int m_w16;
    int m_h20;
};

class CTextHorizontalLine : public CTextCustomItem
{
public:
    CTextHorizontalLine();
    ~CTextHorizontalLine();
    void realize( QPainter* );
    void draw(QPainter* p, int x, int y,
	      int ox, int oy, int cx, int cy, int cw, int ch,
	      QRegion& backgroundRegion, const QColorGroup& cg, const CTextOptions& to );

    bool expandsHorizontally() const { return TRUE; }
public:
};

class CTextLineBreak : public CTextCustomItem
{
public:
    CTextLineBreak(const QMap<QString, QString> &attr );
    ~CTextLineBreak();

    bool breakLine() const { return TRUE; }
    Clear clearBehind() const { return m_clear24; }

    void draw(QPainter* , int , int ,
	      int, int, int, int, int, int,
	      QRegion& , const QColorGroup& , const CTextOptions&  ){}
public:
    Clear m_clear24;
};

class CTextRichString
{
    friend class CRichTextFormatter;
    struct Item {
	Item()
	: width(-1),newline(0),format(0)
	{
	};
	~Item() {
	};
	int base;
	signed int width : 30;
	uint newline : 1;
	CTextCharFormat* format;
	QString c;
    };
    Item* m_array0;
    int m_cap4;
    int m_len8;

public:
    CTextRichString( CTextFormatCollection* fmt );
    CTextRichString( const CTextRichString &other );
    CTextRichString& operator=( const CTextRichString &other );
    ~CTextRichString();

    int length() const;
    bool isEmpty() const;
    void remove( int index, int len );
    void insert( int index, const QString& c, const CTextCharFormat& fmt );
    void append( const QString& c,const  CTextCharFormat& fmt );
    void clear();

    QString charAt( int index ) const;
    QString& getCharAt( int index );
    CTextCharFormat *formatAt( int index ) const;
    bool haveSameFormat( int index1, int index2 ) const;

    bool isCustomItem( int index ) const;
    CTextCustomItem* customItemAt( int index ) const;

    CTextFormatCollection* m_coll; // make private

public:
    void setLength( int l );
};

class CTextParagraph
{
public:
    CTextParagraph( CTextParagraph* p, CTextFormatCollection* formatCol, const CTextCharFormat& fmt,
	   const QStyleSheetItem *stl, const QMap<QString, QString> &attr );

    CTextParagraph( CTextParagraph* p, CTextFormatCollection* formatCol, const CTextCharFormat& fmt,
	   const QStyleSheetItem *stl );

    ~CTextParagraph();

    CTextParagraph* m_parent0;
    CTextFormatCollection* m_dict4;
    CTextCharFormat m_fmt8;
    CTextRichString m_rich60;
    const QStyleSheetItem* m_item76;
    QMap<QString, QString> m_attr80;
    CTextParagraph* m_firstChild84;
    CTextParagraph* m_prevSibling88;
    CTextParagraph* m_nextSibling92;

    CTextParagraph* nextInDocument() const;
    CTextParagraph* prevInDocument() const;

    CTextParagraph* lastChild() const;

    inline QMap<QString, QString> attributes()  const
    {
	return m_attr80;
    }

    int m_origin96;
    int m_height100;
    bool m_flag104;
    bool m_flag105;
    int m_id108;

    CTextCustomItem::Clear m_clear112;

    CTextFlow* flow() const;

    inline int margin(QStyleSheetItem::Margin m) const
    {
	if (m_item76->margin(m) != QStyleSheetItem::Undefined)
	    return m_item76->margin(m);
	return 0;
    }

    inline int topMargin() const
    {
	int m = margin( QStyleSheetItem::MarginTop );
	if ( !m_prevSibling88 && m_parent0 )
	    m += m_parent0->topMargin();
	return m;
    }

    inline int bottomMargin() const
    {
	int m = margin( QStyleSheetItem::MarginBottom );
	if ( !m_nextSibling92 && m_parent0 )
	    m += m_parent0->bottomMargin();
	return m;
    }

    int labelMargin() const;

    inline int totalMargin(QStyleSheetItem::Margin m) const
    {
	int tm = m_parent0? m_parent0->totalMargin( m ) : 0;
	if (m_item76->margin(m) != QStyleSheetItem::Undefined)
	    tm += m_item76->margin(m);
	return tm;
    }

    inline int totalLabelMargin() const
    {
	int tlm = m_parent0? m_parent0->totalLabelMargin() : 0;
	tlm += labelMargin();
	return tlm;
    }

    int numberOfSubParagraph( CTextParagraph* subparagraph, bool onlyListItems);
    QStyleSheetItem::ListStyle listStyle();
    inline int alignment() const
    {
	if ( m_align116 != QStyleSheetItem::Undefined )
	    return m_align116;
	if ( m_item76->alignment() != QStyleSheetItem::Undefined )
	    return m_item76->alignment();
	return m_parent0?m_parent0->alignment():QStyleSheetItem::AlignLeft;
    }

    void invalidateLayout();

public:
    void init();
    int m_align116;

public:
    CTextFlow* m_flow120;
};

class CTextImage : public CTextCustomItem
{
public:
    CTextImage(const QMap<QString, QString> &attr, const QString& context,
		       const QMimeSourceFactory &factory);
    ~CTextImage();

    Placement placement() const { return m_placement44; }
    void realize( QPainter* );

    void draw(QPainter* p, int x, int y,
	      int ox, int oy, int cx, int cy, int cw, int ch,
	      QRegion& backgroundRegion, const QColorGroup& cg, const CTextOptions& to );

public:
    QRegion* m_reg24;
    QPixmap m_pixmap28;
    Placement m_placement44;
    int m_w48;
    QString m_src52;
};

class CRichTextFormatter
{
public:
    CRichTextFormatter(CRichText& document );
    ~CRichTextFormatter();

    CTextParagraph* m_rt0;
    CTextFlow* m_flow4;
    void update( QPainter* p = 0);
    int m_x8;
    int m_x12;
    int m_x16;
    int m_x20;
    int m_ascent24;
    int m_descent28;
    int m_x32;
    int m_x36;
    bool atEnd() const;
    bool pastEnd() const;
    bool atEndOfLine() const;
    bool pastEndOfLine() const;
    void gotoParagraph( QPainter* p, CTextParagraph* b );

    void initParagraph( QPainter* p, CTextParagraph* b );
    bool updateLayout( QPainter* p = 0, int ymax = -1 );

    void makeLineLayout( QPainter* p = 0 );
    bool gotoNextLine( QPainter* p = 0 );
    void gotoLineStart( QPainter* p = 0 );
    void drawLine( QPainter* p, int ox, int oy,
		   int cx, int cy, int cw, int ch,
		   QRegion& backgroundRegion,
		   const QColorGroup& cg, const CTextOptions& to );
    void drawLabel( QPainter* p, CTextParagraph* par, int x, int y, int w, int h, int ox, int oy,
		   QRegion& backgroundRegion,
		   const QColorGroup& cg, const CTextOptions& to );
    void gotoNextItem( QPainter* p = 0 );

    void updateCharFormat( QPainter* p = 0 );

    int y() const { return m_yQuery84; }
    int x() const { return m_x20 + m_x36; }
    CTextCharFormat* format() const;
    int m_x40;
    int m_x44;
    int m_x48;
    int m_x52;
    int m_x56;
    int m_leftMargin60;
    int m_rightMargin64;

    int m_leftBase68;
    int m_rightBase72;
    int m_leftIndent76;

    CQtTriple position() const;
    QRect lineGeometry() const;
    void right( QPainter* p = 0 );
    void left( QPainter* p = 0 );
    bool goTo( QPainter* p, int xpos, int ypos );

    bool rightOneItem( QPainter* p = 0 );
    bool lazyRightOneItem();
    CRichText* m_rt80;

public:
    int m_yQuery84;
    CTextCharFormat* m_format88;
    int m_align92;
    double m_scale96, m_x104;
    int adjustHorizontalMargins( CTextCustomItem::Clear );
};

class CTextTableCell : public QLayoutItem
{
public:
    CTextTableCell(CTextTable* table,
      int row, int column,
      const QMap<QString, QString> &attr,
      const QStyleSheetItem* style,
      const CTextCharFormat& fmt, const QString& context,
      const QMimeSourceFactory &factory, const QStyleSheet *sheet, const QString& doc, int& pos );
    ~CTextTableCell();
    QSize sizeHint() const ;
    QSize minimumSize() const ;
    QSize maximumSize() const ;
    QSizePolicy::ExpandData expanding() const;
    bool isEmpty() const;
    void setGeometry( const QRect& ) ;
    QRect geometry() const;

    bool hasHeightForWidth() const;
    int heightForWidth( int ) const;

    void realize();

    int row() const { return m_row36; }
    int column() const { return m_col40; }
    int rowspan() const { return m_rowSpan44; }
    int colspan() const { return m_colSpan48; }
    int stretch() const { return m_pct52; }

    CRichText* richText()  const { return m_rich28; }
    CTextTable* table() const { return m_table24; }

    void draw( int x, int y,
	       int ox, int oy, int cx, int cy, int cw, int ch,
	       QRegion& backgroundRegion, const QColorGroup& cg, const CTextOptions& to );

public:
    QPainter* painter() const;
    QRect m_rect8;
    CTextTable* m_table24;
    CRichText* m_rich28;
    QBrush* m_brush32;
    int m_row36;
    int m_col40;
    int m_rowSpan44;
    int m_colSpan48;
    int m_pct52;
    int m_w56;
    int m_w60;
    bool m_flag64;
};

class CRichTextIterator
{
public:
    CRichTextIterator( CRichText& );

    CQtTriple position() const;
    QString text() const;
    QRect lineGeometry() const;
    CTextCharFormat* format() const;
    CTextParagraph* outmostParagraph() const { return m_fc8.m_rt0; }

    bool goTo( const QPoint& pos );
    void goTo( const CQtTriple& position );
    bool right( bool doFormat = TRUE );

public:
    struct Item {
	Item( const CRichTextFormatter& cur, QList<CTextTableCell> &cells )
	    : fc( cur ), it( cells )
    {}
	CRichTextFormatter fc;
	QListIterator<CTextTableCell> it;
    };
    CRichText& m_doc0;
    CRichTextFormatter m_fc8;
    QList<Item> m_stack120;
    bool m_dirty152;
    void update();
};

bool operator>( const CRichTextIterator &i1, const CRichTextIterator &i2 );

class CTextFlow
{
public:
    CTextFlow();
    ~CTextFlow();

    void initialize( int w );

    int adjustLMargin( int yp, int margin, int space );
    int adjustRMargin( int yp, int margin, int space );

    void registerFloatingItem( CTextCustomItem* item, bool right = FALSE );
    void drawFloatingItems(QPainter* p,
			   int ox, int oy, int cx, int cy, int cw, int ch,
			   QRegion& backgroundRegion, const QColorGroup& cg, const CTextOptions& to );
    void adjustFlow( int  &yp, int w, int h, bool pages = TRUE );

    int m_width0;
    int m_x4;
    int m_x8;

    int m_x12;

public:
    QList<CTextCustomItem> m_items16;
    QList<CTextCustomItem> m_items48;

};

class CRichText : public CTextParagraph
{
public:
    CRichText( const QString &doc, const QFont& fnt,
	       const QString& context = QString::null, int margin = 8,
	       const QMimeSourceFactory* factory = 0,
	       const QStyleSheet* sheet = 0 );
    CRichText( const QMap<QString, QString> &attr, const QString &doc, int& pos,
	       const QStyleSheetItem* style, const CTextCharFormat& fmt,
	       const QString& context = QString::null,
	       int margin = 8, const QMimeSourceFactory* factory = 0, const QStyleSheet* sheet = 0 );
    ~CRichText();

    bool isValid() const;

    QString context() const;
    void dump();

    void draw(QPainter* p, int x, int y,
	      int ox, int oy, int cx, int cy, int cw, int ch,
	      QRegion& backgroundRegion, const QColorGroup& cg, const CTextOptions& to );

    void doLayout( QPainter* p, int nwidth );
    QString anchorAt( const QPoint& pos ) const;

    void append( const QString& txt, const QMimeSourceFactory* factory = 0, const QStyleSheet* sheet = 0 );

    CTextParagraph* getParBefore( int y ) const;

public:
    void init( const QString& doc, int& pos );

    bool parse (CTextParagraph* current, const QStyleSheetItem* cursty, CTextParagraph* dummy,
		CTextCharFormat fmt, const QString& doc, int& pos,
		QStyleSheetItem::WhiteSpaceMode = QStyleSheetItem::WhiteSpaceNormal );

    bool eatSpace(const QString& doc, int& pos, bool includeNbsp = FALSE );
    bool eat(const QString& doc, int& pos, QChar c);
    bool lookAhead(const QString& doc, int& pos, QChar c);
    QString parseOpenTag(const QString& doc, int& pos, QMap<QString, QString> &attr, bool& emptyTag);
    QString parseCloseTag( const QString& doc, int& pos );
    bool eatCloseTag(const QString& doc, int& pos, const QString& open);
    QChar parseHTMLSpecialChar(const QString& doc, int& pos);
    QString parseWord(const QString& doc, int& pos, bool insideTag = FALSE, bool lower = FALSE);
    QString parsePlainText(const QString& doc, int& pos, QStyleSheetItem::WhiteSpaceMode wsm, bool justOneWord);
    bool hasPrefix(const QString& doc, int pos, QChar c);
    bool hasPrefix(const QString& doc, int pos, const QString& s);
    bool m_flag124;
    QString m_context128;
    QStyleSheetItem* m_item132;
    const QStyleSheet* m_ss136;
    const QMimeSourceFactory* m_factory140;
    static bool space_;
    const QStyleSheetItem* m_rootItem144;

    CTextCustomItem* parseTable( const QMap<QString, QString> &attr, const CTextCharFormat &fmt, const QString &doc, int& pos );

    bool m_flag148;
    CTextParagraph* m_exit152;
};

inline QColor CTextCharFormat::color() const
{
    return m_color12;
}

inline QFont CTextCharFormat::font() const
{
    return m_font8;
}

inline QString CTextCharFormat::anchorHref() const
{
    return m_str32;
}

inline QString CTextCharFormat::anchorName() const
{
    return m_str36;
}

inline CTextCustomItem * CTextCharFormat::customItem() const
{
    return m_item44;
}

inline bool CTextCharFormat::isAnchor() const
{
    return !m_str32.isEmpty()  || !m_str32.isEmpty();
}

inline int CTextRichString::length() const
{
    return m_len8;
}

inline void CTextRichString::append( const QString& c,const  CTextCharFormat& fmt )
{
	insert( length(), c, fmt);
}

inline bool CTextRichString::isEmpty() const
{
    return m_len8 == 0;
}

inline QString CTextRichString::charAt( int index ) const
{
    return m_array0[index].c;
}

inline CTextCharFormat *CTextRichString::formatAt( int index ) const
{
    return m_array0[index].format;
}

inline CTextCustomItem* CTextRichString::customItemAt( int index ) const
{
    return m_array0[index].format->customItem();
}

inline bool CTextRichString::isCustomItem( int index ) const
{
    return customItemAt( index ) != 0;
}

inline bool CTextRichString::haveSameFormat( int index1, int index2 ) const
{
    return m_array0[index1].format == m_array0[index2].format;
}

inline CTextCharFormat* CRichTextFormatter::format() const
{
    return m_rt0->m_rich60.formatAt( m_x16 );
}


/* the 32-bit layout */
#ifdef CR_LAYOUT_CHECK
#include <stddef.h>

typedef char crQFontSzChk[(sizeof(void *) != 4 || (sizeof(QFont) == 4)) ? 1 : -1];
typedef char crQColorSzChk[(sizeof(void *) != 4 || (sizeof(QColor) == 8)) ? 1 : -1];
typedef char crQStringSzChk[(sizeof(void *) != 4 || (sizeof(QString) == 4)) ? 1 : -1];
typedef char crCTextCharFormatSzChk[(sizeof(void *) != 4 || (sizeof(CTextCharFormat) == 52)) ? 1 : -1];
typedef char crOffKeyChk[(sizeof(void *) != 4 || (offsetof(CTextCharFormat, m_key20) == 20)) ? 1 : -1];
typedef char crOffBackChk[(sizeof(void *) != 4 || (offsetof(CTextCharFormat, m_backptr40) == 40)) ? 1 : -1];

typedef char crCTFCSizeChk[(sizeof(void *) != 4 || (sizeof(CTextFormatCollection) == 32)) ? 1 : -1];
typedef char crCTFCOff28Chk[(sizeof(void *) != 4 || (offsetof(CTextFormatCollection, m_current28) == 28)) ? 1 : -1];

typedef char crCTCIOff4Chk[(sizeof(void *) != 4 || (offsetof(CTextCustomItem, count) == 4)) ? 1 : -1];
typedef char crCTCIOff8Chk[(sizeof(void *) != 4 || (offsetof(CTextCustomItem, m_x8) == 8)) ? 1 : -1];
typedef char crCTCIOff12Chk[(sizeof(void *) != 4 || (offsetof(CTextCustomItem, m_y12) == 12)) ? 1 : -1];
typedef char crCTCIOff16Chk[(sizeof(void *) != 4 || (offsetof(CTextCustomItem, m_w16) == 16)) ? 1 : -1];
typedef char crCTCIOff20Chk[(sizeof(void *) != 4 || (offsetof(CTextCustomItem, m_h20) == 20)) ? 1 : -1];

typedef char crImgSizeChk[(sizeof(void *) != 4 || (sizeof(CTextImage) == 56)) ? 1 : -1];
typedef char crImgPixmapSizeChk[(sizeof(void *) != 4 || (sizeof(QPixmap) == 16)) ? 1 : -1];
typedef char crImgEntryChk[(sizeof(void *) != 4 || (offsetof(CTextImage, m_reg24) == 24)) ? 1 : -1];
typedef char crImgPixmapChk[(sizeof(void *) != 4 || (offsetof(CTextImage, m_pixmap28) == 28)) ? 1 : -1];
typedef char crImgPlaceChk[(sizeof(void *) != 4 || (offsetof(CTextImage, m_placement44) == 44)) ? 1 : -1];
typedef char crImgW48Chk[(sizeof(void *) != 4 || (offsetof(CTextImage, m_w48) == 48)) ? 1 : -1];
typedef char crImgSrcChk[(sizeof(void *) != 4 || (offsetof(CTextImage, m_src52) == 52)) ? 1 : -1];

typedef char crLayItemSizeChk[(sizeof(void *) != 4 || (sizeof(QLayoutItem) == 8)) ? 1 : -1];
typedef char crCellSizeChk[(sizeof(void *) != 4 || (sizeof(CTextTableCell) == 68)) ? 1 : -1];
typedef char crCellRectChk[(sizeof(void *) != 4 || (offsetof(CTextTableCell, m_rect8) == 8)) ? 1 : -1];
typedef char crCellTableChk[(sizeof(void *) != 4 || (offsetof(CTextTableCell, m_table24) == 24)) ? 1 : -1];
typedef char crOffParaFmtChk[(sizeof(void *) != 4 || (offsetof(CTextParagraph, m_fmt8) == 8)) ? 1 : -1];
typedef char crParaSizeChk[(sizeof(void *) != 4 || (sizeof(CTextParagraph) == 124)) ? 1 : -1];
typedef char crRtSizeChk[(sizeof(void *) != 4 || (sizeof(CRichText) == 156)) ? 1 : -1];
typedef char crRtCtxChk[(sizeof(void *) != 4 || (offsetof(CRichText, m_context128) == 128)) ? 1 : -1];
typedef char crRtExitChk[(sizeof(void *) != 4 || (offsetof(CRichText, m_exit152) == 152)) ? 1 : -1];
typedef char crCellRichChk[(sizeof(void *) != 4 || (offsetof(CTextTableCell, m_rich28) == 28)) ? 1 : -1];
typedef char crCellBrushChk[(sizeof(void *) != 4 || (offsetof(CTextTableCell, m_brush32) == 32)) ? 1 : -1];
typedef char crCellRowChk[(sizeof(void *) != 4 || (offsetof(CTextTableCell, m_row36) == 36)) ? 1 : -1];
typedef char crCellColChk[(sizeof(void *) != 4 || (offsetof(CTextTableCell, m_col40) == 40)) ? 1 : -1];
typedef char crCellRSChk[(sizeof(void *) != 4 || (offsetof(CTextTableCell, m_rowSpan44) == 44)) ? 1 : -1];
typedef char crCellCSChk[(sizeof(void *) != 4 || (offsetof(CTextTableCell, m_colSpan48) == 48)) ? 1 : -1];
typedef char crCellPctChk[(sizeof(void *) != 4 || (offsetof(CTextTableCell, m_pct52) == 52)) ? 1 : -1];
typedef char crCellW56Chk[(sizeof(void *) != 4 || (offsetof(CTextTableCell, m_w56) == 56)) ? 1 : -1];
typedef char crCellW60Chk[(sizeof(void *) != 4 || (offsetof(CTextTableCell, m_w60) == 60)) ? 1 : -1];
typedef char crCellFlagChk[(sizeof(void *) != 4 || (offsetof(CTextTableCell, m_flag64) == 64)) ? 1 : -1];

typedef char crLBSizeChk[(sizeof(void *) != 4 || (sizeof(CTextLineBreak) == 28)) ? 1 : -1];
typedef char crLBClearChk[(sizeof(void *) != 4 || (offsetof(CTextLineBreak, m_clear24) == 24)) ? 1 : -1];
typedef char crHLSizeChk[(sizeof(void *) != 4 || (sizeof(CTextHorizontalLine) == 24)) ? 1 : -1];

typedef char crFmtSizeChk[(sizeof(void *) != 4 || (sizeof(CRichTextFormatter) == 112)) ? 1 : -1];
typedef char crFmtFlowChk[(sizeof(void *) != 4 || (offsetof(CRichTextFormatter, m_flow4) == 4)) ? 1 : -1];
typedef char crFmtL60Chk[(sizeof(void *) != 4 || (offsetof(CRichTextFormatter, m_leftMargin60) == 60)) ? 1 : -1];
typedef char crFmtR64Chk[(sizeof(void *) != 4 || (offsetof(CRichTextFormatter, m_rightMargin64) == 64)) ? 1 : -1];
typedef char crFmtL68Chk[(sizeof(void *) != 4 || (offsetof(CRichTextFormatter, m_leftBase68) == 68)) ? 1 : -1];
typedef char crFmtR72Chk[(sizeof(void *) != 4 || (offsetof(CRichTextFormatter, m_rightBase72) == 72)) ? 1 : -1];
typedef char crFmtI76Chk[(sizeof(void *) != 4 || (offsetof(CRichTextFormatter, m_leftIndent76) == 76)) ? 1 : -1];
typedef char crFmtY84Chk[(sizeof(void *) != 4 || (offsetof(CRichTextFormatter, m_yQuery84) == 84)) ? 1 : -1];
typedef char crFmtX20Chk[(sizeof(void *) != 4 || (offsetof(CRichTextFormatter, m_x20) == 20)) ? 1 : -1];
typedef char crFmtX40Chk[(sizeof(void *) != 4 || (offsetof(CRichTextFormatter, m_x40) == 40)) ? 1 : -1];
typedef char crFmtX44Chk[(sizeof(void *) != 4 || (offsetof(CRichTextFormatter, m_x44) == 44)) ? 1 : -1];
typedef char crFmtX48Chk[(sizeof(void *) != 4 || (offsetof(CRichTextFormatter, m_x48) == 48)) ? 1 : -1];
typedef char crFmtX8Chk[(sizeof(void *) != 4 || (offsetof(CRichTextFormatter, m_x8) == 8)) ? 1 : -1];
typedef char crFmtX32Chk[(sizeof(void *) != 4 || (offsetof(CRichTextFormatter, m_x32) == 32)) ? 1 : -1];
typedef char crFmtAscChk[(sizeof(void *) != 4 || (offsetof(CRichTextFormatter, m_ascent24) == 24)) ? 1 : -1];
typedef char crFmtDesChk[(sizeof(void *) != 4 || (offsetof(CRichTextFormatter, m_descent28) == 28)) ? 1 : -1];
typedef char crFmtF88Chk[(sizeof(void *) != 4 || (offsetof(CRichTextFormatter, m_format88) == 88)) ? 1 : -1];
typedef char crFmtAlign92Chk[(sizeof(void *) != 4 || (offsetof(CRichTextFormatter, m_align92) == 92)) ? 1 : -1];
typedef char crFmtX36Chk[(sizeof(void *) != 4 || (offsetof(CRichTextFormatter, m_x36) == 36)) ? 1 : -1];
typedef char crFmtX56Chk[(sizeof(void *) != 4 || (offsetof(CRichTextFormatter, m_x56) == 56)) ? 1 : -1];
typedef char crTripleSizeChk[(sizeof(void *) != 4 || (sizeof(CQtTriple) == 12)) ? 1 : -1];
typedef char crFmtS96Chk[(sizeof(void *) != 4 || (offsetof(CRichTextFormatter, m_scale96) == 96)) ? 1 : -1];
typedef char crFmtX104Chk[(sizeof(void *) != 4 || (offsetof(CRichTextFormatter, m_x104) == 104)) ? 1 : -1];

typedef char crIterStackChk[(sizeof(void *) != 4 || (offsetof(CRichTextIterator, m_stack120) == 120)) ? 1 : -1];
typedef char crIterDirtyChk[(sizeof(void *) != 4 || (offsetof(CRichTextIterator, m_dirty152) == 152)) ? 1 : -1];
#endif

#endif
