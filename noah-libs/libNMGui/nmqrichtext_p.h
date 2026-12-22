/****************************************************************************
** $Id: qt/src/kernel/qrichtext_p.h   2.3.10   edited 2005-01-24 $
**
** Definition of internal rich text classes
**
** Created : 990124
**
** Copyright (C) 1999-2000 Trolltech AS.  All rights reserved.
**
** This file is part of the kernel module of the Qt GUI Toolkit.
**
** This file may be distributed under the terms of the Q Public License
** as defined by Trolltech AS of Norway and appearing in the file
** LICENSE.QPL included in the packaging of this file.
**
** This file may be distributed and/or modified under the terms of the
** GNU General Public License version 2 as published by the Free Software
** Foundation and appearing in the file LICENSE.GPL included in the
** packaging of this file.
**
** Licensees holding valid Qt Enterprise Edition or Qt Professional Edition
** licenses may use this file in accordance with the Qt Commercial License
** Agreement provided with the Software.
**
** This file is provided AS IS with NO WARRANTY OF ANY KIND, INCLUDING THE
** WARRANTY OF DESIGN, MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE.
**
** See http://www.trolltech.com/pricing.html or email sales@trolltech.com for
**   information about Qt Commercial License Agreements.
** See http://www.trolltech.com/qpl/ for QPL licensing information.
** See http://www.trolltech.com/gpl/ for GPL licensing information.
**
** Contact info@trolltech.com if any conditions of this licensing are
** not clear to you.
**
**********************************************************************/

/*
 * libNMGui (NP1501): the vendor's copy of Qt 2.3's qrichtext_p.h, renamed as
 * in nmqrichtext.cpp. The vendor's changes are marked "Vendor".
 */

#ifndef NMQRICHTEXT_P_H
#define NMQRICHTEXT_P_H


//
//  W A R N I N G
//  -------------
//
// This file is not part of the Qt API.  It exists for the convenience
// of qrichtext.cpp.  This header file may change from version to version
// without notice, or even be removed.
//
// We mean it.
//
//

#ifndef QT_H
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
#endif // QT_H

#ifndef QT_NO_RICHTEXT

class QTextCustomItem;
class NMQTextFormatCollection;
class NMQRichText;
class NMQTextView;
class NMQTextFlow;
class NMQTextTable;


class NMQtTriple
{
public:
    NMQtTriple() : a(-1), b(-1), c(-1) {}
    NMQtTriple(int a_, int b_, int c_):a(a_),b(b_),c(c_){};
    bool isNull() const { return a == -1 && b == -1 && c == -1; }
    int a,b,c;
};
bool operator==( const NMQtTriple &t1, const NMQtTriple &t2 );
bool operator!=( const NMQtTriple &t1, const NMQtTriple &t2 );
bool operator<( const NMQtTriple &t1, const NMQtTriple &t2 );
bool operator>( const NMQtTriple &t1, const NMQtTriple &t2 );
bool operator>=( const NMQtTriple &t1, const NMQtTriple &t2 );


class NMQTextCharFormat : public QShared
{
    friend class NMQTextFormatCollection;

public:
    NMQTextCharFormat();
    NMQTextCharFormat( const NMQTextCharFormat &format );
    NMQTextCharFormat( const QFont &f, const QColor &c );
    NMQTextCharFormat &operator=( const NMQTextCharFormat &fmt );
    bool operator==( const NMQTextCharFormat &format );
    virtual ~NMQTextCharFormat();

    NMQTextCharFormat makeTextFormat( const QStyleSheetItem *style, const QMap<QString,QString>& attr,
				     QTextCustomItem* item = 0) const;

    QColor color() const;
    QFont font() const;
    QString anchorHref() const;
    QString anchorName() const;
    bool useLinkColor() const { return linkColor; }
    
    bool isAnchor() const;

    NMQTextCharFormat formatWithoutCustom();

    QTextCustomItem *customItem() const;

private:
    QFont font_;
    QColor color_;
    QString key;
    int logicalFontSize;
    int stdPointSize;
    QString anchor_href;
    QString anchor_name;
    void createKey();
    NMQTextFormatCollection* parent;
    QTextCustomItem* custom;
    uint linkColor : 1;
};


class NMQTextFormatCollection
{
    friend class NMQTextCharFormat;

public:
    NMQTextFormatCollection();

