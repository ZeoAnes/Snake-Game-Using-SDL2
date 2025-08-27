#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include <ctime>
#include "utils.hpp"

int utils::genRandomNum_width_version() {

	// 800 / 32 = 25,
	srand(time(NULL));
	return ((rand()) % 25) * 32;
}

int utils::genRandomNum_height_version() {
	srand(time(NULL));
	return ((rand() % 19)) * 32;
}

char utils::integer_to_char(int n) {
	return n + 48;
}

std::string utils::integer_to_string(int n) {
	std::string str = "";
	if (n == 0) {
		str = "0";
	}
	while(n > 0) {
		str.insert(str.begin(), integer_to_char(n % 10));
		n /= 10;
	}

	return str;
}

char* utils::integer_to_charptr(int n) {
		int len = nbdigits(n);

		char* ptr = new char[len + 1];

		for (int i = len - 1 ; i >= 0 ; i--) {
			ptr[i] = integer_to_char(n % 10);
			n /= 10;
		}

		ptr[len] = '\0';
		return ptr;
}

int utils::nbdigits(int n) {
	int len = 0;
	while (n > 0) {
		n/=10;
		len++;
	}


	return len;
}