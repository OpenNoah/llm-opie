/* fceuhost.cpp - nesplayer in host builds: the public FCE Ultra (upstream/, without its drivers) with the window of
 * ../gbcplayer/gamescreen.h.  Started with the path of a .nes file.  What the vendor changed (overlay/) is for the
 * device's framebuffer and sound device, or leaves functions out, and is not used. */
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/time.h>
#include <qpe/noahfileops.h>
#include <qpe/qpeapplication.h>
#include "gamescreen.h"

#include "upstream/src/driver.h"

#define SAVES "/mnt/Settings/nesplayer"
#define RATE 48000

static uint colours[256];

class Nes : public GameScreen
{
public:
    Nes(const QString &title, int lines) : GameScreen(title, 256, lines, 2, true), pad(0), pads(0)
    {
        memset(gun, 0, sizeof(gun));
    }

    void connectTo(const FCEUGI *game)
    {
        for (int port = 0; port < 2; port++)
            if (game->input[port] == SI_ZAPPER)         // the light gun is the mouse
                FCEUI_SetInput(port, SI_ZAPPER, gun, 1);
            else
                FCEUI_SetInput(port, SI_GAMEPAD, &pads, 0);
    }
    // Up and down, or left and right, at once are not possible on the device's pad
    void readPad()
    {
        pads = pad;
        if ((pads & 0x30) == 0x30)
            pads &= ~0x30;
        if ((pads & 0xc0) == 0xc0)
            pads &= ~0xc0;
    }
    int firstLine, lastLine;
    GameSound *sound;

protected:
    void frame();
    void key(Key k, bool down)
    {
        static const int bits[] = { 0, 0x10, 0x20, 0x40, 0x80, 0x01, 0x02, 0x04, 0x08 };
        if (down)
            pad |= bits[k];
        else
            pad &= ~bits[k];
    }
    void saveState() { FCEUI_SaveState(0); }
    void loadState() { FCEUI_LoadState(0); }
    void mouse(int x, int y, bool down)
    {
        gun[0] = QMAX(x, 0);
        gun[1] = QMAX(y, 0) + firstLine;
        gun[2] = down;
    }

private:
    uint32 pad;                 // the keys held
    uint32 pads;                // of all players, for the emulator
    uint32 gun[3];
};

void Nes::frame()
{
    uint8 *picture;
    int32 *samples;
    int32 count;
    readPad();
    FCEUI_Emulate(&picture, &samples, &count, 0);
    if (picture) {
        const uint8 *from = picture + firstLine * 256;
        uint *to = bits();
        for (int i = 0; i < 256 * (lastLine - firstLine + 1); i++)
            to[i] = colours[from[i]];
        showPicture();
    }
    QArray<short> out(count);
    for (int i = 0; i < count; i++)
        out[i] = QMAX(-32768, QMIN(samples[i], 32767));
    sound->play(out.data(), count);
}

extern "C" {

void FCEUD_SetPalette(uint8 i, uint8 r, uint8 g, uint8 b)
{
    colours[i] = r << 16 | g << 8 | b;
}

void FCEUD_GetPalette(uint8 i, uint8 *r, uint8 *g, uint8 *b)
{
    *r = colours[i] >> 16;
    *g = colours[i] >> 8;
    *b = colours[i];
}

void FCEUD_PrintError(char *text)
{
    fprintf(stderr, "%s\n", text);
}

void FCEUD_Message(char *text)
{
    fputs(text, stderr);
}

FILE *FCEUD_UTF8fopen(const char *name, const char *mode)
{
    return fopen(name, mode);
}

uint64 FCEUD_GetTime()
{
    struct timeval now;
    gettimeofday(&now, 0);
    return (uint64)now.tv_sec * 1000 + now.tv_usec / 1000;
}

uint64 FCEUD_GetTimeFreq()
{
    return 1000;
}

// No game over a network
int FCEUD_SendData(void *, uint32) { return 0; }
int FCEUD_RecvData(void *, uint32) { return 0; }
void FCEUD_NetplayText(uint8 *) {}
void FCEUD_NetworkClose() {}

}

static bool open;

// The battery's memory is written when the game is closed
static void finish()
{
    if (open) {
        open = false;
        FCEUI_CloseGame();
        FCEUI_Kill();
    }
}

static void stop(int)
{
    exit(1);
}

int main(int argc, char **argv)
{
    QPEApplication app(argc, argv);
    if (argc < 2)
        return 1;
    const char *const name = argv[argc - 1];
    const QString title = GameScreen::title(name);

    static const char *const dirs[] = { "fcs", "snaps", "gameinfo", "sav", "cheats", 0 };
    for (int i = 0; dirs[i]; i++)
        noahMakeDirs(QString(SAVES "/") + dirs[i]);
    FCEUI_Initialize();
    FCEUI_SetBaseDirectory(GameScreen::hostName(SAVES).data());
    FCEUI_SetSoundVolume(100);
    FCEUI_SetRenderedLines(8, 231, 0, 239);

    FCEUGI *game = FCEUI_LoadGame(GameScreen::hostName(name));
    if (!game) {
        GameScreen::failed(name);
        return 1;
    }
    open = true;
    atexit(finish);
    signal(SIGINT, stop);
    signal(SIGTERM, stop);
    signal(SIGHUP, stop);

    int first, last;
    FCEUI_GetCurrentVidSystem(&first, &last);
    Nes window(title, last - first + 1);
    window.firstLine = first;
    window.lastLine = last;
    app.setMainWidget(&window);
    window.connectTo(game);
    FCEUI_Sound(RATE);
    GameSound speaker(RATE, 1);

    window.sound = &speaker;
    window.start();
    const int result = app.exec();
    finish();
    return result;
}
