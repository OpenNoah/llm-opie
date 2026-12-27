/* The transitions between two pictures: effects.c */
#ifndef EFFECTS_H
#define EFFECTS_H

#ifdef __cplusplus
extern "C" {
#endif

extern int isPlaying;

int init_myfb(int on);
void show_aaa(unsigned char *pic);
void StopShowImage(int reload);

#ifdef __cplusplus
}
#endif

#endif
