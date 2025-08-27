#pragma once
#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include <string>


namespace utils {
	inline float hireTimeInSeconds() {
		float t = SDL_GetTicks();

		return t*0.001f;
	}

	
	int genRandomNum_width_version();
	int genRandomNum_height_version();
	char integer_to_char(int n);
	std::string integer_to_string(int n);
	char* integer_to_charptr(int n);
	int nbdigits(int n);

}