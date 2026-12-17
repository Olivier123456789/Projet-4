#pragma once
#include "Types.h"
#include <SDL3/SDL.h>

struct Button
{
	Button(SDL_FRect rect, bool b) : b(rect), selected(b) {};
	SDL_FRect b;
	bool selected = false;
};

struct Menuplay
{
	Menuplay(SDL_FRect playButton, bool bPlayButton, SDL_FRect quitButton, bool bQuitButton) :playButton(playButton, bPlayButton), quitButton(quitButton, bQuitButton) {}
	SDL_FRect title{100,100,500,200};
	Button playButton;
	Button quitButton;
};


struct Menupause
{
	Menupause(SDL_FRect resumeButton, bool bResumeButton, SDL_FRect quitButton, bool bQuitButton) :resumeButton(resumeButton, bResumeButton), quitButton(quitButton, bQuitButton) {}
	Button resumeButton;
	Button quitButton;
};

void menuDemarrer(bool& enCours, Menuplay& menu, TypeScreen& screen);

void menuPause(bool& enCours, Menupause& menu, TypeScreen& screen);

