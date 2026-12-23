/****************************************************************************
** $Id: qt/src/widgets/qtextview.cpp   2.3.10   edited 2005-01-24 $
**
** Implementation of the NMQTextView class
**
** Created : 990101
**
** Copyright (C) 1992-2000 Trolltech AS.  All rights reserved.
**
** This file is part of the widgets module of the Qt GUI Toolkit.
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
 * libNMGui (NP1501): the vendor's copy of Qt 2.3's qtextview.cpp, QTextView
 * renamed NMQTextView (and the rich-text classes NMQ*). The vendor's changes
 * are marked "Vendor"; see notes 21 (libNMGui).
 */

#include "nmqtextview.h"
#ifndef QT_NO_TEXTVIEW
#include "nmqrichtext_p.h"
#include "nmqstylesheet.h"
#include "qtextcodec.h"
#include <string.h>
#include <sys/types.h>

extern bool isBreakable( const QChar *c, bool checkNext = FALSE );

#include "qapplication.h"
#include "qlayout.h"
#include "qpainter.h"

#include "qstack.h"
#include "stdio.h"
#include "qfile.h"
#include "qtextstream.h"
#include "qlayout.h"
#include "qbitmap.h"
#include "qtimer.h"
#include "qimage.h"
#include "qmime.h"
#include "qdragobject.h"
#include "qclipboard.h"
#include "qdragobject.h"

#ifdef QT_KEYPAD_MODE
extern bool qt_singleFocusWidget(const QWidget *in);
extern bool qt_modalEditingEnabled;
#endif


/*!
  \class NMQTextView qtextview.h
  \brief A sophisticated single-page rich text viewer.
  \ingroup basic
  \ingroup helpsystem

  Unlike QSimpleRichText, which merely draws small pieces of rich
  text, a NMQTextView is a real widget, with scrollbars when necessary,
  for showing large text documents.

  The rendering style and available tags are defined by a
  styleSheet(). Custom tags can be created and placed in a custom
  style sheet. Change the style sheet with \l{setStyleSheet()}; see
  QStyleSheet for details. Currently, a small XML/CSS1 subset including
  embedded images and tables is supported. See QStyleSheet for
  details. Possible images within the text document are resolved by
  using a QMimeSourceFactory.  See setMimeSourceFactory() for details.

  Using NMQTextView is quite similar to QLabel. It's mainly a call to
  setText() to set the contents. Setting the background color is
  slightly different from other widgets, since a text view is a
  scrollable widget that naturally provides a scrolling background. You
  can specify the colorgroup of the displayed text with
  setPaperColorGroup() or directly define the paper background with
  setPaper(). NMQTextView supports both plain color and complex pixmap
  backgrounds.

  Note that we do not intend to add a full-featured web browser widget
  to Qt (since that would easily double Qt's size and only few
  applications would benefit from it). In particular, the rich text
  support in Qt is supposed to provide a fast, portable and sufficient
  way to add reasonable online help facilities to applications. We
  will, however, extend it to some degree in future versions of Qt.

  For even more, like hypertext capabilities, see QTextBrowser.
*/

/* Eats PageUp/PageDown key events while the page keys are disabled (the
   default is enabled: see setPageKeyEnabled). */
class PageKeyEater : public QObject
{
public:
    PageKeyEater( QObject *parent ) : QObject( parent ) {}
protected:
    bool eventFilter( QObject *, QEvent *e )
    {
	if ( e->type() == QEvent::KeyPress || e->type() == QEvent::KeyRelease ) {
	    QKeyEvent *ke = (QKeyEvent *)e;
	    if ( ke->key() == Key_PageUp || ke->key() == Key_PageDown )
		return TRUE;
	}
	return FALSE;
    }
};

class QTextViewData
{
public:
    QStyleSheet* sheet_;
    NMQRichText* doc_;
    QMimeSourceFactory* factory_;
    QString original_txt;
    QString txt;
    QString contxt;
    QColorGroup mypapcolgrp;
    QColorGroup papcolgrp;
    QColor mylinkcol;
    QColor paplinkcol;
    bool linkunderline;
    QTimer* resizeTimer;
    QTimer* scrollTimer;
    Qt::TextFormat textformat;
    NMQRichTextFormatter* fcresize;
    QPoint cursor;
    /* Vendor additions (names ours). */
    QRect selrect;                  /* the selected lines, global coordinates */
    QPoint selpos;                  /* the pen position, global coordinates */
    int imageindex;                 /* imageClicked's argument: images before the tapped one, + 1 */
    NMQtTriple selorigin;
    NMQtTriple selstart;
    NMQtTriple selend;
    uint selection :1;
    uint dirty :1;
    uint dragselection :1;
    uint ownpalette : 1;
    uint tap :1;                    /* pressed and not moved */
    uint imageselection :1;         /* the press selected an image */
    uint dragged :1;                /* the selection left the item it started in */
    uint unused7 :1;                /* cleared by init(), never read */
    uint unused8 :1;                /* cleared by init(), never read */
    PageKeyEater* pagekeyeater;
    bool pagekeyenabled;
};


/* Vendor helpers for word selection. QChar keeps the row byte first on QWS. */



