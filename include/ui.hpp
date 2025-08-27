#pragma once
#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include <SDL2/SDL_ttf.h>
#include <string>
#include "Entity.hpp"

using namespace std;

class Text : public Entity {
	private :

	
	public :

	Text(MyVector2f p_pos, SDL_Texture* p_tex, TTF_Font* p_font , const char* text );
	void updateScore(int p_score);


};