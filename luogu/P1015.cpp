// P1015 [NOIP 1999 普及组] 回文数
// N 进制（2<=N<=10 或 16）大数，长度 <=100，问 30 步内能否变回文数
#include <cstdio>
#include <cstring>
#include <string>
#include <vector>
#include <algorithm>

static int BASE;

static inline int toVal(char c) {
    if (c >= '0' && c <= '9') return c - '0';
    return c - 'A' + 10;
}

static inline char toCh(int v) {
    if (v < 10) return static_cast<char>('0' + v);
    return static_cast<char>('A' + v - 10);
}

// a + reverse(a)，均为 BASE 进制字符串，无前导零
static std::string addRev(const std::string &a) {
    int n = static_cast<int>(a.size());
    std::vector<int> res;
    res.reserve(n + 2);
    int carry = 0;
    for (int i = 0; i < n; ++i) {
        int s = toVal(a[i]) + toVal(a[n - 1 - i]) + carry;
        res.push_back(s % BASE);
        carry = s / BASE;
    }
    while (carry) {
        res.push_back(carry % BASE);
        carry /= BASE;
    }
    std::string out;
    out.reserve(res.size());
    for (std::vector<int>::reverse_iterator it = res.rbegin(); it != res.rend(); ++it)
        out.push_back(toCh(*it));
    return out;
}

static bool isPal(const std::string &s) {
    int i = 0, j = static_cast<int>(s.size()) - 1;
    while (i < j) {
        if (s[i] != s[j]) return false;
        ++i;
        --j;
    }
    return true;
}

int main() {
    char buf[256];
    if (scanf("%d", &BASE) != 1) return 0;
    if (scanf("%255s", buf) != 1) return 0;

    std::string cur(buf);
    for (int step = 0; step <= 30; ++step) {
        if (isPal(cur)) {
            printf("STEP=%d\n", step);
            return 0;
        }
        if (step == 30) break;
        cur = addRev(cur);
    }
    printf("Impossible!\n");
    return 0;
}
