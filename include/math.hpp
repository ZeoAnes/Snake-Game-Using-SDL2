#pragma once

#include <iostream>
#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>

struct MyVector2f {
	float x, y;
	MyVector2f();
	MyVector2f(float p_x , float p_y);
	void print();
	bool operator==(const MyVector2f& other) {
	if (x == other.x && y == other.y) {
		return true;
	} 
	else {
		return false;
	}}
};