/* retrohost.cpp - sfcplayer and mameplayer in host builds: a window for an emulator that is a libretro library, Snes9x and MAME.
 * They take the place of the vendor's programs (an old Snes9x and a MAME of about 2001), of which there is no source.
 * Started with the path of a game by ../gameplatform.  The libraries are not in this repository (noah-qws's scripts/setup-snes9x.sh,
 * setup-mame.sh); PLAYER is the program's name.
 *
 * Buttons: Z, X, C, V and F, G are B, A, Y, X and L, R of the Super Nintendo's pad, and 1 to 6 of an arcade machine. */
#include <signal.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <zlib.h>
#include <qasciidict.h>
#include <qpe/noahfileops.h>
#include <qpe/qpeapplication.h>
#include "gamescreen.h"

#include <libretro.h>

#define SAVES "/mnt/Settings/" PLAYER
#define MOST (64 << 20)                 // bytes of a game that is read here

static retro_pixel_format format = RETRO_PIXEL_FORMAT_0RGB1555;
static QCString saves;                  // the host's name of SAVES
static unsigned pad;                    // the buttons held, a bit for each RETRO_DEVICE_ID_JOYPAD_
static QByteArray heard;                // a frame's sound
static uint heardBytes;
static QAsciiDict<QCString> settings(211);
static volatile sig_atomic_t ended;     // by the game itself, or by a signal

class Player : public GameScreen
{
public:
    Player(const QString &title, const retro_system_av_info &av, const QCString &state)
        : GameScreen(title, av.geometry.base_width, av.geometry.base_height, 1, true), m_state(state), m_sound(0)
    {
        setShape(av.geometry);
        setTimes(av.timing);
        extern bool noah_qws_rootless();                // libqte
        if (noah_qws_rootless()) {
            int h = m_height;
            while (h < 400)
                h += m_height;
            resize((int)(h * m_shape + 0.5), h);
        }
    }
    ~Player() { delete m_sound; }

    void setShape(const retro_game_geometry &g)
    {
        m_width = g.base_width;
        m_height = g.base_height;
        m_shape = g.aspect_ratio > 0 ? g.aspect_ratio : (double)m_width / m_height;
    }
    void setTimes(const retro_system_timing &t)
    {
        const int rate = t.sample_rate > 0 ? (int)(t.sample_rate + 0.5) : 48000;
        m_frames = (int)(rate / (t.fps > 1 ? t.fps : 60));
        if (!m_sound || rate != m_rate) {
            delete m_sound;
            m_sound = new GameSound(m_rate = rate, 2);
        }
    }
    void draw(const void *data, int w, int h, int pitch);

protected:
    void frame();
    void key(Key k, bool down)
    {
        static const int buttons[] = { 0, RETRO_DEVICE_ID_JOYPAD_UP, RETRO_DEVICE_ID_JOYPAD_DOWN,
            RETRO_DEVICE_ID_JOYPAD_LEFT, RETRO_DEVICE_ID_JOYPAD_RIGHT, RETRO_DEVICE_ID_JOYPAD_A,
            RETRO_DEVICE_ID_JOYPAD_B, RETRO_DEVICE_ID_JOYPAD_SELECT, RETRO_DEVICE_ID_JOYPAD_START };
        press(buttons[k], down);
    }
    void otherKey(int key, bool down)
    {
        switch (key) {
        case 0:         pad = 0; break;
        case Key_C:     press(RETRO_DEVICE_ID_JOYPAD_Y, down); break;
        case Key_V:     press(RETRO_DEVICE_ID_JOYPAD_X, down); break;
        case Key_F:     press(RETRO_DEVICE_ID_JOYPAD_L, down); break;
        case Key_G:     press(RETRO_DEVICE_ID_JOYPAD_R, down); break;
        case Key_5:     press(RETRO_DEVICE_ID_JOYPAD_SELECT, down); break;      // as in MAME: a coin
        case Key_1:     press(RETRO_DEVICE_ID_JOYPAD_START, down); break;
        }
    }
    void saveState();
    void loadState();

private:
    static void press(int button, bool down)
    {
        if (down)
            pad |= 1 << button;
        else
            pad &= ~(1 << button);
    }

