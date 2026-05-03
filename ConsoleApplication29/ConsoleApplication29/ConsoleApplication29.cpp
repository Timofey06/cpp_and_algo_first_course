#include <iostream>
#include <any>

int main() {
	auto func = []<typename T>(T& res, std::any value)
	    requires std::is_copy_constructible_v<T>
	{ 
		res = std::any_cast<T>(value);
	};

	int a;
	func(a, 123);
	std::cout << a;
}