    NMQTextCharFormat*  registerFormat( const NMQTextCharFormat &format );
    void unregisterFormat( const NMQTextCharFormat &format  );

protected:
    QDict<NMQTextCharFormat > cKey;
    NMQTextCharFormat* lastRegisterFormat;
};


class NMQTextOptions {
public:
    NMQTextOptions( const QBrush* p = 0, QColor lc = Qt::blue, bool lu = TRUE )
	:paper( p ), linkColor( lc ), linkUnderline( lu ), offsetx( 0 ), offsety( 0 ),
	 itemSelected( FALSE )
    {
    };
    const QBrush* paper;
    QColor linkColor;
    bool linkUnderline;
    int offsetx;
    int offsety;
    void erase( QPainter* p, const QRect& r ) const;
    bool inSelection( const NMQtTriple& ) const;
    NMQtTriple selstart;
    NMQtTriple selend;
    /* Vendor: TRUE while drawLine draws a custom item (an image) that lies in
       the selection; NMQTextImage::draw then highlights the image. */
    bool itemSelected;
};


class QTextCustomItem : public QShared
{
public:
    QTextCustomItem()
	: xpos(0), ypos(0), width(-1), height(0)
    {}
    virtual ~QTextCustomItem() {}
    virtual void draw(QPainter* p, int x, int y,
		      int ox, int oy, int cx, int cy, int cw, int ch,
		      QRegion& backgroundRegion, const QColorGroup& cg,
		      const NMQTextOptions& to ) = 0;

    virtual void realize( QPainter* ) { width = 0; }

    enum Placement { PlaceInline = 0, PlaceLeft, PlaceRight };
    virtual Placement placement() const { return PlaceInline; }
    bool placeInline() { return placement() == PlaceInline; }

    virtual bool breakLine() const { return ownLine(); }
    enum Clear { ClearNone, ClearLeft, ClearRight, ClearBoth }; //  move to QStyleSheetItem?
    virtual Clear clearBehind() const { return ClearNone; }

    virtual bool noErase() const { return FALSE; };
    virtual bool expandsHorizontally() const { return FALSE; }
    virtual bool ownLine() const { return expandsHorizontally(); };
    virtual void resize( QPainter*, int nwidth ){ width = nwidth; };

    virtual bool isTable() const { return FALSE; }

    int xpos; // used for floating items
    int ypos; // used for floating items
    int width;
    int height;
};


class NMQTextHorizontalLine : public QTextCustomItem
{
public:
    NMQTextHorizontalLine();
    ~NMQTextHorizontalLine();
    void realize( QPainter* );
    void draw(QPainter* p, int x, int y,
	      int ox, int oy, int cx, int cy, int cw, int ch,
	      QRegion& backgroundRegion, const QColorGroup& cg, const NMQTextOptions& to );

    bool expandsHorizontally() const { return TRUE; }
private:
};

class NMQTextLineBreak : public QTextCustomItem
{
public:
    NMQTextLineBreak(const QMap<QString, QString> &attr );
    ~NMQTextLineBreak();

    bool breakLine() const { return TRUE; }
    Clear clearBehind() const { return clr; }

    void draw(QPainter* , int , int ,
	      int, int, int, int, int, int,
	      QRegion& , const QColorGroup& , const NMQTextOptions&  ){}
private:
    Clear clr;
};


class NMQTextRichString
{
    friend class NMQRichTextFormatter;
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
	NMQTextCharFormat* format;
	QString c;
    };
    Item* items;
    int store;
    int len;

public:
    NMQTextRichString( NMQTextFormatCollection* fmt );
    NMQTextRichString( const NMQTextRichString &other );
    NMQTextRichString& operator=( const NMQTextRichString &other );
    ~NMQTextRichString();

    int length() const;
    bool isEmpty() const;
    void remove( int index, int len );
    void insert( int index, const QString& c, const NMQTextCharFormat& fmt );
    void append( const QString& c,const  NMQTextCharFormat& fmt );
    void clear();

    QString charAt( int index ) const;
    QString& getCharAt( int index );
    NMQTextCharFormat *formatAt( int index ) const;
    bool haveSameFormat( int index1, int index2 ) const;

    bool isCustomItem( int index ) const;
    QTextCustomItem* customItemAt( int index ) const;

    NMQTextFormatCollection* formats; // make private

private:
    void setLength( int l );
};


