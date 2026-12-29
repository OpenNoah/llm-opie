/* This file is part of the KDE Project
   Copyright (c) 2002 Paul Chitescu <paulc-devel@null.ro>

   This library is free software; you can redistribute it and/or
   modify it under the terms of the GNU Library General Public
   License version 2 as published by the Free Software Foundation.

   This library is distributed in the hope that it will be useful,
   but WITHOUT ANY WARRANTY; without even the implied warranty of
   MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU
   Library General Public License for more details.

   You should have received a copy of the GNU Library General Public License
   along with this library; see the file COPYING.LIB.  If not, write to
   the Free Software Foundation, Inc., 51 Franklin Street, Fifth Floor,
   Boston, MA 02110-1301, USA.
*/

#ifndef __KSIMPLESOUND_H
#define __KSIMPLESOUND_H

#include <config.h>
#include <qobject.h>
#include <qwidget.h> // vendor:

#ifdef QT_NO_SOUND
#error KSimpleSound needs QSound support compiled in Qt
#endif

#include <kparts/part.h>
#include <kparts/factory.h>

// vendor: the sound's own widget, with the buttons to play and stop
class KSoundWidget : public QWidget
{
	Q_OBJECT
public:
    KSoundWidget( QWidget *parent = 0, const char *name = 0 );
    ~KSoundWidget();

private:
    void *m_unused;                     // vendor: four bytes that nobody uses
};

class KSimpleSound : public KParts::ReadOnlyPart
{
	Q_OBJECT
public:
    KSimpleSound( QWidget *parentWidget, const char *widgetName,
		  QObject *parent, const char *name,
		  const QStringList &args = QStringList() );

    virtual ~KSimpleSound();

public slots:
    virtual void play();
    virtual void stop();                // vendor:

protected slots:
    void fileOpen();

protected:
    virtual bool openFile();
    bool m_autoplay;
    bool m_loop;
    bool m_hidden;                      // vendor: hidden="true"
    KSoundWidget *m_soundWidget;
};

class SimpleSoundFactory : public KParts::Factory
{
	Q_OBJECT
public:
    SimpleSoundFactory();
    virtual ~SimpleSoundFactory();

    static KInstance* instance();

protected:
    virtual KParts::Part* createPartObject( QWidget *parentWidget, const char *widgetName,
                                            QObject *parent, const char *name,
					    const char *classname = "KParts::ReadOnlyPart",
					    const QStringList &args = QStringList() );
};

#endif // __KSIMPLESOUND_H
