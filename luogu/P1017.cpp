// P1017 [NOIP 2000 提高组] 进制转换
// 十进制 -> 负进制（-20 <= R <= -2，|n| <= 37336）
#include <cstdio>
#include <string>
#include <algorithm>

int main() {
    int n, R;
    if (scanf("%d %d", &n, &R) != 2) return 0;

    const int orig = n;
    std::string s;

    while (n != 0) {
        int r = n % R;      // C++ 取余可能为负
        n /= R;
        if (r < 0) {        // 调到 [0, |R|)
            r -= R;
            n += 1;
        }
        s.push_back(r < 10 ? static_cast<char>('0' + r)
                           : static_cast<char>('A' + r - 10));
    }
    if (s.empty()) s = "0";
    std::reverse(s.begin(), s.end());

    printf("%d=%s(base%d)\n", orig, s.c_str(), R);
    return 0;
}
