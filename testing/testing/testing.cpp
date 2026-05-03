#include <iostream>
#include <string>

int main()
{
    std::string str;
    {
        char* arr = new char[1];
        arr[0] = 'a';
        char a = 'b';
        str.append(arr);
        str.push_back(a);
    }
    std::cout << str.data();
}

