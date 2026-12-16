# LC 15 重做笔记（三数之和）

## 一、原记录

1. 这道题的思路是滑动窗口 + 去重。
2. 对数组的每一个元素进行一次滑动窗口，并且进行三次去重。对当前元素进行去重 --> 对 left 进行去重 --> 对 right 进行去重。
3. 考虑边界问题。

```cpp
class Solution {
public:
    vector<vector<int>> threeSum(vector<int>& nums) {
        int n = nums.size();
        vector<vector<int>> res;
        if(n<3){
            return res;
        }
        sort(nums.begin(),nums.end());
        for(int i = 0;i<n-2;i++){
            if(nums[i]>0){
                break;
            }
            //第一次去重
            if(i>0&&nums[i]==nums[i-1]){//注意边界如果没有i>0的条件，当i=0时num[i-1]未定义
                continue;
            }
            int left = i+1;
            int right = n-1;
            while(left<right){
                int sum = nums[i]+nums[left]+nums[right];
                if(sum==0){
                    res.push_back({nums[i],nums[left],nums[right]});
                    //第二次去重
                    while(left<right&&nums[left+1]==nums[left]){
                        left++;
                    }
                    //第三次去重
                    while(left<right&&nums[right-1]==nums[right]){
                        right--;
                    }
                    left++;
                    right--;
                }else if(sum<0){
                    left++;
                }else{
                    right--;
                }
            }
        }
        return res;
    }
};
```

---

## 二、【补充】先把名字叫对：这是"对撞双指针"，不是滑动窗口

| | 滑动窗口（LC 3 / 209 / 76） | 本题（LC 15） |
|---|---|---|
| 指针方向 | **同向**：右扩、左缩 | **相向**：left 向右、right 向左 |
| 靠什么推进 | 维护一个可增删的**窗口状态**（和、计数…） | 排序后的**单调性**（和太大就换小的） |
| 答案 | 窗口本身 | 找到一对就记录、两边都收 |

**归类：双指针 → 对撞（相向）双指针。** 同类题：167 两数之和 II、11 盛水容器、18 四数之和。

## 三、【补充】为什么能双指针：排序后的单调性

排序后固定 `nums[i]`，`left=i+1`、`right=n-1`：

- `sum < 0` → 需要更大的和 → `left++`
- `sum > 0` → 需要更小的和 → `right--`
- `sum == 0` → 记录；然后 `left++`、`right--` 继续找

每一步至少排除一个数，所以内层是 $O(n)$，总 $O(n^2)$。

## 四、【补充】三处去重（漏一处就重复）

| 位置 | 写法 | 为什么 |
|---|---|---|
| ① 固定的 `i` | `if (i > 0 && nums[i] == nums[i-1]) continue;` | 同一个值当"第一个数"只算一次；没有 `i>0` 会读 `nums[-1]` |
| ② `left` | `while (left < right && nums[left] == nums[left+1]) left++;` | 跳过后面相同的值，避免同一组答案再出现 |
| ③ `right` | `while (left < right && nums[right] == nums[right-1]) right--;` | 同上 |

- **去重本质：同一个位置上，相同的值只处理一次。**
- **`left < right` 不能省**：没有它会在只剩两个相同元素时越界/死循环。
- **找到解之后还要 `left++`、`right--`**：去重循环停在"最后一个相同的值"上，还要再跨一步离开这一对。
- ②③ 的 while 只放在 `sum == 0` 分支里，别提到循环顶部。

## 五、【补充】边界与易错

- `n < 3` 早返回。
- 外层 `i < n - 2`（要给 left、right 留位置）。
- `nums[i] > 0` 提前 `break`：最小的数都 > 0，三正数不可能和为 0。
- `sum` 用 `int` 在本约束下安全（$|nums[i]|\le 10^5$，最大 $3\times10^5$）；范围更大时要 `long long`。
- 排序后才能去重 + 双指针；不排序无解。

## 六、【补充】和 167 / 18 的关系

| 题 | 结构 |
|---|---|
| 1. 两数之和 | 哈希 |
| 167. 两数之和 II | 排序后双指针 |
| **15. 三数之和** | **固定 1 个 + 两数之和 + 三处去重** |
| 18. 四数之和 | 固定 2 个 + 两数之和（去重更多一层） |

**多一层"固定"，就多一层循环，复杂度多一个 n。**

## 七、【补充】复杂度

- 时间：排序 $O(n\log n)$ + 外层 $n$ × 内层双指针 $O(n)$ = **$O(n^2)$**
- 空间：额外 $O(1)$（返回结果不计；排序栈 $O(\log n)$）

> 仓库 `solutions/two-pointers/15-threeSum/threeSum.cpp` 的 12 组用例（含重复、全零、乱序、长样例）全部 PASS。

---

## 八、一句话

> 三数之和 = **排序 + 固定 i + 对撞双指针 + 三处去重**。
> 排序是为了"能夹逼"和"能去重"；去重是为了"每组答案只出现一次"。
