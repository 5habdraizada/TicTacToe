#ifndef SCREENS_H
#define SCREENS_H

typedef enum { SCREEN_MENU,
               SCREEN_MODE,
               SCREEN_GAME,
               SCREEN_GAMEOVER,
               SCREEN_QUIT } Screen;

Screen screen_menu(void);
Screen screen_mode(void);
Screen screen_game(void);
Screen screen_gameover(void);

#endif