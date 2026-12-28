/* $Id: help.c,v 1.14 2004/12/26 04:19:20 stpohle Exp $ 
 * Display complex help text and information screen about the game
 */

#include "bomberclone.h"
#include "menu.h"
#include "player.h"

/*
 * show the manual pages
 */
void help (int showpage) {
	int page = showpage, menuselect = 2, y = 0;
	char title[255];
	_menu *menu;
	
    menu_displaytext ("Please Wait", "Loading GFX Data");

	if (page < 0 || page >= HP_max)
		page = 0;
	
	while (menuselect != -1 && menuselect != 1 && bman.state != GS_quit) {
		if (page == HP_howto0) {
			sprintf (title, "HowToPlay(%d/%d)", page + 1, HP_max);
			menu = menu_new (title, 320, 220);

			menu_create_text (menu, "help", 12, 55, 33, 9, COLOR_brown,
			"The goal of the game is to be the last one, who is alive. You can "
			"drop bombs which will explode after a certain time and destroy "
			"everything in horizontal and vertical direction. So you can "
			"remove stones or kill other players. But take care. Don't kill "
			"yourself otherwise the game will be over for you. During the game "
			"you will find diffrenent powerups to raise your skills. If you "
			"are running faster than your opponent and you have many bombs, "
			"you can catch him within lots of bombs and he has no chance to "
			"escape.");
		}
		else if (page == HP_howto1) {
			sprintf (title, "HowToPlay(%d/%d)", page + 1, HP_max);
			menu = menu_new (title, 320, 220);

			menu_create_text (menu, "help", 12, 55, 33, 9, COLOR_brown,
			"yourself otherwise the game will be over for you. During the game "
			"you will find diffrenent powerups to raise your skills. If you "
			"are running faster than your opponent and you have many bombs, "
			"you can catch him within lots of bombs and he has no chance to "
			"escape.");
		}
		else if (page == HP_howto2) {
			sprintf (title, "HowToPlay(%d/%d)", page + 1, HP_max);
			menu = menu_new (title, 320, 220);

			menu_create_image (menu, "img", 145, 143, 0, gfx.players[0].menu_image, NULL);
			menu_create_text (menu, "help", 12, 55, 33, 9, COLOR_brown,
			"You will get points for every player you have killed. If you win "
			"the game, you can earn additional points depending on how many "
			"players played the game. ");
		}
		else if (page == HP_powerup0) {
			sprintf (title, "Powerups(%d/%d)", page + 1, HP_max);
			menu = menu_new (title, 320, 220);

			y = 50;
			menu_create_text (menu, "help", 12, y, 33, 10, COLOR_brown,
			"In the game you will find some diffend kind of powerups. There "
			"are the powerups who give you more power for the whole game and "
			"the special powerups which will hold only for a certain time.");
			y += 115;
			menu_create_label (menu, "Permanent", -1, y, 2, COLOR_yellow);
			y += (5 + font[2].size.y);
		}
		else if (page == HP_powerup1) {
			sprintf (title, "Powerups(%d/%d)", page + 1, HP_max);
			menu = menu_new (title, 320, 220);

			y = 50;
			menu_create_image (menu, "bomb", 12, y, 0, gfx.menu_field[FT_bomb], NULL);
			menu_create_text (menu, "help", 62, y, 30, 10, COLOR_brown,
			"Give you another bomb to drop. Maximum number of bombs is %d.", MAX_BOMBS);
			y += 55;

			menu_create_image (menu, "fire", 12, y, 1, gfx.menu_field[FT_fire], NULL);
			menu_create_text (menu, "help", 62, y, 25, 10, COLOR_brown,
			"The range of your bombs will be increased. Maximum range is %d.", MAX_RANGE);
			y += 55;

			menu_create_image (menu, "shoe", 12, y, 1, gfx.menu_field[FT_shoe], NULL);
			menu_create_text (menu, "help", 62, y, 30, 10, COLOR_brown,
			"This will make your player run faster. The maximum speed will be "
			"%1.2f.", MAX_SPEED);
		}
		else if (page == HP_powerup2) {
			sprintf (title, "Powerups(%d/%d)", page + 1, HP_max);
			menu = menu_new (title, 320, 220);

			y = 45;
			menu_create_label (menu, "Special", -1, y, 2, COLOR_yellow);
			y += (5 + font[2].size.y);

			menu_create_image (menu, "kick", 12, y, 1, gfx.menu_field[FT_sp_kick], NULL);
			menu_create_text (menu, "help", 62, y, 29, 10, COLOR_brown,
			"Allowes you to kick some bombs around the level. This will hold "
			"just a short time of %d seconds. The maximum distance you can "
			"kick the bombs is %d fields.", SPECIAL_KICK_TIME, SPECIAL_KICK_MAXDIST);
			y += 100;

			menu_create_image (menu, "push", 12, y, 1, gfx.menu_field[FT_sp_push], NULL);
			menu_create_text (menu, "help", 62, y, 29, 1, COLOR_brown,
			"Push bombs one field, as long as nothing is behind this bomb.");
		}
		else if (page == HP_powerup3) {
			sprintf (title, "Powerups(%d/%d)", page + 1, HP_max);
			menu = menu_new (title, 320, 220);

			y = 50;
			menu_create_text (menu, "help", 62, y, 28, 2, COLOR_brown,
			"nothing is behind this bomb.");
			y += 40;

			menu_create_image (menu, "droprow", 12, y, 1, gfx.menu_field[FT_sp_row], NULL);
			menu_create_text (menu, "help", 62, y, 28, 10, COLOR_brown,
			"You can drop a row of that many bombs you have still left to drop.");
			y += 55;

			menu_create_image (menu, "dropliquid", 12, y, 1, gfx.menu_field[FT_sp_liquid], NULL);
			menu_create_text (menu, "help", 62, y, 28, 10, COLOR_brown,
			"The bomb you push now won't stop moving untill they explode.");
		}
		else if (page == HP_powerup4) {
			sprintf (title, "Powerups(%d/%d)", page + 1, HP_max);
			menu = menu_new (title, 320, 220);

			y = 50;
			menu_create_image (menu, "dropliquid", 12, y, 1, gfx.menu_field[FT_sp_moved], NULL);
			menu_create_text (menu, "help", 62, y, 28, 10, COLOR_brown,
			"The bomb you push will stop moving on the next border or bomb.");
			y += 55;

			menu_create_image (menu, "dropltrigger", 12, y, 1, gfx.menu_field[FT_sp_trigger], NULL);
			menu_create_text (menu, "help", 62, y, 28, 10, COLOR_brown,
			"You will be able to drop triggered bombs. Use the special key to "
			"let all your bombs explode. at the time where you want it.");
		}
		else if (page == HP_death0) {
			sprintf (title, "Powerups(%d/%d)", page + 1, HP_max);
			menu = menu_new (title, 320, 220);

			y = 45;
			menu_create_label (menu, "Death Item", -1, y, 2, COLOR_yellow);
			y += (5 + font[2].size.y);

			menu_create_text (menu, "help", 12, y, 33, 8, COLOR_brown,
			"In the game you will find another type of item to collect. This "
			"item is not a powerup at all. If you collect it you will get a "
			"random illness. This illness will hold for %dseconds. If you have "
			"contact to another player the other player will get all the "
			"illnesses you have too.", ILL_TIMEOUT);
		}
		else if (page == HP_death1) {
			sprintf (title, "Powerups(%d/%d)", page + 1, HP_max);
			menu = menu_new (title, 320, 220);

			y = 50;
			menu_create_text (menu, "help", 12, y, 33, 10, COLOR_brown,
			"other player will get all the illnesses you have too.");
			y += 40;

			menu_create_image (menu, "pwdeath", 12, y+8, 1, gfx.menu_field[FT_death], NULL);
			menu_create_text (menu, "help", 62, y, 33, 10, COLOR_brown,
			"This will make your player ill. We have at the moment %d diffrent "
			"types of illnesses for you to collect. To make the game more", PI_max);
			y += 3*font[0].size.y;
			menu_create_text (menu, "help", 12, y, 30, 10, COLOR_brown,
			"interesting we won't put here a list of all types there are.");
		}
		else if (page == HP_keyboard0) {
			sprintf (title, "Keyboard(%d/%d)", page + 1, HP_max);
			menu = menu_new (title, 320, 220);

			y = 50;
			menu_create_label (menu, "During a Game", -1, y, 2, COLOR_yellow);
			y += font[2].size.y;

			/* vendor bug: place of the 640x480 screen, nobody sees this picture */
			menu_create_image (menu, "img", 450, 100, 0, gfx.players[7].menu_image, NULL);

			menu_create_text (menu, "help", 12, y, 30, 8, COLOR_brown,
			"Arrow Keys - Moving of the                 Player\n"
			"B          - Dropping bombs\n"
			"A          - Special Use Key\n"
			"UP         - Start the Game                (only Server)\n"
			"Enter      - Send Entered Text Message\n"
			"ESC        - Exit Game\n");
		}
		else if (page == HP_keyboard1) {
			sprintf (title, "Keyboard(%d/%d)", page + 1, HP_max);
			menu = menu_new (title, 320, 220);

			y = 45;
			menu_create_label (menu, "Player Select", -1, y, 2, COLOR_yellow);
			y += font[2].size.y;

			menu_create_text (menu, "help", 12, y, 30, 8, COLOR_brown,
			"Left/Right - Select and Deselect a Player\n"
			"UP    - Mini Help Screen\n"
			"Down  - Player Screen\n"
			"Left  - Map and Game Settings\n"
			"Right - Start the Game if at last 2 Playersare selected. (only "
			"Server)\n");
		}
		else if (page == HP_keyboard2) {
			sprintf (title, "Keyboard(%d/%d)", page + 1, HP_max);
			menu = menu_new (title, 320, 220);

			y = 50;
			menu_create_text (menu, "help", 12, y, 30, 8, COLOR_brown,
			"ESC   - Exit Game\n");
		}
		else break;			
		
		if (page > 0) menu_create_button (menu, "Prev Page", 12, 210, 100, 0);
		else if (menuselect == 0)
			menuselect = 2;
		menu_create_button (menu, "Main Menu", 117, 210, 100, 1);
		if (page < HP_max-1) menu_create_button (menu, "Next Page", 222, 210, 100, 2);
		
		menu_focus_id (menu, menuselect);
		menuselect = menu_loop (menu);
		if (menuselect == 0 && page > 0)
			page--;
		if (menuselect == 2 && page < HP_max - 1)
			page++;
		menu_delete (menu);
	}
};
