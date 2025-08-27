#include "math.hpp"

MyVector2f::MyVector2f() : x(0.0), y(0.0) {}

MyVector2f::MyVector2f(float p_x, float p_y) : x(p_x), y(p_y) {

}

void MyVector2f::print() {
	std::cout << x << " " << y << std::endl; 
}


