/*
 * gamemusiclist.h: the list of songs of a music game (vendor TU
 * 0x595e30..0x59862c): every "<name>.ti" timing file in a directory that has
 * a "<name>.mp3" next to it.
 */
#ifndef GAMEMUSICLIST_H
#define GAMEMUSICLIST_H

#include <string>
#include <vector>

/* size 8 */
struct GameMusicInfo
{
    std::string mp3;                /* +0x0 "<dir><name>.mp3" */
    std::string ti;                 /* +0x4 "<dir><name>.ti" */
};

/* size 12 */
class GameMusicList : public std::vector<GameMusicInfo>
{
public:
    GameMusicList(const char *dir);
    ~GameMusicList();
    int Size();
    void CheckAndAddList(const char *file);
    void FileList(const char *dir);
};

#endif