class NMQTextParagraph
{
public:
    NMQTextParagraph( NMQTextParagraph* p, NMQTextFormatCollection* formatCol, const NMQTextCharFormat& fmt,
	   const QStyleSheetItem *stl, const QMap<QString, QString> &attr );

    NMQTextParagraph( NMQTextParagraph* p, NMQTextFormatCollection* formatCol, const NMQTextCharFormat& fmt,
	   const QStyleSheetItem *stl );

    ~NMQTextParagraph();

    NMQTextParagraph* parent;
    NMQTextFormatCollection* formats;
    NMQTextCharFormat format;
    NMQTextRichString text;
    const QStyleSheetItem* style;
    QMap<QString, QString> attributes_;
    NMQTextParagraph* child;
    NMQTextParagraph* prev;
    NMQTextParagraph* next;

    NMQTextParagraph* nextInDocument() const;
    NMQTextParagraph* prevInDocument() const;

    NMQTextParagraph* lastChild() const;

    inline QMap<QString, QString> attributes()  const
    {
	return attributes_;
    }

    int ypos;
    int height;
    bool dirty;
    bool selected;
    int id;

    QTextCustomItem::Clear clear;

    NMQTextFlow* flow() const;

    inline int margin(QStyleSheetItem::Margin m) const
    {
	if (style->margin(m) != QStyleSheetItem::Undefined)
	    return style->margin(m);
	return 0;
    }

    inline int topMargin() const
    {
	int m = margin( QStyleSheetItem::MarginTop );
	if ( !prev && parent )
	    m += parent->topMargin();
	return m;
    }

    inline int bottomMargin() const
    {
	int m = margin( QStyleSheetItem::MarginBottom );
	if ( !next && parent )
	    m += parent->bottomMargin();
	return m;
    }

    int labelMargin() const;

    inline int totalMargin(QStyleSheetItem::Margin m) const
    {
	int tm = parent? parent->totalMargin( m ) : 0;
	if (style->margin(m) != QStyleSheetItem::Undefined)
	    tm += style->margin(m);
	return tm;
    }

    inline int totalLabelMargin() const
    {
	int tlm = parent? parent->totalLabelMargin() : 0;
	tlm += labelMargin();
	return tlm;
    }

    int numberOfSubParagraph( NMQTextParagraph* subparagraph, bool onlyListItems);
    QStyleSheetItem::ListStyle listStyle();
    inline int alignment() const
    {
	if ( align != QStyleSheetItem::Undefined )
	    return align;
	if ( style->alignment() != QStyleSheetItem::Undefined )
	    return style->alignment();
	return parent?parent->alignment():QStyleSheetItem::AlignLeft;
    }

    void invalidateLayout();

private:
    void init();
    int align;

protected:
    NMQTextFlow* flow_;
};


class NMQTextImage : public QTextCustomItem
{
public:
    NMQTextImage(const QMap<QString, QString> &attr, const QString& context,
		       const QMimeSourceFactory &factory);
    ~NMQTextImage();

    Placement placement() const { return place; }
    void realize( QPainter* );

    void draw(QPainter* p, int x, int y,
	      int ox, int oy, int cx, int cy, int cw, int ch,
	      QRegion& backgroundRegion, const QColorGroup& cg, const NMQTextOptions& to );

private:
    QRegion* reg;
    QPixmap pm;
    Placement place;
    int tmpwidth;
    QString imgId;
};


class NMQRichTextFormatter
{
public:
    NMQRichTextFormatter(NMQRichText& document );
    ~NMQRichTextFormatter();


    NMQTextParagraph* paragraph;
    NMQTextFlow* flow;
    void update( QPainter* p = 0);
//     void updateParagraph( QPainter* );
    int first;
    int last;
    int current;
    int currentx;
    int currentasc;
    int currentdesc;
    int currentoffset;
    int currentoffsetx;
    bool atEnd() const;
    bool pastEnd() const;
    bool atEndOfLine() const;
    bool pastEndOfLine() const;
    void gotoParagraph( QPainter* p, NMQTextParagraph* b );

    void initParagraph( QPainter* p, NMQTextParagraph* b );
    bool updateLayout( QPainter* p = 0, int ymax = -1 );


