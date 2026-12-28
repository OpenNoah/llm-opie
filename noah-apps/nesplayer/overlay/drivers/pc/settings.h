/* vendor: from sdl.h, with whole numbers for the scales */
#ifndef SETTINGS_H
#define SETTINGS_H

typedef struct {
	int xres;
	int yres;
	int xscale,yscale;
	int xscalefs,yscalefs;
	int efx,efxfs;
	int bpp;
	int fullscreen;
	int doublebuf;
	char *fshack;
	char *fshacksave;
	int special,specialfs;
} DSETTINGS;

#ifdef __cplusplus
extern "C" {
#endif
extern DSETTINGS g_settings;
#ifdef __cplusplus
}
#endif

#define _doublebuf g_settings.doublebuf
#define _bpp g_settings.bpp
#define _xres g_settings.xres
#define _yres g_settings.yres
#define _fullscreen g_settings.fullscreen
#define _xscale g_settings.xscale
#define _yscale g_settings.yscale
#define _xscalefs g_settings.xscalefs
#define _yscalefs g_settings.yscalefs
#define _efx g_settings.efx
#define _efxfs g_settings.efxfs

#endif
