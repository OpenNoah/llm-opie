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
#ifndef SERVER_INTERFACE_H
#define SERVER_INTERFACE_H


#include <qstring.h>
#include <qpixmap.h>
#include <qwidget.h>
#include <qtopia/applnk.h>
#include <qtopia/storage.h>


// np1000 vendor reconstruction (np1501 RE, 06-opie.md round 27z): the virtual
// ORDER + signatures below match the vendor qpe Launcher primary vtable
// (indices 108-128): createGUI, destroyGUI, createIMEGUI, destroyIMEGUI,
// typeAdded(5-arg), typeRemoved, applicationAdded, applicationRemoved,
// allApplicationsRemoved, applicationStateChanged, documentAdded,
// documentRemoved, aboutToAddBegin, aboutToAddEnd, allDocumentsRemoved,
// documentChanged, storageChanged, applicationScanningProgress,
// documentScanningProgress, requiresApplications, requiresDocuments.
// Vendor deltas vs the upstream 1.7 interface:
//   - createIMEGUI()/destroyIMEGUI() added after destroyGUI (np1000 IME plugin
//     load/unload; the vendor Launcher dlopens the IME lib in createIMEGUI).
//   - typeAdded() gained a 5th QPixmap (the desktop-view icon the vendor
//     Launcher forwards to NMDesktopBase::newView). RE-FINE: the 5th arg's
//     exact source (documentlist passes the type pixmap).
//   - app2Lnks() added (a second AppLnkSet consulted as a findExec fallback
//     by RunningAppBar::applicationLaunched/Terminated + Launcher::systemMessage).
class ServerInterface {
public:
    virtual ~ServerInterface();

    virtual void createGUI() = 0;
    virtual void destroyGUI() = 0;

    // np1000 vendor additions: IME GUI plugin load/unload (vtable 110/111).
    // np1000 vendor (add45c): PURE virtual (no inline default bodies — the
    // vendor emits no weak ServerInterface::createIMEGUI/destroyIMEGUI
    // symbols; Launcher is the only implementor and overrides both).
    virtual void createIMEGUI() = 0;
    virtual void destroyIMEGUI() = 0;

    // These notify of the application categories, like what is used in the current launcher tabs,
    // for example "Applications", "Games" etc.
    virtual void typeAdded( const QString& type, const QString& name, const QPixmap& pixmap, const QPixmap& bgPixmap, const QPixmap& icon ) = 0;
    virtual void typeRemoved( const QString& type ) = 0;

    // These functions notify when an application is added or removed and to which category it belongs
    virtual void applicationAdded( const QString& type, const AppLnk& doc ) = 0;
    virtual void applicationRemoved( const QString& type, const AppLnk& doc ) = 0;
    virtual void allApplicationsRemoved() = 0;
    // Useful for wait icons, or running application lists etc
    enum ApplicationState { Launching, Running, Terminated };
    virtual void applicationStateChanged( const QString& name, ApplicationState state ) = 0;
    static const AppLnkSet& appLnks();
    // np1000 vendor addition: second AppLnkSet (findExec fallback).
    static const AppLnkSet& app2Lnks();

    // These functions notify of adding, removal and changes of document links used in the documents tab for example
    // np1000 vendor vtable order (Launcher's ServerInterface sub-vtable, 2026-12-18):
    // aboutToAddBegin/End come before documentAdded/documentRemoved.
    virtual void aboutToAddBegin() {}
    virtual void aboutToAddEnd() {}
    virtual void documentAdded( const DocLnk& doc ) = 0;
    virtual void documentRemoved( const DocLnk& doc ) = 0;
    virtual void allDocumentsRemoved() = 0;
    virtual void documentChanged( const DocLnk& oldDoc, const DocLnk& newDoc ) = 0;

    virtual void storageChanged( const QList<FileSystem> & ) = 0;

    virtual void applicationScanningProgress( int percent ) = 0;
    virtual void documentScanningProgress( int percent ) = 0;

    // Tells the server if the GUI needs to be updated about documents or applnks
    virtual bool requiresApplications() const = 0;
    virtual bool requiresDocuments() const = 0;

    enum DockArea { Top, Bottom, Left, Right };
    // np1000 vendor (add45c): dockWidget() removed (no vendor symbol — the
    // vendor keeps the DockArea enum + LayoutManager::addDocked, but not the
    // ServerInterface::dockWidget static wrapper).
};


#endif // SERVER_INTERFACE_H