/*!
  Returns the document title parsed from the content.
*/
QString NMQTextView::documentTitle() const
{
    return richText().attributes()["title"];
}

/*!
  Destructs the view.
*/
NMQTextView::~NMQTextView()
{
    delete d->sheet_;   // vendor: styleSheet() creates it
    delete d->fcresize;
    NMQTextFormatCollection* formats = d->doc_?d->doc_->formats:0;
    delete d->doc_;
    delete formats; //#### fix inheritance structure in rich text
    delete d;
}
/* An ASCII letter. */
static bool isLatinLetter( const QChar &c )
{
    char ch = c.latin1();
    return ch && ( ( ch >= 'A' && ch <= 'Z' ) || ( ch >= 'a' && ch <= 'z' ) );
}

/* One of the GBK punctuation marks a word does not contain: 。．？；］. */
static int isGbkStop( const unsigned char *gbk )
{
    static const unsigned short stops[] = { 0xa1a3, 0xa3ae, 0xa3bf, 0xa3bb, 0xa3dd };
    unsigned short code = ( gbk[0] << 8 ) | gbk[1];
    for ( unsigned int i = 0; i < sizeof( stops ) / sizeof( stops[0] ); i++ )
	if ( code == stops[i] )
	    return -1;
    return 0;
}

/* A character that GBK encodes in the hanzi rows (lead byte 0x81..0xa0 or
   0xaa..0xfe), or a full-width letter or digit; not the full-width comma or
   isGbkStop's marks. */
static inline bool isGbkLetter( const unsigned char *p )
{
    return p[0] == 0xa3 && ( ( p[1] >= 0xc1 && p[1] <= 0xda ) || ( p[1] >= 0xe1 && p[1] <= 0xfa ) );
}

static inline bool isGbkDigit( const unsigned char *p )
{
    if ( p[0] != 0xa3 || p[1] < 0xb0 )
	return FALSE;
    if ( p[1] > 0xb9 )
	return FALSE;
    return TRUE;
}

static inline bool isGbkChar( const unsigned char *p )
{
    if ( p[0] >= 0x81 && p[0] <= 0xa0 )
	return TRUE;
    if ( p[0] >= 0xaa && p[0] <= 0xfe )
	return TRUE;
    return FALSE;
}

static bool isGbkHanzi( const QChar &c )
{
    QString s( c );
    char gbk[3] = "";
    const unsigned char *p = (unsigned char *)gbk;
    strcpy( gbk, QTextCodec::codecForName( "gbk" )->fromUnicode( s ).data() );
    if ( ( p[0] == 0xa3 && p[1] == 0xac ) || isGbkStop( p ) )
	return FALSE;
    if ( isGbkLetter( p ) || isGbkDigit( p ) )
	return FALSE;
    return isGbkChar( p );
}

/*!
  Constructs an empty NMQTextView
  with the standard \a parent and \a name optional arguments.
*/
NMQTextView::NMQTextView(QWidget *parent, const char *name)
    : QScrollView( parent, name, WRepaintNoErase )
{
    init();
}


/*!
  Constructs a NMQTextView displaying the contents \a text with context
  \a context, with the standard \a parent and \a name optional
  arguments.
*/
NMQTextView::NMQTextView( const QString& text, const QString& context,
		      QWidget *parent, const char *name)
    : QScrollView( parent, name, WRepaintNoErase )
{
    init();
    setText( text, context );
}


void NMQTextView::init()
{
    d = new QTextViewData;
    d->mypapcolgrp = palette().active();
    d->papcolgrp = d->mypapcolgrp;
    d->mylinkcol = blue;
    d->paplinkcol = d->mylinkcol;
    d->linkunderline = TRUE;
    d->fcresize = 0;

    setKeyCompression( TRUE );
    setVScrollBarMode( QScrollView::Auto );
    setHScrollBarMode( QScrollView::Auto );

    d->doc_ = 0;
    d->sheet_ = 0;
    d->factory_ = 0;
    d->txt = QString::fromLatin1("<p></p>");
    d->textformat = AutoText;
    d->dirty = TRUE;
    d->selection = FALSE;
    d->dragselection = FALSE;
    d->ownpalette = FALSE;
    d->imageselection = FALSE;
    d->imageindex = 0;
    d->dragged = FALSE;
    d->pagekeyenabled = TRUE;
    d->unused7 = FALSE;
    d->unused8 = FALSE;

    viewport()->setBackgroundMode( PaletteBase );
    viewport()->setFocusProxy( this );
    viewport()->setFocusPolicy( WheelFocus );

    d->resizeTimer = new QTimer( this, "qt_resizetimer" );
    connect( d->resizeTimer, SIGNAL( timeout() ), this, SLOT( doResize() ));
    d->scrollTimer = new QTimer( this );
    connect( d->scrollTimer, SIGNAL( timeout() ), this, SLOT( doAutoScroll() ));
    d->pagekeyeater = new PageKeyEater( this );
    if ( !d->pagekeyenabled )
	installEventFilter( d->pagekeyeater );
}

