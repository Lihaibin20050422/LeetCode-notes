#include <iostream>
#include <vector>
using namespace std;

int countPrimes(int n) {
    if (n <= 2) {
        return 0;
    }
    vector<bool> isPrime(n, true);
    isPrime[0] = false;
    isPrime[1] = false;
    for (int i = 2; (long long)i * i < n; i++) {
        if (isPrime[i]) {   // 补上这个关键判断，否则会冗余筛
            for (int j = i * i; j < n; j += i) {
                isPrime[j] = false;
            }
        }
    }
    int cnt = 0;
    for (int i = 0; i < n; i++) {
        if (isPrime[i] == true) {
            cnt++;
        }
    }
    return cnt;
}

static void Check(int n, int expect, const char *desc) {
    int got = countPrimes(n);
    cout << desc << "  n=" << n << "  expect=" << expect << "  got=" << got
         << (got == expect ? "  PASS" : "  FAIL") << endl;
}

int main() {
    Check(0, 0, "n=0");
    Check(1, 0, "n=1");
    Check(2, 0, "n=2（2 本身不算）");
    Check(3, 1, "n=3（只有 2）");
    Check(10, 4, "n=10（2,3,5,7）");
    Check(20, 8, "n=20");
    Check(100, 25, "n=100");
    Check(1000, 168, "n=1000");
    Check(10000, 1229, "n=10000");
    return 0;
}
