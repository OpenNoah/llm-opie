// The application side of the shared sources in ../WikiHandPublic/src, which include
// "hbpublic.h" from the application's directory (HandBookcase has its own). Here: the
// WikipediaSearch flavour of HBResult (see hbresult.h) and WikipediaSearch's pictures.

#ifndef HBPUBLIC_H
#define HBPUBLIC_H

#include "wsglobal.h"

#define WIKIPEDIASEARCH
#define hbLoadPixmap wsLoadPixmap
#ifdef NOAH_HOST_RESIZE
// A background picture for a page of size w x h: the picture at the top, in the middle, its
// stripes around it.
QPixmap hbBackground(const QString &name, int w, int h);
#endif

#endif
