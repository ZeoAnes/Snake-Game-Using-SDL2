#include "Entity.hpp"


Entity::Entity(MyVector2f p_pos, SDL_Texture* p_tex) : pos(p_pos), tex(p_tex){

	currentFrame.w = 32;
	currentFrame.h = 32;
	currentFrame.x = 0;
	currentFrame.y = 0;

}


MyVector2f& Entity::getPos() {
	return pos;
}

SDL_Texture* Entity::getTex() {
	return tex;
}



SDL_Rect& Entity::getCurrentFrame() {
	return currentFrame;
}




void Entity::move(int p_direction) {
		if(p_direction == 1) 
		{
			// right
			 
			if (pos.x <= 768)
				pos.x += 32;


			if (pos.x == 800)
				pos.x = 0; 

		}
		 else if (p_direction == -1)
		{
			// left
			if (pos.x >= 0)
				pos.x -= 32;

			if (pos.x == -32) {
				pos.x = 768;
			}


		}

		else if (p_direction == 2) {
			// up
			
			if(pos.y >= 0) {
			pos.y -= 32;}

			if (pos.y == -32)
				pos.y = 576;	



		}
		else if (p_direction == -2) {
			// down

			if (pos.y <= 576) {
				pos.y += 32;
			}

			if (pos.y == 608) {
				pos.y = 0;
			}

		}
	}







void Player::move(int p_direction) {

	if (direction == -p_direction) {
		p_direction = direction;
	}

		if(p_direction == 1) 
		{
			// right

			direction = 1;
			for (int i = vec.size() - 1 ; i >= 1 ; i--) {
				vec[i].getPos() = vec[i - 1].getPos();
			}

			vec[0].move(1);

		}
		 else if (p_direction == -1 )
		{
			// left
			direction = -1;
			for (int i = vec.size() - 1 ; i >= 1 ; i--) {
				vec[i].getPos() = vec[i - 1].getPos();
			}

			vec[0].move(-1); 
		}

		else if (p_direction == 2 ) {
		
			// up
			direction = 2;
			for (int i = vec.size() - 1 ; i >= 1 ; i--) {
				vec[i].getPos() = vec[i - 1].getPos();
			}

			vec[0].move(2);
		}

		else if (p_direction == -2) {
			
			// down

			direction = -2;
			for (int i = vec.size() - 1 ; i >= 1 ; i--) {
				vec[i].getPos() = vec[i - 1].getPos();
			}

			vec[0].move(-2);

		}
	}



std::vector<Entity>& Player::getVector() {
	return vec;
}

MyVector2f Player::getPos() {
	return vec[0].getPos();
}

void Player::grow(SDL_Texture* p_tex) {
	 vec.push_back(Entity(MyVector2f(vec.back().getPos().x - 32 , vec.back().getPos().y) , p_tex));
}


int Player::getDirection() {
	return direction;
}
void Player::setDirection(int p_direction) {
	direction = p_direction;
}


void Background::setBackground(SDL_Texture* p_tile1_texture, SDL_Texture* p_tile2_texture) {
	int k = 1;
	for (int i = 0 ; i < 25 ; i++) {
		for(int j = 0 ; j < 19 ; j++) {
			if (k == 1) {

			arr[i][j] = Entity(MyVector2f(i * 32, j * 32), p_tile1_texture); }

			else if (k == -1) {

			arr[i][j] = Entity(MyVector2f(i * 32, j * 32), p_tile2_texture); 

			}

			k*=-1;
		}
	}
}