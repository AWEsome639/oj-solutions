#include <bits/stdc++.h>
using namespace std;

typedef long double ld;
const int MAXN = 100005;
const ld EPS = 1e-12;

int n, tot;
int q[MAXN], head, tail;
ld dp[MAXN], g[MAXN];

inline ld x(int i) { return (ld)1 / (ld)(n - i); }
inline ld y(int i) { return dp[i] - (ld)i / (ld)(n - i); }
inline ld k(int i) { return (ld)-i; }
inline ld slope(int i, int j) { return (y(j) - y(i)) / (x(j) - x(i)); }

bool check(ld mid) {
    q[head = tail = 1] = 0;
    dp[0] = 0; g[0] = 0;
    for (int i = 1; i <= n; ++i) {
        while (head < tail && slope(q[head], q[head + 1]) - k(i) > -EPS) ++head;
        int j = q[head];
        dp[i] = dp[j] + (ld)(i - j) / (ld)(n - j) - mid;
        g[i] = g[j] + 1;
        while (head < tail && slope(q[tail], i) - slope(q[tail - 1], q[tail]) > -EPS) --tail;
        q[++tail] = i;
    }
    return g[n] >= tot;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n >> tot;
    ld l = 0, r = 2e6, mid;
    for (int it = 0; it < 200; ++it) {
        mid = (l + r) / 2;
        if (check(mid)) l = mid;
        else r = mid;
    }
    check(l);
    cout << fixed << setprecision(9) << dp[n] + (ld)l * tot << '\n';
    return 0;
}
// Time: O(N log precision), Memory: O(N)
