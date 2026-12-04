# 50. Pow(x, n)

## 题目

实现 `pow(x, n)`，计算 $x$ 的 `n` 次幂（`n` 为整数，可正可负）。

示例：`x = 2.0, n = 10` → `1024`；`x = 2.0, n = -2` → `0.25`

## 思路：快速幂（二进制分解）

**把指数 `n` 看成二进制，逐位处理。**

```
x^13 = x^(1101₂) = x^8 · x^4 · x^1
```

所以只需要：

1. 维护 `x` 的平方（`x → x² → x⁴ → x⁸ ...`）
2. 检查 `n` 的**最低位**：为 1 就把当前 `x` 乘进结果
3. `n` 右移一位，继续

**指数每次减半，所以是 $O(\log n)$。**

## 代码

```cpp
double myPow(double x, int n) {
    long long exp = n;              // 关键：long long，防 -n 溢出
    if (exp < 0) {
        x = 1.0 / x;
        exp = -exp;
    }
    double res = 1.0;
    while (exp > 0) {
        if (exp & 1) res *= x;      // 这一位是 1，乘进来
        x = x * x;                  // 底数平方
        exp >>= 1;                  // 指数右移
    }
    return res;
}
```

## 复杂度

- 时间 $O(\log n)$
- 空间 $O(1)$

对比暴力：$O(n)$（`n` 最大 $2^{31}$ 时完全不可能）。

## 要点

### 1. `long long exp` 是必须的

`n = INT_MIN = -2147483648` 时：

- `int` 下 `-n` **溢出**（2147483648 超出 int 范围）
- 溢出后符号错乱，结果全错

**用 `long long` 接住，问题消失。** 这是 LC 50 最经典的坑。

### 2. 负指数：先取倒数，再按正指数算

```cpp
if (exp < 0) { x = 1.0 / x; exp = -exp; }
```

### 3. 精度：快速幂的误差很小

LC 判定标准：**相对/绝对误差 ≤ 1e-5**。

快速幂只做乘法，误差约为 $O(\log n \times \epsilon)$ ≈ **1e-15**，远低于要求。

> **如果你在本地觉得“精度不够”，多半是比较方式的问题**：
> `cout` 默认只显示 6 位有效数字；`==` 精确比较会把 `1e-16` 的误差当成不等。

### 4. 递归写法（同样 O(log n)）

```cpp
double myPow(double x, long long n){
    if (n == 0) return 1;
    if (n < 0)  return 1.0 / myPow(x, -n);
    double half = myPow(x, n / 2);
    return (n % 2 == 0) ? half * half : half * half * x;
}
```

**"算一半，再平方"——分治版快速幂。**

### 5. 蓝桥版：整数快速幂取模

```c
long long qpow(long long a, long long b, long long mod){
    long long r = 1;
    while (b) { if (b & 1) r = r * a % mod; a = a * a % mod; b >>= 1; }
    return r;
}
```

**同一骨架，加 `% mod` 即可。** 蓝桥填空高频。

## 相关题目

- 372. 超级次方（指数是数组形式）
- 3070 / 面试题 08.05：快速幂的变体
- 509. 斐波那契（矩阵快速幂的入门）
- 蓝桥：整数快速幂取模、矩阵快速幂
