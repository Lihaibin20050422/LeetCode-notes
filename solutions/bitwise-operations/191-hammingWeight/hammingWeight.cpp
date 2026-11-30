#include <iostream>
using namespace std;

int hammingWeight(int n) {
    int cnt = 0;
    while(n != 0){
        n = n & (n - 1);
        cnt++;
    }
    return cnt;
}

int main()
{
    // 测试样例
    cout << hammingWeight(11) << endl;   // 1011，输出3
    cout << hammingWeight(128) << endl;  // 10000000，输出1
    cout << hammingWeight(0) << endl;    // 0，输出0
    return 0;
}

