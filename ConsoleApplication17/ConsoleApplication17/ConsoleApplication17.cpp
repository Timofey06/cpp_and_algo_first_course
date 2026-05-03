#include <iostream>

class AbstractToken{
    int a;
};

class OperandToken : virtual AbstractToken{};

template<typename T, bool Flag>
class OperatorToken : virtual AbstractToken{
   virtual void A() {}
};

template<typename T>
class BOperatorToken : OperatorToken<T, true> {
    void A() override {}
};

int main()
{
    OperandToken operand;
    OperandToken* t1 = &operand;

    BOperatorToken<int> op;
    BOperatorToken<int>* t3 = &op;

    AbstractToken* t2 = (AbstractToken*)t1;
    std::cout << typeid(*t2).name() << "\n";
    t2 = (AbstractToken*)t3;
    std::cout << typeid(*t2).name() << "\n";

}