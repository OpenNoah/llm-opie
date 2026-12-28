#include "CInput.h"
CInput* CInputInit(int joystick_number,int enable_joystick){
	
	
	
	CInput *p;
	
	p=(CInput *)malloc(sizeof(CInput));
	if(!p){
		fprintf(stderr,"error:CInputInit");
		return NULL;
	}
	memset(p,0,sizeof(CInput));
	
	
	if(enable_joystick){
		SDL_Init(SDL_INIT_JOYSTICK);
		p->joystick = SDL_JoystickOpen(joystick_number);
		if ( p->joystick == NULL ) {
			printf("Couldn't open joystick \n");
		}
	}
	return p;
	
}

void CInputFree(CInput *self){
	if(self->joystick)SDL_JoystickClose(self->joystick);
	free(self);
}

void CInputUpdate(CInput *self,int disabled){
	
	int i;
	Uint8 *keys;
	
	for(i=0;i<MAX_BUTTONS;++i)self->button[i]=0;
	if(disabled)return;
	if(self->joystick){
		if(SDL_JoystickGetButton(self->joystick, 13) == SDL_PRESSED)self->button[BUTTON_0]=1;
		if(SDL_JoystickGetButton(self->joystick, 12) == SDL_PRESSED)self->button[BUTTON_1]=1;
		if(SDL_JoystickGetButton(self->joystick, 14) == SDL_PRESSED)self->button[BUTTON_2]=1;
		if(SDL_JoystickGetButton(self->joystick, 15) == SDL_PRESSED)self->button[BUTTON_3]=1;
		if(SDL_JoystickGetButton(self->joystick, 0) == SDL_PRESSED)self->button[BUTTON_UP]=1;
		if(SDL_JoystickGetButton(self->joystick, 4) == SDL_PRESSED)self->button[BUTTON_DOWN]=1;
		if(SDL_JoystickGetButton(self->joystick, 6) == SDL_PRESSED)self->button[BUTTON_RIGHT]=1;
		if(SDL_JoystickGetButton(self->joystick, 2) == SDL_PRESSED)self->button[BUTTON_LEFT]=1;
		if(SDL_JoystickGetButton(self->joystick, 8) == SDL_PRESSED)self->button[BUTTON_START]=1;
		if(SDL_JoystickGetButton(self->joystick, 16) == SDL_PRESSED)self->button[BUTTON_VOLUP]=1;
		if(SDL_JoystickGetButton(self->joystick, 17) == SDL_PRESSED)self->button[BUTTON_VOLDOWN]=1;
	}
	keys = SDL_GetKeyState(NULL);
	
	if ( keys[SDLK_UP] == SDL_PRESSED){self->button[BUTTON_UP]=1;}
	if ( keys[SDLK_DOWN] == SDL_PRESSED ) {self->button[BUTTON_DOWN]=1;}
	if ( keys[SDLK_RIGHT] == SDL_PRESSED ) {self->button[BUTTON_RIGHT]=1;}
	if ( keys[SDLK_LEFT] == SDL_PRESSED ) {self->button[BUTTON_LEFT]=1;}
	
	if ( keys[SDLK_F9] == SDL_PRESSED )self->button[BUTTON_0]=1;
	if ( keys[SDLK_F10] == SDL_PRESSED )self->button[BUTTON_1]=1;
	if ( keys[SDLK_ESCAPE] == SDL_PRESSED )self->button[BUTTON_EXIT]=1;
	if ( keys[SDLK_KP_ENTER] == SDL_PRESSED || keys[SDLK_RETURN] == SDL_PRESSED )self->button[BUTTON_2]=1;
#ifdef NOAH_HOST_PORT		// easier to reach on a computer's keyboard
	if ( keys[SDLK_x] || keys[SDLK_SPACE] )self->button[BUTTON_0]=1;
	if ( keys[SDLK_z] )self->button[BUTTON_1]=1;
#endif
	for(i=0;i<MAX_BUTTONS;++i){
		if(!self->button[i]){
			self->repeat[i]=0;
		}else{
			
			if(self->hold[i] && self->repeat[i]){
				self->button[i]=0;
			}
			self->repeat[i]=1;
		}
		
	}
	
}


void CInputDefaultSetting(CInput *self){
	
	int i;
	
	for(i=0;i<MAX_BUTTONS;++i){
		if(i<4)self->hold[i]=0;else self->hold[i]=1;
	}
	self->min_axis=10000;
}

void CInputSetMinAxis(CInput *self,int x){
	self->min_axis=x;
}
void CInputHoldArrows(CInput *self){
	self->hold[BUTTON_UP]=1;
	self->hold[BUTTON_DOWN]=1;
	self->hold[BUTTON_LEFT]=1;
	self->hold[BUTTON_RIGHT]=1;
}
void CInputUnholdArrows(CInput *self){
	
	self->hold[BUTTON_UP]=0;
	self->hold[BUTTON_DOWN]=0;
	self->hold[BUTTON_LEFT]=0;
	self->hold[BUTTON_RIGHT]=0;
}
void CInputHoldButtons(CInput *self){
	self->hold[BUTTON_0]=1;
	self->hold[BUTTON_1]=1;
	self->hold[BUTTON_2]=1;
	self->hold[BUTTON_3]=1;
	self->hold[BUTTON_START]=1;
/* JyCet volume add */
	self->hold[BUTTON_VOLUP]=1;
	self->hold[BUTTON_VOLDOWN]=1;
}
void CInputUnholdButtons(CInput *self){
	
	self->hold[BUTTON_0]=0;
	self->hold[BUTTON_1]=0;
	self->hold[BUTTON_2]=0;
	self->hold[BUTTON_3]=0;
	self->hold[BUTTON_START]=0;
/* JyCet volume add */
	self->hold[BUTTON_VOLUP]=0;
	self->hold[BUTTON_VOLDOWN]=0;
}