    void makeLineLayout( QPainter* p = 0 );
    bool gotoNextLine( QPainter* p = 0 );
    void gotoLineStart( QPainter* p = 0 );
    void drawLine( QPainter* p, int ox, int oy,
		   int cx, int cy, int cw, int ch,
		   QRegion& backgroundRegion,
		   const QColorGroup& cg, const NMQTextOptions& to );
    void drawLabel( QPainter* p, NMQTextParagraph* par, int x, int y, int w, int h, int ox, int oy,
		   QRegion& backgroundRegion,
		   const QColorGroup& cg, const NMQTextOptions& to );
    void gotoNextItem( QPainter* p = 0 );

    void updateCharFormat( QPainter* p = 0 );

    int y() const { return y_; }
    int x() const { return currentx + currentoffsetx; }
    NMQTextCharFormat* format() const;
    int width;
    int widthUsed;
    int height;
    int base;
    int fill;
    int lmargin;
    int rmargin;

    int static_lmargin;
    int static_rmargin;
    int static_labelmargin;

    NMQtTriple position() const;
    QRect lineGeometry() const;
    void right( QPainter* p = 0 );
    void left( QPainter* p = 0 );
    bool goTo( QPainter* p, int xpos, int ypos );

    bool rightOneItem( QPainter* p = 0 );
    bool lazyRightOneItem();
    NMQRichText* doc;

private:
    int y_;
    NMQTextCharFormat* formatinuse;
    int alignment;
    double xscale, yscale;
    int adjustHorizontalMargins( QTextCustomItem::Clear );
};


// moved from qrichtext.cpp for GCC 2.7.* compatibility
class NMQTextTableCell : public QLayoutItem
{
public:
    NMQTextTableCell(NMQTextTable* table,
      int row, int column,
      const QMap<QString, QString> &attr,
      const QStyleSheetItem* style,
      const NMQTextCharFormat& fmt, const QString& context,
      const QMimeSourceFactory &factory, const QStyleSheet *sheet, const QString& doc, int& pos );
    ~NMQTextTableCell();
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

    int row() const { return row_; }
    int column() const { return col_; }
    int rowspan() const { return rowspan_; }
    int colspan() const { return colspan_; }
    int stretch() const { return stretch_; }

    NMQRichText* richText()  const { return richtext; }
    NMQTextTable* table() const { return parent; }

    void draw( int x, int y,
	       int ox, int oy, int cx, int cy, int cw, int ch,
	       QRegion& backgroundRegion, const QColorGroup& cg, const NMQTextOptions& to );

private:
    QPainter* painter() const;
    QRect geom;
    NMQTextTable* parent;
    NMQRichText* richtext;
    QBrush* background;
    int row_;
    int col_;
    int rowspan_;
    int colspan_;
    int stretch_;
    int maxw;
    int minw;
    bool hasFixedWidth;
};


class NMQRichTextIterator
{
public:
    NMQRichTextIterator( NMQRichText& );

    NMQtTriple position() const;
    QString text() const;
    QRect lineGeometry() const;
    NMQTextCharFormat* format() const;
    NMQTextParagraph* outmostParagraph() const { return fc.paragraph; }

    bool goTo( const QPoint& pos );
    void goTo( const NMQtTriple& position );
    bool right( bool doFormat = TRUE );

private:
    struct Item {
	Item( const NMQRichTextFormatter& cur, QList<NMQTextTableCell> &cells )
	    : fc( cur ), it( cells )
    {}
	NMQRichTextFormatter fc;
	QListIterator<NMQTextTableCell> it;
    };
    NMQRichText& doc;
    NMQRichTextFormatter fc;
    QList<Item> stack;
    bool dirty;
    void update();
};


bool operator>( const NMQRichTextIterator &i1, const NMQRichTextIterator &i2 );

class NMQTextFlow
{
public:
    NMQTextFlow();
    ~NMQTextFlow();

    void initialize( int w );

    int adjustLMargin( int yp, int margin, int space );
    int adjustRMargin( int yp, int margin, int space );

    void registerFloatingItem( QTextCustomItem* item, bool right = FALSE );
    void drawFloatingItems(QPainter* p,
			   int ox, int oy, int cx, int cy, int cw, int ch,
			   QRegion& backgroundRegion, const QColorGroup& cg, const NMQTextOptions& to );
    void adjustFlow( int  &yp, int w, int h, bool pages = TRUE );

    int width;
    int widthUsed;
    int height;

