// P1597 语句解析：只有 a,b,c 三个变量，赋值右值为一位数字或变量；未赋值为 0
// 逐字符扫描，容忍语句中的空白
#include <cstdio>
#include <string>
#include <iostream>

using namespace std;

int main() {
    string s, line;
    while (getline(cin, line)) s += line;
    int n = (int)s.size();

    int val[3] = {0, 0, 0};
    for (int i = 0; i < n; ) {
        char ch = s[i];
        if (ch == 'a' || ch == 'b' || ch == 'c') {
            int lhs = ch - 'a';
            int j = i + 1;
            while (j < n && s[j] != ':') ++j;      // 跳过空白到 ':'
            if (j < n) ++j;                         // 跳过 ':'
            if (j < n && s[j] == '=') ++j;          // 跳过 '='
            while (j < n && s[j] != ';') {          // 在 ';' 之前找右值
                if (s[j] >= '0' && s[j] <= '9') { val[lhs] = s[j] - '0'; ++j; break; }
                if (s[j] == 'a' || s[j] == 'b' || s[j] == 'c') { val[lhs] = val[s[j] - 'a']; ++j; break; }
                ++j;
            }
            i = j;
            while (i < n && s[i] != ';') ++i;
            if (i < n) ++i;
        } else {
            ++i;
        }
    }
    printf("%d %d %d", val[0], val[1], val[2]);
    return 0;
}