/*!
  Changes the contents of the view to the string \a text and the
  context to \a context.

  \a text may be interpreted either as plain text or as rich text,
  depending on the textFormat(). The default setting is \c AutoText,
  i.e. the text view autodetects the format from \a text.

  For rich text the rendering style and available tags are defined by
  a styleSheet(); see QStyleSheet for details.

  The optional \a context is used to resolve references within the
  text document, for example image sources. It is passed directly to
  the mimeSourceFactory() when quering data.

  \sa text(), setTextFormat()
*/
void NMQTextView::setText( const QString& text, const QString& context)
{
    NMQTextFormatCollection* formats = d->doc_?d->doc_->formats:0;
    delete d->doc_;
    delete formats; //#### fix inheritance structure in rich text
    d->doc_ = 0;
    d->selection = FALSE;

    d->original_txt = text;
    d->contxt = context;

    if ( text.isEmpty() )
	d->txt = QString::fromLatin1("<p></p>");
    else if ( d->textformat == AutoText ) {
	if ( QStyleSheet::mightBeRichText( text ) )
	    d->txt = text;
	else
	    d->txt = QStyleSheet::convertFromPlainText( text );
    }
    else if ( d->textformat == PlainText )
	d->txt = QStyleSheet::convertFromPlainText( text );
    else // rich text
	d->txt = text;


    setContentsPos( 0, 0 );
    richText().invalidateLayout();
    richText().flow()->initialize( visibleWidth() );
    updateLayout();
    viewport()->update();
}

/*!\overload

  Changes the contents of the view to the string \a text.

  \a text may be interpreted either as plain text or as rich text,
  depending on the textFormat(). The default setting is \c AutoText,
  i.e. the text view autodetects the format from \a text.

  This function calls setText( text, QString::null ), i.e. it sets a
  text without any context.

  \sa text(), setTextFormat()
 */
void NMQTextView::setText( const QString& text )
{
    setText( text, QString::null );
}


/*!
  Appends \a text to the current text.

  Useful for log viewers.

  \warning This function has known problems (incorrect painting and
  layouting). If this problem occures to you, use setText( text() +
  theNewText ) instead. The new richtext engine, which is part of Qt
  3.0, is able to handle append(), insert(), etc. properly.
*/
void NMQTextView::append( const QString& text )
{
    richText().append( text,  mimeSourceFactory(), styleSheet() );
    if ( isVisible() ) {
	int y = contentsHeight();
	int h = richText().lastChild()->bottomMargin();
	if ( d->fcresize ) {
	    d->fcresize->updateLayout();
	    doResize();
	} else
	    updateLayout();
	updateContents( contentsX(), y-h, visibleWidth(), h );
    }
    d->original_txt += text;
}

/*!
  Returns the contents of the view.

  \sa context(), setText()
*/
QString NMQTextView::text() const
{
    return d->original_txt;
}

/*!
  Returns the context of the view.

  \sa text(), setText()
*/
QString NMQTextView::context() const
{
    return d->contxt;
}


/* Not identical: gcc inlined other ones of the four equal ~QString pairs. */
void NMQTextView::createRichText()
{
    if ( d->mypapcolgrp != d->papcolgrp )
	viewport()->setBackgroundColor( d->mypapcolgrp.base() );
    d->papcolgrp = d->mypapcolgrp;
    d->paplinkcol = d->mylinkcol;

    int offset = 8;
    if ( width() < 240) 
	offset = 4;
    d->doc_ = new NMQRichText( d->txt, viewport()->font(), d->contxt,
			     offset, mimeSourceFactory(), styleSheet() );
    if (d->doc_->attributes().contains("bgcolor")){
	QColor  col ( d->doc_->attributes()["bgcolor"].latin1() );
	if ( col.isValid() ) {
	    d->papcolgrp.setColor( QColorGroup::Base, col );
	    viewport()->setBackgroundColor( col );
	}
    }
    if (d->doc_->attributes().contains("link")){
	QColor  col ( d->doc_->attributes()["link"].latin1() );
	if ( col.isValid() )
	    d->paplinkcol = col;
    }
    if (d->doc_->attributes().contains("text")){
	QColor  col ( d->doc_->attributes()["text"].latin1() );
	if ( col.isValid() )
	    d->papcolgrp.setColor( QColorGroup::Text,  col );
    }
    if (d->doc_->attributes().contains("background")){
	QString imageName = d->doc_->attributes()["background"];
	QPixmap pm;
	const QMimeSource* m =
	    context().isNull()
		? mimeSourceFactory()->data( imageName )
		: mimeSourceFactory()->data( imageName, context() );
	if ( m ) {
	    if ( !QImageDrag::decode( m, pm ) ) {
		/* The vendor's renaming changed the messages in nmqrichtext.cpp
		   but not this one. */
		qWarning("QTextImage: cannot load %s", imageName.latin1() );
	    }
	}
	if (!pm.isNull())
	    d->papcolgrp.setBrush( QColorGroup::Base, QBrush(d->papcolgrp.base(), pm) );
    }
    d->cursor = QPoint(0,0);
}


