#ifndef mikmod_h_included
#define mikmod_h_included

#include <SDL_mixer.h>

extern Mix_Music *music;
extern Mix_Chunk *sfx10,*sfx11,*sfx12,*sfx13,*sfx14,*sfx15,*sfx16,*sfx17,*sfx18;
extern char *mod_TITLE,*mod_HISCORE,*mod_GAME;
extern signed char g_volume;
extern unsigned char m_volume;
extern int s_volume;
extern int sample_rate;
extern int bInitSound;

void InitMikmod(void);
void FreeMikmod(void);
void LoadSample(void);
void FreeSample(void);
void LoadModuleName(void);
void FreeModuleName(void);
void PlaySample(Mix_Chunk *sample);
void LoadModule(char *name);
void StartModule(void);
void FreeModule(void);
void UpdateMikmod(void);
void SetVolume(unsigned char volume);

#endif
