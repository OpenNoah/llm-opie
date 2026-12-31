/****************************************************************************
** $Id: qt/src/kernel/qrichtext.cpp   2.3.10   edited 2005-01-24 $
**
** Implementation of the internal Qt classes dealing with rich text
**
** Created : 990101
**
** Copyright (C) 1992-2000 Trolltech AS.  All rights reserved.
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
 * libNMGui (NP1501): the vendor's copy of Qt 2.3's qrichtext.cpp, QRichText,
 * QText* and QtTriple renamed MyNMQ* (MyCDQTextCustomItem keeps its name: it comes
 * from libqte). The vendor's changes are marked "Vendor".
 */

#include "mynmqrichtext_p.h"

#ifndef QT_NO_RICHTEXT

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


static int qt_text_paragraph_id = 0;

/* Vendor version: Latin text breaks after anything but a letter or '&';
   more Unicode rows are treated as breakable (or not). */
bool isBreakable( const QChar *c, bool checkNext = FALSE )
{
    char ch = c->latin1();
    if ( ! ch ) {
        uchar row = c->row();
        uchar cell = c->cell();
        if ( row == 0xe5 && cell > 0x25 && cell < 0x6b )
            return FALSE;
        if ( row < 0x11 ) // no asian font
            return FALSE;
        if ( row > 0x2d && row < 0xfb || row == 0x11 ) {
            if ( !checkNext )
                return TRUE;
            else
                return !(c+1)->isPunct();
        }
        if ( row == 0xfe || row == 0xff || ( row >= 0x20 && row <= 0x26 ) || ( row >= 0x2f && row <= 0x33 ) )
            return TRUE;
    } else {
        if ( checkNext && !(c+1)->latin1() )
            return TRUE;
        if ( ch == '&' )
            return FALSE;
        if ( ch == ',' || ch == ';' || ch == ' ' || ch == '\n' )
            return TRUE;
        if ( ( ch >= 'A' && ch <= 'Z' ) || ( ch >= 'a' && ch <= 'z' ) )
            return FALSE;
        return TRUE;
    }
    return FALSE;
}

class MyNMQTextTable: public MyCDQTextCustomItem
{
public:
    MyNMQTextTable(const QMap<QString, QString> &attr);
    ~MyNMQTextTable();
    void realize( QPainter* );
    void verticalBreak( int  y, MyNMQTextFlow* flow );
    void draw(QPainter* p, int x, int y,
              int ox, int oy, int cx, int cy, int cw, int ch,
              QRegion& backgroundRegion, const QColorGroup& cg, const MyNMQTextOptions& to );

    bool noErase() const { return TRUE; };
    bool expandsHorizontally() const { return TRUE; }
    Placement placement() const { return place; }
    bool isTable() const { return TRUE; }
    void resize( QPainter*, int nwidth );
    QString anchorAt( QPainter* p, int x, int y );

private:
    QGridLayout* layout;
    QList<MyNMQTextTableCell> cells;

    friend class MyNMQTextTableCell;
    friend class MyNMQRichTextIterator;
    void addCell( MyNMQTextTableCell* cell );
    QPainter* painter;
    int cachewidth;
    int fixwidth;
    int cellpadding;
    int cellspacing;
    int border;
    int outerborder;
    int stretch;
    int innerborder;

    Placement place;

    void adjustCells( int y , int shift );
};


static double scale_factor( double v )
{
    return v/96;
}


void MyNMQTextOptions::erase( QPainter* p, const QRect& r ) const
{
    if ( !paper )
        return;
    if ( p->device()->devType() == QInternal::Printer )
        return;
    if ( paper->pixmap() )
        p->drawTiledPixmap( r, *paper->pixmap(),
                            QPoint(r.x()+offsetx, r.y()+offsety) );
    else
        p->fillRect(r, *paper );
}

bool MyNMQTextOptions::inSelection( const MyNMQtTriple& pos ) const
{
    MyNMQtTriple t = selstart; t.c = 0;
    return (pos >= t )  && (pos < selend);
}

struct QPixmapInt
{
    QPixmapInt() : ref( 0 ) {}
    QPixmap pm;
    int     ref;
};

static QMap<QString, QPixmapInt> *pixmap_map = 0;

MyNMQTextImage::MyNMQTextImage(const QMap<QString, QString> &attr, const QString& context,
                       const QMimeSourceFactory &factory)
{
    width = height = 0;
    if ( attr.contains("width") )
        width = attr["width"].toInt();
    if ( attr.contains("height") )
        height = attr["height"].toInt();

    reg = 0;
    QString imageName = attr["src"];

    if (!imageName)
        imageName = attr["source"];

    if ( !imageName.isEmpty() ) {
        imgId = QString( "%1,%2,%3" ).arg( imageName ).arg( width ).arg( height );
        if ( !pixmap_map )
            pixmap_map = new QMap<QString, QPixmapInt>;
        if ( pixmap_map->contains( imgId ) ) {
            QPixmapInt& pmi = pixmap_map->operator[](imgId);
            pm = pmi.pm;
            pmi.ref++;
            width = pm.width();
            height = pm.height();
        } else {
            QImage img;
            const QMimeSource* m =
                factory.data( imageName, context );
            if ( !m ) {
                qWarning("MyNMQTextImage: no mimesource for %s", imageName.latin1() );
            }
            else {
                if ( !QImageDrag::decode( m, img ) ) {
                    qWarning("MyNMQTextImage: cannot decode %s", imageName.latin1() );
                }
            }

            if ( !img.isNull() ) {
                if ( width == 0 ) {
                    width = img.width();
                    if ( height != 0 ) {
                        width = img.width() * height / img.height();
                    }
                }
                if ( height == 0 ) {
                    height = img.height();
                    if ( width != img.width() ) {
                        height = img.height() * width / img.width();
                    }
                }

                if ( img.width() != width || img.height() != height ){
                    img = img.smoothScale(width, height);
                    width = img.width();
                    height = img.height();
                }
                pm.convertFromImage( img );
            }
            if ( !pm.isNull() ) {
                QPixmapInt& pmi = pixmap_map->operator[](imgId);
                pmi.pm = pm;
                pmi.ref++;
            }
        }
        if ( pm.mask() ) {
            QRegion mask( *pm.mask() );
            QRegion all( 0, 0, pm.width(), pm.height() );
            reg = new QRegion( all.subtract( mask ) );
        }
    }

    if ( pm.isNull() && (width*height)==0 )
        width = height = 50;

    place = PlaceInline;
    if ( attr["align"] == "left" )
        place = PlaceLeft;
    else if ( attr["align"] == "right" )
        place = PlaceRight;

    tmpwidth = width;
    width = -1; // force realize
}

MyNMQTextImage::~MyNMQTextImage()
{
    if ( pixmap_map && pixmap_map->contains( imgId ) ) {
        QPixmapInt& pmi = pixmap_map->operator[](imgId);
        pmi.ref--;
        if ( !pmi.ref ) {
            pixmap_map->remove( imgId );
            if ( pixmap_map->isEmpty() ) {
                delete pixmap_map;
                pixmap_map = 0;
            }
        }
    }
}

void MyNMQTextImage::realize( QPainter* p )
{
    width = tmpwidth;
    if ( !p || p->device()->devType() != QInternal::Printer )
        return;
    QPaintDeviceMetrics metrics(p->device());
    width = int( width * scale_factor( metrics.logicalDpiX() ) );
    height = int( height * scale_factor( metrics.logicalDpiY() ) );
}

void MyNMQTextImage::draw(QPainter* p, int x, int y,
                    int ox, int oy, int , int , int , int ,
                       QRegion& backgroundRegion, const QColorGroup& cg, const MyNMQTextOptions& to)
{
    if ( pm.isNull() ) {
        p->fillRect( x-ox , y-oy, width, height,  cg.dark() );
        return;
    }

    if ( p->device()->devType() == QInternal::Printer ) {
#ifndef QT_NO_TRANSFORMATIONS
        p->saveWorldMatrix();
        QPaintDeviceMetrics metrics(p->device());
        p->translate( x-ox, y-oy );
        p->scale( scale_factor( metrics.logicalDpiY() ),
                  scale_factor( metrics.logicalDpiY() ) );
        p->drawPixmap( 0, 0, pm );
        p->restoreWorldMatrix();
#else
        p->drawPixmap( x-ox, y-oy, pm );
#endif
        return;
    }

    QRect r( x-ox, y-oy, pm.width(), pm.height() );
    backgroundRegion = backgroundRegion.subtract( r );

    if ( reg ){
        QRegion tmp( *reg );
        tmp.translate( x-ox, y-oy );
        backgroundRegion = backgroundRegion.unite( tmp );
    }
    p->drawPixmap( x-ox , y-oy, pm );
    /* Vendor: a selected image is XORed with an orange fill. */
    if ( to.itemSelected ) {
        Qt::RasterOp rop = p->rasterOp();
        p->setRasterOp( Qt::XorROP );
        p->fillRect( r, QBrush( QColor( 0xfa, 0x84, 0x57 ) ) );
        p->setRasterOp( rop );
    }
}

MyCDQTextWigdet::MyCDQTextWigdet( const QMap<QString, QString> &attr )
{
    widget = 0;
    if ( attr.contains("address") )
#ifdef __mips__
	widget = (QWidget *)attr["address"].toInt();
#else
	sscanf( attr["address"].latin1(), "%p", (void **)&widget );	// NSSPublic.h, WIDGETADDRESS
#endif
    if ( !widget )
	return;
    widget->hide();
    width = height = 0;
    if ( attr.contains("width") )
	width = attr["width"].toInt();
    if ( attr.contains("height") )
	height = attr["height"].toInt();
    if ( width == 0 || height == 0 ) {
	width = widget->width();
	height = widget->height();
    }
    reg = 0;
    place = PlaceInline;
    if ( attr["align"] == "left" )
	place = PlaceLeft;
    else if ( attr["align"] == "right" )
	place = PlaceRight;
    tmpwidth = width;
    width = -1;
}

MyCDQTextWigdet::~MyCDQTextWigdet()
{
}

void MyCDQTextWigdet::realize( QPainter* p )
{
    width = tmpwidth;
    if ( !p || p->device()->devType() != QInternal::Printer )
	return;
    QPaintDeviceMetrics metrics(p->device());
    width = int( width * scale_factor( metrics.logicalDpiX() ) );
    height = int( height * scale_factor( metrics.logicalDpiY() ) );
}

void MyCDQTextWigdet::draw(QPainter* p, int x, int y,
		    int ox, int oy, int , int , int , int ,
		    QRegion& backgroundRegion, const QColorGroup& cg, const MyNMQTextOptions& )
{
    if ( !widget ) {
	p->fillRect( x-ox , y-oy, width, height,  cg.dark() );
	return;
    }

    if ( p->device()->devType() == QInternal::Printer ) {
	p->saveWorldMatrix();
	QPaintDeviceMetrics metrics(p->device());
	p->translate( x-ox, y-oy );
	p->scale( scale_factor( metrics.logicalDpiY() ),
		  scale_factor( metrics.logicalDpiY() ) );
	p->restoreWorldMatrix();
	return;
    }

    QRect r( x-ox, y-oy, widget->width(), widget->height() );
    backgroundRegion = backgroundRegion.subtract( r );
    if ( reg ){
	QRegion tmp( *reg );
	tmp.translate( x-ox, y-oy );
	backgroundRegion = backgroundRegion.unite( tmp );
    }
    widget->move( x-ox, y-oy );
    widget->show();
}

void MyNMQTextHorizontalLine::realize( QPainter* p )
{
    if ( !p || p->device()->devType() != QInternal::Printer )
        return;
    QPaintDeviceMetrics metrics(p->device());
    height = int( height * scale_factor( metrics.logicalDpiY() ) );
}


MyNMQTextHorizontalLine::MyNMQTextHorizontalLine()
{
    height = 8;
}


MyNMQTextHorizontalLine::~MyNMQTextHorizontalLine()
{
}


void MyNMQTextHorizontalLine::draw(QPainter* p, int x, int y,
                                //int ox, int oy, int cx, int cy, int cw, int ch,
                                int ox, int oy, int , int , int , int ,
                                QRegion&, const QColorGroup& cg, const MyNMQTextOptions& to )
{
    QRect r( x-ox, y-oy, width, height);
    to.erase( p, r );
    if ( p->device()->devType() == QInternal::Printer ) {
        QPen oldPen = p->pen();
        p->setPen( QPen( cg.text(), height/8 ) );
        p->drawLine( r.left()-1, y-oy+height/2, r.right()+1, y-oy+height/2 );
        p->setPen( oldPen );
    } else {
        qDrawShadeLine( p, r.left()-1, y-oy+height/2, r.right()+1, y-oy+height/2, cg, TRUE, height/8 );
    }
}

