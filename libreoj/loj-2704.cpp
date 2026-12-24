#include <bits/stdc++.h>
using namespace std;
static const int M1 = 1000000007;
static const int M2 = 1000000009;
static const int BASE = 911382323;
int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;
    static char buf[1000005];
    scanf("%s", buf);
    string s(buf, buf + n);
    vector<int> p1(n + 1, 0), p2(n + 1, 0), q1(n + 1, 1), q2(n + 1, 1);
    for (int i = 0; i < n; i++) {
        int v = s[i] - 'a' + 1;
        p1[i + 1] = ((long long)p1[i] * BASE + v) % M1;
        p2[i + 1] = ((long long)p2[i] * BASE + v) % M2;
        q1[i + 1] = (long long)q1[i] * BASE % M1;
        q2[i + 1] = (long long)q2[i] * BASE % M2;
    }
    auto same = [&](int l1, int l2, int len) -> bool {
        int a1 = (int)((p1[l1 + len] - (long long)p1[l1] * q1[len]) % M1);
        if (a1 < 0) a1 += M1;
        int b1 = (int)((p1[l2 + len] - (long long)p1[l2] * q1[len]) % M1);
        if (b1 < 0) b1 += M1;
        if (a1 != b1) return false;
        int a2 = (int)((p2[l1 + len] - (long long)p2[l1] * q2[len]) % M2);
        if (a2 < 0) a2 += M2;
        int b2 = (int)((p2[l2 + len] - (long long)p2[l2] * q2[len]) % M2);
        if (b2 < 0) b2 += M2;
        return a2 == b2;
    };
    vector<int> pi(n, 0);
    for (int i = 1; i < n; i++) {
        int j = pi[i - 1];
        while (j > 0 && s[i] != s[j]) j = pi[j - 1];
        if (s[i] == s[j]) j++;
        pi[i] = j;
    }
    vector<int> best(n + 1, 0);
    for (int i = n / 2 - 1; i >= 0; i--) {
        int b = best[i + 1] + 2;
        while (b > 0) {
            int len = b;
            if (i + len - 1 >= n - i - len ||
                !same(i, n - i - len, len))
                b--;
            else break;
        }
        best[i] = b;
    }
    int ans = best[0];
    for (int i = pi[n - 1]; i > 0; i = pi[i - 1]) {
        if (i * 2 <= n) ans = max(ans, i + best[i]);
    }
    printf("%d\n", ans);
    return 0;
}
