#include <cmath>
#include <iostream>
#include <vector>

const int kMod = 1000000007;
const double kOne = 1.0;
int Module(int num);
int Module(long long num);
int EilerFunc(int num);
int BinPow(int num, int deg) {
    if (deg == 0) {
        return 1;
    }
    long long numm = num;
    long long temp = 1;
    while (deg > 0) {
        if (deg % 2 == 1) {
            temp *= numm;
            temp = Module(temp);
            deg--;
        }
        else {
            numm *= numm;
            numm = Module(numm);
            deg /= 2;
        }
    }
    return temp;
}
int Module(int num) {
    if (num >= 0) {
        return num % kMod;
    }
    return Module(kMod + num);
}
int Module(long long num) {
    if (num >= 0) {
        return num % kMod;
    }
    return Module(kMod + num);
}

int ModulePow(int num) {
    return BinPow(num, EilerFunc(kMod) - 1);
}

std::vector<int> Division(int num) {
    std::vector<int> simple_divisions;
    for (int i = 2; i < sqrt(num) + 1; i++) {
        if (num % i == 0) {
            simple_divisions.push_back(i);
        }
        while (num % i == 0) {
            num /= i;
        }
    }
    if (num > 1) {
        simple_divisions.push_back(num);
    }
    return simple_divisions;
}

int EilerFunc(int num) {
    std::vector<int> simple_divisions = Division(num);
    double result = num;
    for (int item : simple_divisions) {
        result *= (kOne - kOne / item);
    }
    return result;
}

int Delenie(long long first, long long second) {
    return Module(first * ModulePow(second));
}

int main() {
    int aaaa;
    int bbbb;
    int vvvv;
    int gggg;
    std::cin >> aaaa >> bbbb >> vvvv >> gggg;
  aaaa = Module(aaaa);
  bbbb = Module(bbbb);
  vvvv = Module(vvvv);
  gggg = Module(gggg);

    long long res1 = aaaa * gggg;
    res1 = Module(res1);
    long long res2 = bbbb * vvvv;
    res2 = Module(res2);
    long long res3 = bbbb * gggg;
    res3 = Module(res3);
    long long res4 = res1 + res2;
    res4 = Module(res4);
    int answer = Delenie(res4, res3);
    std::cout << answer;
}