/****************************************************************************
** $Id: qt/src/widgets/qtextview.h   2.3.10   edited 2005-01-24 $
**
** Definition of the MyNMQTextView class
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
 * libNMGui (NP1501): the vendor's copy of Qt 2.3's qtextview.h, QTextView
 * renamed MyNMQTextView, with the vendor's additions. Library-private: the apps
 * use nmgui.h.
 */

#ifndef MyNMQTEXTVIEW_H
#define MyNMQTEXTVIEW_H

#ifndef QT_H
#include "qlist.h"
#include "qpixmap.h"
#include "qscrollview.h"
#include "qcolor.h"
#endif // QT_H

#ifndef QT_NO_TEXTVIEW

class MyNMQRichText;
class QTextViewData;
class MyCDQStyleSheet;
class QMimeSourceFactory;

class Q_EXPORT MyNMQTextView : public QScrollView
{
    Q_OBJECT
    friend class AutoScreen;
    Q_PROPERTY( QString text READ text WRITE setText )
    Q_PROPERTY( TextFormat textFormat READ textFormat WRITE setTextFormat )
    Q_PROPERTY( QBrush paper READ paper WRITE setPaper )
    Q_PROPERTY( QColorGroup paperColorGroup READ paperColorGroup WRITE setPaperColorGroup )
    Q_PROPERTY( QColor linkColor READ linkColor WRITE setLinkColor )
    Q_PROPERTY( bool linkUnderline READ linkUnderline WRITE setLinkUnderline )
    Q_PROPERTY( QString documentTitle READ documentTitle )

public:
    /* How the user made the selection textSelected() reports (names ours):
       a tap selects the word or image under the pen, a drag across items
       selects a range. */
    enum TextSelectionMethod { SelectByTap, SelectByDrag };

    MyNMQTextView(QWidget *parent=0, const char *name=0);
    MyNMQTextView( const QString& text, const QString& context = QString::null,
	       QWidget *parent=0, const char *name=0);
    ~MyNMQTextView();

    virtual void setText( const QString& text, const QString& context  );
    void setText( const QString& text ); // write function for 'text' property
    virtual QString text() const;
    virtual QString context() const;

    TextFormat textFormat() const;
    void setTextFormat( TextFormat );


    MyCDQStyleSheet* styleSheet() const;
    void setStyleSheet( MyCDQStyleSheet* styleSheet );


    // convenience functions
    void setPaper( const QBrush& pap);
    // ##### This non const thing is obsolete
    const QBrush& paper();
    const QBrush& paper() const;

    void setPaperColorGroup( const QColorGroup& colgrp);
    const QColorGroup &paperColorGroup() const;

    void setLinkColor( const QColor& );
    const QColor& linkColor() const;

    void setLinkUnderline( bool );
    bool linkUnderline() const;

    void setMimeSourceFactory( QMimeSourceFactory* factory );
    QMimeSourceFactory* mimeSourceFactory() const;

    QString documentTitle() const;

    int heightForWidth( int w ) const;

    void append( const QString& text );

    bool hasSelectedText() const;
    QString selectedText() const;

    /* Vendor additions. */
    QString visibleText() const;
    void clearSelection();
    void setPageKeyEnabled( bool );
    bool getPageKeyEnabled();

public slots:
#ifndef QT_NO_CLIPBOARD
   void copy();
#endif
   void selectAll();
    void resizeContents( int w, int h );


protected:
    void drawContentsOffset(QPainter*, int ox, int oy,
			    int cx, int cy, int cw, int ch);
    void resizeEvent(QResizeEvent*);
    void viewportResizeEvent(QResizeEvent*);
    void viewportMousePressEvent( QMouseEvent* );
    void viewportMouseReleaseEvent( QMouseEvent* );
    void viewportMouseMoveEvent( QMouseEvent* );
    void keyPressEvent( QKeyEvent * );
    void showEvent( QShowEvent* );
    void focusInEvent( QFocusEvent * );
    void focusOutEvent( QFocusEvent * );

protected:

    MyNMQRichText& richText() const;
    void paletteChange( const QPalette & );

private slots:
    void doResize();
    void clipboardChanged();
    void doAutoScroll();

private:
    void init();
    void createRichText();
    friend class MyNMQRichText;
    QTextViewData* d;
    bool unknownC4;			// set to FALSE by the constructors, not used
    void updateLayout();
    void doSelection( const QPoint& );

    QString selectedRichText() const;

signals:
    void textSelected( const QString &, const QRect &, const QPoint &,
                       MyNMQTextView::TextSelectionMethod );
    void imageClicked( unsigned int );

private:	// Disabled copy constructor and operator=
#if defined(Q_DISABLE_COPY)
    MyNMQTextView( const MyNMQTextView & );
    MyNMQTextView& operator=( const MyNMQTextView & );
#endif
};

#endif // QT_NO_TEXTVIEW

#endif // MyNMQTEXTVIEW_H
