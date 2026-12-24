/**********************************************************************
** Copyright (C) 2000 Trolltech AS.  All rights reserved.
**
** This file is part of Qtopia Environment.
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

#include "toplevel.h"

// np1501: a program of its own (was OPIE_EXPORT_APP( OApplicationFactory<KAstTopLevel> ))
#include <qpe/qpeapplication.h>
#include <qpe/noahstage.h>       // NOAH_STAGE: host builds
#include <qtextcodec.h>
#include "libpassword.h"

int main(int argc, char **argv)
{
    QPEApplication app(argc, argv);
    app.setDefaultCodec(QTextCodec::codecForName("gbk"));
    if (!judgePassword(GamePassword, 0))
        return 0;
    KAstTopLevel game;
    app.setMainWidget(&game);
    NOAH_STAGE(320, 240)
    NOAH_VIEW_SCALED(&game)
    game.show();
    return app.exec();
}
