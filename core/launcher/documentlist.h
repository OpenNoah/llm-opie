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
#ifndef DOCUMENT_LIST_H
#define DOCUMENT_LIST_H


#include <qobject.h>
#include <qtopia/applnk.h>


class DocumentListPrivate;
class ServerInterface;

class DocumentList : public QObject {
    Q_OBJECT
public:
    DocumentList( ServerInterface *serverGui, bool scanDocs = TRUE,
          QObject *parent = 0, const char *name = 0 );
    ~DocumentList();

    void linkChanged( QString link );
    void restoreDone();
    // np1000 vendor (add45c): storageChanged() removed (no vendor symbol —
    // Server::storageChanged no longer calls it).
    void sendAllDocLinks();

    void reloadAppLnks();
    void reloadDocLnks();
    void reforceDocuments();
    void DiffAppLnks();
    // np1000 vendor (add96 RE, dead helper @0x42b2c0): see documentlist.cpp.
    void relinkTimed();

// Orig DocList stuff
    // np1000 vendor (add45c): start() removed (no vendor symbol; it was a
    // dead resume() wrapper).
    void pause();
    void resume();
    void rescan();

    static AppLnkSet *appLnkSet;
    // np1000 vendor (add62 RE): the SECOND app set — vendor B @0x4d3864
    // (_ZN12DocumentList10app2LnkSetE). Built by reloadAppLnks() from
    // MimeType::apps2FolderName() (libqpe T @0x4c794); returned by
    // ServerInterface::app2Lnks(); the findExec fallback set consulted by
    // AppLauncher::sigStopped(). PUBLIC — three TUs reference it.
    static AppLnkSet *app2LnkSet;

/*
    void resend();
signals:
    void added( const DocLnk& doc );
    void removed( const DocLnk& doc );
    void changed( const DocLnk& oldDoc, const DocLnk& newDoc );
    void allRemoved();
    void doneForNow();
private slots:
   void resendWorker();
*/
private slots:
    void startInitialScan();
protected:
    void timerEvent( QTimerEvent *te );
private:
    void add( const DocLnk& doc );
    DocumentListPrivate *d;

};


#endif

