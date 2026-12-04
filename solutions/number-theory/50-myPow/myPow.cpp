#include <iostream>
#include <cmath>
#include <algorithm>
using namespace std;

double myPow(double x, int n) {
    long long exp = n;              // 用 long long，防 -n 溢出（n = INT_MIN 时）
    if (exp < 0) {
        x = 1.0 / x;
        exp = -exp;
    }
    double res = 1.0;
    while (exp > 0) {
        if (exp & 1) {
            res *= x;               // 这一位是 1，乘进来
        }
        x = x * x;                  // 底数平方
        exp >>= 1;                  // 指数右移一位
    }
    return res;
}

/* 力扣的判定标准：相对/绝对误差 ≤ 1e-5 */
static void Check(double x, int n, double expect, const char *desc) {
    double got = myPow(x, n);
    double err = fabs(got - expect) / max(1.0, fabs(expect));
    cout << desc << "  x=" << x << " n=" << n
         << "  expect=" << expect << "  got=" << got
         << "  rel_err=" << err
         << (err <= 1e-5 ? "  PASS" : "  FAIL") << endl;
}

int main() {
    Check(2.0, 10, 1024.0, "样例1");
    Check(2.1, 3, 9.261, "样例2");
    Check(2.0, -2, 0.25, "样例3");
    Check(1.0, 2147483647, 1.0, "底数 1（大指数）");
    Check(-1.0, 2147483647, -1.0, "底数 -1（奇次）");
    Check(0.5, -2, 4.0, "0.5 的负次幂");
    Check(-2.0, 3, -8.0, "负底数奇次");
    Check(-2.0, 4, 16.0, "负底数偶次");
    Check(2.5, 4, 39.0625, "小数底数");
    Check(0.00001, 2147483647, 0.0, "极小底数 → 下溢为 0");
    Check(2.0, -2147483648, 0.0, "INT_MIN 指数（最坑）");
    return 0;
}