/*!
  Returns the current style sheet of the view.

  \sa setStyleSheet()
*/
QStyleSheet* NMQTextView::styleSheet() const
{
    /* Vendor: an own style sheet (NMQStyleSheet: <img> makes an NMQTextImage)
       instead of QStyleSheet::defaultSheet(), created on first use and
       deleted with the view. */
    if ( d->sheet_ )
	return d->sheet_;
    d->sheet_ = new NMQStyleSheet( 0, 0 );
    return d->sheet_;

}

/*!
  Sets the style sheet of the view.

  \sa styleSheet()
*/
void NMQTextView::setStyleSheet( QStyleSheet* styleSheet )
{
    d->sheet_ = styleSheet;
    viewport()->update();
}


/*!
  Returns the current mime source factory  for the view.

  \sa setMimeSourceFactory()
*/
QMimeSourceFactory* NMQTextView::mimeSourceFactory() const
{
    if (!d->factory_)
	return QMimeSourceFactory::defaultFactory();
    else
	return d->factory_;

}

/*!
  Sets the mime source factory for the view. The factory is used to
  resolve named references within rich text documents. If no factory
  has been specified, the text view uses the default factory
  QMimeSourceFactory::defaultFactory().

  Ownership of \a factory is \e not transferred to make it possible
  for several text view widgets to share the same mime source.

  \sa mimeSourceFactory()
*/
void NMQTextView::setMimeSourceFactory( QMimeSourceFactory* factory )
{
    d->factory_ = factory;
    viewport()->update();
}


/*!
  Sets the brush to use as the background to \a pap.

  This may be a nice parchment or marble pixmap or simply another
  plain color.

  Technically, setPaper() is just a convenience function to set the
  base brush of the paperColorGroup().

  \sa paper()
*/
void NMQTextView::setPaper( const QBrush& pap)
{
    d->mypapcolgrp.setBrush( QColorGroup::Base, pap );
    d->papcolgrp.setBrush( QColorGroup::Base, pap );
    d->ownpalette = TRUE;
    viewport()->setBackgroundColor( pap.color() );
    viewport()->update();
}

/*!
  Sets the full colorgroup of the paper to \a colgrp. If not specified
  otherwise in the document itself, any text will use
  QColorGroup::text(). The background will be painted with
  QColorGroup::brush(QColorGroup::Base).

  \sa paperColorGroup(), setPaper()
*/
void NMQTextView::setPaperColorGroup( const QColorGroup& colgrp)
{
    d->mypapcolgrp = colgrp;
    d->papcolgrp = colgrp;
    d->ownpalette = TRUE;
    viewport()->setBackgroundColor( colgrp.base() );
    viewport()->update();
}

/*!
  Returns the colorgroup of the paper.

  \sa setPaperColorGroup(), setPaper()
*/
const QColorGroup& NMQTextView::paperColorGroup() const
{
    return d->papcolgrp;
}

/*!
  Sets the color used to display links in the document to \c col.

  \sa linkColor()
 */
void NMQTextView::setLinkColor( const QColor& col )
{
    d->mylinkcol = col;
    d->paplinkcol = col;
}

/*!
  Returns the current link color.

  The color may either have been set with setLinkColor() or stem from
  the document's body tag.

  \sa setLinkColor()
 */
const QColor& NMQTextView::linkColor() const
{
    return d->paplinkcol;
}

/*!
  Defines whether or not links should be displayed underlined.
 */
void NMQTextView::setLinkUnderline( bool u)
{
    d->linkunderline = u;
}

/*!
  Returns whether or not links should be displayed underlined.
 */
bool NMQTextView::linkUnderline() const
{
    return d->linkunderline;
}

/*!
  Returns the height of the view given a width of \a w.
*/
int NMQTextView::heightForWidth( int w ) const
{
    NMQRichText doc( d->txt, viewport()->font(), d->contxt,
		   8, mimeSourceFactory(), styleSheet() );
    doc.doLayout( 0, w );
    return doc.height;
}

/*!
  Returns the document defining the view as drawable and queryable rich
  text object.  This is not currently useful for applications.
*/
NMQRichText& NMQTextView::richText() const
{
    if (!d->doc_){
	NMQTextView* that = (NMQTextView*) this;
	that->createRichText();
    }
    return *d->doc_;
}

/*!
  Returns the brush used to paint the background.
*/
const QBrush& NMQTextView::paper()
{
#ifdef QT_KEYPAD_MODE
    if( qt_modalEditingEnabled ) {
	if ( !isModalEditing() && !qt_singleFocusWidget(this) )
	    return d->papcolgrp.brush( QColorGroup::Background );
    }
#endif
    return d->papcolgrp.brush( QColorGroup::Base );
}

/*!
  Returns the brush used to paint the background.
*/
const QBrush& NMQTextView::paper() const
{
#ifdef QT_KEYPAD_MODE
    if( qt_modalEditingEnabled ) {
	if ( !isModalEditing() && !qt_singleFocusWidget(this) )
	    return d->papcolgrp.brush( QColorGroup::Background );
    }
#endif
    return d->papcolgrp.brush( QColorGroup::Base );
}

