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

#ifndef MYQRICHTEXT_P_H
#define MYQRICHTEXT_P_H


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
#include "myqstylesheet.h"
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

class MyQTextCustomItem;
class MyQTextFormatCollection;
class MyQRichText;
class MyQTextView;
class MyQTextFlow;
class MyQTextTable;


class QtTriple
{
public:
    QtTriple() : a(-1), b(-1), c(-1) {}
    QtTriple(int a_, int b_, int c_):a(a_),b(b_),c(c_){};
    bool isNull() const { return a == -1 && b == -1 && c == -1; }
    int a,b,c;
};
bool operator==( const QtTriple &t1, const QtTriple &t2 );
bool operator!=( const QtTriple &t1, const QtTriple &t2 );
bool operator<( const QtTriple &t1, const QtTriple &t2 );
bool operator>( const QtTriple &t1, const QtTriple &t2 );
bool operator>=( const QtTriple &t1, const QtTriple &t2 );


class MyQTextCharFormat : public QShared
{
    friend class MyQTextFormatCollection;

public:
    MyQTextCharFormat();
    MyQTextCharFormat( const MyQTextCharFormat &format );
    MyQTextCharFormat( const QFont &f, const QColor &c );
    MyQTextCharFormat &operator=( const MyQTextCharFormat &fmt );
    bool operator==( const MyQTextCharFormat &format );
    virtual ~MyQTextCharFormat();

    MyQTextCharFormat makeTextFormat( const MyQStyleSheetItem *style, const QMap<QString,QString>& attr,
				     MyQTextCustomItem* item = 0) const;

    QColor color() const;
    QFont font() const;
    QString anchorHref() const;
    QString anchorName() const;
    bool useLinkColor() const { return linkColor; }
    
    bool isAnchor() const;

    MyQTextCharFormat formatWithoutCustom();

    MyQTextCustomItem *customItem() const;

private:
    QFont font_;
    QColor color_;
    QString key;
    int logicalFontSize;
    int stdPointSize;
    QString anchor_href;
    QString anchor_name;
    void createKey();
    MyQTextFormatCollection* parent;
    MyQTextCustomItem* custom;
    uint linkColor : 1;
};


class MyQTextFormatCollection
{
    friend class MyQTextCharFormat;

public:
    MyQTextFormatCollection();

    MyQTextCharFormat*  registerFormat( const MyQTextCharFormat &format );
    void unregisterFormat( const MyQTextCharFormat &format  );

protected:
    QDict<MyQTextCharFormat > cKey;
    MyQTextCharFormat* lastRegisterFormat;
};


class MyQTextOptions {
public:
    MyQTextOptions( const QBrush* p = 0, QColor lc = Qt::blue, bool lu = TRUE )
	:paper( p ), linkColor( lc ), linkUnderline( lu ), offsetx( 0 ), offsety( 0 )
    {
    };
    const QBrush* paper;
    QColor linkColor;
    bool linkUnderline;
    int offsetx;
    int offsety;
    void erase( QPainter* p, const QRect& r ) const;
    bool inSelection( const QtTriple& ) const;
    QtTriple selstart;
    QtTriple selend;
};


class MyQTextCustomItem : public QShared
{
public:
    MyQTextCustomItem()
	: xpos(0), ypos(0), width(-1), height(0)
    {}
    virtual ~MyQTextCustomItem() {}
    virtual void draw(QPainter* p, int x, int y,
		      int ox, int oy, int cx, int cy, int cw, int ch,
		      QRegion& backgroundRegion, const QColorGroup& cg,
		      const MyQTextOptions& to ) = 0;

    virtual void realize( QPainter* ) { width = 0; }

    enum Placement { PlaceInline = 0, PlaceLeft, PlaceRight };
    virtual Placement placement() const { return PlaceInline; }
    bool placeInline() { return placement() == PlaceInline; }

