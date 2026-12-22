/*
 * gamemusiclist.cpp: GameMusicList (vendor TU 0x595e30..0x59862c).
 *
 * Vendor quirks kept:
 * - FileList() returns without closedir() when lstat() fails on an entry
 *   (and stops listing the directory there).
 * - CheckAndAddList() copies the path into a 256-byte buffer unchecked.
 */
#include <stdio.h>
#include <qpe/noahrootfs.h>   /* NOAH_PATH_C: host builds */
#include <string.h>
#include <dirent.h>
#include <sys/stat.h>

#include "gamemusiclist.h"

GameMusicList::GameMusicList(const char *dir)
{
    FileList(dir);
}

int GameMusicList::Size()
{
    return list.size();
}

GameMusicList::~GameMusicList()
{
}

/* Adds the songs of the regular files directly in dir (dir must end in
 * '/'). */
void GameMusicList::FileList(const char *dir)
{
    DIR *d;
    if ((d = opendir(NOAH_PATH_C( dir ))) == NULL)
        return;
    struct dirent *ent;
    while ((ent = readdir(d)) != NULL) {
        if (strcmp(ent->d_name, ".") == 0 || strcmp(ent->d_name, "..") == 0)
            continue;
        std::string path(dir);
        path += ent->d_name;
        struct stat st;
        /* Vendor quirk: returns without closedir(). */
        if (lstat(NOAH_PATH_C( path.c_str() ), &st) < 0)
            return;
        if (S_ISDIR(st.st_mode))
            continue;
        if (S_ISREG(st.st_mode))
            CheckAndAddList(path.c_str());
    }
    closedir(d);
}

/* Adds file if it is "<name>.ti" and "<name>.mp3" exists. */
void GameMusicList::CheckAndAddList(const char *file)
{
    char mp3[256];
    int len = strlen(file);
    if (len > 3) {
        const char *ext = &file[len - 3];
        if (strcmp(ext, ".ti") == 0) {
#ifndef __mips__
            if (len + 2 > (int)sizeof(mp3))
                return;
#endif
            strcpy(mp3, file);      /* Vendor quirk: no length check */
            char *p = &mp3[len - 3];
            strcpy(p, ".mp3");
            FILE *fp;
            if ((fp = fopen(NOAH_PATH_C( mp3 ), "rb")) == NULL)
                return;
            fclose(fp);
            GameMusicInfo info;
            info.mp3 = mp3;
            info.ti = file;
            list.push_back(info);
        }
    }
}
