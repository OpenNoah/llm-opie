/****************************************************************************
** $Id: qt/src/kernel/crichtext.h   2.3.10   edited 2005-01-24 $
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

#ifndef CRICHTEXT_H
#define CRICHTEXT_H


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

class CTextCustomItem;
class CTextFormatCollection;
class CRichText;
class CTextEdit;
class CTextFlow;
class CTextTable;


class CQtTriple
{
public:
    CQtTriple() : a(-1), b(-1), c(-1) {}
    CQtTriple(int a_, int b_, int c_):a(a_),b(b_),c(c_){};
    bool isNull() const { return a == -1 && b == -1 && c == -1; }
    int a,b,c;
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

private:
    QFont font_;
    QColor color_;
    QString key;
    int logicalFontSize;
    int stdPointSize;
    QString anchor_href;
    QString anchor_name;
    void createKey();
    CTextFormatCollection* parent;
    CTextCustomItem* custom;
    uint linkColor : 1;
};


class CTextFormatCollection
{
    friend class CTextCharFormat;

public:
    CTextFormatCollection();

    CTextCharFormat*  registerFormat( const CTextCharFormat &format );
    void unregisterFormat( const CTextCharFormat &format  );

protected:
    QDict<CTextCharFormat > cKey;
    CTextCharFormat* lastRegisterFormat;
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
	: xpos(0), ypos(0), width(-1), height(0)
    {}
    virtual ~CTextCustomItem() {}
    virtual void draw(QPainter* p, int x, int y,
		      int ox, int oy, int cx, int cy, int cw, int ch,
		      QRegion& backgroundRegion, const QColorGroup& cg,
		      const CTextOptions& to ) = 0;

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
private:
};

class CTextLineBreak : public CTextCustomItem
{
public:
    CTextLineBreak(const QMap<QString, QString> &attr );
    ~CTextLineBreak();

    bool breakLine() const { return TRUE; }
    Clear clearBehind() const { return clr; }

    void draw(QPainter* , int , int ,
	      int, int, int, int, int, int,
	      QRegion& , const QColorGroup& , const CTextOptions&  ){}
private:
    Clear clr;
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
    Item* items;
    int store;
    int len;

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

    CTextFormatCollection* formats; // make private

private:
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

    CTextParagraph* parent;
    CTextFormatCollection* formats;
    CTextCharFormat format;
    CTextRichString text;
    const QStyleSheetItem* style;
    QMap<QString, QString> attributes_;
    CTextParagraph* child;
    CTextParagraph* prev;
    CTextParagraph* next;

    CTextParagraph* nextInDocument() const;
    CTextParagraph* prevInDocument() const;

    CTextParagraph* lastChild() const;

    inline QMap<QString, QString> attributes()  const
    {
	return attributes_;
    }

    int ypos;
    int height;
    bool dirty;
    bool selected;
    int id;

    CTextCustomItem::Clear clear;

    CTextFlow* flow() const;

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

    int numberOfSubParagraph( CTextParagraph* subparagraph, bool onlyListItems);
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
    CTextFlow* flow_;
};


class CTextImage : public CTextCustomItem
{
public:
    CTextImage(const QMap<QString, QString> &attr, const QString& context,
		       const QMimeSourceFactory &factory);
    ~CTextImage();

    Placement placement() const { return place; }
    void realize( QPainter* );

    void draw(QPainter* p, int x, int y,
	      int ox, int oy, int cx, int cy, int cw, int ch,
	      QRegion& backgroundRegion, const QColorGroup& cg, const CTextOptions& to );

private:
    QRegion* reg;
    QPixmap pm;
    Placement place;
    int tmpwidth;
    QString imgId;
};


class CRichTextFormatter
{
public:
    CRichTextFormatter(CRichText& document );
    ~CRichTextFormatter();


    CTextParagraph* paragraph;
    CTextFlow* flow;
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

    int y() const { return y_; }
    int x() const { return currentx + currentoffsetx; }
    CTextCharFormat* format() const;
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

    CQtTriple position() const;
    QRect lineGeometry() const;
    void right( QPainter* p = 0 );
    void left( QPainter* p = 0 );
    bool goTo( QPainter* p, int xpos, int ypos );

    bool rightOneItem( QPainter* p = 0 );
    bool lazyRightOneItem();
    CRichText* doc;

private:
    int y_;
    CTextCharFormat* formatinuse;
    int alignment;
    double xscale, yscale;
    int adjustHorizontalMargins( CTextCustomItem::Clear );
};


// moved from qrichtext.cpp for GCC 2.7.* compatibility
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

    int row() const { return row_; }
    int column() const { return col_; }
    int rowspan() const { return rowspan_; }
    int colspan() const { return colspan_; }
    int stretch() const { return stretch_; }

    CRichText* richText()  const { return richtext; }
    CTextTable* table() const { return parent; }

    void draw( int x, int y,
	       int ox, int oy, int cx, int cy, int cw, int ch,
	       QRegion& backgroundRegion, const QColorGroup& cg, const CTextOptions& to );

private:
    QPainter* painter() const;
    QRect geom;
    CTextTable* parent;
    CRichText* richtext;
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


class CRichTextIterator
{
public:
    CRichTextIterator( CRichText& );

    CQtTriple position() const;
    QString text() const;
    QRect lineGeometry() const;
    CTextCharFormat* format() const;
    CTextParagraph* outmostParagraph() const { return fc.paragraph; }

    bool goTo( const QPoint& pos );
    void goTo( const CQtTriple& position );
    bool right( bool doFormat = TRUE );

private:
    struct Item {
	Item( const CRichTextFormatter& cur, QList<CTextTableCell> &cells )
	    : fc( cur ), it( cells )
    {}
	CRichTextFormatter fc;
	QListIterator<CTextTableCell> it;
    };
    CRichText& doc;
    CRichTextFormatter fc;
    QList<Item> stack;
    bool dirty;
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

    int width;
    int widthUsed;
    int height;

    int pagesize;

private:
    QList<CTextCustomItem> leftItems;
    QList<CTextCustomItem> rightItems;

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

#ifdef QT_KEYPAD_MODE
    void setSelectedAnchor(const QString &a, const CQtTriple &s, const CQtTriple &e) 
    { selectedanchor = a; selectedanchorstartpos = s; selectedanchorendpos = e; }
    QString selectedAnchor() const { return selectedanchor; }
    CQtTriple selectedAnchorStartPos() const{ return selectedanchorstartpos; }
    CQtTriple selectedAnchorEndPos() const{ return selectedanchorendpos; }
#endif
private:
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
    bool valid;
    QString contxt;
    QStyleSheetItem* base;
    const QStyleSheet* sheet_;
    const QMimeSourceFactory* factory_;
    static bool space_;
    const QStyleSheetItem* nullstyle;
#ifdef QT_KEYPAD_MODE
    QString selectedanchor;
    CQtTriple selectedanchorstartpos;
    CQtTriple selectedanchorendpos;
#endif
    
    CTextCustomItem* parseTable( const QMap<QString, QString> &attr, const CTextCharFormat &fmt, const QString &doc, int& pos );

    bool keep_going;
    CTextParagraph* b_cache;
};


inline QColor CTextCharFormat::color() const
{
    return color_;
}

inline QFont CTextCharFormat::font() const
{
    return font_;
}

inline QString CTextCharFormat::anchorHref() const
{
    return anchor_href;
}

inline QString CTextCharFormat::anchorName() const
{
    return anchor_name;
}

inline CTextCustomItem * CTextCharFormat::customItem() const
{
    return custom;
}

inline bool CTextCharFormat::isAnchor() const
{
    return !anchor_href.isEmpty()  || !anchor_href.isEmpty();
}

inline int CTextRichString::length() const
{
    return len;
}

inline void CTextRichString::append( const QString& c,const  CTextCharFormat& fmt )
{
	insert( length(), c, fmt);
}

inline bool CTextRichString::isEmpty() const
{
    return len == 0;
}

inline QString CTextRichString::charAt( int index ) const
{
    return items[index].c;
}

inline CTextCharFormat *CTextRichString::formatAt( int index ) const
{
    return items[index].format;
}

inline CTextCustomItem* CTextRichString::customItemAt( int index ) const
{
    return items[index].format->customItem();
}

inline bool CTextRichString::isCustomItem( int index ) const
{
    return customItemAt( index ) != 0;
}

inline bool CTextRichString::haveSameFormat( int index1, int index2 ) const
{
    return items[index1].format == items[index2].format;
}

inline CTextCharFormat* CRichTextFormatter::format() const
{
    return paragraph->text.formatAt( current );
}

#endif // QT_FEATURE_RICHTEXT

#endif // CRICHTEXT_H
