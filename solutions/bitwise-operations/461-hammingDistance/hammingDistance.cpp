#include <iostream>
using namespace std;

int hammingDistance(int x, int y) {
    int z = x ^ y;
    int cnt = 0;
    while (z != 0) {
        z = z & (z - 1);
        cnt++;
    }
    return cnt;
}

int main()
{
    cout << hammingDistance(1, 4) << endl;
    cout << hammingDistance(3, 1) << endl;
    return 0;
}