    virtual bool breakLine() const { return ownLine(); }
    enum Clear { ClearNone, ClearLeft, ClearRight, ClearBoth }; //  move to MyQStyleSheetItem?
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


class MyQTextHorizontalLine : public MyQTextCustomItem
{
public:
    MyQTextHorizontalLine();
    ~MyQTextHorizontalLine();
    virtual void realize( QPainter* );
    void draw(QPainter* p, int x, int y,
	      int ox, int oy, int cx, int cy, int cw, int ch,
	      QRegion& backgroundRegion, const QColorGroup& cg, const MyQTextOptions& to );

    bool expandsHorizontally() const { return TRUE; }
private:
};

class MyQTextLineBreak : public MyQTextCustomItem
{
public:
    MyQTextLineBreak(const QMap<QString, QString> &attr );
    ~MyQTextLineBreak();

    bool breakLine() const { return TRUE; }
    Clear clearBehind() const { return clr; }

    void draw(QPainter* , int , int ,
	      int, int, int, int, int, int,
	      QRegion& , const QColorGroup& , const MyQTextOptions&  ){}
private:
    Clear clr;
};


class MyQTextRichString
{
    friend class MyQRichTextFormatter;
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
	MyQTextCharFormat* format;
	QString c;
    };
    Item* items;
    int store;
    int len;

public:
    MyQTextRichString( MyQTextFormatCollection* fmt );
    MyQTextRichString( const MyQTextRichString &other );
    MyQTextRichString& operator=( const MyQTextRichString &other );
    ~MyQTextRichString();

    int length() const;
    bool isEmpty() const;
    void remove( int index, int len );
    void insert( int index, const QString& c, const MyQTextCharFormat& fmt );
    void append( const QString& c,const  MyQTextCharFormat& fmt );
    void clear();

    QString charAt( int index ) const;
    QString& getCharAt( int index );
    MyQTextCharFormat *formatAt( int index ) const;
    bool haveSameFormat( int index1, int index2 ) const;

    bool isCustomItem( int index ) const;
    MyQTextCustomItem* customItemAt( int index ) const;

    MyQTextFormatCollection* formats; // make private

private:
    void setLength( int l );
};


class MyQTextParagraph
{
public:
    MyQTextParagraph( MyQTextParagraph* p, MyQTextFormatCollection* formatCol, const MyQTextCharFormat& fmt,
	   const MyQStyleSheetItem *stl, const QMap<QString, QString> &attr );

    MyQTextParagraph( MyQTextParagraph* p, MyQTextFormatCollection* formatCol, const MyQTextCharFormat& fmt,
	   const MyQStyleSheetItem *stl );

    ~MyQTextParagraph();

    MyQTextParagraph* parent;
    MyQTextFormatCollection* formats;
    MyQTextCharFormat format;
    MyQTextRichString text;
    const MyQStyleSheetItem* style;
    QMap<QString, QString> attributes_;
    MyQTextParagraph* child;
    MyQTextParagraph* prev;
    MyQTextParagraph* next;

    MyQTextParagraph* nextInDocument() const;
    MyQTextParagraph* prevInDocument() const;

    MyQTextParagraph* lastChild() const;

    inline QMap<QString, QString> attributes()  const
    {
	return attributes_;
    }

    int ypos;
    int height;
    bool dirty;
    bool selected;
    int id;

    MyQTextCustomItem::Clear clear;

    MyQTextFlow* flow() const;

    inline int margin(MyQStyleSheetItem::Margin m) const
    {
	if (style->margin(m) != MyQStyleSheetItem::Undefined)
	    return style->margin(m);
	return 0;
    }

    inline int topMargin() const
    {
	int m = margin( MyQStyleSheetItem::MarginTop );
	if ( !prev && parent )
	    m += parent->topMargin();
	return m;
    }

    inline int bottomMargin() const
    {
	int m = margin( MyQStyleSheetItem::MarginBottom );
	if ( !next && parent )
	    m += parent->bottomMargin();
	return m;
    }

    int labelMargin() const;

