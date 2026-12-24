#include <bits/stdc++.h>
using namespace std;
typedef __int128 i128;
void print128(i128 x) {
    if (x == 0) { puts("0"); return; }
    if (x < 0) { putchar('-'); x = -x; }
    char s[64]; int p = 0;
    while (x > 0) { s[p++] = char('0' + (int)(x % 10)); x /= 10; }
    while (p) putchar(s[--p]);
    putchar('\n');
}
int main() {
    long long N; int M;
    if (scanf("%lld %d", &N, &M) != 2) return 0;
    vector<string> s(M);
    vector<long long> c(M);
    i128 totalF = 0;
    for (int i = 0; i < M; i++) {
        char buf[200005];
        scanf("%s %lld", buf, &c[i]);
        s[i] = buf;
        i128 cntf = 0;
        for (char ch : s[i]) if (ch == 'F') cntf++;
        totalF += cntf * (i128)c[i];
    }
    if (totalF < (i128)N) { puts("-1"); return 0; }
    i128 a = 0, b = 0, ans = 0;
    for (int i = M - 1; i >= 0; i--) {
        i128 len = (i128)s[i].size();
        i128 cntf = 0;
        for (char ch : s[i]) if (ch == 'F') cntf++;
        i128 ci = (i128)c[i];
        if (2 * cntf - len <= 0) {
            i128 cnt = 0;
            for (int j = (int)s[i].size() - 1; j >= 0; j--) {
                if (s[i][j] != 'F') continue;
                cnt++;
                i128 val = (b + len - j + len * (ci - 1)) - (2 * a + 2 * cnt + 2 * (ci - 1) * cntf);
                if (val > ans) ans = val;
            }
        } else {
            i128 cnt = 0;
            for (int j = (int)s[i].size() - 1; j >= 0; j--) {
                if (s[i][j] != 'F') continue;
                cnt++;
                i128 val = (b + len - j) - (2 * a + 2 * cnt);
                if (val > ans) ans = val;
            }
        }
        a += cntf * ci;
        b += len * ci;
    }
    print128(ans);
    return 0;
}
