// What the windows of grammar share.

#ifndef YCCPUBLIC_H
#define YCCPUBLIC_H

#include <qstring.h>
#include <qtextcodec.h>
#include <qimage.h>
#include <qpixmap.h>
#include <qpe/qpeapplication.h>

#define YCC_PICS "/pics/np1000/grammarStudy/"

/* The path of a picture */
#define YCC_PIC(name) (QPEApplication::qpeDir() + YCC_PICS + name)
/* Loads a picture into a pixmap */
#define YCC_LOAD(pix, name) (pix).convertFromImage(QImage(YCC_PIC(name)))

/* GBK text as unicode */
#define YCC_GBK(text) QTextCodec::codecForName("GBK")->toUnicode(text)

/* The title bar is drawn again */
#define YCC_REPAINT_TITLE() \
    QApplication::postEvent(topData()->qwsManager, new QPaintEvent(QRect(0, -24, width(), 24), FALSE))

#endif
