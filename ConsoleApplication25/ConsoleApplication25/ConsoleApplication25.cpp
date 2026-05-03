#include <iostream>
#include <vector>
#include <string>
#include <unordered_map>
#include <deque>

struct Test {
    std::vector<int> v1;
    std::unordered_map<int, int> m1;
    std::deque<int> d1;
    std::string s1;

    bool IsEmpty() const {
        return v1.empty() && m1.empty() && d1.empty() && s1.empty();
    }
};

int main()
{
    std::cout << "Hello World!\n";
}