    inline int totalMargin(MyQStyleSheetItem::Margin m) const
    {
	int tm = parent? parent->totalMargin( m ) : 0;
	if (style->margin(m) != MyQStyleSheetItem::Undefined)
	    tm += style->margin(m);
	return tm;
    }

    inline int totalLabelMargin() const
    {
	int tlm = parent? parent->totalLabelMargin() : 0;
	tlm += labelMargin();
	return tlm;
    }

    int numberOfSubParagraph( MyQTextParagraph* subparagraph, bool onlyListItems);
    MyQStyleSheetItem::ListStyle listStyle();
    inline int alignment() const
    {
	if ( align != MyQStyleSheetItem::Undefined )
	    return align;
	if ( style->alignment() != MyQStyleSheetItem::Undefined )
	    return style->alignment();
	return parent?parent->alignment():MyQStyleSheetItem::AlignLeft;
    }

    void invalidateLayout();

private:
    void init();
    int align;

protected:
    MyQTextFlow* flow_;
};


class MyQTextImage : public MyQTextCustomItem
{
public:
    MyQTextImage(const QMap<QString, QString> &attr, const QString& context,
		       const QMimeSourceFactory &factory);
    ~MyQTextImage();

    Placement placement() const { return place; }
    virtual void realize( QPainter* );

    void draw(QPainter* p, int x, int y,
	      int ox, int oy, int cx, int cy, int cw, int ch,
	      QRegion& backgroundRegion, const QColorGroup& cg, const MyQTextOptions& to );

private:
    QRegion* reg;
    QPixmap pm;
    Placement place;
    int tmpwidth;
    QString imgId;
};


class MyQRichTextFormatter
{
public:
    MyQRichTextFormatter(MyQRichText& document );
    ~MyQRichTextFormatter();


    MyQTextParagraph* paragraph;
    MyQTextFlow* flow;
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
    void gotoParagraph( QPainter* p, MyQTextParagraph* b );

    void initParagraph( QPainter* p, MyQTextParagraph* b );
    bool updateLayout( QPainter* p = 0, int ymax = -1 );


    void makeLineLayout( QPainter* p = 0 );
    bool gotoNextLine( QPainter* p = 0 );
    void gotoLineStart( QPainter* p = 0 );
    void drawLine( QPainter* p, int ox, int oy,
		   int cx, int cy, int cw, int ch,
		   QRegion& backgroundRegion,
		   const QColorGroup& cg, const MyQTextOptions& to );
    void drawLabel( QPainter* p, MyQTextParagraph* par, int x, int y, int w, int h, int ox, int oy,
		   QRegion& backgroundRegion,
		   const QColorGroup& cg, const MyQTextOptions& to );
    void gotoNextItem( QPainter* p = 0 );

    void updateCharFormat( QPainter* p = 0 );

    int y() const { return y_; }
    int x() const { return currentx + currentoffsetx; }
    MyQTextCharFormat* format() const;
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

    QtTriple position() const;
    QRect lineGeometry() const;
    void right( QPainter* p = 0 );
    void left( QPainter* p = 0 );
    bool goTo( QPainter* p, int xpos, int ypos );

    bool rightOneItem( QPainter* p = 0 );
    bool lazyRightOneItem();
    MyQRichText* doc;

private:
    int y_;
    MyQTextCharFormat* formatinuse;
    int alignment;
    double xscale, yscale;
    int adjustHorizontalMargins( MyQTextCustomItem::Clear );
};


// moved from qrichtext.cpp for GCC 2.7.* compatibility
class MyQTextTableCell : public QLayoutItem
{
public:
    MyQTextTableCell(MyQTextTable* table,
      int row, int column,
      const QMap<QString, QString> &attr,
      const MyQStyleSheetItem* style,
      const MyQTextCharFormat& fmt, const QString& context,
      const QMimeSourceFactory &factory, const MyQStyleSheet *sheet, const QString& doc, int& pos );
    ~MyQTextTableCell();
    QSize sizeHint() const ;
    QSize minimumSize() const ;
    QSize maximumSize() const ;
    virtual QSizePolicy::ExpandData expanding() const;
    virtual bool isEmpty() const;
    void setGeometry( const QRect& ) ;
    virtual QRect geometry() const;

