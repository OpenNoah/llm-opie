/*  This file is part of the KDE project
    Copyright (C) 2001 Simon Hausmann <hausmann@kde.org>
    Copyright (C) 2006 basysKom GmbH <info@basyskom.de>
    Copyright (C) 2006 ROAD GmbH <info@road-gmbh.de>

    This library is free software; you can redistribute it and/or
    modify it under the terms of the GNU Library General Public
    License as published by the Free Software Foundation; either
    version 2 of the License, or (at your option) any later version.

    This library is distributed in the hope that it will be useful,
    but WITHOUT ANY WARRANTY; without even the implied warranty of
    MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU
    Library General Public License for more details.

    You should have received a copy of the GNU Library General Public License
    along with this library; see the file COPYING.LIB.  If not, write to
    the Free Software Foundation, Inc., 51 Franklin Street, Fifth Floor,
    Boston, MA 02110-1301, USA.
*/


#include "run.h"
#include "view.h"

#include <khtml_part.h>

Run::Run( View *view, const KURL &url, const KParts::URLArgs &args )
    : KHTMLRun( static_cast<KHTMLPart *>(view->part()), 0,
		    url, args, true )
{
    m_view = view;
}

void Run::foundMimeType( const QString &mimeType )
{ 
    kdDebug() << "Run::foundMimeType( " << mimeType << " ) url: " << m_strURL << endl;
    mimeType.ascii(); // vendor: not used
    QString type = mimeType;
    // vendor: every type goes to the view, only KHTMLPart asks for "Save As"
    m_view->openURL( m_strURL, type, urlArgs() );
#if 0
    // FIXME: maybe we should read this mimetype list from the config file
    if (type == "text/html" || type=="text/xml" || 
            type=="application/xhtml+xml" || type=="text/plain") 
        m_view->openURL( m_strURL, type, urlArgs() );
    else
    {
        if ( type != "inode/directory" && // dirs can't be saved
            !m_strURL.isLocalFile() )
        {
//            if ( isTextExecutable(mimeType) )
//                mimeType = QString::fromLatin1("text/plain"); // view, don't execute
            QString suggestedFilename = m_strURL.filename(); 
            KHTMLPopupGUIClient::saveURL( part()->widget(), i18n( "Save As" ), m_strURL, urlArgs().metaData(), QString::null, 0, suggestedFilename, type );

            m_bFinished = true;
            emit error();
            return;
        }
    }
#endif
}

void Run::handleError( KIO::Job *job)
{
    emit error();
    // Show an error page if possible.
    static_cast< KHTMLPart *>(m_view->part())->showError(job);
}