    const QCString m_state;
    int m_width, m_height, m_rate, m_frames;
    double m_shape;
    GameSound *m_sound;
};

static Player *window;

void Player::frame()
{
    heardBytes = 0;
    if (!ended)
        retro_run();
    if (ended) {
        close();
        return;
    }
    if (!heardBytes) {                  // the sound gives the speed
        heard.resize(QMAX(heard.size(), (uint)m_frames * 4));
        memset(heard.data(), 0, m_frames * 4);
        heardBytes = m_frames * 4;
    }
    m_sound->play((const short *)heard.data(), heardBytes / 4);
}

void Player::draw(const void *data, int w, int h, int pitch)
{
    if (!data || w <= 0 || h <= 0)      // the same picture again
        return;
    setPicture(w, h, m_shape);
    uint *to = bits();
    for (int y = 0; y < h; y++, to += w) {
        const char *line = (const char *)data + y * pitch;
        const ushort *from = (const ushort *)line;
        if (format == RETRO_PIXEL_FORMAT_XRGB8888)
            memcpy(to, line, w * 4);
        else if (format == RETRO_PIXEL_FORMAT_RGB565)
            for (int x = 0; x < w; x++) {
                const uint c = from[x], r = c >> 11, g = c >> 5 & 63, b = c & 31;
                to[x] = (r << 3 | r >> 2) << 16 | (g << 2 | g >> 4) << 8 | (b << 3 | b >> 2);
            }
        else
            for (int x = 0; x < w; x++) {
                const uint c = from[x], r = c >> 10 & 31, g = c >> 5 & 31, b = c & 31;
                to[x] = (r << 3 | r >> 2) << 16 | (g << 3 | g >> 2) << 8 | (b << 3 | b >> 2);
            }
    }
    showPicture();
}

// Written beside it and renamed: a full disk leaves the old file
static bool write(const QCString &name, const void *data, size_t size)
{
    const QCString part = name + ".new";
    FILE *f = fopen(part, "wb");
    if (!f)
        return false;
    bool ok = fwrite(data, 1, size, f) == size;
    ok = fclose(f) == 0 && ok;
#ifdef _WIN32
    if (ok)
        remove(name);
#endif
    if (ok && rename(part, name) == 0)
        return true;
    remove(part);
    return false;
}

static bool read(const QCString &name, QByteArray &data)
{
    FILE *f = fopen(name, "rb");
    if (!f)
        return false;
    fseek(f, 0, SEEK_END);
    const long size = ftell(f);
    rewind(f);
    const bool ok = size > 0 && size <= MOST && data.resize(size) && fread(data.data(), 1, size, f) == (size_t)size;
    fclose(f);
    return ok;
}

void Player::saveState()
{
    QByteArray state(retro_serialize_size());
    if (state.size() && retro_serialize(state.data(), state.size()))
        write(m_state, state.data(), state.size());
}

void Player::loadState()
{
    QByteArray state;
    if (read(m_state, state))
        retro_unserialize(state.data(), state.size());
}

