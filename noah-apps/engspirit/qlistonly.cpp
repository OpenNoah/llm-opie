/*
 * qlistonly.cpp: stands in for an unidentified vendor object.
 *
 * The vendor's link has one object more than the sources here (.comment has
 * one more "GCC: (GNU) 4.1.2" string, one per object). Its only trace is one
 * .pdr record, for QGList::count(), between qtextformat.o's last function and
 * qpetsoundplayer.o's first, and no allocated bytes: a translation unit that
 * defines nothing and includes <qlist.h> (which emits the inline virtual
 * QGList::count() and QGList's vtable as comdat copies that the link
 * discards) gives exactly that. Its name and other contents are unknown
 * (notes 17).
 */
#include <qlist.h>