    virtual bool hasHeightForWidth() const;
    virtual int heightForWidth( int ) const;

    void realize();

    int row() const { return row_; }
    int column() const { return col_; }
    int rowspan() const { return rowspan_; }
    int colspan() const { return colspan_; }
    int stretch() const { return stretch_; }

    MyQRichText* richText()  const { return richtext; }
    MyQTextTable* table() const { return parent; }

    void draw( int x, int y,
	       int ox, int oy, int cx, int cy, int cw, int ch,
	       QRegion& backgroundRegion, const QColorGroup& cg, const MyQTextOptions& to );

private:
    QPainter* painter() const;
    QRect geom;
    MyQTextTable* parent;
    MyQRichText* richtext;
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


class MyQRichTextIterator
{
public:
    MyQRichTextIterator( MyQRichText& );

    QtTriple position() const;
    QString text() const;
    QRect lineGeometry() const;
    MyQTextCharFormat* format() const;
    MyQTextParagraph* outmostParagraph() const { return fc.paragraph; }

    bool goTo( const QPoint& pos );
    void goTo( const QtTriple& position );
    bool right( bool doFormat = TRUE );

private:
    struct Item {
	Item( const MyQRichTextFormatter& cur, QList<MyQTextTableCell> &cells )
	    : fc( cur ), it( cells )
    {}
	MyQRichTextFormatter fc;
	QListIterator<MyQTextTableCell> it;
    };
    MyQRichText& doc;
    MyQRichTextFormatter fc;
    QList<Item> stack;
    bool dirty;
    void update();
};


bool operator>( const MyQRichTextIterator &i1, const MyQRichTextIterator &i2 );

class MyQTextFlow
{
public:
    MyQTextFlow();
    ~MyQTextFlow();

    void initialize( int w );

    int adjustLMargin( int yp, int margin, int space );
    int adjustRMargin( int yp, int margin, int space );

    void registerFloatingItem( MyQTextCustomItem* item, bool right = FALSE );
    void drawFloatingItems(QPainter* p,
			   int ox, int oy, int cx, int cy, int cw, int ch,
			   QRegion& backgroundRegion, const QColorGroup& cg, const MyQTextOptions& to );
    void adjustFlow( int  &yp, int w, int h, bool pages = TRUE );

    int width;
    int widthUsed;
    int height;

    int pagesize;

private:
    QList<MyQTextCustomItem> leftItems;
    QList<MyQTextCustomItem> rightItems;

};


class MyQRichText : public MyQTextParagraph
{
public:
    MyQRichText( const QString &doc, const QFont& fnt,
	       const QString& context = QString::null, int margin = 8,
	       const QMimeSourceFactory* factory = 0,
	       const MyQStyleSheet* sheet = 0 );
    MyQRichText( const QMap<QString, QString> &attr, const QString &doc, int& pos,
	       const MyQStyleSheetItem* style, const MyQTextCharFormat& fmt,
	       const QString& context = QString::null,
	       int margin = 8, const QMimeSourceFactory* factory = 0, const MyQStyleSheet* sheet = 0 );
    ~MyQRichText();

    bool isValid() const;

    QString context() const;
    void dump();

    void draw(QPainter* p, int x, int y,
	      int ox, int oy, int cx, int cy, int cw, int ch,
	      QRegion& backgroundRegion, const QColorGroup& cg, const MyQTextOptions& to );

    void doLayout( QPainter* p, int nwidth );
    QString anchorAt( const QPoint& pos ) const;

    void append( const QString& txt, const QMimeSourceFactory* factory = 0, const MyQStyleSheet* sheet = 0 );