    int pagesize;

private:
    QList<QTextCustomItem> leftItems;
    QList<QTextCustomItem> rightItems;

};


class NMQRichText : public NMQTextParagraph
{
public:
    NMQRichText( const QString &doc, const QFont& fnt,
	       const QString& context = QString::null, int margin = 8,
	       const QMimeSourceFactory* factory = 0,
	       const QStyleSheet* sheet = 0 );
    NMQRichText( const QMap<QString, QString> &attr, const QString &doc, int& pos,
	       const QStyleSheetItem* style, const NMQTextCharFormat& fmt,
	       const QString& context = QString::null,
	       int margin = 8, const QMimeSourceFactory* factory = 0, const QStyleSheet* sheet = 0 );
    ~NMQRichText();

    bool isValid() const;

    QString context() const;
    void dump();

    void draw(QPainter* p, int x, int y,
	      int ox, int oy, int cx, int cy, int cw, int ch,
	      QRegion& backgroundRegion, const QColorGroup& cg, const NMQTextOptions& to );

    void doLayout( QPainter* p, int nwidth );
    QString anchorAt( const QPoint& pos ) const;

    void append( const QString& txt, const QMimeSourceFactory* factory = 0, const QStyleSheet* sheet = 0 );

    NMQTextParagraph* getParBefore( int y ) const;

#ifdef QT_KEYPAD_MODE
    void setSelectedAnchor(const QString &a, const NMQtTriple &s, const NMQtTriple &e) 
    { selectedanchor = a; selectedanchorstartpos = s; selectedanchorendpos = e; }
    QString selectedAnchor() const { return selectedanchor; }
    NMQtTriple selectedAnchorStartPos() const{ return selectedanchorstartpos; }
    NMQtTriple selectedAnchorEndPos() const{ return selectedanchorendpos; }
#endif
private:
    void init( const QString& doc, int& pos );

    bool parse (NMQTextParagraph* current, const QStyleSheetItem* cursty, NMQTextParagraph* dummy,
		NMQTextCharFormat fmt, const QString& doc, int& pos,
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
    bool valid;
    QString contxt;
    QStyleSheetItem* base;
    const QStyleSheet* sheet_;
    const QMimeSourceFactory* factory_;
    static bool space_;
    const QStyleSheetItem* nullstyle;
#ifdef QT_KEYPAD_MODE
    QString selectedanchor;
    NMQtTriple selectedanchorstartpos;
    NMQtTriple selectedanchorendpos;
#endif
    
    QTextCustomItem* parseTable( const QMap<QString, QString> &attr, const NMQTextCharFormat &fmt, const QString &doc, int& pos );

    bool keep_going;
    NMQTextParagraph* b_cache;
};


inline QColor NMQTextCharFormat::color() const
{
    return color_;
}

inline QFont NMQTextCharFormat::font() const
{
    return font_;
}

inline QString NMQTextCharFormat::anchorHref() const
{
    return anchor_href;
}

inline QString NMQTextCharFormat::anchorName() const
{
    return anchor_name;
}

inline QTextCustomItem * NMQTextCharFormat::customItem() const
{
    return custom;
}

inline bool NMQTextCharFormat::isAnchor() const
{
    return !anchor_href.isEmpty()  || !anchor_href.isEmpty();
}

inline int NMQTextRichString::length() const
{
    return len;
}

inline void NMQTextRichString::append( const QString& c,const  NMQTextCharFormat& fmt )
{
	insert( length(), c, fmt);
}

inline bool NMQTextRichString::isEmpty() const
{
    return len == 0;
}

inline QString NMQTextRichString::charAt( int index ) const
{
    return items[index].c;
}

inline NMQTextCharFormat *NMQTextRichString::formatAt( int index ) const
{
    return items[index].format;
}

inline QTextCustomItem* NMQTextRichString::customItemAt( int index ) const
{
    return items[index].format->customItem();
}

inline bool NMQTextRichString::isCustomItem( int index ) const
{
    return customItemAt( index ) != 0;
}

inline bool NMQTextRichString::haveSameFormat( int index1, int index2 ) const
{
    return items[index1].format == items[index2].format;
}

inline NMQTextCharFormat* NMQRichTextFormatter::format() const
{
    return paragraph->text.formatAt( current );
}

#endif // QT_FEATURE_RICHTEXT

#endif // NMQRICHTEXT_P_H