MyNMQTextLineBreak::MyNMQTextLineBreak(const QMap<QString, QString> &attr )
{
    clr = MyCDQTextCustomItem::ClearNone;
    if ( attr.contains("clear") ) {
        QString s = attr["clear"].lower();
        if ( s  == "left" )
            clr = MyCDQTextCustomItem::ClearLeft;
        else if ( s == "right" )
            clr = MyCDQTextCustomItem::ClearRight;
        else if ( s == "both" || s == "all")
            clr = MyCDQTextCustomItem::ClearBoth;
    }
}

MyNMQTextLineBreak::~MyNMQTextLineBreak()
{
}

//************************************************************************

bool MyNMQRichText::space_ = FALSE;


MyNMQRichText::MyNMQRichText( const QString &doc, const QFont& font,
                      const QString& context,
                      int margin, const QMimeSourceFactory* factory,
                      const MyCDQStyleSheet* sheet )
    : MyNMQTextParagraph( 0, new MyNMQTextFormatCollection(),
                      MyNMQTextCharFormat( font, QColor() ), new MyCDQStyleSheetItem(0,"") )
{
    base = (MyCDQStyleSheetItem*)style;
    contxt = context;

    // for access during parsing only
    factory_ = factory? factory : QMimeSourceFactory::defaultFactory();
    // for access during parsing only
    sheet_ = sheet? sheet : (MyCDQStyleSheet*)MyCDQStyleSheet::defaultSheet();

    int pos = 0;

    //set up base style

    base->setDisplayMode(MyCDQStyleSheetItem::DisplayBlock);
    base->setFontFamily( font.family() );
    base->setFontItalic( font.italic() );
    base->setFontUnderline( font.underline() );
    base->setFontWeight( font.weight() );
    base->setFontSize( font.pointSize() );
    base->setLogicalFontSize( 3 );
    base->setMargin( MyCDQStyleSheetItem::MarginAll, margin );

    keep_going = TRUE;
    init( doc, pos );

    // clear references that are no longer needed
    factory_ = 0;
    sheet_ = 0;
}

// constructor for nested text in text (tables, etc.)
MyNMQRichText::MyNMQRichText( const QMap<QString, QString> &attr, const QString &doc, int& pos,
                        const MyCDQStyleSheetItem* basestyle, const MyNMQTextCharFormat& fmt,
                        const QString& context,
                        int margin,  const QMimeSourceFactory* factory, const MyCDQStyleSheet* sheet  )
    :MyNMQTextParagraph( 0, new MyNMQTextFormatCollection(),
                     MyNMQTextCharFormat( fmt ), new MyCDQStyleSheetItem(*basestyle), attr )
{
    base = (MyCDQStyleSheetItem*)style;
    contxt = context;

    // for access during parsing only
    factory_ = factory? factory : QMimeSourceFactory::defaultFactory();
    // for access during parsing only
    sheet_ = sheet? sheet : (MyCDQStyleSheet*)MyCDQStyleSheet::defaultSheet();

    base->setDisplayMode(MyCDQStyleSheetItem::DisplayBlock);
    base->setMargin( MyCDQStyleSheetItem::MarginAll, margin );

    keep_going = FALSE;
    init( doc, pos );

     // clear references that are no longer needed
    factory_ = 0;
    sheet_ = 0;
}


void MyNMQRichText::init( const QString& doc, int& pos )
{
    if ( !flow_ )
        flow_ = new MyNMQTextFlow();

    nullstyle = sheet_->item("");

    valid = TRUE;
    // for access during parsing only
    space_ = FALSE;
    if ( !keep_going )
        parse(this, style, 0, format, doc, pos);
    else  do {
        parse(this, style, 0, format, doc, pos);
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
    b_cache = 0;
}

MyNMQRichText::~MyNMQRichText()
{
    delete base;
    delete flow_;
}

void MyNMQRichText::dump()
{
}

bool MyNMQRichText::isValid() const
{
    return valid;
}

/*!
  Returns the context of the rich text document. If no context has been specified
  in the constructor, a null string is returned.
*/
QString MyNMQRichText::context() const
{
    return contxt;
}

#define ENSURE_ENDTOKEN     if ( curstyle->displayMode() == MyCDQStyleSheetItem::DisplayBlock \
                     || curstyle->displayMode() == MyCDQStyleSheetItem::DisplayListItem ){ \
                    (dummy?dummy:current)->text.append( "\n", fmt ); \
                }

#define CLOSE_TAG (void) eatSpace(doc, pos); \
                int recoverPos = pos; \
                valid = (hasPrefix(doc, pos, QChar('<')) \
                         && hasPrefix(doc, pos+1, QChar('/')) \
                         && eatCloseTag(doc, pos, tagname) ); \
                if (!valid) { \
                    pos = recoverPos; \
                    valid = TRUE; \
                    return TRUE; \
                }

#define PROVIDE_DUMMY   if ( current->child && !dummy ) { \
                    dummy = new MyNMQTextParagraph( current, formats, fmt,  nullstyle ); \
                    MyNMQTextParagraph* it = current->child; \
                    while ( it->next ) \
                        it = it->next; \
                    it->next = dummy; \
                    dummy->prev = it; \
                }

void MyNMQRichText::append( const QString& txt, const QMimeSourceFactory* factory, const MyCDQStyleSheet* sheet  )
{
    // for access during parsing only
    factory_ = factory? factory : QMimeSourceFactory::defaultFactory();
    // for access during parsing only
    sheet_ = sheet? sheet : (MyCDQStyleSheet*)MyCDQStyleSheet::defaultSheet();
    // for access during parsing only
    space_ = FALSE;
    int pos = 0;
    lastChild()->invalidateLayout(); // fix bottom border
    parse( this, style, 0, format, txt, pos );
    // clear references that are no longer needed
    factory_ = 0;
    sheet_ = 0;
}


bool MyNMQRichText::parse (MyNMQTextParagraph* current, const MyCDQStyleSheetItem* curstyle, MyNMQTextParagraph* dummy,
                       MyNMQTextCharFormat fmt, const QString &doc, int& pos, MyCDQStyleSheetItem::WhiteSpaceMode wsm )
{
    if ( wsm != MyCDQStyleSheetItem::WhiteSpacePre && !space_)
        space_ = !eatSpace(doc, pos);
    while ( valid && pos < int(doc.length() )) {
        int beforePos = pos;
        if (hasPrefix(doc, pos, QChar('<')) ){
            if (hasPrefix(doc, pos+1, QChar('/'))) {
                ENSURE_ENDTOKEN
                if ( curstyle->isAnchor() ) {
                    PROVIDE_DUMMY
                    (dummy?dummy:current)->text.append( "", fmt );
                }
                return TRUE;
            }
            QMap<QString, QString> attr;
            bool emptyTag = FALSE;
            QString tagname = parseOpenTag(doc, pos, attr, emptyTag);

            const MyCDQStyleSheetItem* nstyle = sheet_->item(tagname);
            if ( nstyle && !nstyle->selfNesting() && ( tagname == curstyle->name() ) ) {
                pos = beforePos;
                ENSURE_ENDTOKEN
                return FALSE;
            }
            if ( nstyle && !nstyle->allowedInContext( curstyle ) ) {
                QString msg;
                msg.sprintf( "QText Warning: Document not valid ( '%s' not allowed in '%s' #%d)",
                         tagname.ascii(), current->style->name().ascii(), pos);
                sheet_->error( msg );
                pos = beforePos;
                ENSURE_ENDTOKEN
                return FALSE;
            }
            if ( !nstyle ) {
                if ( emptyTag )
                    continue;
                nstyle = nullstyle;
            }

            MyCDQTextCustomItem* custom = sheet_->tag( tagname, attr, contxt, *factory_ , emptyTag );
            if ( custom || tagname == "br") {
                PROVIDE_DUMMY
                if ( !custom && !attr.isEmpty() )
                    custom = new MyNMQTextLineBreak( attr );
                if ( custom ) {
                    (dummy?dummy:current)->text.append( "", fmt.makeTextFormat( nstyle, attr, custom ) );
                    if ( custom->ownLine() && custom->placeInline() ) {
                        (dummy?dummy:current)->text.append( "\n", fmt ) ;
                        if ( wsm != MyCDQStyleSheetItem::WhiteSpacePre )
                            eatSpace(doc, pos);
                        space_ = FALSE;
                    }
                } else {// br
                    (dummy?dummy:current)->text.append( "\n", fmt ) ;
                    if ( wsm != MyCDQStyleSheetItem::WhiteSpacePre )
                        eatSpace(doc, pos);
                    space_ = FALSE;
                }
            }
	    else if ( tagname == "title" ) {
		QString title;
		while ( pos < (int)doc.length() ) {
		    if ( hasPrefix( doc, pos, QChar('<') ) && 
			    hasPrefix( doc, pos+1, QChar('/') ) &&
			    parseCloseTag( doc, pos ) == "title" )
			break;
		    title += doc[ pos ];
		    ++pos;
		}
		attr.replace( "title", title );
		attributes_ = attr;
	    }
            else if ( tagname == "table" ) {
                PROVIDE_DUMMY
                int reserved_id = qt_text_paragraph_id++;
                MyNMQTextCharFormat nfmt( fmt.makeTextFormat( nstyle, attr ) );
                custom = parseTable( attr, nfmt, doc, pos );
                (dummy?dummy:current)->text.append( "", fmt.makeTextFormat( nstyle, attr, custom ) );
                (dummy?dummy:current)->text.append( "\n", fmt ) ;
                if ( custom->placeInline() ) {
                    // inline tables need to be at the end of a paragraph for proper selection handling
                    if ( !current->text.isEmpty() ){
                        dummy = new MyNMQTextParagraph( current, formats, fmt, nullstyle );
                        dummy->id = reserved_id;
                        dummy->text = current->text;
                        current->text.clear();
                        current->child = dummy;
                    }
                    dummy = 0;
                }
                CLOSE_TAG
                (void ) eatSpace( doc, pos );
                space_ = FALSE;
            }
            else if (nstyle->displayMode() == MyCDQStyleSheetItem::DisplayBlock
                || nstyle->displayMode() == MyCDQStyleSheetItem::DisplayListItem
                || nstyle->displayMode() == MyCDQStyleSheetItem::DisplayNone
                ) {

                if ( !current->text.isEmpty() ){
                    dummy = new MyNMQTextParagraph( current, formats, fmt, nullstyle );
                    dummy->text = current->text;
                    dummy->text.append( "\n", fmt );
                    current->text.clear();
                    current->child = dummy;
                }

                MyNMQTextParagraph* subparagraph = new MyNMQTextParagraph( current, formats, fmt.makeTextFormat(nstyle,attr), nstyle, attr );

                if ( current == this && !child && text.isEmpty() )
                    attributes_ = attr; // propagate attributes

                bool recover = FALSE;
                space_ = FALSE;
                if (parse( subparagraph, nstyle, 0, subparagraph->format, doc, pos,
                           nstyle->whiteSpaceMode() != MyCDQStyleSheetItem::WhiteSpaceNormal?
                           nstyle->whiteSpaceMode() : wsm) ) {
                    (void) eatSpace(doc, pos);
                    int recoverPos = pos;
                    valid = (hasPrefix(doc, pos, QChar('<'))
                             && hasPrefix(doc, pos+1, QChar('/'))
                             && eatCloseTag(doc, pos, tagname) );
                    // sloppy mode, warning was done in eatCloseTag
                    if (!valid) {
                        pos = recoverPos;
                        valid = TRUE;
                        recover = TRUE;
                    }
                }
                if ( subparagraph->style->displayMode() == MyCDQStyleSheetItem::DisplayNone ) {
                    // delete invisible paragraphs
                    delete subparagraph;
                } else {
                    // connect visible paragraphs
                    if ( !current->child )
                        current->child = subparagraph;
                    else {
                        MyNMQTextParagraph* it = current->child;
                        while ( it->next )
                            it = it->next;
                        it->next = subparagraph;
                        subparagraph->prev = it;
                    }
                    dummy = 0;
                }

                if ( recover ) {
                    ENSURE_ENDTOKEN
                    return TRUE; // sloppy, we could return FALSE to abort
                }
                (void) eatSpace(doc, pos);
                space_ = FALSE;
            }
            else { // containers and empty tags
                if ( parse( current, nstyle, dummy, fmt.makeTextFormat(nstyle, attr), doc, pos,
                            nstyle->whiteSpaceMode() != MyCDQStyleSheetItem::WhiteSpaceNormal?
                            nstyle->whiteSpaceMode() : wsm) ) {
                    CLOSE_TAG
                    if ( current->child && current->lastChild()->style == nullstyle )
                        dummy = current->lastChild();
                    else
                        dummy = 0;
                    if ( wsm != MyCDQStyleSheetItem::WhiteSpacePre && !space_ )
                        space_ = !eatSpace( doc, pos ); // start of line, eat space
                }
            }
        }
        else { // plain text
            if ( current->child && !dummy ) {
                dummy = new MyNMQTextParagraph( current, formats, fmt,  nullstyle );
                MyNMQTextParagraph* it = current->child;
                while ( it->next )
                    it = it->next;
                it->next = dummy;
                dummy->prev = it;
            }
            QString word = parsePlainText( doc, pos, wsm, TRUE );
            if (valid){
                (dummy?dummy:current)->text.append( word, fmt );
                space_ = word[(int)word.length()-1] != ' ';
            }
        }
    }
    ENSURE_ENDTOKEN
    return TRUE;
}

