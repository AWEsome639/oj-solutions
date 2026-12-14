#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    scanf("%d", &n);
    vector<int> par(n, 0), depth(n, 0), rootChild(n, 0), a(n, 0);
    for (int i = 1; i < n; i++) {
        scanf("%d", &par[i]);
        depth[i] = depth[par[i]] + 1;
        rootChild[i] = (par[i] == 0 ? i : rootChild[par[i]]);
    }
    for (int i = 0; i < n; i++) scanf("%d", &a[i]);
    unordered_map<long long, int> cnt;
    cnt.reserve(n * 2);
    for (int i = 0; i < n; i++) {
        if (a[i]) cnt[(long long)rootChild[i] * (n + 1) + depth[i]]++;
    }
    for (int i = 0; i < n; i++) {
        int ans = -1;
        if (a[i]) {
            if (cnt[(long long)rootChild[i] * (n + 1) + depth[i]] == 1) ans = depth[i];
        }
        printf("%d%c", ans, i == n - 1 ? '\n' : ' ');
    }
    return 0;
}
// Time: O(n log n), Memory: O(n)
