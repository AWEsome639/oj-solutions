// P1689 方程求解：X±Y=Z，其中一个是 ?，求它
// 值域 0 ≤ X,Y,Z < 1e9，但 ? 的答案可能为负（样例 2 = -1）⇒ 用 long long
// 鲁棒性：读完整 stdin、跳过所有空白（含 \r）、缓冲 4e6
#include <cstdio>
#include <cctype>
static char buf[4000005], s[4000005];
static long long val(const char *p, int len, bool &isQ) {
    if (len == 1 && p[0] == '?') { isQ = true; return 0; }
    isQ = false;
    long long v = 0;
    for (int i = 0; i < len; ++i) v = v * 10 + (p[i] - '0');
    return v;
}
int main() {
    size_t got = fread(buf, 1, sizeof(buf) - 1, stdin);
    buf[got] = 0;
    int n = 0;
    for (size_t i = 0; i < got; ++i)
        if (!isspace((unsigned char)buf[i])) s[n++] = buf[i];
    s[n] = 0;
    int op = -1, eq = -1;
    for (int i = 0; i < n; ++i) {
        if (op < 0 && (s[i] == '+' || s[i] == '-')) op = i;
        if (s[i] == '=') { eq = i; break; }
    }
    if (op < 0 || eq < 0) return 0;
    char sign = s[op];
    bool qx, qy, qz;
    long long X = val(s, op, qx);
    long long Y = val(s + op + 1, eq - op - 1, qy);
    long long Z = val(s + eq + 1, n - eq - 1, qz);
    long long ans;
    if (qx)      ans = (sign == '+') ? Z - Y : Z + Y;
    else if (qy) ans = (sign == '+') ? Z - X : X - Z;
    else         ans = (sign == '+') ? X + Y : X - Y;
    printf("%lld\n", ans);
    return 0;
}
