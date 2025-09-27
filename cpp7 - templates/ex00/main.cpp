#include <iostream>
#include <string>
#include "whatever.hpp"

class Point {
public:
	int x, y;
	Point(int x = 0, int y = 0) : x(x), y(y) {}
	bool operator<(const Point& other) const {
		return (x + y) < (other.x + other.y);
	}
	bool operator>(const Point& other) const {
		return (x + y) > (other.x + other.y);
	}
};
std::ostream& operator<<(std::ostream& os, const Point& p) {
	os << "(" << p.x << "," << p.y << ")";
	return os;
}

int main( void ) {
	// Test from subject
	std::cout << "\nTest from subject:" << std::endl;
	int a = 2;
	int b = 3;
	::swap( a, b );
	std::cout << "a = " << a << ", b = " << b << std::endl;
	std::cout << "min( a, b ) = " << ::min( a, b ) << std::endl;
	std::cout << "max( a, b ) = " << ::max( a, b ) << std::endl;
	
	std::string c = "chaine1";
	std::string d = "chaine2";
	::swap(c, d);
	std::cout << "c = " << c << ", d = " << d << std::endl;
	std::cout << "min( c, d ) = " << ::min( c, d ) << std::endl;
	std::cout << "max( c, d ) = " << ::max( c, d ) << std::endl;
	
	// Test with complex types
	std::cout << "\nTesting with complex type (Point):" << std::endl;
	Point p1(1, 2);
	Point p2(2, 3);
	std::cout << "Before swap: p1 = " << p1 << ", p2 = " << p2 << std::endl;
	::swap(p1, p2);
	std::cout << "After swap: p1 = " << p1 << ", p2 = " << p2 << std::endl;
	std::cout << "min(p1, p2) = " << ::min(p1, p2) << std::endl;
	std::cout << "max(p1, p2) = " << ::max(p1, p2) << std::endl;
	
	return 0;
}
