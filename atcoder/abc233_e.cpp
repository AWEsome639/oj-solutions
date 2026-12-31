#include <cstdio>
#include <cstring>
#include <vector>

int main() {
    static char s[500005];
    if (scanf("%500000s", s) != 1) return 0;
    int n = (int)strlen(s);
    std::vector<long long> pref(n + 1, 0);
    for (int i = 0; i < n; ++i) pref[i + 1] = pref[i] + (s[i] - '0');
    std::vector<int> out;
    long long carry = 0;
    for (int p = 0; p < n; ++p) {
        long long total = pref[n - p] + carry;
        out.push_back((int)(total % 10));
        carry = total / 10;
    }
    while (carry > 0) {
        out.push_back((int)(carry % 10));
        carry /= 10;
    }
    int top = (int)out.size() - 1;
    while (top > 0 && out[top] == 0) --top;
    for (int i = top; i >= 0; --i) putchar('0' + out[i]);
    putchar('\n');
    return 0;
}