    MyQTextParagraph* getParBefore( int y ) const;

#ifdef QT_KEYPAD_MODE
    void setSelectedAnchor(const QString &a, const QtTriple &s, const QtTriple &e) 
    { selectedanchor = a; selectedanchorstartpos = s; selectedanchorendpos = e; }
    QString selectedAnchor() const { return selectedanchor; }
    QtTriple selectedAnchorStartPos() const{ return selectedanchorstartpos; }
    QtTriple selectedAnchorEndPos() const{ return selectedanchorendpos; }
#endif
private:
    void init( const QString& doc, int& pos );

    bool parse (MyQTextParagraph* current, const MyQStyleSheetItem* cursty, MyQTextParagraph* dummy,
		MyQTextCharFormat fmt, const QString& doc, int& pos,
		MyQStyleSheetItem::WhiteSpaceMode = MyQStyleSheetItem::WhiteSpaceNormal );

    bool eatSpace(const QString& doc, int& pos, bool includeNbsp = FALSE );
    bool eat(const QString& doc, int& pos, QChar c);
    bool lookAhead(const QString& doc, int& pos, QChar c);
    QString parseOpenTag(const QString& doc, int& pos, QMap<QString, QString> &attr, bool& emptyTag);
    QString parseCloseTag( const QString& doc, int& pos );
    bool eatCloseTag(const QString& doc, int& pos, const QString& open);
    QChar parseHTMLSpecialChar(const QString& doc, int& pos);
    QString parseWord(const QString& doc, int& pos, bool insideTag = FALSE, bool lower = FALSE);
    QString parsePlainText(const QString& doc, int& pos, MyQStyleSheetItem::WhiteSpaceMode wsm, bool justOneWord);
    bool hasPrefix(const QString& doc, int pos, QChar c);
    bool hasPrefix(const QString& doc, int pos, const QString& s);
    bool valid;
    QString contxt;
    MyQStyleSheetItem* base;
    const MyQStyleSheet* sheet_;
    const QMimeSourceFactory* factory_;
    static bool space_;
    const MyQStyleSheetItem* nullstyle;
#ifdef QT_KEYPAD_MODE
    QString selectedanchor;
    QtTriple selectedanchorstartpos;
    QtTriple selectedanchorendpos;
#endif
    
    MyQTextCustomItem* parseTable( const QMap<QString, QString> &attr, const MyQTextCharFormat &fmt, const QString &doc, int& pos );

    bool keep_going;
    MyQTextParagraph* b_cache;
};


inline QColor MyQTextCharFormat::color() const
{
    return color_;
}

inline QFont MyQTextCharFormat::font() const
{
    return font_;
}

inline QString MyQTextCharFormat::anchorHref() const
{
    return anchor_href;
}

inline QString MyQTextCharFormat::anchorName() const
{
    return anchor_name;
}

inline MyQTextCustomItem * MyQTextCharFormat::customItem() const
{
    return custom;
}

inline bool MyQTextCharFormat::isAnchor() const
{
    return !anchor_href.isEmpty()  || !anchor_href.isEmpty();
}

inline int MyQTextRichString::length() const
{
    return len;
}

inline void MyQTextRichString::append( const QString& c,const  MyQTextCharFormat& fmt )
{
	insert( length(), c, fmt);
}

inline bool MyQTextRichString::isEmpty() const
{
    return len == 0;
}

inline QString MyQTextRichString::charAt( int index ) const
{
    return items[index].c;
}

inline MyQTextCharFormat *MyQTextRichString::formatAt( int index ) const
{
    return items[index].format;
}

inline MyQTextCustomItem* MyQTextRichString::customItemAt( int index ) const
{
    return items[index].format->customItem();
}

inline bool MyQTextRichString::isCustomItem( int index ) const
{
    return customItemAt( index ) != 0;
}

inline bool MyQTextRichString::haveSameFormat( int index1, int index2 ) const
{
    return items[index1].format == items[index2].format;
}

inline MyQTextCharFormat* MyQRichTextFormatter::format() const
{
    return paragraph->text.formatAt( current );
}

#endif // QT_FEATURE_RICHTEXT

#endif // MYQRICHTEXT_P_H
