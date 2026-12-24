/*
 * Copyright (C) 2000 Stefan Schimanski <schimmi@kde.org>
 *
 * This program is free software; you can redistribute it and/or
 * modify it under the terms of the GNU Library General Public
 * License as published by the Free Software Foundation; either
 * version 2 of the License, or (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU
 * Library General Public License for more details.
 *
 * You should have received a copy of the GNU Library General Public
 * License along with this program; if not, write to the Free
 * Software Foundation, Inc., 675 Mass Ave, Cambridge, MA 02139, USA.
 */

#include "kbounce.h"

// np1501: a program of its own (was OPIE_EXPORT_APP( OApplicationFactory<KJezzball> ))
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
    KJezzball game(0, 0, 0);
    app.setMainWidget(&game);
    NOAH_STAGE(320, 240)
    NOAH_VIEW_SCALED(&game)
    game.show();
    return app.exec();
}