extern "C" {

static void message(enum retro_log_level level, const char *text, ...)
{
    if (level < RETRO_LOG_WARN)
        return;
    va_list args;
    va_start(args, text);
    vfprintf(stderr, text, args);
    va_end(args);
}

// The emulator's options all have their own defaults: "text; default|another|..."
static const char *setting(const char *key)
{
    const QCString *s = settings.find(key);
    return s ? s->data() : 0;
}

static bool environment(unsigned what, void *data)
{
    switch (what) {
    case RETRO_ENVIRONMENT_GET_CAN_DUPE:
        *(bool *)data = true;
        return true;
    case RETRO_ENVIRONMENT_SET_PIXEL_FORMAT:
        format = *(const retro_pixel_format *)data;
        return true;
    case RETRO_ENVIRONMENT_GET_SYSTEM_DIRECTORY:
    case RETRO_ENVIRONMENT_GET_SAVE_DIRECTORY:
        *(const char **)data = saves;
        return true;
    case RETRO_ENVIRONMENT_GET_LOG_INTERFACE:
        ((retro_log_callback *)data)->log = message;
        return true;
    case RETRO_ENVIRONMENT_SET_VARIABLES:
        for (const retro_variable *v = (const retro_variable *)data; v->key; v++) {
            QCString value(v->value);
            value = value.mid(value.find(';') + 1);
            const int end = value.find('|');
            settings.replace(v->key, new QCString((end < 0 ? value : value.left(end)).stripWhiteSpace()));
        }
        return true;
    case RETRO_ENVIRONMENT_GET_VARIABLE:
        ((retro_variable *)data)->value = setting(((retro_variable *)data)->key);
        return ((retro_variable *)data)->value != 0;
    case RETRO_ENVIRONMENT_SET_GEOMETRY:
        if (window)
            window->setShape(*(const retro_game_geometry *)data);
        return true;
    case RETRO_ENVIRONMENT_SET_SYSTEM_AV_INFO:
        if (window) {
            window->setShape(((const retro_system_av_info *)data)->geometry);
            window->setTimes(((const retro_system_av_info *)data)->timing);
        }
        return true;
    case RETRO_ENVIRONMENT_SHUTDOWN:
        ended = 1;
        return true;
    }
    return false;
}

static void video(const void *data, unsigned w, unsigned h, size_t pitch)
{
    if (window)
        window->draw(data, w, h, pitch);
}

static size_t samples(const int16_t *data, size_t frames)
{
    const uint size = frames * 4;
    if (heardBytes + size > heard.size())
        heard.resize(heardBytes + size + 4096);
    memcpy(heard.data() + heardBytes, data, size);
    heardBytes += size;
    return frames;
}

static void sample(int16_t left, int16_t right)
{
    const int16_t both[2] = { left, right };
    samples(both, 1);
}

static void poll()
{
}

// Up and down, or left and right, at once are not possible on a pad
static int16_t button(unsigned port, unsigned device, unsigned, unsigned id)
{
    if (port != 0 || (device & RETRO_DEVICE_MASK) != RETRO_DEVICE_JOYPAD || id > 15)
        return 0;
    static const unsigned upDown = 3 << RETRO_DEVICE_ID_JOYPAD_UP, leftRight = 3 << RETRO_DEVICE_ID_JOYPAD_LEFT;
    unsigned held = pad;
    if ((held & upDown) == upDown)
        held &= ~upDown;
    if ((held & leftRight) == leftRight)
        held &= ~leftRight;
    return held >> id & 1;
}

}

static uint number(const uchar *p, int bytes)
{
    uint n = 0;
    while (bytes--)
        n = n << 8 | p[bytes];
    return n;
}

