#include <iostream>
using namespace std;

bool isPowerOfTwo(int n) {
    return (n > 0) && ((n & (n - 1)) == 0); //这里提交时踩坑了，是关于运算符优先级问题，==的优先级比&高，得加括号
}

int main()
{
    cout << boolalpha;
    cout << isPowerOfTwo(1) << endl;
    cout << isPowerOfTwo(16) << endl;
    cout << isPowerOfTwo(3) << endl;
    cout << isPowerOfTwo(0) << endl;
    cout << isPowerOfTwo(-8) << endl;
    return 0;
}
