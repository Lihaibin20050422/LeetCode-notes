#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int gcd(int a, int b) {
    while (b != 0) {
        int r = a % b;
        a = b;
        b = r;
    }
    return a;
}

int findGCD(vector<int>& nums) {
    int Max = *max_element(nums.begin(), nums.end());
    int Min = *min_element(nums.begin(), nums.end());
    return gcd(Max, Min);
}

static void Check(vector<int> nums, int expect, const char *desc) {
    int got = findGCD(nums);
    cout << desc << "  expect=" << expect << "  got=" << got
         << (got == expect ? "  PASS" : "  FAIL") << endl;
}

int main() {
    Check({2,5,6,9,10}, 2, "样例1");
    Check({7,5,6,8,3}, 1, "样例2（最大最小互质）");
    Check({3,3}, 3, "只有一个数（min=max）");
    Check({1,1}, 1, "全是 1");
    Check({6,10}, 2, "两个数");
    Check({9,18,27}, 9, "最小是最大值的因子");
    Check({100,1}, 1, "含 1");
    Check({12,8,4}, 4, "中间数不影响");
    return 0;
}
