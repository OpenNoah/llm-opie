/****************************************************************************
** $Id: qt/src/widgets/qtabbar.h   2.3.10   edited 2005-01-24 $
**
** Definition of VTab and VTabBar classes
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

#ifndef VTABBAR_H
#define VTABBAR_H

#ifndef QT_H
#include "qwidget.h"
#include "qpainter.h"
#include "qlist.h"
#include "qiconset.h"
#endif // QT_H

#ifndef QT_NO_TABBAR

class Q_EXPORT VTab
{
public:
    VTab(): enabled( TRUE ), id( 0 ), iconset( 0 ) {}
    virtual ~VTab();
    VTab( const QString& text )
	: label( text ), enabled( TRUE ), id( 0 ), iconset( 0 ) {}
    VTab( const QIconSet& icon, const QString& text = QString::null )
	: label( text ), enabled( TRUE ), id( 0 ), iconset( new QIconSet(icon) ) {}
#if 1
    void setText( const QString& text) { label = text; }
    QString text() const { return label; }
    void setIconSet( const QIconSet& icon ) { iconset = new QIconSet( icon ); }
    QIconSet* iconSet() const { return iconset; }
    void setRect( const QRect& rect ) { r = rect; }
    QRect rect() const { return r; }
    void setEnabled( bool enable ) { enabled = enable; }
    bool isEnabled() const { return enabled; }
    void setIdentifier( int i ) { id = i; }
    int identitifer() const { return id; }
#endif
// private: (public for compatibility, ### change 3.0)
    QString label;
    QRect r;    // the bounding rectangle of this - may overlap with others
    bool enabled;
    int id;
    QIconSet* iconset;     // optional iconset
};


struct VTabPrivate;


class Q_EXPORT VTabBar: public QWidget
{
    Q_OBJECT

public:
    VTabBar( QWidget *parent = 0, const char *name = 0 );
   ~VTabBar();

    enum Shape { RoundedAbove, RoundedBelow,
		 TriangularAbove, TriangularBelow };

    Shape shape() const;
    virtual void setShape( Shape );

    void show();

    virtual int addTab( VTab * );
    virtual int insertTab( VTab *, int index = -1 );
    virtual void removeTab( VTab * );

    virtual void setTabEnabled( int, bool );
    bool isTabEnabled( int ) const;

    QSize sizeHint() const;
    QSize minimumSizeHint() const;
    QSizePolicy sizePolicy() const;

    int currentTab() const;
    int keyboardFocusTab() const;

    VTab * tab( int );
    int count() const;

    virtual void layoutTabs();

public slots:
    virtual void setCurrentTab( int );
    virtual void setCurrentTab( VTab * );

signals:
    void  selected( int );

protected:
    virtual void paint( QPainter *, VTab *, bool );
    virtual void paintLabel( QPainter*, const QRect&, VTab*, bool ) const;

    void focusInEvent( QFocusEvent *e );
    void focusOutEvent( QFocusEvent *e );

    virtual VTab * selectTab( const QPoint & p ) const;
    void updateMask();

    void resizeEvent( QResizeEvent * );
    void paintEvent( QPaintEvent * );
    void mousePressEvent ( QMouseEvent * );
    void mouseReleaseEvent ( QMouseEvent * );
    void keyPressEvent( QKeyEvent * );
    void styleChange( QStyle& );

    QList<VTab> * tabList();

private slots:
    void scrollTabs();

private:
    QList<VTab> * l;
    QList<VTab> * lstatic;
    void drawTab( QPainter *, const VTabBar *, VTab *, bool );
    void drawTabMask( QPainter *, const VTabBar *, VTab *, bool );
    void makeVisible( VTab* t  );
    void updateArrowButtons();
    VTabPrivate * d;
    int rowHeight;

private:	// Disabled copy constructor and operator=
#if defined(Q_DISABLE_COPY)
    VTabBar( const VTabBar & );
    VTabBar& operator=( const VTabBar & );
#endif
};


#endif // QT_NO_TABBAR

#endif // VTABBAR_H
