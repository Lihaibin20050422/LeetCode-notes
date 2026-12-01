#include <iostream>
#include <vector>
using namespace std;

int missingNumber(vector<int>& nums) {
    int res = 0;
    for(int i = 0; i <= (int)nums.size(); i++){   // 异或 0..n
        res ^= i;
    }
    for(int i = 0; i < (int)nums.size(); i++){    // 再异或数组里的所有数
        res ^= nums[i];
    }
    return res;
}

static void Check(vector<int> nums, int expect, const char *desc) {
    int got = missingNumber(nums);
    cout << desc << "  expect=" << expect << "  got=" << got
         << (got == expect ? "  PASS" : "  FAIL") << endl;
}

int main()
{
    Check({3,0,1}, 2, "样例1");
    Check({0,1}, 2, "样例2");
    Check({9,6,4,2,3,5,7,0,1}, 8, "样例3");
    Check({0}, 1, "缺最后一个数");
    Check({1}, 0, "缺 0");
    Check({}, 0, "空数组（缺 0）");
    return 0;
}
