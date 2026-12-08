// P1572 计算分数：逐项累加并用 gcd 约分
#include <cstdio>
#include <cstdlib>
#include <cstring>
typedef long long ll;
static ll gcd_(ll a, ll b) { while (b) { ll t = a % b; a = b; b = t; } return a < 0 ? -a : a; }
int main() {
    static char s[205];
    if (scanf("%s", s) != 1) return 0;
    int i = 0, n = (int)strlen(s);
    ll num = 0, den = 1;          // 累加结果
    while (i < n) {
        int sgn = 1;
        if (s[i] == '+') { sgn = 1; ++i; }
        else if (s[i] == '-') { sgn = -1; ++i; }
        ll a = 0, b = 0;
        while (i < n && s[i] >= '0' && s[i] <= '9') { a = a * 10 + (s[i] - '0'); ++i; }
        if (i < n && s[i] == '/') ++i;
        while (i < n && s[i] >= '0' && s[i] <= '9') { b = b * 10 + (s[i] - '0'); ++i; }
        if (b == 0) b = 1;
        num = num * b + sgn * a * den;
        den = den * b;
        ll g = gcd_(num, den);
        if (g > 1) { num /= g; den /= g; }
        if (num == 0) den = 1;
    }
    if (den == 1) printf("%lld\n", num);
    else printf("%lld/%lld\n", num, den);
    return 0;
}
