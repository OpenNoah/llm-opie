
#include "CBmps.h"
#ifdef NOAH_HOST_PORT
#include <noahcfile.h>
#endif


CBmps* CBmpsInit(int nums){
	CBmps *p;

	if( nums < 0 )return(NULL);

	p=(CBmps *)malloc(sizeof(CBmps));
	if(NULL==p){
		fprintf(stderr,"ERROR:NO MEMORY at CBmpsInit()\n");
		return(NULL);
	}
	memset(p,0,sizeof(CBmps));
	p->nums=nums;

	p->bmp=(SDL_Surface **)malloc(sizeof(SDL_Surface *)*p->nums);
	if(p->bmp == NULL){
		fprintf(stderr,"ERROR:NO MEMORY at CBmpsInit()\n");
		free(p);
		return(NULL);
	}



	memset(p->bmp,0,sizeof(SDL_Surface *)*p->nums);
	p->index=0;
	return(p);
}
int CBmpsFree(CBmps *self){

	int i;

	for(i=0;i<self->nums;++i)
		if(self->bmp[i]!=NULL){
			SDL_FreeSurface(self->bmp[i]);
			self->bmp[i]=NULL;
		}

	if(NULL!=self->bmp){
		free(self->bmp);
		self->bmp=NULL;
	}
	if(NULL!=self){
		free(self);

	}

	return(0);
}
int CBmpsLoad(CBmps *self, char *filename){
	CBmpsLoadWzNum(self,filename,self->index);
	CBmpsSetTransparent(self,255,0,255);
	return 0;
}
int CBmpsLoadWzNum(CBmps* self,char *filename,int num){


	if(self==NULL)return(-1);
	self->index=num;
	if(self->index>=self->nums){
		fprintf(stderr,"ERROR:excess CBmps.nums %d\n",num);
		return(-1);
	}

	self->bmp[self->index]=SDL_LoadBMP(filename);

	if(NULL==self->bmp[self->index]){
		fprintf(stderr,"ERROR:NO MEMORY or cant find %s at CBmpsLoad()\n",filename);
		return(-1);
	}



	self->index++;
	return(0);
}

int CBmpsConvert(CBmps* self){

	int i,res=0;
	SDL_Surface *sf,*converted;

	for(i=0;i<self->nums;++i){
		sf=self->bmp[i];
		if(NULL!=sf){
			//flag is set to 0
//			converted=SDL_ConvertSurface(sf,screen->format,0);
			converted=SDL_DisplayFormat(sf);
			if(NULL==converted){
				fprintf(stderr,"ERROR:cant convert at CBmpsConvert\n");
				res=-1;
			}else{
				SDL_FreeSurface(self->bmp[i]);
				self->bmp[i]=converted;
			}
		}
	}

	return(res);
}
int CBmpsSetTransparent(CBmps* self,int r,int g,int b){
	int i;
	Uint32 trans;
	SDL_Surface *sf;
	for(i=0;i<self->nums;++i){
		sf=self->bmp[i];
		if(NULL!=sf){
			//set transparent color
			trans=SDL_MapRGB(sf->format,r,g,b);
			SDL_SetColorKey(sf,SDL_SRCCOLORKEY,trans);
		}
	}
	return(0);
}

SDL_Surface* CScreenInitDefault(int w,int h){

	int flags=SDL_SWSURFACE;
	return CScreenInit(w,h,32,flags);
}
SDL_Surface* CScreenInitDefaultHW(int w,int h){

	int flags=SDL_HWSURFACE|SDL_HWPALETTE;
	return CScreenInit(w,h,32,flags);
}

SDL_Surface* CScreenInit(int w,int h,int bpp,int flags){

	SDL_Surface *p;

	if(SDL_Init(SDL_INIT_VIDEO)){
		fprintf(stderr,"couldn't initialize SDL:%s\n",SDL_GetError());
		return(NULL);
	}
	atexit(SDL_Quit);

	p=SDL_SetVideoMode(w,h,bpp,flags);
	if(p==NULL){
		fprintf(stderr,"couldn't set %dx%dx%d video mode: %s\n",w,h,bpp,SDL_GetError());
		return(NULL);
	}
	//erase mouse cursor
	SDL_ShowCursor(0);


	return(p);

}

//assuming 'self' is already allocated.
int CBmpsLoadFromFileWithDir(CBmps *self,char *filename,char *dir){

	FILE *fp;
	char buf[4096],filenamebuf[4096];
	char *ignore="#\r\n";
	int index;
	char * p;
	Uint32 trans;//for black as transparent color

	if(self==NULL){
		fprintf(stderr,"ERROR:must allocate CBmps before CBmpsLoadFromFile()\n");
		return(-1);
	}

	fp=fopen(filename,"rb");
	if(NULL==fp){
		fprintf(stderr,"ERROR:cant open %s\n",filename);
		return(-1);
	}
	do{
		if(NULL==(fgets(buf,4096,fp)))break;
		if(NULL!=strchr(ignore,*buf))continue;

		p=strtok(buf,"\r\t\n #");
		index=atoi(p);
		p=strtok(NULL,"\r\t\n #");
//		sprintf(filenamebuf,"%s%s",env->bitmapsdir,p);
		sprintf(filenamebuf,"%s%s",dir,p);
		if(CBmpsLoadWzNum(self,filenamebuf,index))continue;
		p=strtok(NULL,"\r\t\n #");
		if(NULL==p){//if more character exists,doesn't set transparent color
			trans=SDL_MapRGB(self->bmp[index]->format,255,0,255);
//			SDL_SetColorKey(self->bmp[index],SDL_SRCCOLORKEY|SDL_RLEACCEL,trans);
			SDL_SetColorKey(self->bmp[index],SDL_SRCCOLORKEY,trans);
		}

	}while(1);
	fclose(fp);
	return 0;

}


int CBmpsBlit(CBmps *self,SDL_Surface *dest,int num,int x,int y){

	SDL_Surface *p;
	SDL_Rect dr;

	p=self->bmp[num];
	if(p==NULL)return(-1);

	dr.w=p->w;
	dr.h=p->h;
	dr.x=x;
	dr.y=y;

	SDL_BlitSurface(p,NULL,dest,&dr);

	return(0);
}
