#include <iostream>
#include <deque>


int main()
{
	std::deque<int> dek;
	dek.push_back(1);
	dek.push_back(2);
	auto pp = dek.begin();
	pp += 1;
	pp -= 1;
	dek.push_back(3);
	dek.push_back(4);
	dek.push_back(5);
	dek.push_back(6);
	std::cout << *pp;
}