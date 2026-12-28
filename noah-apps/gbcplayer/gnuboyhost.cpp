/* gnuboyhost.cpp - gbcplayer in host builds: the public gnuboy (upstream/, unchanged) with the window of gamescreen.h.
 * Started with the path of a .gb or .gbc file.  What the vendor changed in gnuboy (gnuboy/) is for the device's
 * framebuffer and sound device and is not used.  In place of gnuboy's main.c and its drivers. */
#include <signal.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <qpe/qpeapplication.h>
#include "gamescreen.h"

extern "C" {
#include "upstream/defs.h"
#include "upstream/regs.h"
#include "upstream/hw.h"
#include "upstream/cpu.h"
#include "upstream/emu.h"
#include "upstream/exports.h"
#include "upstream/fb.h"
#include "upstream/input.h"
#include "upstream/lcd.h"
#include "upstream/loader.h"
#include "upstream/pcm.h"
#include "upstream/rc.h"
#include "upstream/rckeys.h"
#include "upstream/rtc.h"
#include "upstream/sound.h"
#include "upstream/sys.h"

void emu_step();                 // emu.c

struct fb fb;
struct pcm pcm;
rcvar_t vid_exports[] = { RCV_END };
rcvar_t pcm_exports[] = { RCV_END };
rcvar_t joy_exports[] = { RCV_END };
}

#define SAVES "/mnt/Settings/gbcplayer"
#define RATE 44100

class GameBoy : public GameScreen
{
public:
    GameBoy(const QString &title) : GameScreen(title, 160, 144, 3, false) {}

protected:
    // The body of gnuboy's emu_run()
    void frame()
    {
        cpu_emulate(2280);
        while (R_LY > 0 && R_LY < 144)
            emu_step();
        showPicture();
        rtc_tick();
        sound_mix();
        pcm_submit();
        if (!(R_LCDC & 0x80))
            cpu_emulate(32832);
        while (R_LY > 0)                // the next frame
            emu_step();
    }
    void key(Key k, bool down)
    {
        static const int keys[] = { 0, K_UP, K_DOWN, K_LEFT, K_RIGHT, 'd', 's', K_SPACE, K_ENTER };
        rc_dokey(keys[k], down);
    }
    void saveState() { state_save(-1); }
    void loadState() { state_load(-1); }
};

static GameSound *sound;

extern "C" {

void vid_begin() {}
void vid_init() {}
void vid_preinit() {}
void vid_close() {}
void vid_setpal(int, int, int, int) {}
void vid_settitle(char *) {}
void vid_end() {}

void pcm_init() {}
void pcm_close() {}
void pcm_pause(int) {}
int pcm_submit()
{
    short samples[4096];
    const int n = QMIN(pcm.pos, (int)(sizeof(samples) / 2));
    for (int i = 0; i < n; i++)
        samples[i] = (pcm.buf[i] - 128) * 256;
    pcm.pos = 0;
    sound->play(samples, n / 2);
    return 1;                           // the time has passed
}

void joy_init() {}
void joy_poll() {}
void joy_close() {}

void ev_poll(int)
{
}

void doevents() {}

void die(char *text, ...)
{
    va_list args;
    va_start(args, text);
    vfprintf(stderr, text, args);
    va_end(args);
    exit(1);
}

int load_rom_and_rc(char *rom)
{
    if (loader_init(rom))
        return -1;
    emu_reset();
    return 0;
}

}

// The battery's memory is written at the end of the program
static void stop(int)
{
    exit(1);
}

int main(int argc, char **argv)
{
    QPEApplication app(argc, argv);
    if (argc < 2)
        return 1;
    const char *const game = argv[argc - 1];

    static const char *const commands[] = { "bind up +up", "bind down +down", "bind left +left", "bind right +right",
                                            "bind d +a", "bind s +b", "bind enter +start", "bind space +select", 0 };
    init_exports();
    for (int i = 0; commands[i]; i++) {
        QCString command(commands[i]);
        rc_command(command.data());     // it writes into it
    }
    QCString saves = GameScreen::hostName(SAVES);
    char *value = saves.data();
    rc_setvar((char *)"savedir", 1, &value);

    GameBoy window(GameScreen::title(game));
    app.setMainWidget(&window);

    fb.w = 160;
    fb.h = 144;
    fb.pelsize = 4;
    fb.pitch = 160 * 4;
    fb.cc[0].l = 16;
    fb.cc[1].l = 8;
    fb.enabled = 1;
    fb.ptr = (byte *)window.bits();

    static byte buffer[4096];
    pcm.hz = RATE;
    pcm.stereo = 1;
    pcm.buf = buffer;
    pcm.len = sizeof(buffer);

    if (load_rom_and_rc(strdup(GameScreen::hostName(game)))) {
        window.hide();
        GameScreen::failed(game);
        return 1;
    }
    signal(SIGINT, stop);
    signal(SIGTERM, stop);
    signal(SIGHUP, stop);
    GameSound speaker(RATE, 2);
    sound = &speaker;
    lcd_begin();
    window.start();
    return app.exec();
}
