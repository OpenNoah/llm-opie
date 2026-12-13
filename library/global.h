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
#ifndef GLOBAL_H
#define GLOBAL_H

#include <qstringlist.h>
#include <qguardedptr.h>
#include <qpixmap.h>
class QDawg;
class QLabel;
class QWidget;
class AppLnk;
class DocLnkSet;

class Global
{
public:
    Global();

    // Dictionaries
    static const QDawg& fixedDawg();
    static const QDawg& addedDawg();
    static const QDawg& dawg(const QString& name);

    static void addWords(const QStringList& word);
    static void addWords(const QString& dictname, const QStringList& word);
    // static void removeWords(const QStringList& word); -- if someone wants it

    static void createDocDir();

    static void findDocuments(DocLnkSet* folder, const QString &mimefilter=QString::null);

    static QString applicationFileName(const QString& appname, const QString& filename);

    struct Command {
	const char *file;
	QWidget *(*func)( bool );
	bool maximized;
	bool documentary;
    };
    static void setBuiltinCommands( Command* );

    static void execute( const QString &exec, const QString &document=QString::null );
    // np1501 vendor additions: qcop relays of execute() with vendor-specific
    // message names (decoded from libqpe; bodies identical to execute()).
    // NOTE: xxExecute's two-arg message carries a vendor typo: "xxEexecute(...)".
    static void xxExecute( const QString &exec, const QString &document=QString::null );
    static void exappExecute( const QString &exec, const QString &document=QString::null );
    static void setDocument( QWidget* receiver, const QString& document );
    static bool terminateBuiltin( const QString& );
    static void terminate( const AppLnk* );

    static bool isBuiltinCommand( const QString &name );

    // system messaging
    static void applyStyle();
    static void statusMessage(const QString&);
    static QWidget *shutdown( bool = FALSE );
    static QWidget *restart( bool = FALSE );
    static void hideInputMethod();
    static void showInputMethod();

    // noahmobile NP1000 extensions (vendor)
    static void OpenLEDLight_Cycle(int);
    static void OpenLEDLight_One(int);
    static void CloseLEDLight();
    static int Np1000_getDeviceInfo(QString& model, QString& version,
                                    QString& revision, QString& serial);
    static int Np1000_version_check();
    static void showInputMethodNew();
    static void setInputMethods(ushort m);

    // noahmobile NP1000 desktop-background extensions (vendor)
    static int getDesktopMode();
    static int getDesktopBackgroupMode();
    static QPixmap getDesktopBackgroupPixmap();
    static int setDesktopBackgroupPixmap(const QPixmap& pm);
    static void setDesktopBackgroupMode(int mode);

    // noahmobile NP1000 disk-size extensions (vendor)
    static int Np1000_getUsrDiskSize(double& total, double& freeSize);
    static int Np1000_getUsrDiskSize(QString& total, QString& freeSize);
    static int Np1000_getSdSize(double& total, double& freeSize);
    static int Np1000_getSdSize(QString& total, QString& freeSize);
    static QString Np1000_mmc_fat_check();

    // noahmobile NP1000 screensaver extension (vendor; imported by bin/qpe)
    static int Np1000_restartScreenSaver();
    static void setDefaultBlueStormStyle();
    static void setFileTypeToApp( const QStringList& fileTypes, const QString& app, bool b );

    static void writeHWClock();

    static QString shellQuote(const QString& s);
    static QString stringQuote(const QString& s);

#ifdef QTOPIA_INTERNAL_LANGLIST
    static QStringList languageList();
    static QStringList helpPath();
#endif

private:
    static void invoke( const QString &exec);
    static Command* builtin;
    static QGuardedPtr<QWidget> *running;
};

#endif
