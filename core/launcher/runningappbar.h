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

	// np1000 vendor (add81 RE): the vendor's moc meta-object carries THREE
	// SLOTS — staticMetaObject 0x21c vs the tree's 0x188 for one:
	// applicationLaunched(const QString&) + applicationTerminated(const
	// QString&) (BOTH Public access — the vendor's new_metaaccess(3)
	// writes 2/2/0; the tree had them as plain public methods) +
	// received(...) (Private — unchanged). Decoded from the vendor's
	// lazy-init @0x47ff14: slot names "applicationLaunched(const
	// QString&)"/"applicationTerminated(const QString&)" (.rodata
	// 0x48DCC0/0x48DCE4) + "received(const QCString&,const
	// QByteArray&)" (0x48DD0C); class "RunningAppBar" (0x48DCB0), super
	// "QObject" (0x48A1E8); 1 signal taskChanged (moc-normalized WITHOUT
	// the space: "taskChanged(const AppLnk&,int)" @0x48DD38 — the tree's
	// declaration keeps the space; moc strips it). Declaration order =
	// moc order (proven by NMQUSBMsgBox add79): appLaunched BEFORE
	// appTerm BEFORE received. The Launcher's direct calls
	// (launcher.cpp:277/279) still work — public slots are public.
public slots:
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