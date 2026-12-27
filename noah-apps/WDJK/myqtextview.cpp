/****************************************************************************
** $Id: qt/src/widgets/qtextview.cpp   2.3.10   edited 2005-01-24 $
**
** Implementation of the MyQTextView class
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

#include "myqtextview.h"
#ifndef QT_NO_TEXTVIEW
#include "myqrichtext_p.h"
#include "myqtextview_p.h"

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
#include "qtextcodec.h"
#include "qdragobject.h"

#ifdef QT_KEYPAD_MODE
extern bool qt_singleFocusWidget(const QWidget *in);
extern bool qt_modalEditingEnabled;
#endif


/*!
  \class MyQTextView qtextview.h
  \brief A sophisticated single-page rich text viewer.
  \ingroup basic
  \ingroup helpsystem

  Unlike QSimpleRichText, which merely draws small pieces of rich
  text, a MyQTextView is a real widget, with scrollbars when necessary,
  for showing large text documents.

  The rendering style and available tags are defined by a
  styleSheet(). Custom tags can be created and placed in a custom
  style sheet. Change the style sheet with \l{setStyleSheet()}; see
  QStyleSheet for details. Currently, a small XML/CSS1 subset including
  embedded images and tables is supported. See QStyleSheet for
  details. Possible images within the text document are resolved by
  using a QMimeSourceFactory.  See setMimeSourceFactory() for details.

  Using MyQTextView is quite similar to QLabel. It's mainly a call to
  setText() to set the contents. Setting the background color is
  slightly different from other widgets, since a text view is a
  scrollable widget that naturally provides a scrolling background. You
  can specify the colorgroup of the displayed text with
  setPaperColorGroup() or directly define the paper background with
  setPaper(). MyQTextView supports both plain color and complex pixmap
  backgrounds.

  Note that we do not intend to add a full-featured web browser widget
  to Qt (since that would easily double Qt's size and only few
  applications would benefit from it). In particular, the rich text
  support in Qt is supposed to provide a fast, portable and sufficient
  way to add reasonable online help facilities to applications. We
  will, however, extend it to some degree in future versions of Qt.

  For even more, like hypertext capabilities, see QTextBrowser.
*/

extern bool isBreakable( const QChar* c, bool checkNext );     // myqrichtext.cpp

/*!
  Constructs an empty MyQTextView
  with the standard \a parent and \a name optional arguments.
*/
MyQTextView::MyQTextView(QWidget *parent, const char *name)
    : QScrollView( parent, name, WRepaintNoErase )
{
    init();
}


/*!
  Constructs a MyQTextView displaying the contents \a text with context
  \a context, with the standard \a parent and \a name optional
  arguments.
*/
MyQTextView::MyQTextView( const QString& text, const QString& context,
		      QWidget *parent, const char *name)
    : QScrollView( parent, name, WRepaintNoErase )
{
    init();
    setText( text, context );
}


// vendor: what the pen counts as Chinese
// 。．？；］“”（）
static const unsigned short s_otherSymbols[] = {
    0xA1A3, 0xA3AE, 0xA3BF, 0xA3BB, 0xA3DD, 0xA1B0, 0xA1B1, 0xA3A8, 0xA3A9
};

bool MyQTextView::IsChineseComma(const unsigned char *s)
{
    return s[0] == 0xA3 && s[1] == 0xAC;        // ，
}

int MyQTextView::IsChineseOtherSymbol(const unsigned char *s)
{
    for (int i = 0; i < 9; i++) {
        if (((s[0] << 8) | s[1]) == s_otherSymbols[i])
            return -1;                          // vendor: -1 for yes
    }
    return 0;
}

bool MyQTextView::IsChineseAlpha(const unsigned char *s)
{
    return s[0] == 0xA3 && ((s[1] >= 0xC1 && s[1] <= 0xDA) || (s[1] >= 0xE1 && s[1] <= 0xFA));
}

bool MyQTextView::IsChineseNumeral(const unsigned char *s)
{
    return s[0] == 0xA3 && s[1] >= 0xB0 && s[1] <= 0xB9;
}

bool MyQTextView::IsChinese(const QChar *c)
{
    QString s(*c);
    char gbk[3] = "";
    strcpy(gbk, QTextCodec::codecForName("gbk")->fromUnicode(s));
    bool ret = false;
    if (!IsChineseComma((const unsigned char *)gbk) &&
        !IsChineseOtherSymbol((const unsigned char *)gbk) &&
        !IsChineseAlpha((const unsigned char *)gbk) &&
        !IsChineseNumeral((const unsigned char *)gbk)) {
        unsigned char b = gbk[0];
        if (b >= 0x81 && b <= 0xA0)
            ret = true;
        else
            ret = b >= 0xAA && b <= 0xFE;
    }
    return ret;
}


