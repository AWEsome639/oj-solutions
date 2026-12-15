#include <bits/stdc++.h>
using namespace std;

int n, m;
vector<long long> cap, wts;

bool check(int x) {
    vector<long long> c = cap;
    int idx = x - 1;
    while (idx >= 0) {
        long long w = wts[idx];
        long long cnt = 0;
        while (idx >= 0 && wts[idx] == w) { cnt++; idx--; }
        long long need = cnt;
        for (int i = 0; i < n && need > 0; ++i) {
            long long take = c[i] / w;
            if (take > need) take = need;
            c[i] -= take * w;
            need -= take;
        }
        if (need > 0) return false;
    }
    return true;
}

int main() {
    if (scanf("%d %d", &n, &m) != 2) return 0;
    cap.resize(n);
    for (int i = 0; i < n; ++i) scanf("%lld", &cap[i]);
    wts.resize(m);
    for (int i = 0; i < m; ++i) scanf("%lld", &wts[i]);
    sort(wts.begin(), wts.end());
    int lo = 0, hi = m;
    while (lo < hi) {
        int mid = (lo + hi + 1) >> 1;
        if (check(mid)) lo = mid;
        else hi = mid - 1;
    }
    printf("%d\n", lo);
    return 0;
}
