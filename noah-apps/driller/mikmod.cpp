// vendor: the sound of Drill2x (drill_audio.c) with SDL_mixer instead of MikMod; the names are the old ones

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "SDL.h"
#include "mikmod.h"
#ifdef NOAH_HOST_PORT
#include <noahcfile.h>
#endif

extern char *wavdir;

Mix_Music *music;
Mix_Chunk *sfx10,*sfx11,*sfx12,*sfx13,*sfx14,*sfx15,*sfx16,*sfx17,*sfx18;
// voices of the MikMod version, not used any more
int v4,v1,v2,v3;
char *mod_TITLE,*mod_HISCORE,*mod_GAME;
signed char g_volume;
unsigned char m_volume;
int s_volume;
int sample_rate;
int bInitSound;

void InitMikmod(void){
	bInitSound=0;
	if(SDL_InitSubSystem(SDL_INIT_AUDIO))return;
	if(Mix_OpenAudio(22050,AUDIO_S16,2,4096)){
		printf("Unable to open audio!\n");
		bInitSound=0;
		return;
	}
	bInitSound=1;
}

void FreeMikmod(void){
	if(!bInitSound)return;
	Mix_CloseAudio();
}

void LoadSample(void)
{
	FILE *fp;
	char g_string[255];
	char args[255];
	int argd;
	char ligne[256];
	if(!bInitSound)return;
	if ((fp = fopen( "/mnt/Data/driller/wav/wav.txt" , "r")) != NULL) {
		while(fgets(ligne,sizeof(ligne),fp) != NULL){

#ifdef NOAH_HOST_PORT
			argd=0;			// an empty line
#endif
			sscanf(ligne, "%d %s", &argd,(char*)&args);

			if ( argd == 10 ){
				sprintf((char*)g_string, "%s%s" , wavdir , args);
				sfx10 = Mix_LoadWAV( g_string );
			}else if ( argd == 11 ){
				sprintf((char*)g_string, "%s%s" , wavdir , args);
				sfx11 = Mix_LoadWAV( g_string );
			}else if ( argd == 12 ){
				sprintf((char*)g_string, "%s%s" , wavdir , args);
				sfx12 = Mix_LoadWAV( g_string );
			}else if ( argd == 13 ){
				sprintf((char*)g_string, "%s%s" , wavdir , args);
				sfx13 = Mix_LoadWAV( g_string );
			}else if ( argd == 14 ){
				sprintf((char*)g_string, "%s%s" , wavdir , args);
				sfx14 = Mix_LoadWAV( g_string );
			}else if ( argd == 15 ){
				sprintf((char*)g_string, "%s%s" , wavdir , args);
				sfx15 = Mix_LoadWAV( g_string );
			}else if ( argd == 16 ){
				sprintf((char*)g_string, "%s%s" , wavdir , args);
				sfx16 = Mix_LoadWAV( g_string );
			}else if ( argd == 17 ){
				sprintf((char*)g_string, "%s%s" , wavdir , args);
				sfx17 = Mix_LoadWAV( g_string );
			}else if ( argd == 18 ){
				sprintf((char*)g_string, "%s%s" , wavdir , args);
				sfx18 = Mix_LoadWAV( g_string );
			}
		}fclose(fp);
	}

	return;
}

void FreeSample(void){
	if(!bInitSound)return;
	Mix_FreeChunk(sfx10);
	Mix_FreeChunk(sfx11);
	Mix_FreeChunk(sfx12);
	Mix_FreeChunk(sfx13);
	Mix_FreeChunk(sfx14);
	Mix_FreeChunk(sfx15);
	Mix_FreeChunk(sfx16);
	Mix_FreeChunk(sfx17);
	Mix_FreeChunk(sfx18);
}

void FreeModuleName(void){
	if(!bInitSound)return;
	free(mod_TITLE);
	free(mod_HISCORE);
	free(mod_GAME);
}

void PlaySample(Mix_Chunk *sample){
	if(!bInitSound)return;
	Mix_PlayChannel(-1,sample,0);
}

void LoadModuleName(void)
{
	FILE *fp;
	char arg1[255];
	char arg2[255];
	char ligne[256];

	if(!bInitSound)return;
	if ((fp = fopen("/mnt/Data/driller/mod/mod.txt", "r")) != NULL) {
		while (fgets(ligne, sizeof(ligne), fp) != NULL) {
			sscanf(ligne, "%s %s", (char*)&arg1, (char*)&arg2);

			if (strcmp(arg1,"title")==0){
				mod_TITLE = (char*) calloc( strlen(arg2) + 1 , sizeof(char));
				strcpy( mod_TITLE , arg2 );
			}else if (strcmp(arg1,"hiscore")==0){
				mod_HISCORE = (char*) calloc( strlen(arg2) + 1 , sizeof(char));
				strcpy( mod_HISCORE , arg2 );
			}else if (strcmp(arg1,"game")==0){
				mod_GAME = (char*) calloc( strlen(arg2) + 1 , sizeof(char));
				strcpy( mod_GAME , arg2 );
			}
		}fclose(fp);
	}

	return;

}

void LoadModule(char *name){
	char path[256];

	if(!bInitSound)return;
	if(music){
		Mix_HaltMusic();
		Mix_FreeMusic(music);
		music=NULL;
	}
	sprintf(path,"/mnt/Data/driller/mod/%s",name);
	music=Mix_LoadMUS(path);
}

static void MusicFinished(void){
	if(!bInitSound)return;
	Mix_HaltMusic();
	Mix_FreeMusic(music);
	music=NULL;
}

void StartModule(void){
	if(!bInitSound)return;
	if(music){
		printf("Start playing the module\n");
		Mix_PlayMusic(music,-1);
		Mix_HookMusicFinished(MusicFinished);
	}else{
		printf("impossible to read module\n");
	}
}

void FreeModule(void){
	if(!bInitSound)return;
	if(music){
		printf("free the module\n");
		Mix_HaltMusic();
		Mix_FreeMusic(music);
		music=NULL;
	}
}

void SetVolume(unsigned char volume){
	m_volume=(volume*128)/100;
	s_volume=(volume*256)/100;
}

void UpdateMikmod(void){
}
