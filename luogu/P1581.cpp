// P1581 A+B Problem（升级版）：按质数进制相加
// 个位 2 进制、十位 3、百位 5、千位 7、万位 11……（第 i 位用第 i 个质数作底）
#include <cstdio>
#include <cstring>
#include <vector>
#include <algorithm>
using namespace std;
static int primes[14] = {2,3,5,7,11,13,17,19,23,29,31,37,41,43};
int main() {
    char s[512];
    if (scanf("%s", s) != 1) return 0;
    vector<int> x, y;
    vector<int> *cur = &x;
    int val = 0; bool has = false;
    for (char *p = s; ; ++p) {
        if (*p == ',' || *p == '+' || *p == '\0') {
            if (has) cur->push_back(val);
            val = 0; has = false;
            if (*p == '+') cur = &y;
            if (*p == '\0') break;
        } else { val = val * 10 + (*p - '0'); has = true; }
    }
    reverse(x.begin(), x.end());
    reverse(y.begin(), y.end());
    int n = (int)max(x.size(), y.size());
    vector<int> r; int carry = 0;
    for (int i = 0; i < n; ++i) {
        int v = (i < (int)x.size() ? x[i] : 0) + (i < (int)y.size() ? y[i] : 0) + carry;
        int b = primes[i];
        r.push_back(v % b); carry = v / b;
    }
    int k = n;
    while (carry > 0 && k < 14) { int b = primes[k]; r.push_back(carry % b); carry /= b; ++k; }
    while (r.size() > 1 && r.back() == 0) r.pop_back();
    for (int i = (int)r.size() - 1; i >= 0; --i) {
        printf("%d", r[i]);
        if (i) printf(",");
    }
    printf("\n");
    return 0;
}
