#include "Menu.h"

void menuDemarrer(bool& enCours, Menuplay& menu, TypeScreen& screen)
{
	SDL_Event a;
	const bool* touches = SDL_GetKeyboardState(nullptr);
	while (SDL_PollEvent(&a))
	{
		if (menu.playButton.selected && touches[SDL_SCANCODE_RETURN])
		{
			screen = Game;
			break;
		}
		if (menu.quitButton.selected && touches[SDL_SCANCODE_RETURN])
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

void menuPause(bool& enCours, Menupause& menu, TypeScreen& screen)
{
	SDL_Event a;
	const bool* touches = SDL_GetKeyboardState(nullptr);
	while (SDL_PollEvent(&a))
	{
		if (menu.resumeButton.selected && touches[SDL_SCANCODE_RETURN])
		{
			screen = Game;
			break;
		}
		if (menu.quitButton.selected && touches[SDL_SCANCODE_RETURN])
		{
			screen = Menu;
		}
		if (touches[SDL_SCANCODE_RIGHT])
		{
			menu.quitButton.selected = true, menu.resumeButton.selected = false;
		}
		if (touches[SDL_SCANCODE_LEFT])
		{
			menu.quitButton.selected = false, menu.resumeButton.selected = true;
		}
	}
}