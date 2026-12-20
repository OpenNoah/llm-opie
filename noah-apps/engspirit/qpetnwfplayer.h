/*
 * qpetnwfplayer.h: QPetNwfPlayer, plays an .nwf movie with the neplayer
 * application. Vendor TU 0x633fb0..0x634724.
 */
#ifndef QPETNWFPLAYER_H
#define QPETNWFPLAYER_H

/* Only static members; never instantiated. */
class QPetNwfPlayer
{
public:
    static void PlayNwf(const char *file);
    /* file: absolute path, or a name under the game's nwf directory */
    static void Play(const char *file);
};

#endif
