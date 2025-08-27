#include "RenderWindow.hpp"
#include <iostream>


RenderWindow::RenderWindow(const char* p_title, int p_w, int p_h) : window(nullptr) , renderer (nullptr) {
	window = SDL_CreateWindow(p_title, SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, p_w, p_h, SDL_WINDOW_SHOWN);
	if (window == nullptr) {
		std::cout << "Cant create window, ERROR IS :" << SDL_GetError() << std::endl;

	}

	renderer = SDL_CreateRenderer(window, -1 , SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC);
}

SDL_Texture* RenderWindow::loadTexture(const char* p_filePath) {
	SDL_Texture* texture = nullptr;
	texture = IMG_LoadTexture(renderer, p_filePath);

	if (texture == nullptr)
		std::cout << "Failed TO loadTexture :" << SDL_GetError() << std::endl;

	return texture;
}

SDL_Texture* RenderWindow::loadFontTexture(TTF_Font* p_font, SDL_Color& p_color, const char* p_text) {
	if(!p_font) {
		std::cout << "couldnt create font " << TTF_GetError() << std::endl;
	}

	SDL_Surface* surf = TTF_RenderText_Blended(p_font , p_text , p_color);
	if(!surf) {
		std::cout << "couldnt create surface " << SDL_GetError() << std::endl;
	}
	SDL_Texture* tex = SDL_CreateTextureFromSurface(renderer, surf);

	if(!tex) {
		std::cout << "coldnt create texture for text " << SDL_GetError() <<std::endl; 
	}


	SDL_FreeSurface(surf);

	return tex;
}

void RenderWindow::CleanUp() {
	SDL_DestroyWindow(window);
}

void RenderWindow::clear() {
	SDL_RenderClear(renderer);
}

void RenderWindow::render(Entity& p_Entity) {
	SDL_Rect src;
	src.x = p_Entity.getCurrentFrame().x;
	src.y = p_Entity.getCurrentFrame().y;
	src.w = p_Entity.getCurrentFrame().w;
	src.h = p_Entity.getCurrentFrame().h;

	SDL_Rect dest;
	dest.x = p_Entity.getPos().x ;
	dest.y = p_Entity.getPos().y ;
	dest.w = p_Entity.getCurrentFrame().w ;
	dest.h = p_Entity.getCurrentFrame().h ;

	SDL_RenderCopy(renderer, p_Entity.getTex(), &src, &dest);
}

void RenderWindow::display() {
	SDL_RenderPresent(renderer);
}

