#ifndef BUTTONIMAGES_H
#define BUTTONIMAGES_H

/* The pictures of the title buttons, pressed and normal */
enum {
    BtnAdd, BtnAutoadd, BtnClose, BtnClear, BtnDelete, BtnFull, BtnLock, BtnNext, BtnOpen,
    BtnOriginal, BtnPause, BtnPlay, BtnPrevious, BtnRotateLeft, BtnRotateRight, BtnSetting,
    BtnSlide, BtnThumbnails, BtnUnlock, BtnZoomin, BtnZoomout, BtnView, BtnWallpaper
};

static const char buttonDown[][30] = {
    "add_clk.png",
    "autoadd_clk.png",
    "close_clk.png",
    "clear_clk.png",
    "delete_clk.png",
    "full_clk.png",
    "lock_clk.png",
    "next_clk.png",
    "open_clk.png",
    "original_clk.png",
    "pause_clk.png",
    "play_clk.png",
    "previous_clk.png",
    "rotate_left_clk.png",
    "rotate_right_clk.png",
    "setting_clk.png",
    "slide_clk.png",
    "thumbnails_clk.png",
    "unlock_clk.png",
    "zoomin_clk.png",
    "zoomout_clk.png",
    "view_clk.png",
    "wallpaper_clk.png",
};

static const char buttonUp[][30] = {
    "add.png",
    "autoadd.png",
    "close.png",
    "clear.png",
    "delete.png",
    "full.png",
    "lock.png",
    "next.png",
    "open.png",
    "original.png",
    "pause.png",
    "play.png",
    "previous.png",
    "rotate_left.png",
    "rotate_right.png",
    "setting.png",
    "slide.png",
    "thumbnails.png",
    "unlock.png",
    "zoomin.png",
    "zoomout.png",
    "view.png",
    "wallpaper.png",
};

#define BUTTON_IMAGE(b) (down ? buttonDown[b] : buttonUp[b])

#define PHOTO_PICS QString(QPEApplication::qpeDir() += QString("pics/np1000/photo/"))

#endif
