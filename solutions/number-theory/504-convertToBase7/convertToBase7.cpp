#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
using namespace std;

string convertToBase7(int num) {
    if (num == 0) {
        return "0";
    }
    bool symbol = (num < 0);
    if (num < 0) {
        num = -num;
    }
    vector<char> res;
    while (num > 0) {
        res.push_back(char('0' + num % 7));
        num = num / 7;
    }
    if (symbol) {
        res.push_back('-');
    }
    reverse(res.begin(), res.end());
    return string(res.begin(), res.end());
}

static void Check(int num, string expect, const char *desc) {
    string got = convertToBase7(num);
    cout << desc << "  num=" << num << "  expect=\"" << expect
         << "\"  got=\"" << got << "\"  " << (got == expect ? "PASS" : "FAIL") << endl;
}

int main() {
    Check(0, "0", "零");
    Check(1, "1", "一位");
    Check(7, "10", "正好进位");
    Check(8, "11", "进位后余 1");
    Check(49, "100", "两位进位");
    Check(100, "202", "样例");
    Check(-7, "-10", "负数");
    Check(-1, "-1", "负一位");
    Check(6, "6", "最大一位");
    return 0;
}
