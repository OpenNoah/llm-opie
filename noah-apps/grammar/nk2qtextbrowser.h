/****************************************************************************
** $Id: qt/src/widgets/qtextbrowser.h   2.3.10   edited 2005-01-24 $
**
** Definition of the NK2QTextBrowser class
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

#ifndef NK2QTEXTBROWSER_H
#define NK2QTEXTBROWSER_H

#ifndef QT_H
#include "qlist.h"
#include "qpixmap.h"
#include "qscrollview.h"
#include "qcolor.h"
#include "nk2qtextview.h"
#endif // QT_H

#ifndef QT_NO_TEXTBROWSER

class NK2QTextBrowserData;

class Q_EXPORT NK2QTextBrowser : public NK2QTextView
{
    Q_OBJECT
    Q_PROPERTY( QString source READ source WRITE setSource )

public:
    NK2QTextBrowser( QWidget *parent=0, const char *name=0 );
    ~NK2QTextBrowser();

    virtual void setSource(const QString& name);
    QString source() const;

    void setText( const QString& contents, const QString& context=QString::null );

    void scrollToAnchor(const QString& name);
    // RE: vendor delta
    void resetHighlightedText();


public slots:
    virtual void backward();
    virtual void forward();
    virtual void home();

signals:
    void backwardAvailable( bool );
    void forwardAvailable( bool );
    void highlighted( const QString& );
    void textChanged();
    void keyLeft();
    void keyRight();

protected:
    void viewportMousePressEvent( QMouseEvent* );
    void viewportMouseReleaseEvent( QMouseEvent* );
    void viewportMouseMoveEvent( QMouseEvent* );
    void keyPressEvent( QKeyEvent * e);
    void showEvent( QShowEvent* );
#ifdef QT_KEYPAD_MODE
    bool selectNextPrevHref(bool next);
    bool containsAnchor() const;
#endif

private:
    void popupDetail( const QString& contents, const QPoint& pos );
    QString anchorAt(const QPoint& pos); // public in 3.0
    NK2QTextBrowserData *d;

private:	// Disabled copy constructor and operator=
#if defined(Q_DISABLE_COPY)
    NK2QTextBrowser( const NK2QTextBrowser & );
    NK2QTextBrowser& operator=( const NK2QTextBrowser & );
#endif
};

#endif // QT_NO_TEXTBROWSER

#endif // NK2QTEXTBROWSER_H
