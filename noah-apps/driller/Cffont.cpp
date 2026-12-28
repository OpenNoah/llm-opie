/*
text put structures for SDL
*/

#include "Cffont.h"
#include <SDL.h>

/*private funcs for init*/
void CffontSetup(Cffont *self)
{
	int i;
	int x,y;
	SDL_Rect *w;

	printf("%d,%d,%d,%d\n",self->width,self->height,self->font->w,self->font->h);
	x=0;
	y=0;
	w=self->fontarea;
	for(i=0;i<N_ASCII;++i,++w){
		w->w=self->width;
		w->h=self->height;
		w->x=x;
		w->y=y;
		x+=self->width;
		if(x>=self->font->w){
			x=0;
			y+=self->height;
		}
	}
}

void CffontSetupFromFireworks(Cffont *self,int size)
{
	int i;
	int x,y;
	SDL_Rect *w;
	int space_x=16,space_y=16,plus=96;
	if(size==8){space_x=31;space_y=31;plus=128;}
	if(size==16){space_x=15;space_y=15;plus=96;}
	if(size==32){space_x=7;space_y=7;plus=64;}

	printf("%d,%d,%d,%d\n",self->width,self->height,self->font->w,self->font->h);
	x=0;
	y=0;
	w=self->fontarea;
	for(i=0;i<N_ASCII;++i,++w){
		w->w=self->width;
		w->h=self->height;

		if(i<33||i>33+plus){

			w->x=space_x*self->width;
			w->y=space_y*self->height;

		}else{

			w->x=x;
			w->y=y;
			y+=self->height;
			if(y>=self->font->h){
				y=0;
				x+=self->width;
			}
		}
	}

}

//8x8 bitmaped font loading func
Cffont* CffontInitDefault8(char *filename)
{
	return CffontInit(filename,8,8,0x0ff,0,0x0ff);
}

//16x16 bitmaped font loading func
Cffont* CffontInitDefault16(char *filename)
{
	return CffontInit(filename,16,16,0x0ff,0,0x0ff);
}

//32x32 bitmaped font loading func
Cffont* CffontInitDefault32(char *filename)
{
	return CffontInit(filename,32,32,0x0ff,0,0x0ff);
}

Cffont* CffontInit(char *filename,int width,int height,int r,int g,int b)
{
	//JYCET conversion surface font
	SDL_Surface *src;
	Cffont *p;
	Uint32 color;
	src = SDL_LoadBMP(filename);



	p=(Cffont *)malloc(sizeof(Cffont));
	if(NULL==p){
		fprintf(stderr,"ERROR:no memory at CffontInit\n");
		return(NULL);
	}
	memset(p,0,sizeof(Cffont));
	//p->font=SDL_LoadBMP(filename);
	p->font=SDL_DisplayFormat(src);
	if(NULL==p->font){
		fprintf(stderr,"ERROR:NO MEMORY or cant find %s at CffontInit\n",filename);
		free(p);
		return(NULL);
	}
	color=SDL_MapRGB(p->font->format,r,g,b);
	SDL_SetColorKey(p->font,SDL_SRCCOLORKEY,color);
	p->width=width;
	p->height=height;
//	SDL_DisplayFormat(p->font);
	CffontSetupFromFireworks(p,p->width);

	SDL_FreeSurface(src);

	return(p);


}

void CffontFree(Cffont *self)
{
	if(NULL==self)return;
	if(NULL==self->font)return;
	SDL_FreeSurface(self->font);
	free(self);
}

int CffontBlit(Cffont *self,char *string,SDL_Surface *surf)
{
	return CffontBlitxy(self,string,surf,0,0);
}

int CffontBlitxy(Cffont *self,char *string,SDL_Surface *surf,int x,int y)
{
	static SDL_Rect src,dest;
	//JYCET chgt valeur static
	dest.y=y;
	dest.w=self->width;
	dest.h=self->height;

	while(*string){
		if (*string>32){
			dest.x=x;
			src = self->fontarea[*string];
			SDL_BlitSurface(self->font,&src,surf,&dest);
		}
		++string;
		x += self->width;
	}
	return(0);
}