// The largest file of a zip archive in its place; false if it is damaged
static bool unzip(QByteArray &data)
{
    const uchar *const zip = (const uchar *)data.data();
    const uint size = data.size();
    if (size < 22)
        return false;
    uint end = size - 22;
    while (number(zip + end, 4) != 0x06054b50)
        if (end-- == 0 || size - end > 66000)
            return false;
    uint entry = number(zip + end + 16, 4), best = 0, bestSize = 0;
    for (int left = number(zip + end + 10, 2); left > 0; left--) {
        if (entry > size - 46 || size < 46 || number(zip + entry, 4) != 0x02014b50)
            return false;
        if (number(zip + entry + 24, 4) > bestSize) {
            best = entry;
            bestSize = number(zip + entry + 24, 4);
        }
        entry += 46 + number(zip + entry + 28, 2) + number(zip + entry + 30, 2) + number(zip + entry + 32, 2);
    }
    if (!bestSize || bestSize > MOST)
        return false;
    const uint packed = number(zip + best + 20, 4), method = number(zip + best + 10, 2);
    uint from = number(zip + best + 42, 4);
    if (from > size - 30)
        return false;
    from += 30 + number(zip + from + 26, 2) + number(zip + from + 28, 2);
    if (from > size || packed > size - from)
        return false;
    QByteArray file(bestSize);
    if (method == 0) {
        if (packed != bestSize)
            return false;
        memcpy(file.data(), zip + from, bestSize);
    } else {
        z_stream z;
        memset(&z, 0, sizeof(z));
        z.next_in = (Bytef *)zip + from;
        z.avail_in = packed;
        z.next_out = (Bytef *)file.data();
        z.avail_out = bestSize;
        if (method != 8 || inflateInit2(&z, -MAX_WBITS) != Z_OK)
            return false;
        const bool ok = inflate(&z, Z_FINISH) == Z_STREAM_END && z.total_out == bestSize;
        inflateEnd(&z);
        if (!ok)
            return false;
    }
    data = file;
    return true;
}

static bool loaded;
static QCString battery;                // the file of the cartridge's memory

static void finish()
{
    if (!loaded)
        return;
    loaded = false;
    const size_t size = retro_get_memory_size(RETRO_MEMORY_SAVE_RAM);
    void *const memory = retro_get_memory_data(RETRO_MEMORY_SAVE_RAM);
    if (size && memory)
        write(battery, memory, size);
    retro_unload_game();
    retro_deinit();
}

// The next frame closes the window: a game can't be saved in the middle of one
static void stop(int)
{
    ended = 1;
}

int main(int argc, char **argv)
{
    QPEApplication app(argc, argv);
    if (argc < 2)
        return 1;
    const char *const name = argv[argc - 1];
    const QString title = GameScreen::title(name);
    const QCString path = GameScreen::hostName(name);

    noahMakeDirs(SAVES);
    saves = GameScreen::hostName(SAVES);
    const QCString file = saves + "/" + title.utf8();
    battery = file + ".srm";

    retro_set_environment(environment);
    retro_set_video_refresh(video);
    retro_set_audio_sample(sample);
    retro_set_audio_sample_batch(samples);
    retro_set_input_poll(poll);
    retro_set_input_state(button);
    retro_init();

    retro_system_info system;
    memset(&system, 0, sizeof(system));
    retro_get_system_info(&system);
    retro_game_info game;
    memset(&game, 0, sizeof(game));
    game.path = path;
    QByteArray data;
    bool ok = true;
    if (!system.need_fullpath) {
        ok = read(path, data);
        if (ok && data.size() > 4 && memcmp(data.data(), "PK\3\4", 4) == 0)
            ok = unzip(data);
        game.data = data.data();
        game.size = data.size();
    }
    if (!ok || !retro_load_game(&game)) {
        GameScreen::failed(name);
        return 1;
    }
    loaded = true;
    QByteArray kept;
    const size_t size = retro_get_memory_size(RETRO_MEMORY_SAVE_RAM);
    void *const memory = retro_get_memory_data(RETRO_MEMORY_SAVE_RAM);
    if (size && memory && read(battery, kept))
        memcpy(memory, kept.data(), QMIN(size, (size_t)kept.size()));
    atexit(finish);
    signal(SIGINT, stop);
    signal(SIGTERM, stop);
#ifdef SIGHUP
    signal(SIGHUP, stop);
    signal(SIGPIPE, SIG_IGN);           // the display is gone: save first
#endif

    retro_system_av_info av;
    memset(&av, 0, sizeof(av));
    retro_get_system_av_info(&av);
    Player player(title, av, file + ".state");
    window = &player;
    app.setMainWidget(&player);
    player.start();
    const int result = app.exec();
    window = 0;
    finish();
    return result;
}
