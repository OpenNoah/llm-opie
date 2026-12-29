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

#ifndef MyNMQRICHTEXT_P_H
#define MyNMQRICHTEXT_P_H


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
#include "mycdqstylesheet.h"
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

class MyCDQTextCustomItem;
class MyNMQTextFormatCollection;
class MyNMQRichText;
class MyNMQTextView;
class MyNMQTextFlow;
class MyNMQTextTable;


class MyNMQtTriple
{
public:
    MyNMQtTriple() : a(-1), b(-1), c(-1) {}
    MyNMQtTriple(int a_, int b_, int c_):a(a_),b(b_),c(c_){};
    bool isNull() const { return a == -1 && b == -1 && c == -1; }
    int a,b,c;
};
bool operator==( const MyNMQtTriple &t1, const MyNMQtTriple &t2 );
bool operator!=( const MyNMQtTriple &t1, const MyNMQtTriple &t2 );
bool operator<( const MyNMQtTriple &t1, const MyNMQtTriple &t2 );
bool operator>( const MyNMQtTriple &t1, const MyNMQtTriple &t2 );
bool operator>=( const MyNMQtTriple &t1, const MyNMQtTriple &t2 );


class MyNMQTextCharFormat : public QShared
{
    friend class MyNMQTextFormatCollection;

public:
    MyNMQTextCharFormat();
    MyNMQTextCharFormat( const MyNMQTextCharFormat &format );
    MyNMQTextCharFormat( const QFont &f, const QColor &c );
    MyNMQTextCharFormat &operator=( const MyNMQTextCharFormat &fmt );
    bool operator==( const MyNMQTextCharFormat &format );
    virtual ~MyNMQTextCharFormat();

    MyNMQTextCharFormat makeTextFormat( const MyCDQStyleSheetItem *style, const QMap<QString,QString>& attr,
				     MyCDQTextCustomItem* item = 0) const;

    QColor color() const;
    QFont font() const;
    QString anchorHref() const;
    QString anchorName() const;
    bool useLinkColor() const { return linkColor; }
    QFont baseFont() const { return baseFont_; }
    bool isDotUnder() const { return dotUnder; }
    int scriptMode() const { return script; }
    
    bool isAnchor() const;

    MyNMQTextCharFormat formatWithoutCustom();

    MyCDQTextCustomItem *customItem() const;

private:
    QFont font_;
    QColor color_;
    QFont baseFont_;		// vendor: the font before <sup> and <sub>
    QString key;
    int logicalFontSize;
    int stdPointSize;
    QString anchor_href;
    QString anchor_name;
    void createKey();
    MyNMQTextFormatCollection* parent;
    MyCDQTextCustomItem* custom;
    uint linkColor : 1;
    uint dotUnder : 1;		// vendor: <udot>
    uint script : 2;		// vendor: 1 <sup>, 2 <sub>
};


class MyNMQTextFormatCollection
{
    friend class MyNMQTextCharFormat;

public:
    MyNMQTextFormatCollection();

    MyNMQTextCharFormat*  registerFormat( const MyNMQTextCharFormat &format );
    void unregisterFormat( const MyNMQTextCharFormat &format  );

protected:
    QDict<MyNMQTextCharFormat > cKey;
    MyNMQTextCharFormat* lastRegisterFormat;
};


class MyNMQTextOptions {
public:
    MyNMQTextOptions( const QBrush* p = 0, QColor lc = Qt::blue, bool lu = TRUE )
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
    bool inSelection( const MyNMQtTriple& ) const;
    MyNMQtTriple selstart;
    MyNMQtTriple selend;
    /* Vendor: TRUE while drawLine draws a custom item (an image) that lies in
       the selection; MyNMQTextImage::draw then highlights the image. */
    bool itemSelected;
};


class MyCDQTextCustomItem : public QShared
{
public:
    MyCDQTextCustomItem()
	: xpos(0), ypos(0), width(-1), height(0)
    {}
    virtual ~MyCDQTextCustomItem() {}
    virtual void draw(QPainter* p, int x, int y,
		      int ox, int oy, int cx, int cy, int cw, int ch,
		      QRegion& backgroundRegion, const QColorGroup& cg,
		      const MyNMQTextOptions& to ) = 0;

    virtual void realize( QPainter* ) { width = 0; }