/*!
  \reimp
*/
void NMQTextView::drawContentsOffset(QPainter* p, int ox, int oy,
				 int cx, int cy, int cw, int ch)
{
    if ( !d->ownpalette && d->mypapcolgrp == d->papcolgrp ) {
	d->mypapcolgrp = colorGroup();
	d->papcolgrp = d->mypapcolgrp;
    }
    NMQTextOptions to(&paper(), d->paplinkcol, d->linkunderline );
    to.offsetx = ox;
    to.offsety = oy;
    if ( d->selection ) {
	to.selstart = d->selstart;
	to.selend = d->selend;
    }

    QRegion r(cx-ox, cy-oy, cw, ch);

    NMQRichTextFormatter tc( richText() );
    tc.gotoParagraph( p, richText().getParBefore( cy ) );
    NMQTextParagraph* b = tc.paragraph;

    QFontMetrics fm( p->fontMetrics() );
    while ( b && tc.y() <= cy + ch ) {

	if ( b && b->dirty ) //ensure the paragraph is laid out
	    tc.updateLayout( p, cy + ch );

	tc.gotoParagraph( p, b );

	if ( tc.y() + tc.paragraph->height > cy ) {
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

    to.selstart = NMQtTriple();
    to.selstart = to.selend;
    richText().flow()->drawFloatingItems( p, ox, oy, cx, cy, cw, ch, r, paperColorGroup(), to );

    p->setClipRegion(r);

    if ( paper().pixmap() )
	p->drawTiledPixmap(0, 0, visibleWidth(), visibleHeight(),
			   *paper().pixmap(), ox, oy);
    else
	p->fillRect(0, 0, visibleWidth(), visibleHeight(), paper() );

    p->setClipping( FALSE );

#if 0
    int pagesize = richText().flow()->pagesize;
    if ( pagesize > 0 ) {
	p->setPen( DotLine );
	for (int page = cy / pagesize; page <= (cy+ch) / pagesize; ++page ) {
	    p->drawLine( cx-ox, page * pagesize - oy, cx-ox+cw, page*
			 pagesize - oy );
	}
    }
#endif

}

/*!
  \reimp
*/
void NMQTextView::viewportResizeEvent(QResizeEvent* )
{
}

void NMQTextView::doResize()
{
    if ( !d->fcresize->updateLayout( 0, d->fcresize->y() + d->fcresize->paragraph->height + 1000 ) )
	d->resizeTimer->start( 0, TRUE );
    NMQTextFlow* flow = richText().flow();
    resizeContents( QMAX( flow->widthUsed-1, visibleWidth() ), flow->height );
}

/*!
  \reimp
*/
void NMQTextView::resizeEvent( QResizeEvent* e )
{
    if ( e->size().width() == e->oldSize().width() ) {
	int vw = visibleWidth();
	QScrollView::resizeEvent( e );
	if ( vw == visibleWidth() )
	    return;
    } else {
	setUpdatesEnabled( FALSE ); // to hinder qscrollview from showing/hiding scrollbars. Safe since we call resizeContents later!
	QScrollView::resizeEvent( e );
	setUpdatesEnabled( TRUE);
    }
    richText().invalidateLayout();
    richText().flow()->initialize( visibleWidth() );
    updateLayout();
}


/*!
  \reimp
*/
/* Not identical: registers only (which of two addresses is kept on the stack). */
void NMQTextView::viewportMousePressEvent( QMouseEvent* e )
{
    if ( e->button() != LeftButton )
	return;
    d->cursor = e->pos() + QPoint( contentsX(), contentsY() );
    NMQRichTextIterator it( richText() );
    it.goTo( d->cursor );

    /* Vendor: a tap on an image selects it; the release emits imageClicked
       with the image's number in the document (counted from 1). */
    d->imageindex = 0;
    if ( it.outmostParagraph() ) {
	for ( NMQTextParagraph *b = it.outmostParagraph()->prevInDocument(); b; b = b->prevInDocument() ) {
	    for ( int i = 0; i < b->text.length(); i++ ) {
		if ( b->text.customItemAt( i ) )
		    d->imageindex++;
	    }
	}
	for ( int i = 0; i < it.outmostParagraph()->text.length(); i++ ) {
	    QTextCustomItem *custom = it.outmostParagraph()->text.customItemAt( i );
	    if ( !custom )
		continue;
	    d->imageindex++;
	    QRect rect( custom->xpos, custom->ypos, custom->width, custom->height );
	    QRegion r( rect );
	    if ( r.contains( d->cursor ) ) {
		clearSelection();
		d->imageselection = TRUE;
		d->selection = TRUE;
		d->dragselection = TRUE;
		d->tap = TRUE;
		d->dragged = FALSE;
		NMQtTriple p( it.position().a, i, 0 );
		NMQtTriple q( it.position().a, i + 1, 0 );
		d->selorigin = p;
		d->selstart = d->selorigin;
		d->selend = q;
		QRect lr = it.lineGeometry();
		repaintContents( lr, FALSE );
		return;
	    }
	}
    }

    /* Vendor: a tap on a word (a Latin letter or a GBK hanzi) selects the
       whole word. */
    QChar c = it.text()[ (int)it.position().c ];
    if ( isLatinLetter( c ) || isGbkHanzi( c ) ) {
	if ( !d->imageselection && !it.text().isNull() && !it.text().stripWhiteSpace().isEmpty() ) {
	    clearSelection();
	    NMQRichTextIterator from( richText() );
	    NMQRichTextIterator to( richText() );
	    from.goTo( d->cursor );
	    to.goTo( d->cursor );
	    from.goTo( NMQtTriple( from.position().a, from.position().b, 0 ) );
	    if ( from.text().length() < 2 ) {
		to.right( TRUE );
	    } else {
		QChar last = from.text()[ (int)from.text().length() - 1 ];
		if ( ( isLatinLetter( last ) || isGbkHanzi( last ) ) && !isBreakable( &last ) )
		    to.right( TRUE );
		else
		    to.goTo( NMQtTriple( from.position().a, from.position().b, from.text().length() - 1 ) );
	    }
	    d->selection = TRUE;
	    d->dragselection = TRUE;
	    d->tap = TRUE;
	    d->selorigin = from.position();
	    d->selstart = d->selorigin;
	    d->selend = to.position();
	    d->dragged = FALSE;
	    QRect r = to.lineGeometry();
	    r = r.unite( from.lineGeometry() );
	    while ( from.position() < to.position() && from.right( FALSE ) )
		r = r.unite( from.lineGeometry() );
	    d->selrect = QRect( mapToGlobal( r.topLeft() ), mapToGlobal( r.bottomRight() ) );
	    d->selpos = e->globalPos();
	    repaintContents( r, FALSE );
	} else {
	    d->tap = FALSE;
	    clearSelection();
	}
    }

    bool sel = d->selection && it.position() >= d->selstart && it.position() < d->selend;
    if ( !sel ) {
	clearSelection();
	d->selorigin = it.position();
	d->selstart = d->selorigin;
	d->selend = d->selstart;
	d->dragselection = TRUE;
    }
}

/*!
  \reimp
*/
void NMQTextView::viewportMouseReleaseEvent( QMouseEvent* e )
{
    if ( e->button() != LeftButton )
	return;
    if ( d->scrollTimer->isActive() )
	d->scrollTimer->stop();
    if ( !d->dragselection ) {
	clearSelection();
	return;
    }
    d->dragselection = FALSE;
    if ( d->imageselection ) {
	d->imageselection = FALSE;
	clearSelection();
	emit imageClicked( d->imageindex );
    } else if ( d->selection && hasSelectedText() && !selectedText().isEmpty() ) {
	TextSelectionMethod m = ( d->dragged && !d->tap ) ? SelectByDrag : SelectByTap;
	emit textSelected( selectedText(), d->selrect, d->selpos, m );
    }
    d->tap = FALSE;
}



/*!  Returns TRUE if there is any text selected, FALSE otherwise.

  \sa selectedText()
*/
bool NMQTextView::hasSelectedText() const
{
    return d->selection;
}

/*!  Returns a copy of the selected text in plain text format.

  \sa hasSelectedText()
*/
QString NMQTextView::selectedText() const
{
    if ( !d->selection )
	return QString::null;

    NMQRichTextIterator it( richText() );
    it.goTo( d->selstart );

    if ( d->selstart.a == d->selend.a && d->selstart.b == d->selend.b )
	return it.text().mid( d->selstart.c, d->selend.c - d->selstart.c );

    int column = 0;
    QString txt;
    QString s = it.text().mid( d->selstart.c );
    while ( it.position() < d->selend ) {
	if ( !s.isEmpty() ) {
	    if ( column + s.length() > 79 &&
		it.outmostParagraph()->style->whiteSpaceMode() == QStyleSheetItem::WhiteSpaceNormal ) {
		txt += '\n';
		column = 0;
	    }
	    if ( s[(int)s.length()-1]== '\n' )
		column = 0;
	    txt += s;
	    column += s.length();
	}
	int oldpar = it.position().a;
	if ( !it.right( FALSE ) )
	    break;
	if ( it.position().a != oldpar ) {
	    txt += '\n';
	    column = 0;
	}
	s = it.text();
	if ( it.position().a == d->selend.a && it.position().b == d->selend.b )
	    s = s.left( d->selend.c );
    }
    return txt;
}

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

static QString formatDiff(const NMQTextView* view, NMQTextCharFormat* pfmt, NMQTextCharFormat* nfmt)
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

/*!  Returns a copy of the selected text in rich text format (XML).

  \sa hasSelectedText()
*/
QString NMQTextView::selectedRichText() const
{
    if ( !d->selection )
	return QString::null;

    NMQRichTextIterator it( richText() );
    it.goTo( d->selstart );
    QString txt;
    QString s = it.text().mid( d->selstart.c );
    NMQTextCharFormat ifmt;
    NMQTextCharFormat* pfmt = &ifmt;
    while ( it.position() < d->selend ) {
	NMQTextCharFormat* nfmt = it.format();
	txt += formatDiff(this,pfmt,nfmt);
	pfmt = nfmt;
	txt += s;
	int oldpar = it.position().a;
	if ( !it.right( FALSE ) )
	    break;
	if ( it.position().a != oldpar )
	    txt += "</p><p>";
	s = it.text();
	if ( it.position().a == d->selend.a && it.position().b == d->selend.b )
	    s = s.left( d->selend.c );
    }
    txt += formatDiff(this,pfmt,&ifmt);
    return txt;
}

#ifndef QT_NO_CLIPBOARD
/*!
  Copies the marked text to the clipboard.
*/
void NMQTextView::copy()
{
#if defined(_WS_X11_)
    disconnect( QApplication::clipboard(), SIGNAL(dataChanged()), this, 0);
#endif
    QString t = selectedText();
    QRegExp nbsp(QChar(0x00a0U));
    t.replace( nbsp, " " );
#if defined(_OS_WIN32_)
    // Need to convert NL to CRLF
    QRegExp nl("\\n");
    t.replace( nl, "\r\n" );
#endif
    QApplication::clipboard()->setText( t );
#if defined(_WS_X11_)
    connect( QApplication::clipboard(), SIGNAL(dataChanged()),
	     this, SLOT(clipboardChanged()) );
#endif
}
#endif

/*!
  Selects all text.
*/
void NMQTextView::selectAll()
{
    NMQRichTextIterator it( richText() );
    d->selstart = it.position();
    while ( it.right( FALSE ) ) { }
    d->selend = it.position();
    viewport()->update();
    d->selection = TRUE;
#if defined(_WS_X11_)
    copy();
#endif
}

/*!
  \reimp
*/
void NMQTextView::viewportMouseMoveEvent( QMouseEvent* e)
{
    if (e->state() & LeftButton ) {
	if (d->dragselection ) {
	    d->tap = FALSE;
	    doSelection( e->pos() );
	}
    }
}

/*!
  Provides scrolling and paging.
*/
void NMQTextView::keyPressEvent( QKeyEvent * e)
{
    /* Vendor: steps of the scroll bars' line steps (Qt: 10 pixels). */
    int vstep = verticalScrollBar()->lineStep();
    int hstep = horizontalScrollBar()->lineStep();
    int unknown = 0;
    switch (e->key()) {
    case Key_Right:
	scrollBy( hstep, 0 );
	break;
    case Key_Left:
	scrollBy( -hstep, 0 );
	break;
    case Key_Up:
	scrollBy( 0, -vstep );
	break;
    case Key_Down:
	scrollBy( 0, vstep );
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
#ifndef QT_NO_CLIPBOARD
    case Key_F16: // Copy key on Sun keyboards
	copy();
	break;
    case Key_C:
	if ( e->state() & ControlButton )
	    copy();
	break;
#endif
    default:
	unknown++;
    }
    if ( unknown )				// unknown key
	e->ignore();
}

/*!
  \reimp
*/
void NMQTextView::paletteChange( const QPalette & p )
{
    QScrollView::paletteChange( p );
    if ( !d->ownpalette ) {
	d->mypapcolgrp = palette().active();
	d->papcolgrp = d->mypapcolgrp;
    }
}


/*!
  Returns the current text format.

  \sa setTextFormat()
 */
Qt::TextFormat NMQTextView::textFormat() const
{
    return d->textformat;
}

/*!
  Sets the text format to \a format. Possible choices are
  <ul>
  <li> \c PlainText - all characters are displayed verbatim,
  including all blanks and linebreaks.
  <li> \c RichText - rich text rendering. The available
  styles are defined in the default stylesheet
  QStyleSheet::defaultSheet().
  <li> \c AutoText - this is also the default. The label
  autodetects which rendering style suits best, \c PlainText
  or \c RichText. Technically, this is done by using the
  QStyleSheet::mightBeRichText() heuristic.
  </ul>
 */
void NMQTextView::setTextFormat( Qt::TextFormat format )
{
    d->textformat = format;
    setText( d->original_txt, d->contxt ); // trigger update
}


/*!\internal
 */
void NMQTextView::updateLayout()
{
    if ( !isVisible() ) {
	d->dirty = TRUE;
	return;
    }

    QSize cs( viewportSize( contentsWidth(), contentsHeight() ) );
    int ymax = contentsY() + cs.height() + 1;

    delete d->fcresize;
    d->fcresize = new NMQRichTextFormatter( richText() );
    d->fcresize->initParagraph( 0, &richText() );
    d->fcresize->updateLayout( 0, ymax );

    NMQTextFlow* flow = richText().flow();
    QSize vs( viewportSize( flow->widthUsed, flow->height ) );

    // This condition is wrong. See Qtopia bug 2271 (among others).
    //if ( vs.width() != visibleWidth() ) {
	flow->initialize( vs.width() );
	richText().invalidateLayout();
	d->fcresize->gotoParagraph( 0, &richText() );
	d->fcresize->updateLayout( 0, ymax );
    //}

    resizeContents( QMAX( flow->widthUsed-1, vs.width() ), flow->height );
    d->resizeTimer->start( 0, TRUE );
    d->dirty = FALSE;
}


/*!\reimp
 */
void NMQTextView::showEvent( QShowEvent* )
{
    if ( d->dirty )
	updateLayout();
}

void NMQTextView::clearSelection()
{
    if ( !d->selection )
	return; // nothing to do
    d->selection = FALSE;
    NMQRichTextIterator it( richText() );
    it.goTo( d->selend );
    int y = it.lineGeometry().bottom();
    it.goTo( d->selstart );
    if ( y - it.lineGeometry().top()  >= visibleHeight() )
	viewport()->update();
    else {
	QRect r = it.lineGeometry();
	while ( it.position() < d->selend && it.right() ) {
	    r = r.unite( it.lineGeometry() );
	}
	updateContents( r );
    }
}

/*! Lets the view scroll on PageUp/PageDown, or makes it ignore them, so
  that its parent can use them (vendor). */
void NMQTextView::setPageKeyEnabled( bool on )
{
    d->pagekeyenabled = on;
    if ( !on )
	installEventFilter( d->pagekeyeater );
    else
	removeEventFilter( d->pagekeyeater );
}

void NMQTextView::doAutoScroll()
{
    QPoint pos = viewport()->mapFromGlobal( QCursor::pos() );
    if ( pos.y() < 0 )
	scrollBy( 0, -32 );
    else if (pos.y() > visibleHeight() )
	scrollBy( 0, 32 );
    doSelection( pos );
}

void NMQTextView::doSelection( const QPoint& pos )
{
    QPoint to( pos + QPoint( contentsX(), contentsY()  ) );
    if ( to != d->cursor ) {
	NMQRichTextIterator it( richText() );
	it.goTo( to );
	d->selection = TRUE;
	if ( (it.position() != d->selstart) && (it.position()  != d->selend) ) {
	    NMQRichTextIterator it2( richText() );
	    it2.goTo( d->cursor );
	    /* Vendor: the selection grows by whole words, and is remembered as
	       a drag once it leaves the item it started in. */
	    d->dragged = d->dragged || it.position().a != it2.position().a
			 || it.position().b != it2.position().b;
	    if ( it.position() < it2.position() ) {
		it.goTo( NMQtTriple( it.position().a, it.position().b, 0 ) );
		if ( !it2.text().isEmpty() && isBreakable( it2.text().unicode() + it2.text().length() - 1 ) )
		    it2.goTo( NMQtTriple( it2.position().a, it2.position().b, it2.text().length() - 1 ) );
		else
		    it2.right( TRUE );
	    } else {
		it2.goTo( NMQtTriple( it2.position().a, it2.position().b, 0 ) );
		if ( !it.text().isEmpty() && isBreakable( it.text().unicode() + it.text().length() - 1 ) )
		    it.goTo( NMQtTriple( it.position().a, it.position().b, it.text().length() ) );
		else
		    it.right( TRUE );
	    }
	    if ( it.position() < d->selorigin ) {
		d->selstart = it.position();
		d->selend = d->selorigin;
	    } else {
		d->selstart = d->selorigin;
		d->selend = it.position();
	    }
	    QRect r = it2.lineGeometry();
	    r = r.unite( it.lineGeometry() );
	    while ( it.position() < it2.position() && it.right( FALSE ) )
		r = r.unite( it.lineGeometry() );
	    while ( it2.position() < it.position() && it2.right( FALSE ) )
		r = r.unite( it2.lineGeometry() );
	    d->selrect = QRect( mapToGlobal( r.topLeft() ), mapToGlobal( r.bottomRight() ) );
	    d->selpos = mapToGlobal( pos );
	    d->cursor = to;
	    repaintContents( r, FALSE );
	}
    }

    if ( pos.y() < 0 || pos.y() > visibleHeight() ) {
	if ( d->scrollTimer->isActive() )
	    d->scrollTimer->stop();
	d->scrollTimer->start( 100, FALSE );
    } else {
	d->scrollTimer->stop();
    }
}

/*!
  Returns the text of the visible part of the view, from the line under the
  top edge to the line above the bottom edge (vendor).
*/
QString NMQTextView::visibleText() const
{
    int step = verticalScrollBar()->lineStep();
    QPoint start( contentsX(), contentsY() + step * 2 / 3 );
    QPoint end = QPoint( visibleWidth(), visibleHeight() - step * 2 / 3 ) + QPoint( contentsX(), contentsY() );
    NMQRichTextIterator it( richText() );
    it.goTo( start );
    NMQRichTextIterator it2( richText() );
    it2.goTo( end );
    QString s = it.text();
    while ( it.position() < it2.position() && it.right( FALSE ) )
	s += it.text();
    return s;
}

void NMQTextView::clipboardChanged()
{
#if defined(_WS_X11_)
    disconnect( QApplication::clipboard(), SIGNAL(dataChanged()),
		this, SLOT(clipboardChanged()) );
    clearSelection();
#endif
}

/*!\reimp
 */
void NMQTextView::focusInEvent( QFocusEvent * )
{
    setMicroFocusHint(width()/2, 0, 1, height(), FALSE);
}

/*!\reimp
 */
void NMQTextView::focusOutEvent( QFocusEvent * )
{
}

/*! Returns whether the view scrolls on PageUp/PageDown (vendor). */
bool NMQTextView::getPageKeyEnabled()
{
    return d->pagekeyenabled;
}

#endif  // QT_NO_TEXTVIEW
