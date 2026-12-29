// vendor: the part of libplayer.so (XIP Flash) that is used here. The library is bought in and has no source: names of
// the functions are from its symbol table, those of the fields and types are ours (see also noah-apps/flash).
#ifndef SWFPLAYER_H
#define SWFPLAYER_H

struct swf_ui {
    void *swf;                                  // the player, from swf_reent_new()
    int unknown1[2];
    int unknown2;                               // set to 0 before swf_set_size()
    int unknown3[4];
    int x;                                      // where the picture goes
    int y;
    int width;
    int height;
    int unknown4[2];
    void (*draw)( swf_ui *, char *picture );    // 32 bits per pixel
    int (*isKeyDown)( swf_ui *, int key );
    void (*unknown5)( swf_ui * );
    void (*unknown6)( swf_ui * );
    void (*getUrl)( swf_ui *, const char *url, const char *target );
    void *unknown7;
    int (*read)( swf_ui *, int fd, unsigned char *buf, int size );
    unsigned int swf_data_offset;
    unsigned int swf_data_len;
};

extern "C" {
void *swf_reent_new();
void swf_reent_free( void *swf );
void swf_set_ui( void *swf, swf_ui *ui );
int swf_play_url( void *swf, const char *file );
int swf_get_size( void *swf, int *width, int *height );
int swf_set_size( void *swf, int width, int height );
int swf_play( void *swf, int, int );            // ms to the next call, < 0 at the end
int swf_mouse_down( void *swf, int x, int y );
int swf_mouse_up( void *swf, int x, int y );
int swf_mouse_move( void *swf, int x, int y, int pressed );
}

#endif
