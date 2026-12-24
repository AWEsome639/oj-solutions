#include <bits/stdc++.h>
using namespace std;
static const int MAXN = 55;
int n, k;
int a[MAXN], b[MAXN], c[MAXN];
vector<pair<int,int>> ans;
void norm() {
    int mx = 0;
    for (int i = 1; i <= n; i++) mx = max(mx, a[i]);
    mx = mx / k * k;
    for (int i = 1; i <= n; i++) {
        while (a[i] < mx) {
            a[i] += k;
            ans.push_back({1, i});
        }
    }
    int mn = 1e9;
    for (int i = 1; i <= n; i++) mn = min(mn, a[i]);
    for (int i = 1; i <= n; i++) a[i] -= mn;
}
int main() {
    if (scanf("%d %d", &n, &k) != 2) return 0;
    for (int i = 1; i <= n; i++) scanf("%d", &a[i]);
    bool found = false;
    for (int d = 0; d < k; d++) {
        for (int i = 1; i <= n; i++) c[i] = a[i] % k;
        for (int i = 1; i <= n - k + 1; i++) {
            b[i] = (d + k - c[i]) % k;
            for (int j = i; j <= i + k - 1; j++) c[j] = (c[j] + b[i]) % k;
        }
        bool ok = true;
        for (int i = 1; i <= n; i++) if (c[i] != d) { ok = false; break; }
        if (ok) { found = true; break; }
    }
    if (!found) { puts("-1"); return 0; }
    norm();
    for (int i = 1; i <= n - k + 1; i++) {
        for (int j = 1; j <= b[i]; j++) ans.push_back({2, i});
        int mx = 0;
        for (int j = i; j <= i + k - 1; j++) mx = max(mx, a[j]);
        mx += b[i];
        for (int j = 1; j <= n; j++) {
            if (j < i || i + k <= j) {
                while (a[j] < mx) {
                    a[j] += k;
                    ans.push_back({1, j});
                }
                a[j] -= b[i];
            }
        }
        norm();
    }
    printf("%zu\n", ans.size());
    for (auto &p : ans) printf("%d %d\n", p.first, p.second);
    return 0;
}
