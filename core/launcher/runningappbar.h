/**********************************************************************
** Copyright (C) 2000-2002 Trolltech AS.  All rights reserved.
**
** This file is part of the Qtopia Environment.
**
** This file may be distributed and/or modified under the terms of the
** GNU General Public License version 2 as published by the Free Software
** Foundation and appearing in the file LICENSE.GPL included in the
** packaging of this file.
**
** This file is provided AS IS with NO WARRANTY OF ANY KIND, INCLUDING THE
** WARRANTY OF DESIGN, MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE.
**
** See http://www.trolltech.com/gpl/ for GPL licensing information.
**
** Contact info@trolltech.com if any conditions of this licensing are
** not clear to you.
**
**********************************************************************/

#ifndef RUNNING_APP_BAR_H
#define RUNNING_APP_BAR_H

#include <qframe.h>
#include <qlist.h>

class AppLnk;
class QCString;
class QPaintEvent;
class QMouseEvent;
class QSize;
class QString;

// np1000 vendor reconstruction (np1501 RE, 06-opie round 27z): the vendor
// RunningAppBar is a QObject-based (non-visual) task tracker whose addTask/
// removeTask simply emit taskChanged(const AppLnk&, int); Launcher::
// procTaskChanged is connected to that signal (createGUI) and forwards the
// task state to the NMDesktopBase desktop (setTask). The tree's QFrame-based
// visual bar is kept here for build continuity (taskbar.cpp); the appList/
// paint/mouse machinery is vestigial once the tab-less Launcher (which never
// shows the bar) lands. RE-FINE: the vendor base is QObject, ctor(QObject*).
class RunningAppBar : public QFrame
{
	Q_OBJECT

public:
	RunningAppBar(QWidget* parent);
	~RunningAppBar();

	void addTask(const AppLnk& appLnk);
	void removeTask(const AppLnk& appLnk);
	void paintEvent(QPaintEvent* event);
	void mousePressEvent(QMouseEvent*);
	void mouseReleaseEvent(QMouseEvent*);
	QSize sizeHint() const;

	void applicationLaunched(const QString &);
	void applicationTerminated(const QString &);

signals:
	// np1000 vendor addition: emitted by addTask(1)/removeTask(0); connected
	// by the vendor Launcher::createGUI to Launcher::procTaskChanged.
	void taskChanged(const AppLnk&, int);

private slots:
	void received(const QCString& msg, const QByteArray& data);

private:
	QList<AppLnk> appList;
	int selectedAppIndex;
	int spacing;
};

#endif
