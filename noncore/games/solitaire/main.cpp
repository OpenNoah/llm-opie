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

#include "canvascardwindow.h"

// np1501: a program of its own (was OPIE_EXPORT_APP( OApplicationFactory<CanvasCardWindow> ))
#include <qpe/qpeapplication.h>
#include <qtextcodec.h>

extern "C" int judgePassword(int, int);     // libpassword: 0 if the user may not play

int main(int argc, char **argv)
{
    QPEApplication app(argc, argv);
    app.setDefaultCodec(QTextCodec::codecForName("gbk"));
    if (!judgePassword(1, 0))
        return 0;
    CanvasCardWindow game;
    app.setMainWidget(&game);
    game.show();
    return app.exec();
}
