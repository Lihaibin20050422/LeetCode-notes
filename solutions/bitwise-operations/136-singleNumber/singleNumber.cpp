#include <iostream>
#include <vector>
using namespace std;

int singleNumber(vector<int>& nums) {
    int res = 0;
    for(int i = 0; i < (int)nums.size(); i++){
        res ^= nums[i];
    }
    return res;
}

static void Check(vector<int> nums, int expect, const char *desc) {
    int got = singleNumber(nums);
    cout << desc << "  expect=" << expect << "  got=" << got
         << (got == expect ? "  PASS" : "  FAIL") << endl;
}

int main() {
    Check({2,2,1}, 1, "样例1");
    Check({4,1,2,1,2}, 4, "样例2");
    Check({1}, 1, "只有一个数");
    Check({0}, 0, "单个数是 0");
    Check({5,5,0}, 0, "剩下的恰好是 0");
    Check({1,2,3,2,1}, 3, "单数在中间");
    Check({-1,-1,-3}, -3, "含负数（补码下异或同样成立）");
    Check({7,7,7,7,9}, 9, "两对 + 一个");

    /* 大数组：1..n 各两次，只有一个 42 */
    {
        vector<int> big;
        for (int i = 1; i <= 1000; i++) {
            big.push_back(i);
            big.push_back(i);
        }
        big.push_back(42);
        cout << "1..1000 各两次 + 一个 42: "
             << (singleNumber(big) == 42 ? "PASS" : "FAIL") << endl;
    }
    return 0;
}
