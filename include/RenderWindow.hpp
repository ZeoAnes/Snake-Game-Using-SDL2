#pragma once
#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include <SDL2/SDL_TTF.h>
#include "Entity.hpp"

class RenderWindow {
    public :

    RenderWindow(const char* p_title, int p_w, int p_h);
    void CleanUp();
    SDL_Texture* loadTexture(const char* p_filePath);
    SDL_Texture* loadFontTexture(TTF_Font* p_font, SDL_Color& p_color, const char* p_text);     
    void clear();
    void render(Entity& p_Entity);
    void display();

    private :

    SDL_Window* window;
    SDL_Renderer* renderer;   


};