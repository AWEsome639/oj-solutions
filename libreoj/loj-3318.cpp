#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;
    vector<int> d(n + 1);
    for (int i = 1; i <= n; ++i) scanf("%d", &d[i]);

    set<int> avail;
    for (int i = 1; i <= n; ++i) avail.insert(i);

    vector<int> p(n + 1);
    for (int i = n; i >= 1; --i) {
        /* place the largest unused value not exceeding d[i] */
        set<int>::iterator it = avail.upper_bound(d[i]);
        if (it == avail.begin()) { printf("-1\n"); return 0; }
        --it;
        p[i] = *it;
        avail.erase(it);
    }

    /* count inversions of p */
    vector<int> bit(n + 2, 0);
    long long inv = 0;
    for (int i = 1; i <= n; ++i) {
        int s = 0;
        for (int x = p[i]; x > 0; x -= x & -x) s += bit[x];
        inv += (long long)(i - 1) - s;
        for (int x = p[i]; x <= n; x += x & -x) ++bit[x];
    }

    printf("%lld\n", inv);
    return 0;
}
