#include <iostream>
#include <string>
#include <vector>

class Abs {
public:
    Abs(const std::string& a): a(a){}
    std::string a;
};

int main()
{
  std::vector<Abs*> vec;
  for (auto to : "abcd"){
       Abs* a = new Abs(std::string(1,to));
       vec.push_back(a);
  }
}
