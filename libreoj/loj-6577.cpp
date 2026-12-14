#include <bits/stdc++.h>
using namespace std;

struct Tile { int p, h, id; };

int main() {
    int n;
    scanf("%d", &n);
    vector<Tile> a(n + 1), b(n + 1);
    for (int i = 1; i <= n; ++i) { scanf("%d", &a[i].p); a[i].id = i; }
    for (int i = 1; i <= n; ++i) scanf("%d", &a[i].h);
    for (int i = 1; i <= n; ++i) { scanf("%d", &b[i].p); b[i].id = i; }
    for (int i = 1; i <= n; ++i) scanf("%d", &b[i].h);

    sort(a.begin() + 1, a.end(), [](const Tile &x, const Tile &y) { return x.p < y.p; });
    sort(b.begin() + 1, b.end(), [](const Tile &x, const Tile &y) { return x.p < y.p; });

    multiset<pair<int, int>> sa, sb;
    int ia = 0, ib = 0;
    vector<int> A(n + 1), B(n + 1);

    for (int i = 1; i <= n; ++i) {
        if (sa.empty()) {
            ++ia; sa.insert({a[ia].h, a[ia].id});
            while (ia + 1 <= n && a[ia].p == a[ia + 1].p) {
                ++ia; sa.insert({a[ia].h, a[ia].id});
            }
        }
        if (sb.empty()) {
            ++ib; sb.insert({b[ib].h, b[ib].id});
            while (ib + 1 <= n && b[ib].p == b[ib + 1].p) {
                ++ib; sb.insert({b[ib].h, b[ib].id});
            }
        }
        if (sa.size() < sb.size()) {
            int h = sa.rbegin()->first;
            auto it = sb.lower_bound({h, INT_MIN});
            if (it == sb.begin()) { printf("impossible\n"); return 0; }
            --it;
            A[i] = sa.rbegin()->second;
            B[i] = it->second;
            sa.erase(prev(sa.end()));
            sb.erase(it);
        } else {
            int h = sb.begin()->first;
            auto it = sa.upper_bound({h, INT_MAX});
            if (it == sa.end()) { printf("impossible\n"); return 0; }
            A[i] = it->second;
            B[i] = sb.begin()->second;
            sa.erase(it);
            sb.erase(sb.begin());
        }
    }

    for (int i = 1; i <= n; ++i) printf("%d ", A[i]);
    puts("");
    for (int i = 1; i <= n; ++i) printf("%d ", B[i]);
    puts("");
    return 0;
}
// Time: O(n log n), Memory: O(n)