    enum Placement { PlaceInline = 0, PlaceLeft, PlaceRight };
    virtual Placement placement() const { return PlaceInline; }
    bool placeInline() { return placement() == PlaceInline; }

    virtual bool breakLine() const { return ownLine(); }
    enum Clear { ClearNone, ClearLeft, ClearRight, ClearBoth }; //  move to MyCDQStyleSheetItem?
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


/* Vendor: <widget address="..." width=".." height=".." align="..">, a QWidget placed in the
   text. The address is the pointer written as a decimal number. */
class MyCDQTextWigdet : public MyCDQTextCustomItem
{
public:
    MyCDQTextWigdet( const QMap<QString, QString> &attr );
    ~MyCDQTextWigdet();
    Placement placement() const { return place; }
    void realize( QPainter* );
    void draw(QPainter* p, int x, int y,
	      int ox, int oy, int cx, int cy, int cw, int ch,
	      QRegion& backgroundRegion, const QColorGroup& cg, const MyNMQTextOptions& to );

private:
    QRegion* reg;
    Placement place;
    int tmpwidth;
    QString imgId;
    QWidget *widget;
};


class MyNMQTextHorizontalLine : public MyCDQTextCustomItem
{
public:
    MyNMQTextHorizontalLine();
    ~MyNMQTextHorizontalLine();
    void realize( QPainter* );
    void draw(QPainter* p, int x, int y,
	      int ox, int oy, int cx, int cy, int cw, int ch,
	      QRegion& backgroundRegion, const QColorGroup& cg, const MyNMQTextOptions& to );

    bool expandsHorizontally() const { return TRUE; }
private:
};

class MyNMQTextLineBreak : public MyCDQTextCustomItem
{
public:
    MyNMQTextLineBreak(const QMap<QString, QString> &attr );
    ~MyNMQTextLineBreak();

    bool breakLine() const { return TRUE; }
    Clear clearBehind() const { return clr; }

    void draw(QPainter* , int , int ,
	      int, int, int, int, int, int,
	      QRegion& , const QColorGroup& , const MyNMQTextOptions&  ){}
private:
    Clear clr;
};


class MyNMQTextRichString
{
    friend class MyNMQRichTextFormatter;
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
	MyNMQTextCharFormat* format;
	QString c;
    };
    Item* items;
    int store;
    int len;

public:
    MyNMQTextRichString( MyNMQTextFormatCollection* fmt );
    MyNMQTextRichString( const MyNMQTextRichString &other );
    MyNMQTextRichString& operator=( const MyNMQTextRichString &other );
    ~MyNMQTextRichString();

    int length() const;
    bool isEmpty() const;
    void remove( int index, int len );
    void insert( int index, const QString& c, const MyNMQTextCharFormat& fmt );
    void append( const QString& c,const  MyNMQTextCharFormat& fmt );
    void clear();

    QString charAt( int index ) const;
    QString& getCharAt( int index );
    MyNMQTextCharFormat *formatAt( int index ) const;
    bool haveSameFormat( int index1, int index2 ) const;

    bool isCustomItem( int index ) const;
    MyCDQTextCustomItem* customItemAt( int index ) const;

    MyNMQTextFormatCollection* formats; // make private

private:
    void setLength( int l );
};


class MyNMQTextParagraph
{
public:
    MyNMQTextParagraph( MyNMQTextParagraph* p, MyNMQTextFormatCollection* formatCol, const MyNMQTextCharFormat& fmt,
	   const MyCDQStyleSheetItem *stl, const QMap<QString, QString> &attr );

    MyNMQTextParagraph( MyNMQTextParagraph* p, MyNMQTextFormatCollection* formatCol, const MyNMQTextCharFormat& fmt,
	   const MyCDQStyleSheetItem *stl );

    ~MyNMQTextParagraph();

    MyNMQTextParagraph* parent;
    MyNMQTextFormatCollection* formats;
    MyNMQTextCharFormat format;
    MyNMQTextRichString text;
    const MyCDQStyleSheetItem* style;
    QMap<QString, QString> attributes_;
    MyNMQTextParagraph* child;
    MyNMQTextParagraph* prev;
    MyNMQTextParagraph* next;

    MyNMQTextParagraph* nextInDocument() const;
    MyNMQTextParagraph* prevInDocument() const;

    MyNMQTextParagraph* lastChild() const;

    inline QMap<QString, QString> attributes()  const
    {
	return attributes_;
    }