static bool qt_is_cell_in_use( QList<MyNMQTextTableCell>& cells, int row, int col )
{
    for ( MyNMQTextTableCell* c = cells.first(); c; c = cells.next() ) {
        if ( row >= c->row() && row < c->row() + c->rowspan()
             && col >= c->column() && col < c->column() + c->colspan() )
            return TRUE;
    }
    return FALSE;
}

MyCDQTextCustomItem* MyNMQRichText::parseTable( const QMap<QString, QString> &attr, const MyNMQTextCharFormat &fmt, const QString &doc, int& pos )
{

    MyNMQTextTable* table = new MyNMQTextTable( attr );
    int row = -1;
    int col = -1;

    QString rowbgcolor;
    QString rowalign;
    QString tablebgcolor = attr["bgcolor"];

    QList<MyNMQTextTableCell> multicells;

    QString tagname;
    (void) eatSpace(doc, pos);
    while ( valid && pos < int(doc.length() )) {
        int beforePos = pos;
        if (hasPrefix(doc, pos, QChar('<')) ){
            if (hasPrefix(doc, pos+1, QChar('/'))) {
                tagname = parseCloseTag( doc, pos );
                if ( tagname == "table" ) {
                    pos = beforePos;
                    return table;
                }
            } else {
                QMap<QString, QString> attr2;
                bool emptyTag = FALSE;
                tagname = parseOpenTag( doc, pos, attr2, emptyTag );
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
                        const MyCDQStyleSheetItem* s = sheet_->item(tagname);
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
                        MyNMQTextTableCell* cell  = new MyNMQTextTableCell( table, row, col,
                              attr2, s,
                              fmt.makeTextFormat( s, attr2, 0 ),
                              contxt, *factory_, sheet_, doc, pos );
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

bool MyNMQRichText::eatSpace(const QString& doc, int& pos, bool includeNbsp )
{
    int old_pos = pos;
    while (pos < int(doc.length()) && (doc.unicode())[pos].isSpace() && ( includeNbsp || (doc.unicode())[pos] != QChar(0x00a0U) ) )
        pos++;
    return old_pos < pos;
}

bool MyNMQRichText::eat(const QString& doc, int& pos, QChar c)
{
    valid = valid && (bool) ((doc.unicode())[pos] == c);
    if (valid)
        pos++;
    return valid;
}

bool MyNMQRichText::lookAhead(const QString& doc, int& pos, QChar c)
{
    return ((doc.unicode())[pos] == c);
}

static QMap<QCString, QChar> *html_map = 0;
static void qt_cleanup_html_map()
{
    delete html_map;
    html_map = 0;
}

// Avoid bloat from excessive inlining.
static void map_insert(QMap<QCString, QChar>* map, const char* str, const QChar& ch)
{
    map->insert(str,ch);
}

// static ####################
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

QChar MyNMQRichText::parseHTMLSpecialChar(const QString& doc, int& pos)
{
    QCString s;
    pos++;
    int recoverpos = pos;
    while ( pos < int(doc.length()) && (doc.unicode())[pos] != ';' && !(doc.unicode())[pos].isSpace() && pos < recoverpos + 6) {
        /* Vendor quirk: U+0888 is dropped here too (see parseWord). */
        if ( !( (doc.unicode())[pos] == QChar( (ushort)0x0888 ) ) )
            s += (doc.unicode())[pos];
        pos++;
    }
    if ((doc.unicode())[pos] != ';' && !(doc.unicode())[pos].isSpace() ) {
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

QString MyNMQRichText::parseWord(const QString& doc, int& pos, bool insideTag, bool lower)
{
    QString s;

    if ((doc.unicode())[pos] == '"') {
        pos++;
        while ( pos < int(doc.length()) && (doc.unicode())[pos] != '"' ) {
            /* Vendor quirk: U+0888 is dropped from words (both loops). */
            if ( !( (doc.unicode())[pos] == QChar( 0x88, 0x08 ) ) )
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
                if ( !( (doc.unicode())[pos] == QChar( 0x88, 0x08 ) ) )
                    s += (doc.unicode())[pos];
                pos++;
            }
        }
        if (lower)
            s = s.lower();
    }
    valid = valid && pos <= int(doc.length());

    return s;
}

QString MyNMQRichText::parsePlainText(const QString& doc, int& pos, MyCDQStyleSheetItem::WhiteSpaceMode wsm, bool justOneWord)
{
    QString s;
    while( pos < int(doc.length()) &&
           (doc.unicode())[pos] != '<' ) {
        if (isBreakable( doc.unicode() + pos, pos < int(doc.length()-1) ) && (doc.unicode())[pos] != QChar(0x00a0U) ){

            if ( wsm == MyCDQStyleSheetItem::WhiteSpacePre ) {
                if ( (doc.unicode())[pos] == ' ' )
                    s += QChar(0x00a0U);
                else if ( !( (doc.unicode())[pos] == QChar( (ushort)0x0888 ) ) ) /* vendor: see parseWord */
                    s += (doc.unicode())[pos];
            }
            else { // non-pre mode: collapse whitespace except nbsp
                if( (doc.unicode())[pos].isSpace() ) {
                    while ( pos+1 < int(doc.length() ) &&
                            (doc.unicode())[pos+1].isSpace()  && (doc.unicode())[pos+1] != QChar(0x00a0U) )
                        pos++;
                    if ( wsm == MyCDQStyleSheetItem::WhiteSpaceNoWrap )
                        s += QChar(0x00a0U);
                    else
                        s += ' ';
                } else if ( !( (doc.unicode())[pos] == QChar( (ushort)0x0888 ) ) ) {
                    s += (doc.unicode())[pos];
                }
            }
            pos++;
            if ( justOneWord )
                return s;
        }
        else if ( (doc.unicode())[pos] == '&') {
                s += parseHTMLSpecialChar( doc, pos );
                /* Vendor change: an entity also ends a word (Qt reads on). */
                if ( justOneWord )
                    return s;
        }
        else {
            if ( !( (doc.unicode())[pos] == QChar( (ushort)0x0888 ) ) )
                s += (doc.unicode())[pos];
            pos++;
        }
    }
    valid = valid && pos <= int(doc.length());
    return s;
}

bool MyNMQRichText::hasPrefix(const QString& doc, int pos, QChar c)
{
    if ( pos >= (int)doc.length() )
        return FALSE;
    return valid && (doc.unicode())[pos] ==c;
}

bool MyNMQRichText::hasPrefix(const QString& doc, int pos, const QString& s)
{
    if ( pos + s.length() >= doc.length() )
        return FALSE;
    for (int i = 0; i < int(s.length()); i++) {
        if ((doc.unicode())[pos+i] != s[i])
            return FALSE;
    }
    return TRUE;
}

QString MyNMQRichText::parseOpenTag(const QString& doc, int& pos,
                                  QMap<QString, QString> &attr, bool& emptyTag)
{
    emptyTag = FALSE;
    pos++;
    if ( hasPrefix(doc, pos, '!') ) {
        if ( hasPrefix( doc, pos+1, "--")) {
            pos += 3;
            // eat comments
            QString pref = QString::fromLatin1("-->");
            while ( valid && !hasPrefix(doc, pos, pref )
                        && pos < int(doc.length()) )
                pos++;
            if ( valid && hasPrefix(doc, pos, pref ) ) {
                pos += 3;
                eatSpace(doc, pos, TRUE);
            }
            else
                valid = FALSE;
            emptyTag = TRUE;
            return QString::null;
        }
        else {
            // eat strange internal tags
            while ( valid && !hasPrefix(doc, pos, QChar('>')) && pos < int(doc.length()) )
                pos++;
            if ( valid && hasPrefix(doc, pos, QChar('>')) ) {
                pos++;
                eatSpace(doc, pos, TRUE);
            }
            else
                valid = FALSE;
            return QString::null;
        }
    }

    QString tag = parseWord(doc, pos, TRUE, TRUE);
    eatSpace(doc, pos, TRUE);
    static QString term = QString::fromLatin1("/>");
    static QString s_true = QString::fromLatin1("true");

    while (valid && !lookAhead(doc, pos, '>')
            && ! (emptyTag = hasPrefix(doc, pos, term) ))
    {
        QString key = parseWord(doc, pos, TRUE, TRUE);
        eatSpace(doc, pos, TRUE);
        if ( key.isEmpty()) {
            // error recovery
            while ( pos < int(doc.length()) && !lookAhead(doc, pos, '>'))
                pos++;
            break;
        }
        QString value;
        if (hasPrefix(doc, pos, QChar('=')) ){
            pos++;
            eatSpace(doc, pos);
            value = parseWord(doc, pos, TRUE, FALSE);
        }
        else
            value = s_true;
        attr.insert(key, value );
        eatSpace(doc, pos, TRUE);
    }

    if (emptyTag) {
        eat(doc, pos, '/');
        eat(doc, pos, '>');
    }
    else
        eat(doc, pos, '>');

    return tag;
}

QString MyNMQRichText::parseCloseTag( const QString& doc, int& pos )
{
    pos++;
    pos++;
    QString tag = parseWord(doc, pos, TRUE, TRUE);
    eatSpace(doc, pos, TRUE);
    eat(doc, pos, '>');
    return tag;
}

bool MyNMQRichText::eatCloseTag(const QString& doc, int& pos, const QString& open)
{
    QString tag = parseCloseTag( doc, pos );
    if (!valid) {
        QString msg;
        msg.sprintf( "QText Warning: Document not valid ( '%s' not closing #%d)", open.ascii(), pos);
        sheet_->error( msg );
        valid = TRUE;
    }
    valid = valid && tag == open;
    if (!valid) {
        QString msg;
        msg.sprintf( "QText Warning: Document not valid ( '%s' not closed before '%s' #%d)",
                     open.ascii(), tag.ascii(), pos);
        sheet_->error( msg );
    }
    return valid;
}

void MyNMQRichText::draw(QPainter* p, int x, int y,
                      int ox, int oy, int cx, int cy, int cw, int ch,
                      QRegion& backgroundRegion, const QColorGroup& cg, const MyNMQTextOptions& to )
{
    MyNMQRichTextFormatter tc( *this );
    MyNMQTextParagraph* b = this;
    while ( b ) {
        tc.gotoParagraph( p, b );
        do {
            tc.makeLineLayout( p );
            QRect geom( tc.lineGeometry() );
            if ( geom.bottom()+y > cy && geom.top()+y < cy+ch )
                tc.drawLine( p, ox-x, oy-y, cx-x, cy-y, cw, ch, backgroundRegion, cg, to );
        }
        while ( tc.gotoNextLine( p ) );
        b = tc.paragraph->nextInDocument();
    }
    flow()->drawFloatingItems( p, ox-x, oy-y, cx-x, cy-y, cw, ch, backgroundRegion, cg, to );
}


void MyNMQRichText::doLayout( QPainter* p, int nwidth ) {
    MyNMQRichTextFormatter fc( *this );
    invalidateLayout();
    flow()->initialize( nwidth );
    fc.initParagraph( p, this );
    fc.updateLayout( p );
}

QString MyNMQRichText::anchorAt( const QPoint& pos ) const
{
    MyNMQRichTextIterator it( *((MyNMQRichText*)this) );
    it.goTo( pos );
    return it.format()->anchorHref();
}


/*
  Returns the paragraph right before \a y. Fast through caching.
 */
MyNMQTextParagraph* MyNMQRichText::getParBefore( int y ) const
{
    MyNMQTextParagraph* b = dirty?0:b_cache;
    if ( !b ) {
        b = (MyNMQTextParagraph*)this;
        while ( b->child )
            b = b->child;
    }
    while ( b->ypos > y  && b->prevInDocument() )
        b = b->prevInDocument();
    while ( b->ypos + b->height < y && b->nextInDocument() )
        b = b->nextInDocument();
    MyNMQRichText* that = (MyNMQRichText*) this;
    that->b_cache = b;
    return b;
}

bool operator==( const MyNMQtTriple &t1, const MyNMQtTriple &t2 )
{
    return (t1.a == t2.a) && (t1.b == t2.b) && (t1.c == t2.c);
}

bool operator!=( const MyNMQtTriple &t1, const MyNMQtTriple &t2 )
{
    return (t1.a != t2.a) || (t1.b != t2.b) || (t1.c != t2.c);
}
bool operator<( const MyNMQtTriple &t1, const MyNMQtTriple &t2 )
{
    if ( t1.a != t2.a )
        return t1.a < t2.a;
    else if ( t1.b != t2.b )
        return t1.b < t2.b;
    else if ( t1.c != t2.c )
        return t1.c < t2.c;
    return FALSE;
}

bool operator>=( const MyNMQtTriple &t1, const MyNMQtTriple &t2 )
{
    if ( t1.a != t2.a )
        return t1.a > t2.a;
    else if ( t1.b != t2.b )
        return t1.b > t2.b;
    else if ( t1.c != t2.c )
        return t1.c > t2.c;
    return TRUE;
}

MyNMQRichTextIterator::MyNMQRichTextIterator(MyNMQRichText& document )
    : doc( document ), fc( document )
{
    stack.setAutoDelete( TRUE );
    fc.gotoParagraph( 0, &document );
    dirty = TRUE;
}

MyNMQtTriple MyNMQRichTextIterator::position() const
{
    return (stack.getLast()?stack.getLast()->fc: fc).position();
}

bool MyNMQRichTextIterator::right( bool doFormat )
{
    if ( !doFormat )
        dirty = TRUE;
    else if ( dirty )
        update();
    MyNMQRichTextFormatter* f = stack.getLast()?&stack.getLast()->fc: &fc;

    MyCDQTextCustomItem* c = f->format()->customItem();
    if ( c && c->isTable() && c->placeInline() ) {
        MyNMQTextTable* table = (MyNMQTextTable*) c;
        if ( !table->cells.isEmpty() ) {
            Item* item = new Item( *f, table->cells );
            stack.append( item );
            MyNMQTextTableCell* cell = item->it.current();
            item->fc = MyNMQRichTextFormatter( *cell->richText() );
            item->fc.gotoParagraph( 0, cell->richText() );
            return TRUE;
        }
    }
    bool ok = doFormat?f->rightOneItem():f->lazyRightOneItem();
    while ( !ok && !stack.isEmpty() ) {
        Item* item = stack.getLast();
        ++item->it;
        if ( item->it.current() ) {
            MyNMQTextTableCell* cell = item->it.current();
            item->fc = MyNMQRichTextFormatter( *cell->richText() );
            item->fc.gotoParagraph( 0, cell->richText() );
            ok = TRUE;
            break;
        }
        stack.removeLast();
        f = stack.getLast()?&stack.getLast()->fc: &fc;
        ok = doFormat?f->rightOneItem():f->lazyRightOneItem();
    }
    return ok;
}

QString MyNMQRichTextIterator::text() const
{
    const MyNMQRichTextFormatter& f = stack.getLast()?stack.getLast()->fc:fc;
    if ( f.current < f.paragraph->text.length() )
        return f.paragraph->text.charAt( f.current );
    return QString::null;
}

MyNMQTextCharFormat* MyNMQRichTextIterator::format() const
{
    const MyNMQRichTextFormatter& f = stack.getLast()?stack.getLast()->fc:fc;
    return f.format();
}

QRect MyNMQRichTextIterator::lineGeometry() const
{
    if ( dirty ) {
        MyNMQRichTextIterator* that = (MyNMQRichTextIterator*) this;
        that->update();
    }
    QRect geom( fc.lineGeometry() );
    const MyNMQRichTextFormatter* f = &fc;
    QListIterator<Item> it( stack );
    while ( it.current() ) {
        Item* item = it.current();
        ++it;
        MyNMQTextTable* table = (MyNMQTextTable*)f->format()->customItem();
        MyNMQTextTableCell* cell = item->it.current();
        QRect r( item->fc.lineGeometry() );
        geom.setRect( geom.x() + f->currentx + table->outerborder + r.x() + cell->geometry().x(),
                      geom.y() + f->base - table->height + table->outerborder + r.y() + cell->geometry().y(),
                      r.width(), r.height() );
        f = &item->fc;
    }
    return geom;
}


bool MyNMQRichTextIterator::goTo( const QPoint& pos )
{
    dirty = FALSE;
    stack.clear();
    int x = pos.x();
    int y = pos.y();
    bool within = fc.goTo( 0, x, y );
    MyNMQRichTextFormatter* f = &fc;
    MyCDQTextCustomItem* c = f->format()->customItem();
    while ( c && c->isTable() && c->placeInline() ) {
        MyNMQTextTable* table = (MyNMQTextTable*) c;
        if ( table->cells.isEmpty() )
            return FALSE;
        QRect geom( f->lineGeometry() );
        x -= geom.x() + f->currentx;
        y -= geom.y() + f->base - table->height;
        Item* item = new Item( *f, table->cells );
        stack.append( item );
        while ( !item->it.atLast() ) {
            QPoint p( x - table->outerborder, y - table->outerborder );
            QRect r( item->it.current()->geometry() );
            if ( r.contains( p ) )
                break;
            ++item->it;
        }
        MyNMQTextTableCell* cell = item->it.current();
        item->fc = MyNMQRichTextFormatter( *cell->richText() );
        x -= table->outerborder + cell->geometry().x();
        y -= table->outerborder + cell->geometry().y();
        within = item->fc.goTo( 0, x, y );
        f = &item->fc;
        c = f->format()->customItem();
    }
    return within;
}

void MyNMQRichTextIterator::goTo( const MyNMQtTriple& pos )
{
    MyNMQtTriple rawpos = pos; rawpos.c = 0;
    stack.clear();
    fc.gotoParagraph( 0, &doc );
    while ( position() < rawpos && right( FALSE ) ) { }
    MyNMQRichTextFormatter& f = stack.getLast()?stack.getLast()->fc: fc;
    f.currentoffset = pos.c;
}

void MyNMQRichTextIterator::update()
{
    fc.update();
    for ( Item* i = stack.first(); i; i = stack.next() )
        i->fc.update();
    dirty = FALSE;
}

void MyNMQTextParagraph::invalidateLayout()
{
    dirty = TRUE;
    MyNMQTextParagraph* b = child;
    while ( b ) {
        b->dirty = TRUE;
        b->invalidateLayout();
        b = b->next;
    }
}

MyCDQStyleSheetItem::ListStyle MyNMQTextParagraph::listStyle()
{
    QString s =  attributes()["type"];

    if ( !s )
        return style->listStyle();
    else {
        QCString sl = s.latin1();
        if ( sl == "1" )
            return MyCDQStyleSheetItem::ListDecimal;
        else if ( sl == "a" )
            return MyCDQStyleSheetItem::ListLowerAlpha;
        else if ( sl == "A" )
            return MyCDQStyleSheetItem::ListUpperAlpha;
        sl = sl.lower();
        if ( sl == "square" )
            return MyCDQStyleSheetItem::ListSquare;
        else if ( sl == "disc" )
                return MyCDQStyleSheetItem::ListDisc;
        else if ( sl == "circle" )
            return MyCDQStyleSheetItem::ListCircle;
    }
    return style->listStyle();
}


int MyNMQTextParagraph::numberOfSubParagraph( MyNMQTextParagraph* subparagraph, bool onlyListItems)
{
    MyNMQTextParagraph* it = child;
    int i = 1;
    if ( attributes_.contains( "start" ) )
        i = attributes_["start"].toInt();

    while ( it && it != subparagraph ) {
        if ( !onlyListItems || it->style->displayMode() == MyCDQStyleSheetItem::DisplayListItem )
            ++i;
        it = it->next;
    }
    return i;
}

MyNMQTextParagraph::MyNMQTextParagraph( MyNMQTextParagraph* p, MyNMQTextFormatCollection* formatCol, const MyNMQTextCharFormat& fmt,
              const MyCDQStyleSheetItem *stl, const QMap<QString, QString> &attr )
    : parent( p ), formats( formatCol ), format( fmt ), text( formatCol ), style ( stl ), attributes_( attr )
{
    init();
}


MyNMQTextParagraph::MyNMQTextParagraph( MyNMQTextParagraph* p, MyNMQTextFormatCollection* formatCol, const MyNMQTextCharFormat& fmt,
              const MyCDQStyleSheetItem *stl )
    : parent( p ), formats( formatCol ), format( fmt ), text( formats ), style ( stl )
{
    init();
}


void MyNMQTextParagraph::init()
{
    id = qt_text_paragraph_id++;

    child = next = prev = 0;
    height = ypos = 0;
    dirty = TRUE;
    selected = FALSE;
    flow_ = 0;
    if ( parent )
        flow_ = parent->flow();

    align = MyCDQStyleSheetItem::Undefined;

    if ( attributes_.contains("align") ) {
        QString s = attributes_["align"].lower();
        if ( s  == "center" )
            align = Qt::AlignCenter;
        else if ( s == "right" )
            align = Qt::AlignRight;
        else
            align = Qt::AlignLeft;
    }

    clear = MyCDQTextCustomItem::ClearNone;
    if ( attributes_.contains("clear") ) {
        QString s = attributes_["clear"].lower();
        if ( s  == "left" )
            clear = MyCDQTextCustomItem::ClearLeft;
        else if ( s == "right" )
            clear = MyCDQTextCustomItem::ClearRight;
        else if ( s == "both" || s == "all")
            clear = MyCDQTextCustomItem::ClearBoth;
    }
}

MyNMQTextParagraph::~MyNMQTextParagraph()
{
    while ( child ) {
        MyNMQTextParagraph* tmp = child;
        child = child->next;
        delete tmp;
    }
}

int MyNMQTextParagraph::labelMargin() const
{
    if ( style->displayMode() != MyCDQStyleSheetItem::DisplayListItem )
        return 0;
    QFontMetrics fm( format.font() );
    return fm.width( QString::fromLatin1("123. ") );
}


MyNMQTextParagraph* MyNMQTextParagraph::nextInDocument() const
{
    if ( next  ) {
        MyNMQTextParagraph* b = next;
        while ( b->child )
            b = b->child;
        return b;
    }
    if ( parent ) {
        return parent->nextInDocument();
    }
    return 0;
}

MyNMQTextParagraph* MyNMQTextParagraph::prevInDocument() const
{
    if ( prev ){
        MyNMQTextParagraph* b = prev;
        while ( b->child ) {
            b = b->child;
            while ( b->next )
                b = b->next;
        }
        return b;
    }
    if ( parent ) {
        return parent->prevInDocument();
    }
    return 0;
}

MyNMQTextParagraph* MyNMQTextParagraph::lastChild() const
{
    if ( !child )
        return (MyNMQTextParagraph*) this;
    MyNMQTextParagraph* b = child;
    while ( b->next )
        b = b->next;
    return b->lastChild();
}

MyNMQTextFlow* MyNMQTextParagraph::flow() const
{
    return flow_;
}

MyNMQTextRichString::MyNMQTextRichString( MyNMQTextFormatCollection* fmt )
    : formats( fmt )
{
    items = 0;
    len = 0;
    store = 0;
}

MyNMQTextRichString::~MyNMQTextRichString()
{
    clear();
}

void MyNMQTextRichString::clear()
{
    for (int i = 0; i < len; ++i )
        formats->unregisterFormat( *items[i].format );
    if ( items )
        delete [] items;
    items = 0;
    len = 0;
    store = 0;
}


void MyNMQTextRichString::remove( int index, int lgth )
{
    for (int i = 0; i < lgth; ++i )
        formats->unregisterFormat( *formatAt( index + i ) );

    int olen = length();
    if ( index + lgth >= olen ) {               // range problems
        if ( index < olen ) {                   // index ok
            setLength( index );
        }
    } else if ( lgth != 0 ) {
//      memmove( items+index, items+index+lgth,
//               sizeof(Item)*(olen-index-lgth) );
        for (int i = index; i < olen-lgth; ++i)
            items[i] = items[i+lgth];
        setLength( olen-lgth );
    }
}

void MyNMQTextRichString::insert( int index, const QString& c, const MyNMQTextCharFormat& form )
{
    MyNMQTextCharFormat* f = formats->registerFormat( form );

    if ( index >= len ) {                       // insert after end
        setLength( index+1 );
    } else {                                    // normal insert
//      int olen = len;
        int nlen = len + 1;
        setLength( nlen );
//      memmove( items+index+1, items+index,
//               sizeof(Item)*(olen-index) );
        for (int i = len-1; i > index; --i)
            items[i] = items[i-1];
    }

    items[index].c = c;
    items[index].format = f;
    items[index].width = -1;
}


QString& MyNMQTextRichString::getCharAt( int index )
{
    items[index].width = -1;
    return items[index].c;
}

void MyNMQTextRichString::setLength( int l )
{
    if ( l <= store ) {
        len = l; // TODO shrinking
        return;
    } else {
        store = QMAX( l*2, 40 );
        Item* newitems = new Item[store]; // TODO speedup using new char(....)
//      if ( items )
//          memcpy( newitems, items, sizeof(Item)*len );
        for (int i = 0; i < len; ++i )
            newitems[i] = items[i];
        if ( items )
            delete [] items;
        items = newitems;
        len = l;
    }
}

/* Not identical: the operand order of one or two instructions. */
MyNMQTextRichString::MyNMQTextRichString( const MyNMQTextRichString &other )
{
    formats = other.formats;
    len = other.len;
    items = 0;
    store = 0;
    if ( len ) {
        store = QMAX( len, 40 );
        items = new Item[ store ];
//      memcpy( items, other.items, sizeof(Item)*len );
        for (int i = 0; i < len; ++i ) {
            items[i] = other.items[i];
            items[i].format->ref();
        }
    }
}

MyNMQTextRichString& MyNMQTextRichString::operator=( const MyNMQTextRichString &other )
{
    clear();
    formats = other.formats;
    len = other.len;
    items = 0;
    store = 0;
    if ( len ) {
        items = new Item[ len ];
        store = len;
//      memcpy( items, other.items, sizeof(Item)*len );
        for (int i = 0; i < len; ++i ) {
            items[i] = other.items[i];
            items[i].format->ref();
        }
    }
    return *this;
}


MyNMQRichTextFormatter::MyNMQRichTextFormatter(MyNMQRichText& document )
{
    doc = &document;
    paragraph = doc;
    first = y_ = width = widthUsed = height = base = fill = 0;
    last = first - 1;
    current = currentx = currentoffset = currentoffsetx = 0;
    lmargin = rmargin = 0;
    static_lmargin = static_rmargin = 0;
    currentasc  = currentdesc = 0;
    formatinuse = 0;
    xscale = yscale = 1;
}
MyNMQRichTextFormatter::~MyNMQRichTextFormatter()
{
}

/*
  Like gotoParagraph() but also initializes the paragraph
  (i.e. setting the cached values in the paragraph to the cursor's
  settings and not vice versa.

 */
void MyNMQRichTextFormatter::initParagraph( QPainter* p, MyNMQTextParagraph* b )
{
        b->ypos = y_;
        b->height = 0;
        while ( b->child  ) {
            b->child->ypos = b->ypos;
            b = b->child;
        }
        gotoParagraph( p, b );
}

void MyNMQRichTextFormatter::gotoParagraph( QPainter* p, MyNMQTextParagraph* b )
{
    if ( !formatinuse ) { // ### a bit hacky
        if ( p && p->device()->devType() == QInternal::Printer ) {
            QPaintDeviceMetrics metrics(p->device());
            xscale = scale_factor( metrics.logicalDpiX() );
            yscale = scale_factor( metrics.logicalDpiY() );
        }
    }

    if ( !b )
        return;
    while ( b->child ) {
        b = b->child;
    }

    paragraph = b;
    flow = paragraph->flow();
    if ( paragraph->text.isEmpty() )
        paragraph->text.append( " ", paragraph->format );

    first = y_ = width = widthUsed = height = base = fill = 0;
    last = first - 1;


    y_ =  b->ypos;
    int m =  int(b->topMargin() * yscale);
    flow->adjustFlow( y_, widthUsed, m ) ;

    y_ += m;

    static_lmargin = int(paragraph->totalMargin( MyCDQStyleSheetItem::MarginLeft ) * xscale);
    static_rmargin = int(paragraph->totalMargin( MyCDQStyleSheetItem::MarginRight ) * xscale);
    static_labelmargin = int(paragraph->totalLabelMargin() * xscale);

    alignment = paragraph->alignment();

    width = flow->width;

    int mm = adjustHorizontalMargins( paragraph->clear );
    if ( mm ) {
        flow->adjustFlow( y_, widthUsed, mm + m ) ;
        y_ += mm + m;
    }

    current = 0;

    currentx = lmargin;
    currentoffset = 0;
    currentoffsetx = 0;
    updateCharFormat( p );

}


int MyNMQRichTextFormatter::adjustHorizontalMargins( MyCDQTextCustomItem::Clear clear )
{
    int m = 0;
    lmargin = flow->adjustLMargin( y_ + m, static_lmargin, int(4*xscale) );
    if ( clear == MyCDQTextCustomItem::ClearLeft ||
         clear == MyCDQTextCustomItem::ClearBoth ) {
        while ( lmargin > static_lmargin ) {
            m += int( QMAX( xscale, 1 ) );
            lmargin = flow->adjustLMargin( y_ + m, static_lmargin, int(4*xscale) );
        }
    }
    lmargin += static_labelmargin;
    rmargin = flow->adjustRMargin( y_ + m, static_rmargin, int(4*xscale) );
    if ( clear == MyCDQTextCustomItem::ClearRight ||
         clear == MyCDQTextCustomItem::ClearBoth ) {
        while ( rmargin > static_rmargin ) {
            m += int( QMAX( xscale, 1 ) );
            rmargin = flow->adjustRMargin( y_ + m, static_rmargin, int(4*xscale) );
        }
    }
    return m;
}

void MyNMQRichTextFormatter::update( QPainter* p )
{
    int i = current;
    int io = currentoffset;
    gotoParagraph( p, paragraph );
    makeLineLayout( p );
    gotoLineStart( p );
    while ( current < i  && rightOneItem( p ) ) { }
    while ( currentoffset < io )
        right( p );
}


bool MyNMQRichTextFormatter::gotoNextLine( QPainter* p )
{
    current = last;
    if ( atEnd() ) {
        current++;
        y_ += height + 1; // first pixel below us
        int m = paragraph->bottomMargin();
        MyNMQTextParagraph* nid = paragraph->nextInDocument();
        if ( nid )
            m -= nid->topMargin();
        if ( m > 0 ) {
            flow->adjustFlow( y_, widthUsed, m ) ;
            y_ += m;
        }
        width = flow->width;
        lmargin = flow->adjustLMargin( y_, static_lmargin, int(4*xscale) );
        lmargin += static_labelmargin;
        rmargin = flow->adjustRMargin( y_, static_rmargin, int(4*xscale) );
        paragraph->height = y() - paragraph->ypos; //####
        paragraph->dirty = FALSE;
        return FALSE;
    }
    y_ += height + 1;
    width = flow->width;
    lmargin = flow->adjustLMargin( y_, static_lmargin, int(4*xscale) );
    lmargin += static_labelmargin;
    rmargin = flow->adjustRMargin( y_, static_rmargin, int(4*xscale) );
    current++;
    currentx = lmargin;

    height = 0;
    updateCharFormat( p );
    return TRUE;
}

void MyNMQRichTextFormatter::gotoLineStart( QPainter* p )
{
    current = first;
    currentoffset = currentoffsetx = 0;
    currentx = lmargin + fill;
    updateCharFormat( p );
}


void MyNMQRichTextFormatter::updateCharFormat( QPainter* p )
{
    if ( pastEnd() )
        return;
    MyNMQTextCharFormat* fmt = format();
    QFontMetrics fm( fmt->font() );
    if ( p ) {
        p->setFont( fmt->font() );
        fm = p->fontMetrics();
    }
    currentasc = fm.ascent();
    currentdesc = fm.descent();
    MyCDQTextCustomItem* custom = fmt->customItem();
    if ( custom ) {
        if ( custom->width < 0 ) {
            custom->realize( p );
        }
        if ( width >= 0 && custom->expandsHorizontally() ) {
            custom->resize( p, width - lmargin - rmargin - fm.width(' ' ) );
        }
        if ( custom->placeInline() )
            currentasc = custom->height;
    }
    formatinuse = fmt;
}


void MyNMQRichTextFormatter::drawLabel( QPainter* p, MyNMQTextParagraph* par, int x, int y,
                                    int w, int h, int ox, int oy,
                                    QRegion& backgroundRegion,
                                    const QColorGroup& cg, const MyNMQTextOptions& to )

{
    if ( !par->parent )
        return;
    if ( par->style->displayMode() != MyCDQStyleSheetItem::DisplayListItem )
        return;

    QRect r (x - ox, y-oy, w, h ); ///#### label width?
    to.erase( p, r );
    backgroundRegion = backgroundRegion.subtract( r );
    MyCDQStyleSheetItem::ListStyle s = par->parent->listStyle();

    QFont font = p->font();
    p->setFont( par->parent->format.font() );
    QFontMetrics fm( p->fontMetrics() );
    int size = fm.lineSpacing() / 3;
    if ( size > 12 * xscale )
        size = int(12 * xscale);

    switch ( s ) {
    case MyCDQStyleSheetItem::ListDecimal:
    case MyCDQStyleSheetItem::ListLowerAlpha:
    case MyCDQStyleSheetItem::ListUpperAlpha:
        {
            int n = par->parent->numberOfSubParagraph( par, TRUE );
            QString l;
            switch ( s ) {
            case MyCDQStyleSheetItem::ListLowerAlpha:
                if ( n < 27 ) {
                    l = QChar( ('a' + (char) (n-1)));
                    break;
                }
            case MyCDQStyleSheetItem::ListUpperAlpha:
                if ( n < 27 ) {
                    l = QChar( ('A' + (char) (n-1)));
                    break;
                }
                break;
            default:  //MyCDQStyleSheetItem::ListDecimal:
                l.setNum( n );
                break;
            }
            l += QString::fromLatin1(". ");
            p->drawText( r.right() - fm.width( l ), r.top() + base, l );
        }
        break;
    case MyCDQStyleSheetItem::ListSquare:
        {
            QRect er( r.right() - size * 2, r.top() + fm.height() / 2 - size / 2, size, size );
            p->fillRect( er , cg.brush( QColorGroup::Foreground ) );
        }
        break;
    case MyCDQStyleSheetItem::ListCircle:
        {
            QRect er( r.right()-size*2, r.top() + fm.height() / 2 - size / 2, size, size);
            p->drawEllipse( er );
        }
        break;
    case MyCDQStyleSheetItem::ListDisc:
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

void MyNMQRichTextFormatter::drawLine( QPainter* p, int ox, int oy,
                             int cx, int cy, int cw, int ch,
                             QRegion& backgroundRegion,
                             const QColorGroup& cg, const MyNMQTextOptions& to )

{
    gotoLineStart( p );
    if ( pastEndOfLine() )
        return;

    int gx = 0;
    int gy = y();
    int realWidth = QMAX( width, widthUsed );
    QRect r(gx-ox+lmargin, gy-oy, realWidth-lmargin-rmargin, height);
    bool clipMode = format()->customItem() && format()->customItem()->noErase();

    bool isPrint = p->device()->devType() == QInternal::Printer;

    if (!clipMode )
        to.erase( p, r );



    if ( first == 0 ) {
        //#### TODO cache existence of label
        MyNMQTextParagraph*it = paragraph;
        int m = 0;
        while ( it &&
                ( it->style->displayMode() == MyCDQStyleSheetItem::DisplayListItem
                  || it->prev == 0 ) ) {
            int itm = it->labelMargin();
            m += itm;
            drawLabel( p, it, gx+lmargin-m, gy, itm, height, ox, oy, backgroundRegion, cg, to );
            m += it->margin( MyCDQStyleSheetItem::MarginLeft );
            if ( it->style->displayMode() == MyCDQStyleSheetItem::DisplayListItem && it->prev )
                it = 0;
            else
                it = it->parent;
        }
    }

    QString c;
    QString printString;
    int printX = 0;
    int printY = 0;
    MyNMQTextCharFormat *fmt  = 0;
    bool forceHighLight = FALSE;
    while ( current <= last && ( fmt = format() ) ) {
#ifdef QT_KEYPAD_MODE
        forceHighLight = FALSE;
#endif
	if ( !fmt->anchorHref().isEmpty() && fmt->useLinkColor() ) {
	    if ( QPaintDeviceMetrics(p->device()).depth() > 1 ||
                 p->device()->devType() == QInternal::Printer)
                p->setPen( to.linkColor );
            else
                p->setPen( cg.text() );

#ifdef QT_KEYPAD_MODE
	    if ( position() >= doc->selectedAnchorStartPos() && doc->selectedAnchorEndPos() >= position() )
		forceHighLight = TRUE;
#endif
            if ( to.linkUnderline ) {
                QFont f = fmt->font();
                f.setUnderline( TRUE );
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
        bool only_partially_highlighted = FALSE;
        MyCDQTextCustomItem* custom = fmt->customItem();
        if ( selected || forceHighLight ) {
            MyNMQtTriple pos = position();
            int offsetx = 0;
            int w = paragraph->text.items[current].width;
            if ( to.selstart.c  && to.selstart.a == pos.a && to.selstart.b == pos.b ) {
                QFontMetrics fm( p->fontMetrics() );
                c = paragraph->text.charAt( current );
                offsetx = fm.width( c.left( to.selstart.c ) );
                only_partially_highlighted = TRUE;
            }
            if ( to.selend.c && to.selend.a == pos.a && to.selend.b == pos.b ) {
                QFontMetrics fm( p->fontMetrics() );
                c = paragraph->text.charAt( current );
                w -= fm.width( c.mid( to.selend.c ) );
                only_partially_highlighted = TRUE;
            }
	    if ( custom && custom->placeInline() ) {
		if ( custom->width < 0 )
		    custom->realize( p );
		w = custom->width;
	    }
            highlight.setRect( gx-ox+currentx+offsetx, gy-oy+1, w- offsetx, height );
            /* Vendor: a selected custom item highlights itself (itemSelected). */
            if ( !custom )
                p->fillRect( highlight, cg.highlight() );
            if ( !only_partially_highlighted )
                p->setPen( cg.highlightedText() );
        }

        if ( custom ) {
            int h = custom->height;
            if ( custom->placeInline() ) {
                custom->xpos = gx + currentx;
                custom->ypos = gy + ( base - h ) / 2;
                MyNMQTextOptions ito = to;
                ito.itemSelected = selected;
                custom->draw(p, custom->xpos, custom->ypos, ox, oy,
                             cx, cy, cw, ch, backgroundRegion, cg, ito );
            }
        } else {
            c = paragraph->text.charAt( current );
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
                        printX = gx + currentx - ox;
                        printY = gy-oy+base;
                    }  else {
                        printString += c.left(l);
                    }
                } else {
                    /* Vendor: text is centred on the line; <sup> and <sub> move it up and
                       down, <udot> puts a dot under each character. */
                    int tx = gx + currentx - ox;
                    int ty = gy - oy + ( base + p->fontInfo().pointSize() ) / 2;
                    if ( format()->scriptMode() == 1 || format()->scriptMode() == 2 ) {
                        int bs = format()->baseFont().pointSize();
                        int fs = p->fontInfo().pointSize();
                        if ( format()->scriptMode() == 2 )
                            ty = gy - oy + ( base + bs ) / 2 + 3;
                        else if ( format()->scriptMode() == 1 )
                            ty = gy - oy + base / 2 - bs / 2 + fs - 3;
                    }
                    p->drawText( tx, ty, c, l );
                    int tw = p->fontMetrics().width( c.left( l ) );
                    if ( format()->isDotUnder() ) {
                        int step = tw / l;
                        QBrush oldBrush = p->brush();
                        p->setBrush( Qt::SolidPattern );
                        for ( int i = step / 2; i < tw; i += step )
                            p->drawEllipse( tx + i - 2, ty + 3, 4, 4 );
                        p->setBrush( oldBrush );
                    } else if ( format()->font().underline() ) {
                        p->drawLine( tx, ty, tx + tw, ty );
                    }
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
                if ( l ) {
                    int tx = gx + currentx - ox;
                    int ty = gy - oy + ( base + p->fontInfo().pointSize() ) / 2;
                    if ( format()->scriptMode() == 1 || format()->scriptMode() == 2 ) {
                        int bs = format()->baseFont().pointSize();
                        int fs = p->fontInfo().pointSize();
                        if ( format()->scriptMode() == 2 )
                            ty = gy - oy + ( base + bs ) / 2 + 3;
                        else if ( format()->scriptMode() == 1 )
                            ty = gy - oy + base / 2 - bs / 2 + fs - 3;
                    }
                    p->drawText( tx, ty, c, l );
                }
                p->setClipping( FALSE );
            }

        }
        if ( selected )
            p->setPen( ( isPrint || QPaintDeviceMetrics(p->device()).depth() > 1) ? fmt->color() : cg.text() );

        if ( isPrint && !printString.isEmpty() && !paragraph->text.haveSameFormat( current, current + 1) ) {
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
        p->setClipping( FALSE );
    }
    backgroundRegion = backgroundRegion.subtract(r);
}

bool MyNMQRichTextFormatter::atEnd() const
{
    return current > paragraph->text.length()-2;
}


bool MyNMQRichTextFormatter::pastEnd() const
{
    return current > paragraph->text.length() - 1;
}

bool MyNMQRichTextFormatter::pastEndOfLine() const
{
    return current > last;
}

bool MyNMQRichTextFormatter::atEndOfLine() const
{
    return current > last || (current == last && currentoffset >= int(paragraph->text.charAt( current ).length())-1);
}

bool MyNMQRichTextFormatter::rightOneItem( QPainter* p )
{
    if ( atEnd() ) {
        MyNMQTextParagraph* next = paragraph->nextInDocument();
        if ( next ) {
            if ( next->dirty )
                updateLayout( p );
            gotoParagraph( p, next );
            makeLineLayout( p );
            gotoLineStart( p );
        } else
            return FALSE;
    }
    else if ( current >= last ) {
        (void) gotoNextLine( p );
        makeLineLayout( p );
        gotoLineStart( p );
    }
    else
        gotoNextItem( p );
    return TRUE;
}

bool MyNMQRichTextFormatter::lazyRightOneItem()
{
    if ( atEnd() ) {
        MyNMQTextParagraph* next = paragraph->nextInDocument();
        if ( next )
            gotoParagraph( 0, next );
        else
            return FALSE;
    }
    else if ( !pastEnd() ) {
        current++;
        currentoffset = currentoffsetx = 0;
    }
    return TRUE;
}

void MyNMQRichTextFormatter::right( QPainter* p )
{
    if ( !pastEnd() && !pastEndOfLine() ) {
        QString c =  paragraph->text.charAt( current );
#ifdef _WS_X11_
            //### workaround for broken courier fonts on X11
        int l = c.length();
        for ( int i = 0; i < l; i++ ) {
            if ( c[i] == QChar(0x00a0U) )
                c[i] = ' ';
        }
#endif
        /* Vendor change: <= (Qt: <), so the offset can reach c.length(),
           past the last character of a multi-character item, before
           rightOneItem moves on. */
        if ( currentoffset  <= int(c.length()) - 1 ) {
            MyNMQTextCharFormat* fmt = format();
            QFontMetrics fm( fmt->font() );
            if ( p ) {
                p->setFont( fmt->font() );
                fm = p->fontMetrics();
            }
            currentoffset++;
            currentoffsetx = fm.width( c, currentoffset );
            return;
        }
    }
    (void) rightOneItem( p );
}

// TODO remove this function and its usage
void MyNMQRichTextFormatter::left( QPainter* p )
{
    if ( currentoffset > 0 ) {
        QString c =  paragraph->text.charAt( current );
#ifdef _WS_X11_
            //### workaround for broken courier fonts on X11
        int l = c.length();
        for ( int i = 0; i < l; i++ ) {
            if ( c[i] == QChar(0x00a0U) )
                c[i] = ' ';
        }
#endif
        MyNMQTextCharFormat* fmt = format();
        QFontMetrics fm( fmt->font() );
        if ( p ) {
            p->setFont( fmt->font() );
            fm = p->fontMetrics();
        }
        currentoffset--;
        currentoffsetx = fm.width( c, currentoffset );
    }
    else if ( current == 0 ) {
        if ( paragraph->prevInDocument() ) {
            gotoParagraph( p, paragraph->prevInDocument() );
            makeLineLayout( p );
            gotoLineStart( p );
            while ( !atEnd() )
                (void) rightOneItem( p );
        }
    }
    else {
        int i = current;
        if ( current == first ) {
            gotoParagraph( p, paragraph );
            makeLineLayout( p );
        }
        gotoLineStart( p );
        while ( current <  i - 1 )
            (void) rightOneItem( p );
        QString c =  paragraph->text.charAt( current );
#ifdef _WS_X11_
            //### workaround for broken courier fonts on X11
        int l = c.length();
        for ( int j = 0; j < l; j++ ) {
            if ( c[j] == QChar(0x00a0U) )
                c[j] = ' ';
        }
#endif
        if ( c.length() > 1 ) {
            currentoffset = c.length() - 1;
            MyNMQTextCharFormat* fmt = format();
            QFontMetrics fm( fmt->font() );
            if ( p ) {
                p->setFont( fmt->font() );
                fm = p->fontMetrics();
            }
            currentoffsetx = fm.width( c, currentoffset );
        }
    }
}


bool MyNMQRichTextFormatter::goTo( QPainter* p, int xpos, int ypos )
{

    MyNMQTextParagraph* b = doc->getParBefore( ypos );
    while ( b ) {
        gotoParagraph( p, b );
        b = paragraph;
        b = b->nextInDocument();
        //??? update dirty stuff here?
        if ( !b || y() + paragraph->height  > ypos ) {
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

void MyNMQRichTextFormatter::gotoNextItem( QPainter* p )
{
    if ( pastEnd() )
        return;
    // tabulators belong here
    MyNMQTextRichString::Item* item = &paragraph->text.items[current];
    MyCDQTextCustomItem* custom = item->format->customItem();
    if ( format() != formatinuse ) // the document may have changed
        updateCharFormat( p );
    if ( custom ) {
        if ( custom->placeInline() )
            currentx += custom->width;
    }
    else {
        QString c = item->c;
#ifdef _WS_X11_
            //### workaround for broken courier fonts on X11
        int l = c.length();
        for ( int i = 0; i < l; i++ ) {
            if ( c[i] == QChar(0x00a0U) )
                c[i] = ' ';
        }
#endif
        QFontMetrics fm( formatinuse->font() );
        if ( p )
            fm = p->fontMetrics();
        if ( item->width < 0 )
            item->width = fm.width( c );
        currentx += item->width;
    }
    current++;
    currentoffset = currentoffsetx = 0;

    if ( current < paragraph->text.length() && !paragraph->text.haveSameFormat( current-1, current ) )
        updateCharFormat( p );
}

void MyNMQRichTextFormatter::makeLineLayout( QPainter* p )
{
    first = current;

    if ( pastEnd() )
        return;

    last = first;
    int rh = 0;
    int rasc = 0;
    int rdesc = 0;

    // do word wrap
    int lastSpace =current;
    int lastHeight = rh;
    int lastWidth = currentx;
    int lastAsc = rasc;
    int lastDesc = rdesc;
    bool noSpaceFound = TRUE;

    MyNMQTextCharFormat* fmt = format();
    int fmt_current = current;
    QFontMetrics fm( fmt->font() );
    if ( p ) {
        p->setFont( fmt->font() );
        fm = p->fontMetrics();
    }
    int leading = fm.leading();

    widthUsed = 0;

    QList<MyCDQTextCustomItem> floatingItems;

    bool isTableRow = FALSE;
    MyCDQTextCustomItem::Clear clear = MyCDQTextCustomItem::ClearNone;
    while ( !pastEnd() ) {

        if ( !paragraph->text.haveSameFormat( fmt_current, current ) ) {
            fmt = format();
            fmt_current = current;
            if ( p )
                p->setFont( fmt->font() );
            else
                fm = QFontMetrics( fmt->font() );
            if ( fm.leading() > leading )
                leading = fm.leading();
            if ( fmt ) {
                if ( fmt->isDotUnder() )
                    leading += 10;
                else if ( fmt->font().underline() )
                    leading += 0;
            }
        }

        QChar lastc;
        MyNMQTextRichString::Item* item = &paragraph->text.items[current];
        MyCDQTextCustomItem* custom = item->format->customItem();

        if ( custom ) {
            if (!custom->placeInline() )
                floatingItems.append( custom );
            else if ( current == first && custom->isTable() ) {
                isTableRow = TRUE;
                ( (MyNMQTextTable*)custom)->verticalBreak( y_, flow );
                currentasc = custom->height;
            }
        } else if ( !item->c.isEmpty() ) {
            lastc = item->c[ (int) item->c.length()-1];
        }

        bool custombreak = custom && custom->ownLine() && custom->placeInline();

        if ( custombreak && current > first ) {
            // break _before_ a custom expander
            noSpaceFound = TRUE;
            lastc = '\n'; // fake newline
        } else {
            if ( currentasc + currentdesc > rh )
                rh = currentasc + currentdesc;
            if ( currentasc > rasc )
                rasc = currentasc;
            if ( currentdesc > rdesc )
                rdesc = currentdesc;

            gotoNextItem( p );
            if ( custombreak || (custom && custom->breakLine() ) ) {
                // also break _behind_ a custom expander
                ++current;
                lastc = '\n';
                clear = custom->clearBehind();
            }
        }
        // if a wordbreak is possible and required, do it. Unless we
        // have a newline, of course. In that case we break after the
        // newline to avoid empty lines.
        if ( currentx > width - rmargin && !noSpaceFound && lastc != '\n' ) {
            break;
        }

        // word break is possible (a) after a space, (b) after a
        // newline, (c) before expandable item  or (d) at the end of the paragraph.
        if ( noSpaceFound || isBreakable(&lastc) || lastc == '\n' || current == paragraph->text.length() ){
            lastSpace = current - 1;
            lastHeight = rh;
            lastAsc = rasc;
            lastDesc = rdesc;
            lastWidth = currentx;
            if ( isBreakable(&lastc) )
                noSpaceFound = FALSE;
        }
        if ( lastc == '\n' )
            break;
    }

    last = lastSpace;
    rh = lastHeight;
    rasc = lastAsc + leading/2;
    rdesc = lastDesc + leading/2;

    height = QMAX(rh, rasc+rdesc+1);
    base = rasc;

    fill = 0;
    switch ( alignment ) {
    case Qt::AlignLeft:
        fill = 0;
        break;
    case Qt::AlignCenter:
        fill = (width - rmargin - lastWidth) / 2;
        break;
    case Qt::AlignRight:
        fill = width - rmargin - lastWidth;
        break;
    }

    current = lastSpace;
    int min = lastWidth ;
    if ( min + rmargin > widthUsed )
        widthUsed = min + rmargin;
    if ( widthUsed > width )
        fill = 0; // fall back to left alignment if there isn't sufficient space

    if ( clear != MyCDQTextCustomItem::ClearNone ) {
        int lm = lmargin;
        int rm = rmargin;
        height = QMAX( height, adjustHorizontalMargins( clear ) );
        lmargin = lm;
        rmargin = rm;
    }

    flow->adjustFlow( y_, widthUsed, height, !isTableRow ) ;

    int fl = lmargin;
    int fr = width - rmargin;
    for ( MyCDQTextCustomItem* item = floatingItems.first(); item; item = floatingItems.next() ) {
        item->ypos = y_ + height + 1;
        if ( item->isTable() )
            ( (MyNMQTextTable*)item)->verticalBreak( item->ypos, flow );
        flow->adjustFlow( item->ypos, item->width, item->height,
                          !item->isTable() );
        if ( item->placement() == MyCDQTextCustomItem::PlaceRight ) {
            fr -= item->width;
            item->xpos = fr;
        } else {
            item->xpos = fl;
            fl += item->width;
        }
        flow->registerFloatingItem( item, item->placement() == MyCDQTextCustomItem::PlaceRight );
    }
}

// Note: The cursor's paragraph needs to be initialized
bool MyNMQRichTextFormatter::updateLayout( QPainter* p, int ymax )
{
    MyNMQTextParagraph* b = paragraph;
    gotoParagraph( p, b );
    while ( b && ( ymax < 0 || y_ <= ymax ) ) {

        if ( !b->dirty )
            y_ = b->ypos + b->height;
        else do {
                makeLineLayout( p );
        } while ( gotoNextLine( p ) );

        b = b->nextInDocument();
        if ( b ) {
            if ( b->dirty ) {
                initParagraph( p, b );
            } else {
                gotoParagraph( p, b );
            }
        }
    }
    return b == 0;
}

QRect MyNMQRichTextFormatter::lineGeometry() const
{
    int realWidth = QMAX( width, widthUsed );
    return QRect( 0, y(), realWidth, height );
}

MyNMQtTriple MyNMQRichTextFormatter::position() const
{
    return MyNMQtTriple( paragraph->id, current, currentoffset );
}

MyNMQTextFlow::MyNMQTextFlow()
{
    width = widthUsed = height = pagesize = 0;
}

MyNMQTextFlow::~MyNMQTextFlow()
{
}

void MyNMQTextFlow::initialize( int w)
{
    height = 0;
    width = w;
    widthUsed = 0;

    leftItems.clear();
    rightItems.clear();
}

int MyNMQTextFlow::adjustLMargin( int yp, int margin, int space )
{
    for ( MyCDQTextCustomItem* item = leftItems.first(); item; item = leftItems.next() ) {
        if ( yp >= item->ypos && yp < item->ypos + item->height )
            margin = QMAX( margin, item->xpos + item->width + space );
    }
    return margin;
}

int MyNMQTextFlow::adjustRMargin( int yp, int margin, int space )
{
    for ( MyCDQTextCustomItem* item = rightItems.first(); item; item = rightItems.next() ) {
        if ( yp >= item->ypos && yp < item->ypos + item->height )
            margin = QMAX( margin, width - item->xpos - space );
    }
    return margin;
}

void MyNMQTextFlow::adjustFlow( int  &yp, int w, int h, bool pages )
{
    if ( w > widthUsed )
        widthUsed = w;


    if ( pages && pagesize > 0 ) { // check pages
        int ty = yp;
        int yinpage = ty % pagesize;
        if ( yinpage <= 2 )
            yp += 2 - yinpage;
        else
            if ( yinpage + h > pagesize - 2 )
            yp += ( pagesize - yinpage ) + 2;
    }

    if ( yp + h > height )
        height = yp + h;

}

void MyNMQTextFlow::registerFloatingItem( MyCDQTextCustomItem* item, bool right   )
{
    if ( right ) {
        if ( !rightItems.contains( item ) )
            rightItems.append( item );
    }
    else if ( !leftItems.contains( item ) )
        leftItems.append( item );
}

void MyNMQTextFlow::drawFloatingItems(QPainter* p,
                                   int ox, int oy, int cx, int cy, int cw, int ch,
                                   QRegion& backgroundRegion, const QColorGroup& cg, const MyNMQTextOptions& to )
{
    MyCDQTextCustomItem *item;
    for ( item = leftItems.first(); item; item = leftItems.next() ) {
        item->draw( p, item->xpos, item->ypos, ox, oy, cx, cy, cw, ch, backgroundRegion, cg, to );
    }

    for ( item = rightItems.first(); item; item = rightItems.next() ) {
        item->draw( p, item->xpos, item->ypos, ox, oy, cx, cy, cw, ch, backgroundRegion, cg, to );
    }
}

MyNMQTextTable::MyNMQTextTable(const QMap<QString, QString> & attr  )
{
    cellspacing = 2;
    if ( attr.contains("cellspacing") )
        cellspacing = attr["cellspacing"].toInt();
    cellpadding = 1;
    if ( attr.contains("cellpadding") )
        cellpadding = attr["cellpadding"].toInt();
    border = 0;
    innerborder = 1;
    if ( attr.contains("border" ) ) {
        QString s( attr["border"] );
        if ( s == "true" )
            border = 1;
        else
            border = attr["border"].toInt();
    }

    if ( border == 0 )
        border = 1;
    cellspacing += 2;
    outerborder = cellspacing + border;
    layout = new QGridLayout( 1, 1, cellspacing );

    fixwidth = 0;
    stretch = 0;
    if ( attr.contains("width") ) {
        bool b;
        QString s( attr["width"] );
        int w = s.toInt( &b );
        if ( b ) {
            fixwidth = w;
        } else {
            s = s.stripWhiteSpace();
            if ( s.length() > 1 && s[ (int)s.length()-1 ] == '%' )
                stretch = s.left( s.length()-1).toInt();
        }
    }

    place = PlaceInline;
    if ( attr["align"] == "left" )
        place = PlaceLeft;
    else if ( attr["align"] == "right" )
        place = PlaceRight;
    cachewidth = 0;
}

MyNMQTextTable::~MyNMQTextTable()
{
    delete layout;
}

void MyNMQTextTable::realize( QPainter* p)
{
    painter = p;
    if ( p && p->device()->devType() != QInternal::Printer ) {
        QPaintDeviceMetrics metrics(p->device());
        double xscale = scale_factor( metrics.logicalDpiX() );
        cellspacing = int(cellspacing * xscale);
        border = int(border * xscale);
        innerborder = int(innerborder * xscale);
        outerborder = int(outerborder * xscale);
    }
    for (MyNMQTextTableCell* cell = cells.first(); cell; cell = cells.next() )
        cell->realize();

    width = 0;
}


void MyNMQTextTable::adjustCells( int y , int shift )
{
    QListIterator<MyNMQTextTableCell> it( cells );
    MyNMQTextTableCell* cell;
    bool enlarge = FALSE;
    while ( ( cell = it.current() ) ) {
	++it;
	QRect r = cell->geometry();
	if ( y <= r.top() ) {
	    r.moveBy(0, shift );
	    cell->setGeometry( r );
	    enlarge = TRUE;
	} else if ( y <= r.bottom() ) {
	    r.rBottom() += shift;
	    cell->setGeometry( r );
	    enlarge = TRUE;
	}
    }
    if ( enlarge )
	height += shift;
}

void MyNMQTextTable::verticalBreak( int  yt, MyNMQTextFlow* flow )
{
    if ( flow->pagesize <= 0 )
        return;
    QListIterator<MyNMQTextTableCell> it( cells );
    MyNMQTextTableCell* cell;
    while ( ( cell = it.current() ) ) {
	++it;
	int y = yt + outerborder + cell->geometry().y();
	int oldy = y;
	flow->adjustFlow( y, width, cell->richText()->flow()->height + 2*cellspacing );
	int shift = y - oldy;
	adjustCells( oldy - outerborder - yt, shift );
    }
}

void MyNMQTextTable::draw(QPainter* p, int x, int y,
                       int ox, int oy, int cx, int cy, int cw, int ch,
                       QRegion& backgroundRegion, const QColorGroup& cg, const MyNMQTextOptions& to )
{
    painter = p;
    for (MyNMQTextTableCell* cell = cells.first(); cell; cell = cells.next() ) {
	if ( y + outerborder + cell->geometry().top() - cellspacing < cy+ch
	     && y + outerborder + 2*cellspacing + cell->geometry().bottom() >= cy ) {
	    cell->draw( x+outerborder, y+outerborder, ox, oy, cx, cy, cw, ch, backgroundRegion, cg, to );
	    if ( border ) {
		QRect r( x+outerborder+cell->geometry().x()-innerborder-ox,
			 y+outerborder+cell->geometry().y()-innerborder-oy,
			 cell->geometry().width()+2*innerborder,
			 cell->geometry().height()+2*innerborder);
		if ( p->device()->devType() == QInternal::Printer ) {
		    qDrawPlainRect( p, r, cg.text(), innerborder );
		} else {
		    int s = QMAX( cellspacing-2*innerborder, 0);
		    if ( s ) {
			p->fillRect( r.left()-s, r.top(), s+1, r.height(), cg.button() );
			p->fillRect( r.right(), r.top(), s+1, r.height(), cg.button() );
			p->fillRect( r.left()-s, r.top()-s, r.width()+2*s, s, cg.button() );
			p->fillRect( r.left()-s, r.bottom(), r.width()+2*s, s, cg.button() );
		    }
		    qDrawShadePanel( p, r, cg, TRUE, innerborder );
		}
	    }
	}
    }
    if ( border ) {
	QRect r ( x-ox, y-oy, width, height );
	if ( p->device()->devType() == QInternal::Printer ) {
	    qDrawPlainRect( p, QRect(r.x()+1, r.y()+1, r.width()-2, r.height()-2), cg.text(), border );
	} else {
	    int s = border+QMAX( cellspacing-2*innerborder, 0);
	    if ( s ) {
		p->fillRect( r.left(), r.top(), s, r.height(), cg.button() );
		p->fillRect( r.right()-s, r.top(), s, r.height(), cg.button() );
		p->fillRect( r.left(), r.top(), r.width(), s, cg.button() );	
		p->fillRect( r.left(), r.bottom()-s, r.width(), s, cg.button() );
	    }
	    qDrawShadePanel( p, r, cg, FALSE, border );
	}
	backgroundRegion = backgroundRegion.subtract( r );
    }
}

void MyNMQTextTable::resize( QPainter* p, int nwidth )
{
    if ( nwidth == cachewidth )
        return;
    cachewidth = nwidth;
    painter = p;

    if ( stretch )
        nwidth = nwidth * stretch / 100;

    width = nwidth + 2*outerborder;
    layout->invalidate();
    int shw = layout->sizeHint().width() + 2*outerborder;
    int mw = layout->minimumSize().width() + 2*outerborder;
    if ( stretch )
        width = QMAX( mw, nwidth );
    else
        width = QMAX( mw, QMIN( nwidth, shw ) );

    if ( fixwidth )
        width = fixwidth;

    // play it again, Sam, to fix the stretches
    layout->invalidate();
    mw = layout->minimumSize().width() + 2*outerborder;
    width = QMAX( width, mw );

    int h = layout->heightForWidth( width-2*outerborder );
    layout->setGeometry( QRect(0, 0, width-2*outerborder, h)  );
    height = layout->geometry().height()+2*outerborder;
}

void MyNMQTextTable::addCell( MyNMQTextTableCell* cell )
{
    cells.append( cell );
    layout->addMultiCell( cell, cell->row(), cell->row() + cell->rowspan()-1,
                          cell->column(), cell->column() + cell->colspan()-1 );
}

MyNMQTextTableCell::MyNMQTextTableCell(MyNMQTextTable* table,
       int row, int column,
       const QMap<QString, QString> &attr,
       const MyCDQStyleSheetItem* style,
       const MyNMQTextCharFormat& fmt, const QString& context,
       const QMimeSourceFactory &factory, const MyCDQStyleSheet *sheet, const QString& doc, int& pos )
{
    maxw = QWIDGETSIZE_MAX;
    minw = 0;

    parent = table;
    row_ = row;
    col_ = column;
    stretch_ = 0;
    richtext = new MyNMQRichText( attr, doc, pos, style,
                              fmt, context, parent->cellpadding, &factory, sheet );
    rowspan_ = 1;
    colspan_ = 1;
    if ( attr.contains("colspan") )
        colspan_ = attr["colspan"].toInt();
    if ( attr.contains("rowspan") )
        rowspan_ = attr["rowspan"].toInt();

    background = 0;
    if ( attr.contains("bgcolor") ) {
        background = new QBrush(QColor( attr["bgcolor"] ));
    }

    hasFixedWidth = FALSE;
    if ( attr.contains("width") ) {
        bool b;
        QString s( attr["width"] );
        int w = s.toInt( &b );
        if ( b ) {
            maxw = w;
            minw = maxw;
            hasFixedWidth = TRUE;
        } else {
            s = s.stripWhiteSpace();
            if ( s.length() > 1 && s[ (int)s.length()-1 ] == '%' )
                stretch_ = s.left( s.length()-1).toInt();
        }
    }

    parent->addCell( this );
}

MyNMQTextTableCell::~MyNMQTextTableCell()
{
    delete background;
    background = 0;
    MyNMQTextFormatCollection* formats = richtext?richtext->formats:0;
    delete richtext;
    delete formats; //#### fix inheritance structure in rich text
}

QSize MyNMQTextTableCell::sizeHint() const
{
    //### see MyCDQLabel::sizeHint()
    return QSize(maxw,0).expandedTo( minimumSize() );
}

QSize MyNMQTextTableCell::minimumSize() const
{
    if ( stretch_ )
        return QSize( QMAX( minw, parent->width * stretch_ / 100 - 2*parent->cellspacing), 0);
    return QSize(minw,0);
}

QSize MyNMQTextTableCell::maximumSize() const
{
    return QSize( QWIDGETSIZE_MAX, QWIDGETSIZE_MAX );
}

QSizePolicy::ExpandData MyNMQTextTableCell::expanding() const
{
    return QSizePolicy::BothDirections;
}

bool MyNMQTextTableCell::isEmpty() const
{
    return FALSE;
}
void MyNMQTextTableCell::setGeometry( const QRect& r)
{
    if ( r.width() != richtext->flow()->width ) {
        richtext->doLayout( painter(), r.width() );
    }
    geom = r;
}
QRect MyNMQTextTableCell::geometry() const
{
    return geom;
}

bool MyNMQTextTableCell::hasHeightForWidth() const
{
    return TRUE;
}

int MyNMQTextTableCell::heightForWidth( int w ) const
{
    w = QMAX( minw, w ); //####PAUL SHOULD DO THAT

    if ( richtext->flow()->width != w ) {
        MyNMQTextTableCell* that = (MyNMQTextTableCell*) this;
        that->richtext->doLayout(painter(), w );
    }
    return richtext->flow()->height;
}

void MyNMQTextTableCell::realize()
{

    if ( hasFixedWidth )
        return;

    richtext->doLayout(painter(), QWIDGETSIZE_MAX );
    maxw = richtext->flow()->widthUsed + 6;
    richtext->doLayout(painter(), 0 );
    minw = richtext->flow()->widthUsed;
}

QPainter* MyNMQTextTableCell::painter() const
{
    return parent->painter;
}

void MyNMQTextTableCell::draw(int x, int y,
                        int ox, int oy, int cx, int cy, int cw, int ch,
                        QRegion& backgroundRegion, const QColorGroup& cg, const MyNMQTextOptions& to )
{
    if ( richtext->flow()->width != geom.width() )
        richtext->doLayout(painter(), geom.width() );

    MyNMQTextOptions o(to);
    if ( background )
        o.paper = background;

    QRect r(x-ox+geom.x(), y-oy+geom.y(), geom.width(), geom.height() );
    richtext->draw(painter(), x+geom.x(), y+geom.y(), ox, oy, cx, cy, cw, ch, backgroundRegion, cg, o );

     if ( painter()->device()->devType() != QInternal::Printer ) {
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

MyNMQTextCharFormat::MyNMQTextCharFormat()
    : logicalFontSize( 3 ), stdPointSize( 12 ),
      custom( 0 ), linkColor( TRUE ), dotUnder( FALSE ), script( 0 )
{
}

MyNMQTextCharFormat::MyNMQTextCharFormat( const MyNMQTextCharFormat &format )
    : QShared(), font_( format.font_ ), color_( format.color_ ),
      baseFont_( format.baseFont_ ),
      key( format.key ),
      logicalFontSize( format.logicalFontSize ),
      stdPointSize( format.stdPointSize ),
      anchor_href( format.anchor_href ),
      anchor_name( format.anchor_name ),
      parent(0), custom( format.custom ),
      linkColor( format.linkColor ), dotUnder( format.dotUnder ), script( format.script )
{
    if ( custom )
        custom->ref();
}

MyNMQTextCharFormat::MyNMQTextCharFormat( const QFont &f, const QColor &c )
    : font_( f ), color_( c ), baseFont_( f ), logicalFontSize( 3 ), stdPointSize( f.pointSize() ),
      parent(0), custom( 0 ), linkColor( TRUE ), dotUnder( FALSE ), script( 0 )
{
    createKey();
}

MyNMQTextCharFormat::~MyNMQTextCharFormat()
{
    if ( custom && custom->deref() ) {
        delete custom;
        custom = 0; // helps debugging
    }
}

void MyNMQTextCharFormat::createKey()
{
    QTextOStream ts( &key );
    ts
        << font_.pointSize() << "_"
        << font_.weight() << "_"
        << (int)font_.underline()
        << (int) font_.italic()
        << anchor_href << "_"
        << anchor_name << "_"
        << color_.pixel()
        << font_.family() << "_"
        << dotUnder << "_"
        << script << "_"
        <<(ulong)(size_t) custom;
}

MyNMQTextCharFormat &MyNMQTextCharFormat::operator=( const MyNMQTextCharFormat &fmt )
{
    font_ = fmt.font_;
    baseFont_ = fmt.baseFont_;
    color_ = fmt.color_;
    key = fmt.key;
    logicalFontSize = fmt.logicalFontSize;
    stdPointSize = fmt.stdPointSize;
    anchor_href = fmt.anchor_href;
    anchor_name = fmt.anchor_name;
    custom = fmt.custom;
    linkColor = fmt.linkColor;
    dotUnder = fmt.dotUnder;
    script = fmt.script;
    if ( custom )
        custom->ref();
    return *this;
}

bool MyNMQTextCharFormat::operator==( const MyNMQTextCharFormat &format )
{
    return format.key == key;
}

MyNMQTextCharFormat MyNMQTextCharFormat::makeTextFormat( const MyCDQStyleSheetItem *style,
                                                   const QMap<QString,QString>& attr,
                                                   MyCDQTextCustomItem*  item ) const
{
    MyNMQTextCharFormat format(*this);
    format.custom = item;
    bool changed = FALSE;
    if ( style ) {
        if ( style->name() == "font") {

            if ( attr.contains("color") ) {
                format.color_.setNamedColor( attr["color"] );
                format.linkColor = FALSE;
            }
            if ( attr.contains("size") ) {
                QString a = attr["size"];
                int n = a.toInt();
                if ( a[0] == '+' || a[0] == '-' )
                    n += format.logicalFontSize;
                format.logicalFontSize = n;
                format.font_.setPointSize( format.stdPointSize );
                format.baseFont_ = format.font_;
                style->styleSheet()->scaleFont( format.font_, format.logicalFontSize );
            }
            if ( attr.contains("face") ) {
                QString a = attr["face"];
                if ( a.contains(',') )
                    a = a.left( a.find(',') );
                format.font_.setFamily( a );
            }
        } else if ( style->name() == "udot" ) {
            format.dotUnder = TRUE;
        } else if ( style->name() == "sup" ) {
            QFont f = font_;
            f.setPointSize( 12 );
            format.font_ = QFont( f );
            format.script = 1;
        } else if ( style->name() == "sub" ) {
            QFont f = font_;
            f.setPointSize( 12 );
            format.font_ = QFont( f );
            format.script = 2;
        } else {

            if ( style->isAnchor() ) {
                format.anchor_href = attr["href"];
                format.anchor_name = attr["name"];
                changed = TRUE;
            }

            if ( style->fontWeight() != MyCDQStyleSheetItem::Undefined ) {
                format.font_.setWeight( style->fontWeight() );
                format.baseFont_ = format.font_;
            }
            if ( style->fontSize() != MyCDQStyleSheetItem::Undefined ) {
                format.font_.setPointSize( style->fontSize() );
                format.baseFont_ = format.font_;
            } else if ( style->logicalFontSize() != MyCDQStyleSheetItem::Undefined ) {
                format.logicalFontSize = style->logicalFontSize();
                format.font_.setPointSize( format.stdPointSize );
                style->styleSheet()->scaleFont( format.font_, format.logicalFontSize );
                format.baseFont_ = format.font_;
            }
            else if ( style->logicalFontSizeStep() ) {
                format.logicalFontSize += style->logicalFontSizeStep();
                format.font_.setPointSize( format.stdPointSize );
                style->styleSheet()->scaleFont( format.font_, format.logicalFontSize );
                format.baseFont_ = format.font_;
            }
            if ( !style->fontFamily().isEmpty() ) {
                format.font_.setFamily( style->fontFamily() );
                format.baseFont_ = format.font_;
            }
            if ( style->color().isValid() ) {
                format.color_ = style->color();
                format.baseFont_ = format.font_;
            }
            if ( style->definesFontItalic() ) {
                format.font_.setItalic( style->fontItalic() );
                format.baseFont_ = format.font_;
            }
            if ( style->definesFontUnderline() ) {
                format.font_.setUnderline( style->fontUnderline() );
                format.baseFont_ = format.font_;
            }
        }
    }

    if ( item || font_ != format.font_ || changed || color_ != format.color_
	|| dotUnder != format.dotUnder || script != format.script ) // slight performance improvement
        format.createKey();
    return format;
}


MyNMQTextCharFormat MyNMQTextCharFormat::formatWithoutCustom()
{
    MyNMQTextCharFormat fm( *this );
    fm.custom = 0;
    fm.createKey();
    return fm;
}

MyNMQTextFormatCollection::MyNMQTextFormatCollection()
    : cKey(199),lastRegisterFormat( 0 )
{
}

MyNMQTextCharFormat* MyNMQTextFormatCollection::registerFormat( const MyNMQTextCharFormat &format )
{
    if ( format.parent == this ) {
        MyNMQTextCharFormat* f = ( MyNMQTextCharFormat*) &format;
        f->ref();
        lastRegisterFormat = f;
        return f;
    }

    if ( lastRegisterFormat ) {
        if ( format.key == lastRegisterFormat->key ) {
            lastRegisterFormat->ref();
            return lastRegisterFormat;
        }
    }

    if ( format.isAnchor() ) {
        // fancy speed optimization: do _not_ share any anchors to keep the map smaller
        // see unregisterFormat()
        lastRegisterFormat =  new MyNMQTextCharFormat( format );
        return lastRegisterFormat;
    }

    MyNMQTextCharFormat *fc = cKey[ format.key ];
    if ( fc ) {
        fc->ref();
        lastRegisterFormat = fc;
        return fc;
    } else {
        MyNMQTextCharFormat *f = new MyNMQTextCharFormat( format );
        f->parent = this;
        cKey.insert( f->key, f );
        lastRegisterFormat = f;
        return f;
    }
}

void MyNMQTextFormatCollection::unregisterFormat( const MyNMQTextCharFormat &format )
{
    MyNMQTextCharFormat* f;

    if ( format.isAnchor() ) {
        // fancy speed optimization: do _not_ share any anchors to keep the map smaller
        // see registerFormat()
        f = (MyNMQTextCharFormat*)&format;
        if ( f->deref() ) {
            if ( f == lastRegisterFormat )
                lastRegisterFormat = 0;
            delete f;
        }
        return;
    }

    if ( format.parent == this )
        f = ( MyNMQTextCharFormat*)&format;
    else
        f = cKey[ format.key ];

    if ( f ) {
        if ( f->deref() ) {
            if ( f == lastRegisterFormat )
                lastRegisterFormat = 0;
            cKey.remove( format.key );
            delete f;
        }
    }
}

#endif // QT_NO_RICHTEXT