void MyQTextView::init()
{
    d = new MyQTextViewData;
    d->mypapcolgrp = palette().active();
    d->papcolgrp = d->mypapcolgrp;
    d->mylinkcol = blue;
    d->paplinkcol = d->mylinkcol;
    d->linkunderline = TRUE;
    d->fcresize = 0;
    d->wordSelected = FALSE;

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

    viewport()->setBackgroundMode( PaletteBase );
    viewport()->setFocusProxy( this );
    viewport()->setFocusPolicy( WheelFocus );

    d->resizeTimer = new QTimer( this, "qt_resizetimer" );
    connect( d->resizeTimer, SIGNAL( timeout() ), this, SLOT( doResize() ));
#ifndef QT_NO_DRAGANDDROP
    d->dragTimer = new QTimer( this );
    connect( d->dragTimer, SIGNAL( timeout() ), this, SLOT( doStartDrag() ));
#endif
    d->scrollTimer = new QTimer( this );
    connect( d->scrollTimer, SIGNAL( timeout() ), this, SLOT( doAutoScroll() ));
}

/*!
  Destructs the view.
*/
MyQTextView::~MyQTextView()
{
    delete d->fcresize;
    MyQTextFormatCollection* formats = d->doc_?d->doc_->formats:0;
    delete d->doc_;
    delete formats; //#### fix inheritance structure in rich text
    delete d;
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
void MyQTextView::setText( const QString& text, const QString& context)
{
    MyQTextFormatCollection* formats = d->doc_?d->doc_->formats:0;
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
void MyQTextView::setText( const QString& text )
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
void MyQTextView::append( const QString& text )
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
QString MyQTextView::text() const
{
    return d->original_txt;
}

/*!
  Returns the context of the view.

  \sa text(), setText()
*/
QString MyQTextView::context() const
{
    return d->contxt;
}


void MyQTextView::createRichText()
{
    if ( d->mypapcolgrp != d->papcolgrp )
	viewport()->setBackgroundColor( d->mypapcolgrp.base() );
    d->papcolgrp = d->mypapcolgrp;
    d->paplinkcol = d->mylinkcol;

    int offset = 8;
    if ( width() < 240) 
	offset = 4;
    d->doc_ = new MyQRichText( d->txt, viewport()->font(), d->contxt,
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
QStyleSheet* MyQTextView::styleSheet() const
{
    if (!d->sheet_)
	return QStyleSheet::defaultSheet();
    else
	return d->sheet_;

}

/*!
  Sets the style sheet of the view.

  \sa styleSheet()
*/
void MyQTextView::setStyleSheet( QStyleSheet* styleSheet )
{
    d->sheet_ = styleSheet;
    viewport()->update();
}


/*!
  Returns the current mime source factory  for the view.

  \sa setMimeSourceFactory()
*/
QMimeSourceFactory* MyQTextView::mimeSourceFactory() const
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
void MyQTextView::setMimeSourceFactory( QMimeSourceFactory* factory )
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
void MyQTextView::setPaper( const QBrush& pap)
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
void MyQTextView::setPaperColorGroup( const QColorGroup& colgrp)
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
const QColorGroup& MyQTextView::paperColorGroup() const
{
    return d->papcolgrp;
}

/*!
  Sets the color used to display links in the document to \c col.

  \sa linkColor()
 */
void MyQTextView::setLinkColor( const QColor& col )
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
const QColor& MyQTextView::linkColor() const
{
    return d->paplinkcol;
}

/*!
  Defines whether or not links should be displayed underlined.
 */
void MyQTextView::setLinkUnderline( bool u)
{
    d->linkunderline = u;
}

/*!
  Returns whether or not links should be displayed underlined.
 */
bool MyQTextView::linkUnderline() const
{
    return d->linkunderline;
}


/*!
  Returns the document title parsed from the content.
*/
QString MyQTextView::documentTitle() const
{
    return richText().attributes()["title"];
}

/*!
  Returns the height of the view given a width of \a w.
*/
int MyQTextView::heightForWidth( int w ) const
{
    MyQRichText doc( d->txt, viewport()->font(), d->contxt,
		   8, mimeSourceFactory(), styleSheet() );
    doc.doLayout( 0, w );
    return doc.height;
}

/*!
  Returns the document defining the view as drawable and queryable rich
  text object.  This is not currently useful for applications.
*/
MyQRichText& MyQTextView::richText() const
{
    if (!d->doc_){
	MyQTextView* that = (MyQTextView*) this;
	that->createRichText();
    }
    return *d->doc_;
}

/*!
  Returns the brush used to paint the background.
*/
const QBrush& MyQTextView::paper()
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
const QBrush& MyQTextView::paper() const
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
void MyQTextView::drawContentsOffset(QPainter* p, int ox, int oy,
				 int cx, int cy, int cw, int ch)
{
    if ( !d->ownpalette && d->mypapcolgrp == d->papcolgrp ) {
	d->mypapcolgrp = colorGroup();
	d->papcolgrp = d->mypapcolgrp;
    }
    MyQTextOptions to(&paper(), d->paplinkcol, d->linkunderline );
    to.offsetx = ox;
    to.offsety = oy;
    if ( d->selection ) {
	to.selstart = d->selstart;
	to.selend = d->selend;
    }

    QRegion r(cx-ox, cy-oy, cw, ch);

    MyQRichTextFormatter tc( richText() );
    tc.gotoParagraph( p, richText().getParBefore( cy ) );
    MyQTextParagraph* b = tc.paragraph;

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

    to.selstart = MyQtTriple();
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
void MyQTextView::viewportResizeEvent(QResizeEvent* )
{
}

void MyQTextView::doResize()
{
    if ( !d->fcresize->updateLayout( 0, d->fcresize->y() + d->fcresize->paragraph->height + 1000 ) )
	d->resizeTimer->start( 0, TRUE );
    MyQTextFlow* flow = richText().flow();
    resizeContents( QMAX( flow->widthUsed-1, visibleWidth() ), flow->height );
}

/*!
  \reimp
*/
void MyQTextView::resizeEvent( QResizeEvent* e )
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
void MyQTextView::viewportMousePressEvent( QMouseEvent* e )
{
    if ( e->button() != LeftButton )
	return;
    d->cursor = e->pos() + QPoint( contentsX(), contentsY() );
    MyQRichTextIterator it( richText() );
    it.goTo( d->cursor );

    // vendor: the word under the pen
    QChar c = it.text()[it.position().c];
    char l = c.latin1();
    if ( ( l >= 'A' && l <= 'Z' ) || ( l >= 'a' && l <= 'z' ) || IsChinese( &c ) ) {
	bool hasText = !it.text().isNull() && !it.text().stripWhiteSpace().isEmpty();
	if ( hasText ) {
	    clearSelection();
	    MyQRichTextIterator from( richText() );
	    MyQRichTextIterator to( richText() );
	    from.goTo( d->cursor );
	    to.goTo( d->cursor );
	    from.goTo( MyQtTriple( from.position().a, from.position().b, 0 ) );
	    if ( from.text().length() < 2 ) {
		to.right( TRUE );
	    } else {
		QChar last = from.text()[(int)from.text().length() - 1];
		char ll = last.latin1();
		if ( ( ( ll >= 'A' && ll <= 'Z' ) || ( ll >= 'a' && ll <= 'z' ) || IsChinese( &last ) ) && !isBreakable( &last, FALSE ) )
		    to.right( TRUE );
		else
		    to.goTo( MyQtTriple( from.position().a, from.position().b, from.text().length() - 1 ) );
	    }
	    d->selection = TRUE;
	    d->dragselection = TRUE;
	    d->wordSelected = TRUE;
	    d->selorigin = from.position();
	    d->selstart = d->selorigin;
	    d->selend = to.position();
	    QRect r( to.lineGeometry() );
	    r = r.unite( from.lineGeometry() );
	    while ( from.position() < to.position() ) {
		if ( !from.right( FALSE ) )
		    break;
		r = r.unite( from.lineGeometry() );
	    }
	    d->wordRect = QRect( mapToGlobal( r.topLeft() ), mapToGlobal( r.bottomRight() ) );
	    d->wordPos = e->globalPos();
	    repaintContents( r, FALSE );
	} else {
	    d->wordSelected = FALSE;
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
void MyQTextView::viewportMouseReleaseEvent( QMouseEvent* e )
{
    if ( e->button() == LeftButton ) {
	d->scrollTimer->stop();
#ifndef QT_NO_CLIPBOARD
	if ( d->dragselection ) {
#if defined(_WS_X11_)
	    if ( style() == MotifStyle )
		copy();
#endif
	    d->dragselection = FALSE;
	} else
#endif
	{
	    clearSelection();
	}
    }
}



/*!  Returns TRUE if there is any text selected, FALSE otherwise.

  \sa selectedText()
*/
bool MyQTextView::hasSelectedText() const
{
    return d->selection;
}

/*!  Returns a copy of the selected text in plain text format.

  \sa hasSelectedText()
*/
QString MyQTextView::selectedText() const
{
    if ( !d->selection )
	return QString::null;

    MyQRichTextIterator it( richText() );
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

static QString formatDiff(const MyQTextView* view, MyQTextCharFormat* pfmt, MyQTextCharFormat* nfmt)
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
QString MyQTextView::selectedRichTextInternal() const
{
    if ( !d->selection )
	return QString::null;

    MyQRichTextIterator it( richText() );
    it.goTo( d->selstart );
    QString txt;
    QString s = it.text().mid( d->selstart.c );
    MyQTextCharFormat ifmt;
    MyQTextCharFormat* pfmt = &ifmt;
    while ( it.position() < d->selend ) {
	MyQTextCharFormat* nfmt = it.format();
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
void MyQTextView::copy()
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
void MyQTextView::selectAll()
{
    MyQRichTextIterator it( richText() );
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
void MyQTextView::viewportMouseMoveEvent( QMouseEvent* e)
{
    if (e->state() & LeftButton ) {
	if (d->dragselection ) {
	    doSelection( e->pos() );
	    ensureVisible( d->cursor.x(), d->cursor.y() );
#ifndef QT_NO_DRAGANDDROP
	} else if ( d->dragTimer->isActive() ) {
	    d->dragTimer->stop();
	    doStartDrag();
#endif
	}
    }
}

/*!
  Provides scrolling and paging.
*/
void MyQTextView::keyPressEvent( QKeyEvent * e)
{
#ifdef QT_KEYPAD_MODE
    switch( e->key() ) {
	case Key_Select:
	    if( qt_modalEditingEnabled ) {
		setModalEditing( !isModalEditing() );
	    }
	    return;
	case Key_Back:
	case Key_No:
	    if ( qt_modalEditingEnabled && isModalEditing() ) {
		setModalEditing( FALSE );
	    } else {
		e->ignore();
	    }
	    return;
	default:
	    if( qt_modalEditingEnabled ) {
		if ( !isModalEditing() ) {
		    e->ignore();
		    return;
		}
	    }
    }
#endif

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
#ifndef QT_NO_CLIPBOARD
    case Key_F16: // Copy key on Sun keyboards
	copy();
	break;
#if defined (_WS_WIN_)
    case Key_Insert:
#endif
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
void MyQTextView::paletteChange( const QPalette & p )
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
Qt::TextFormat MyQTextView::textFormat() const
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
void MyQTextView::setTextFormat( Qt::TextFormat format )
{
    d->textformat = format;
    setText( d->original_txt, d->contxt ); // trigger update
}


/*!\internal
 */
void MyQTextView::updateLayout()
{
    if ( !isVisible() ) {
	d->dirty = TRUE;
	return;
    }

    QSize cs( viewportSize( contentsWidth(), contentsHeight() ) );
    int ymax = contentsY() + cs.height() + 1;

    delete d->fcresize;
    d->fcresize = new MyQRichTextFormatter( richText() );
    d->fcresize->initParagraph( 0, &richText() );
    d->fcresize->updateLayout( 0, ymax );

    MyQTextFlow* flow = richText().flow();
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
void MyQTextView::showEvent( QShowEvent* )
{
    if ( d->dirty )
	updateLayout();
}

void MyQTextView::clearSelection()
{
#ifndef QT_NO_DRAGANDDROP
    d->dragTimer->stop();
#endif
    if ( !d->selection )
	return; // nothing to do
    d->selection = FALSE;
    MyQRichTextIterator it( richText() );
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

#ifndef QT_NO_DRAGANDDROP
void MyQTextView::doStartDrag()
{
    QTextDrag* drag = new QTextDrag( selectedText(), this ) ;
    drag->drag();
}
#endif

void MyQTextView::doAutoScroll()
{
    QPoint pos = viewport()->mapFromGlobal( QCursor::pos() );
    if ( pos.y() < 0 )
	scrollBy( 0, -32 );
    else if (pos.y() > visibleHeight() )
	scrollBy( 0, 32 );
    doSelection( pos );
}

void MyQTextView::doSelection( const QPoint& pos )
{
    QPoint to( pos + QPoint( contentsX(), contentsY()  ) );
    if ( to != d->cursor ) {
	MyQRichTextIterator it( richText() );
	it.goTo( to );
	d->selection = TRUE;
	if ( (it.position() != d->selstart) && (it.position()  != d->selend) ) {
	    if ( it.position() < d->selorigin ) {
		d->selstart = it.position();
		d->selend = d->selorigin;
	    } else {
		d->selstart = d->selorigin;
		d->selend = it.position();
	    }
	    MyQRichTextIterator it2( richText() );
	    it2.goTo( d->cursor );
	    QRect r = it2.lineGeometry();
	    r = r.unite( it.lineGeometry() );
	    while ( it.position() < it2.position() && it.right( FALSE ) )
		r = r.unite( it.lineGeometry() );
	    while ( it2.position() < it.position() && it2.right( FALSE ) )
		r = r.unite( it2.lineGeometry() );
	    d->cursor = to;
	    repaintContents( r, FALSE );
	}
    }

    if ( pos.y() < 0 || pos.y() > visibleHeight() )
	d->scrollTimer->start( 100, FALSE );
    else
	d->scrollTimer->stop();
}

// vendor: the text between the top and the bottom edge, by the size of the letters. Not used.
QString MyQTextView::visibleText() const
{
    QFont f( font() );
    int size = f.pointSize();
    QScrollBar *bar = verticalScrollBar();
    int step = verticalScrollBar()->lineStep();
    MyQRichTextIterator it( richText() );
    it.goTo( QPoint( contentsX() + 8, contentsY() + 10 ) );
    MyQRichTextIterator it2( richText() );
    if ( contentsHeight() < visibleHeight() ) {
        if ( size == 16 ) {
            if ( contentsHeight() < 109 ) {
                QPoint end = QPoint( lineWidth(), contentsHeight() - 6 ) + QPoint( contentsX(), contentsY() );
                it2.goTo( end );
            }
            else {
                QPoint end = QPoint( visibleWidth() - 160, contentsHeight() - 10 ) + QPoint( contentsX(), contentsY() );
                it2.goTo( end );
            }
        } else {
            QPoint end = QPoint( lineWidth(), contentsHeight() - 10 ) + QPoint( contentsX(), contentsY() );
            it2.goTo( end );
        }
    } else if ( size == 16 ) {
        if ( bar->value() == bar->maxValue() ) {
            QPoint end = QPoint( visibleWidth() - 20, visibleHeight() - 10 ) + QPoint( contentsX(), contentsY() );
            it2.goTo( end );
        }
        else {
            QPoint end = QPoint( visibleWidth() - 171, visibleHeight() - 6 ) + QPoint( contentsX(), contentsY() );
            it2.goTo( end );
        }
    } else if ( size == 24 ) {
        QPoint end = QPoint( visibleWidth() - 52, visibleHeight() - step * 2 / 3 ) + QPoint( contentsX(), contentsY() );
        it2.goTo( end );
    } else if ( size == 12 ) {
        if ( bar->value() == bar->maxValue() ) {
            QPoint end = QPoint( visibleWidth() - 20, visibleHeight() - 10 ) + QPoint( contentsX(), contentsY() );
            it2.goTo( end );
        }
        else {
            QPoint end = QPoint( visibleWidth() - 172, visibleHeight() - 6 ) + QPoint( contentsX(), contentsY() );
            it2.goTo( end );
        }
    }
    QString s;
    if ( it.lineGeometry().y() >= contentsY() - step * 2 / 3 )
        s = it.text();
    while ( it.position() < it2.position() && it.right( FALSE ) ) {
        if ( size == 16 ) {
            if ( it.lineGeometry().y() >= contentsY() - 6 && it.lineGeometry().bottom() <= contentsY() + 200 )
                s += it.text();
        } else if ( size == 12 ) {
            if ( it.lineGeometry().y() >= contentsY() - 5 && it.lineGeometry().bottom() <= contentsY() + 203 )
                s += it.text();
        } else if ( size == 24 ) {
            if ( it.lineGeometry().y() >= contentsY() - 13 && it.lineGeometry().bottom() <= contentsY() + 202 )
                s += it.text();
        }
    }
    return s;
}

void MyQTextView::clipboardChanged()
{
#if defined(_WS_X11_)
    disconnect( QApplication::clipboard(), SIGNAL(dataChanged()),
		this, SLOT(clipboardChanged()) );
    clearSelection();
#endif
}

/*!\reimp
 */
void MyQTextView::focusInEvent( QFocusEvent * )
{
    setMicroFocusHint(width()/2, 0, 1, height(), FALSE);
}

/*!\reimp
 */
void MyQTextView::focusOutEvent( QFocusEvent * )
{
}

#endif  // QT_NO_TEXTVIEW
