// nesplayer: FCE Ultra 0.98.13-pre with a window of its own. Started by gameplatform with the path of a game.
#include <qpe/qpeapplication.h>
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/time.h>
#include <sys/types.h>
#include <unistd.h>
#include "gamewnd.h"
#include "vendornames.h"

extern "C" {
#include "src/driver.h"
#include "src/drivers/common/config.h"
#include "src/drivers/pc/settings.h"
int zsnes_main(int argc, char **argv);
void zsnes_delay_cb(uint32 ms);
uint8 *zsnes_get_base_directory_callback(void);
uint64 FCEUD_GetTime(void);
uint64 FCEUD_GetTimeFreq(void);
extern FILE *fp_write;
DSETTINGS g_settings;

// Nobody reads or writes a configuration file
CFGSTRUCT DriverConfig[] = {
    AC(g_settings.special),
    AC(g_settings.specialfs),
    AC(_doublebuf),
    AC(_xscale),
    AC(_yscale),
    AC(_xscalefs),
    AC(_yscalefs),
    AC(_bpp),
    AC(_efx),
    AC(_efxfs),
    AC(_fullscreen),
    AC(_xres),
    AC(_yres),
    ENDCFGSTRUCT
};
}

static struct timeval start;

void FCEUD_PrintError(char *s)
{
    printf("%s\n", s);
}

void FCEUD_Message(char *s)
{
    fputs(s, stdout);
}

// As SDL_Delay()
void zsnes_delay_cb(uint32 ms)
{
    int r;
    struct timeval tv;
    uint64 then, now;
    int64 elapsed;
    then = FCEUD_GetTime();
    do {
        errno = 0;
        now = FCEUD_GetTime();
        elapsed = now - then;
        then = now;
        if (elapsed >= ms)
            break;
        ms -= elapsed;
        tv.tv_sec = ms / 1000;
        tv.tv_usec = (ms % 1000) * 1000;
        r = select(0, 0, 0, 0, &tv);
    } while (r && errno == EINTR);
}

FILE *FCEUD_UTF8fopen(const char *name, const char *mode)
{
    return fopen(name, mode);
}

uint8 *zsnes_get_base_directory_callback(void)
{
    char *home = getenv("HOME");
    char *dir;
    if (home) {
        dir = (char *)malloc(strlen(home) + 1 + 7);
        strcpy(dir, home);
        strcat(dir, "/.zsnes");
    } else {
        dir = (char *)malloc(1);
        *dir = 0;
        puts(dir);
    }
    return (uint8 *)dir;
}

static void SetDefaults()
{
    g_settings.special = g_settings.specialfs = 0;
    _bpp = 8;
    _xres = 256;
    _yres = 240;
    _fullscreen = 0;
    _xscale = 1;
    _yscale = 1;
    _xscalefs = _yscalefs = 1;
    _efx = _efxfs = 0;
}

int main(int argc, char **argv)
{
    QPEApplication app(argc, argv);
    QString file(argv[1]);
    CGameWnd wnd(file.latin1());
    app.setMainWidget(&wnd);
    wnd.showFullScreen();
    QPEApplication::grabKeyboard();
    app.processEvents();
    fprintf(stderr, "qpe_run\n");
    SetDefaults();
    gettimeofday(&start, 0);
    zsnes_main(argc, argv);
    // RE: vendor: nobody opens fp_write
#ifdef __mips__
    fclose(fp_write);
#endif
    fprintf(stderr, "qpe_exit\n");
    QPEApplication::grabKeyboard();
    qApp->processEvents();
    QPEApplication::ungrabKeyboard();
    QApplication::exit(0);
    return 0;
}

// Milliseconds since the start, as SDL_GetTicks()
uint64 FCEUD_GetTime(void)
{
    struct timeval now;
    gettimeofday(&now, 0);
    return (now.tv_sec - start.tv_sec) * 1000 + (now.tv_usec - start.tv_usec) / 1000;
}

uint64 FCEUD_GetTimeFreq(void)
{
    return 1000;
}