    int ypos;
    int height;
    bool dirty;
    bool selected;
    int id;

    MyCDQTextCustomItem::Clear clear;

    MyNMQTextFlow* flow() const;

    inline int margin(MyCDQStyleSheetItem::Margin m) const
    {
	if (style->margin(m) != MyCDQStyleSheetItem::Undefined)
	    return style->margin(m);
	return 0;
    }

    inline int topMargin() const
    {
	int m = margin( MyCDQStyleSheetItem::MarginTop );
	if ( !prev && parent )
	    m += parent->topMargin();
	return m;
    }

    inline int bottomMargin() const
    {
	int m = margin( MyCDQStyleSheetItem::MarginBottom );
	if ( !next && parent )
	    m += parent->bottomMargin();
	return m;
    }

    int labelMargin() const;

    inline int totalMargin(MyCDQStyleSheetItem::Margin m) const
    {
	int tm = parent? parent->totalMargin( m ) : 0;
	if (style->margin(m) != MyCDQStyleSheetItem::Undefined)
	    tm += style->margin(m);
	return tm;
    }

    inline int totalLabelMargin() const
    {
	int tlm = parent? parent->totalLabelMargin() : 0;
	tlm += labelMargin();
	return tlm;
    }

    int numberOfSubParagraph( MyNMQTextParagraph* subparagraph, bool onlyListItems);
    MyCDQStyleSheetItem::ListStyle listStyle();
    inline int alignment() const
    {
	if ( align != MyCDQStyleSheetItem::Undefined )
	    return align;
	if ( style->alignment() != MyCDQStyleSheetItem::Undefined )
	    return style->alignment();
	return parent?parent->alignment():MyCDQStyleSheetItem::AlignLeft;
    }

    void invalidateLayout();

private:
    void init();
    int align;

protected:
    MyNMQTextFlow* flow_;
};


class MyNMQTextImage : public MyCDQTextCustomItem
{
public:
    MyNMQTextImage(const QMap<QString, QString> &attr, const QString& context,
		       const QMimeSourceFactory &factory);
    ~MyNMQTextImage();

    Placement placement() const { return place; }
    void realize( QPainter* );

    void draw(QPainter* p, int x, int y,
	      int ox, int oy, int cx, int cy, int cw, int ch,
	      QRegion& backgroundRegion, const QColorGroup& cg, const MyNMQTextOptions& to );

private:
    QRegion* reg;
    QPixmap pm;
    Placement place;
    int tmpwidth;
    QString imgId;
};


class MyNMQRichTextFormatter
{
public:
    MyNMQRichTextFormatter(MyNMQRichText& document );
    ~MyNMQRichTextFormatter();


    MyNMQTextParagraph* paragraph;
    MyNMQTextFlow* flow;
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
    void gotoParagraph( QPainter* p, MyNMQTextParagraph* b );

    void initParagraph( QPainter* p, MyNMQTextParagraph* b );
    bool updateLayout( QPainter* p = 0, int ymax = -1 );


    void makeLineLayout( QPainter* p = 0 );
    bool gotoNextLine( QPainter* p = 0 );
    void gotoLineStart( QPainter* p = 0 );
    void drawLine( QPainter* p, int ox, int oy,
		   int cx, int cy, int cw, int ch,
		   QRegion& backgroundRegion,
		   const QColorGroup& cg, const MyNMQTextOptions& to );
    void drawLabel( QPainter* p, MyNMQTextParagraph* par, int x, int y, int w, int h, int ox, int oy,
		   QRegion& backgroundRegion,
		   const QColorGroup& cg, const MyNMQTextOptions& to );
    void gotoNextItem( QPainter* p = 0 );

    void updateCharFormat( QPainter* p = 0 );

    int y() const { return y_; }
    int x() const { return currentx + currentoffsetx; }
    MyNMQTextCharFormat* format() const;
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

    MyNMQtTriple position() const;
    QRect lineGeometry() const;
    void right( QPainter* p = 0 );
    void left( QPainter* p = 0 );
    bool goTo( QPainter* p, int xpos, int ypos );

    bool rightOneItem( QPainter* p = 0 );
    bool lazyRightOneItem();
    MyNMQRichText* doc;

private:
    int y_;
    MyNMQTextCharFormat* formatinuse;
    int alignment;
    double xscale, yscale;
    int adjustHorizontalMargins( MyCDQTextCustomItem::Clear );
};


