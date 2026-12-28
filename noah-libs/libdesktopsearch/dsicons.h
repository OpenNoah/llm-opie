// libdesktopsearch.so (np1501): the picture of a file by its extension. np1501/notes/60-system-programs.md
#ifndef DSICONS_H
#define DSICONS_H

#include <stdio.h>
#include "dstypemanager.h"

#define DS_PAGE_ROWS 8           // on a page of a list

// Leaves the calling function without a picture.
#define DS_ICON(pix, file, what) {                              \
        if (!pix.load(DS_PICS + file ".png")) {                 \
            puts("not load " what " picture~");                 \
            return;                                             \
        }                                                       \
    }

// A name without extension and path is a type.
#define DS_LOAD_ICON(pix, ext, path)                            \
    if (ext == "" && path.isEmpty())                     \
        DS_ICON(pix, "folder", "wenjianjia")             \
    else if (ext == "txt")                               \
        DS_ICON(pix, "txt", "txt")                       \
    else if (ext == "3gp") DS_ICON(pix, "3gp", "3gp")    \
    else if (ext == "amr") DS_ICON(pix, "amr", "amr")    \
    else if (ext == "avi") DS_ICON(pix, "avi", "avi")    \
    else if (ext == "avm") DS_ICON(pix, "avm", "avm")    \
    else if (ext == "avr") DS_ICON(pix, "avr", "avr")    \
    else if (ext == "bmp") DS_ICON(pix, "bmp", "bmp")    \
    else if (ext == "cas") DS_ICON(pix, "cas", "cas")    \
    else if (ext == "ctd") DS_ICON(pix, "ctd", "ctd")    \
    else if (ext == "dic") DS_ICON(pix, "dic", "dic")    \
    else if (ext == "dms") DS_ICON(pix, "dms", "dms")    \
    else if (ext == "doc") DS_ICON(pix, "doc", "doc")    \
    else if (ext == "gba") DS_ICON(pix, "gba", "gba")    \
    else if (ext == "gif") DS_ICON(pix, "gif", "gif")    \
    else if (ext == "html") DS_ICON(pix, "htm", "html")  \
    else if (ext == "jpg") DS_ICON(pix, "jpg", "jpg")    \
    else if (ext == "lan") DS_ICON(pix, "lan", "lan")    \
    else if (ext == "lrc") DS_ICON(pix, "lrc", "lrc")    \
    else if (ext == "mp3") DS_ICON(pix, "mp3", "mp3")    \
    else if (ext == "mp4") DS_ICON(pix, "mp4", "mp4")    \
    else if (ext == "ndf") DS_ICON(pix, "ndf", "ndf")    \
    else if (ext == "nes") DS_ICON(pix, "nes", "nes")    \
    else if (ext == "noh") DS_ICON(pix, "noh", "noh")    \
    else if (ext == "nwc") DS_ICON(pix, "nwc", "nwc")    \
    else if (ext == "nwe") DS_ICON(pix, "nwe", "nwe")    \
    else if (ext == "nwf") DS_ICON(pix, "nwf", "nwf")    \
    else if (ext == "nwm") DS_ICON(pix, "nwm", "nwm")    \
    else if (ext == "nwo") DS_ICON(pix, "nwo", "nwo")    \
    else if (ext == "nwx") DS_ICON(pix, "nwx", "nwx")    \
    else if (ext == "pdf") DS_ICON(pix, "pdf", "pdf")    \
    else if (ext == "plp") DS_ICON(pix, "plp", "plp")    \
    else if (ext == "png") DS_ICON(pix, "png", "png")    \
    else if (ext == "prg") DS_ICON(pix, "prg", "prg")    \
    else if (ext == "srt") DS_ICON(pix, "srt", "srt")    \
    else if (ext == "ssl") DS_ICON(pix, "ssl", "ssl")    \
    else if (ext == "swf") DS_ICON(pix, "swf", "swf")    \
    else if (ext == "tjd") DS_ICON(pix, "tjd", "tjd")    \
    else if (ext == "tnm") DS_ICON(pix, "tnm", "tnm")    \
    else if (ext == "vnt") DS_ICON(pix, "vnt", "vnt")    \
    else if (ext == "wav") DS_ICON(pix, "wav", "wav")    \
    else if (ext == "xls") DS_ICON(pix, "xls", "xls")    \
    else DS_ICON(pix, "unknown", "unknown")

#endif
