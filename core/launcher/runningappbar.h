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
***********************************************************************/

#ifndef RUNNING_APP_BAR_H
#define RUNNING_APP_BAR_H

#include <qobject.h>
#include <qpixmap.h>
#include <qcstring.h>   // QCString class + the QByteArray typedef (Qt2: a
                        // typedef, not a class — cannot be forward-declared)

class AppLnk;
class QString;

// np1000 vendor reconstruction (np1501 RE, 06-opie rounds 27z/27z-add46):
// the vendor RunningAppBar is a **QObject-based (NON-VISUAL) task tracker**,
// NOT the tree's QFrame visual bar. Vendor symbol set (16 syms):
// ctor(QObject*), received(QCString,QByteArray) [its OWN QCopChannel
// ("QPE/System") created in the ctor], applicationLaunched(QString const&),
// applicationTerminated(QString const&), addTask(AppLnk const&) =
// taskChanged(app,1), removeTask(AppLnk const&) = taskChanged(app,0),
// taskChanged(AppLnk const&,int) [signal], moc boilerplate. NO
// paintEvent/mousePressEvent/mouseReleaseEvent/sizeHint/tr — the vendor
// np1000 UI has no running-app bar widget (the desktop plugin renders
// everything).
//
// Vendor layout (ctor @ 0x432950): QObject@0 (36B), int selectedAppIndex
// @0x24 (initialized -1; never read again — vestigial), QPixmap @0x2c
// (default-constructed; unused by any method — vestigial). The tree's
// appList/spacing members and the appList bookkeeping + update() calls in
// addTask/removeTask are REMOVED (the vendor's addTask/removeTask are pure
// emits; no method touches a list).
class RunningAppBar : public QObject
{
	Q_OBJECT

public:
	RunningAppBar(QObject* parent);
	~RunningAppBar();

	void addTask(const AppLnk& appLnk);
	void removeTask(const AppLnk& appLnk);

	void applicationLaunched(const QString &);
	void applicationTerminated(const QString &);

signals:
	// emitted by addTask(1)/removeTask(0); connected by the vendor
	// Launcher::createGUI to Launcher::procTaskChanged.
	void taskChanged(const AppLnk&, int);

private slots:
	void received(const QCString& msg, const QByteArray& data);

private:
	int selectedAppIndex;   // vendor @0x24 (= -1; vestigial)
	int spacing;            // vendor @0x28 — UNINITIALIZED in the vendor ctor
	                        // (a vestigial 4-byte member from the visual-bar
	                        // era — the tree's original `spacing`; the vendor
	                        // ctor never initializes it and no vendor method
	                        // touches it; the name is a guess — the layout
	                        // slot @0x28 is what matters)
	QPixmap pm;             // vendor @0x2c (vestigial; name unknown)
};

#endif // RUNNING_APP_BAR_H