// moved from qrichtext.cpp for GCC 2.7.* compatibility
class MyNMQTextTableCell : public QLayoutItem
{
public:
    MyNMQTextTableCell(MyNMQTextTable* table,
      int row, int column,
      const QMap<QString, QString> &attr,
      const MyCDQStyleSheetItem* style,
      const MyNMQTextCharFormat& fmt, const QString& context,
      const QMimeSourceFactory &factory, const MyCDQStyleSheet *sheet, const QString& doc, int& pos );
    ~MyNMQTextTableCell();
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

    MyNMQRichText* richText()  const { return richtext; }
    MyNMQTextTable* table() const { return parent; }

    void draw( int x, int y,
	       int ox, int oy, int cx, int cy, int cw, int ch,
	       QRegion& backgroundRegion, const QColorGroup& cg, const MyNMQTextOptions& to );

private:
    QPainter* painter() const;
    QRect geom;
    MyNMQTextTable* parent;
    MyNMQRichText* richtext;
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


class MyNMQRichTextIterator
{
public:
    MyNMQRichTextIterator( MyNMQRichText& );

    MyNMQtTriple position() const;
    QString text() const;
    QRect lineGeometry() const;
    MyNMQTextCharFormat* format() const;
    MyNMQTextParagraph* outmostParagraph() const { return fc.paragraph; }

    bool goTo( const QPoint& pos );
    void goTo( const MyNMQtTriple& position );
    bool right( bool doFormat = TRUE );

private:
    struct Item {
	Item( const MyNMQRichTextFormatter& cur, QList<MyNMQTextTableCell> &cells )
	    : fc( cur ), it( cells )
    {}
	MyNMQRichTextFormatter fc;
	QListIterator<MyNMQTextTableCell> it;
    };
    MyNMQRichText& doc;
    MyNMQRichTextFormatter fc;
    QList<Item> stack;
    bool dirty;
    void update();
};


bool operator>( const MyNMQRichTextIterator &i1, const MyNMQRichTextIterator &i2 );

class MyNMQTextFlow
{
public:
    MyNMQTextFlow();
    ~MyNMQTextFlow();

    void initialize( int w );

    int adjustLMargin( int yp, int margin, int space );
    int adjustRMargin( int yp, int margin, int space );

    void registerFloatingItem( MyCDQTextCustomItem* item, bool right = FALSE );
    void drawFloatingItems(QPainter* p,
			   int ox, int oy, int cx, int cy, int cw, int ch,
			   QRegion& backgroundRegion, const QColorGroup& cg, const MyNMQTextOptions& to );
    void adjustFlow( int  &yp, int w, int h, bool pages = TRUE );

    int width;
    int widthUsed;
    int height;

    int pagesize;

private:
    QList<MyCDQTextCustomItem> leftItems;
    QList<MyCDQTextCustomItem> rightItems;

};


class MyNMQRichText : public MyNMQTextParagraph
{
public:
    MyNMQRichText( const QString &doc, const QFont& fnt,
	       const QString& context = QString::null, int margin = 8,
	       const QMimeSourceFactory* factory = 0,
	       const MyCDQStyleSheet* sheet = 0 );
    MyNMQRichText( const QMap<QString, QString> &attr, const QString &doc, int& pos,
	       const MyCDQStyleSheetItem* style, const MyNMQTextCharFormat& fmt,
	       const QString& context = QString::null,
	       int margin = 8, const QMimeSourceFactory* factory = 0, const MyCDQStyleSheet* sheet = 0 );
    ~MyNMQRichText();

    bool isValid() const;

    QString context() const;
    void dump();

    void draw(QPainter* p, int x, int y,
	      int ox, int oy, int cx, int cy, int cw, int ch,
	      QRegion& backgroundRegion, const QColorGroup& cg, const MyNMQTextOptions& to );

    void doLayout( QPainter* p, int nwidth );
    QString anchorAt( const QPoint& pos ) const;

    void append( const QString& txt, const QMimeSourceFactory* factory = 0, const MyCDQStyleSheet* sheet = 0 );

