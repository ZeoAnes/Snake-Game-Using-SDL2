#pragma once

#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include "math.hpp"
#include <vector>

class Entity {


	protected :
	
	SDL_Rect currentFrame;
	MyVector2f pos;
	SDL_Texture* tex;
	


	public :

	Entity(MyVector2f p_pos = MyVector2f(0,0) , SDL_Texture* p_tex = nullptr);


	void move(int p_direction);
	MyVector2f& getPos();
	SDL_Texture* getTex();
	SDL_Rect& getCurrentFrame();


};


class Player  {
	public :

	Player() {
		vec = {};
	}



	void move(int p_direction);
	std::vector<Entity>& getVector();
	MyVector2f getPos();
	void grow(SDL_Texture* p_tex);

	int getDirection();
	void setDirection(int p_direction);

	private :

	std::vector<Entity> vec;
	int direction;

};

class Background {

	public :

	Entity arr[25][19];
	void setBackground(SDL_Texture* p_tile1_tex, SDL_Texture* p_tile2_tex);



};