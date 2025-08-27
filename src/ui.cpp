#include "ui.hpp"
#include <iostream>


	Text::Text(MyVector2f p_pos, SDL_Texture* p_tex, TTF_Font* p_font, const char* text) {
		pos = p_pos;
		currentFrame.x = 0;
		currentFrame.y = 0;
		tex = p_tex;


		int w,h;
		if (TTF_SizeText(p_font, text, &w, &h) == 0)
		{
			currentFrame.w = w;
			currentFrame.h = h;

		}
	}