    MyNMQTextParagraph* getParBefore( int y ) const;

#ifdef QT_KEYPAD_MODE
    void setSelectedAnchor(const QString &a, const MyNMQtTriple &s, const MyNMQtTriple &e) 
    { selectedanchor = a; selectedanchorstartpos = s; selectedanchorendpos = e; }
    QString selectedAnchor() const { return selectedanchor; }
    MyNMQtTriple selectedAnchorStartPos() const{ return selectedanchorstartpos; }
    MyNMQtTriple selectedAnchorEndPos() const{ return selectedanchorendpos; }
#endif
private:
    void init( const QString& doc, int& pos );

    bool parse (MyNMQTextParagraph* current, const MyCDQStyleSheetItem* cursty, MyNMQTextParagraph* dummy,
		MyNMQTextCharFormat fmt, const QString& doc, int& pos,
		MyCDQStyleSheetItem::WhiteSpaceMode = MyCDQStyleSheetItem::WhiteSpaceNormal );

    bool eatSpace(const QString& doc, int& pos, bool includeNbsp = FALSE );
    bool eat(const QString& doc, int& pos, QChar c);
    bool lookAhead(const QString& doc, int& pos, QChar c);
    QString parseOpenTag(const QString& doc, int& pos, QMap<QString, QString> &attr, bool& emptyTag);
    QString parseCloseTag( const QString& doc, int& pos );
    bool eatCloseTag(const QString& doc, int& pos, const QString& open);
    QChar parseHTMLSpecialChar(const QString& doc, int& pos);
    QString parseWord(const QString& doc, int& pos, bool insideTag = FALSE, bool lower = FALSE);
    QString parsePlainText(const QString& doc, int& pos, MyCDQStyleSheetItem::WhiteSpaceMode wsm, bool justOneWord);
    bool hasPrefix(const QString& doc, int pos, QChar c);
    bool hasPrefix(const QString& doc, int pos, const QString& s);
    bool valid;
    QString contxt;
    MyCDQStyleSheetItem* base;
    const MyCDQStyleSheet* sheet_;
    const QMimeSourceFactory* factory_;
    static bool space_;
    const MyCDQStyleSheetItem* nullstyle;
#ifdef QT_KEYPAD_MODE
    QString selectedanchor;
    MyNMQtTriple selectedanchorstartpos;
    MyNMQtTriple selectedanchorendpos;
#endif
    
    MyCDQTextCustomItem* parseTable( const QMap<QString, QString> &attr, const MyNMQTextCharFormat &fmt, const QString &doc, int& pos );

    bool keep_going;
    MyNMQTextParagraph* b_cache;
};


inline QColor MyNMQTextCharFormat::color() const
{
    return color_;
}

inline QFont MyNMQTextCharFormat::font() const
{
    return font_;
}

inline QString MyNMQTextCharFormat::anchorHref() const
{
    return anchor_href;
}

inline QString MyNMQTextCharFormat::anchorName() const
{
    return anchor_name;
}

inline MyCDQTextCustomItem * MyNMQTextCharFormat::customItem() const
{
    return custom;
}

inline bool MyNMQTextCharFormat::isAnchor() const
{
    return !anchor_href.isEmpty()  || !anchor_href.isEmpty();
}

inline int MyNMQTextRichString::length() const
{
    return len;
}

inline void MyNMQTextRichString::append( const QString& c,const  MyNMQTextCharFormat& fmt )
{
	insert( length(), c, fmt);
}

inline bool MyNMQTextRichString::isEmpty() const
{
    return len == 0;
}

inline QString MyNMQTextRichString::charAt( int index ) const
{
    return items[index].c;
}

inline MyNMQTextCharFormat *MyNMQTextRichString::formatAt( int index ) const
{
    return items[index].format;
}

inline MyCDQTextCustomItem* MyNMQTextRichString::customItemAt( int index ) const
{
    return items[index].format->customItem();
}

inline bool MyNMQTextRichString::isCustomItem( int index ) const
{
    return customItemAt( index ) != 0;
}

inline bool MyNMQTextRichString::haveSameFormat( int index1, int index2 ) const
{
    /* Vendor: meant to redraw marked words one by one, but the callers never pass equal
       indexes, except makeLineLayout at the start of a run. */
    if ( index1 == index2 && ( items[index1].format->isDotUnder() || items[index1].format->font().underline() ) )
	return FALSE;
    return items[index1].format == items[index2].format;
}

inline MyNMQTextCharFormat* MyNMQRichTextFormatter::format() const
{
    return paragraph->text.formatAt( current );
}

#endif // QT_FEATURE_RICHTEXT

#endif // MyNMQRICHTEXT_P_H
