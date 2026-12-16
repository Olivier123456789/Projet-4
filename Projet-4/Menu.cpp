#include "Menu.h"

void menuDemarrer(bool& enCours, Menuplay& menu, TypeScreen screen)
{
	SDL_Event a;
	const bool* touches = SDL_GetKeyboardState(nullptr);
	while (SDL_PollEvent(&a))
	{
		if (touches[SDL_SCANCODE_KP_ENTER] && menu.playButton.selected)
		{
			screen = Game;
		}
		if (touches[SDL_SCANCODE_KP_ENTER] && menu.quitButton.selected)
		{
			enCours = false;
		}
		if (touches[SDL_SCANCODE_RIGHT])
		{
			menu.quitButton.selected = true, menu.playButton.selected = false;
		}
		if (touches[SDL_SCANCODE_LEFT])
		{
			menu.quitButton.selected = false, menu.playButton.selected = true;
		}
	}
}
