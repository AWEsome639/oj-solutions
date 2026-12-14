#include <bits/stdc++.h>
using namespace std;

int n, q, t;
vector<long long> a;
vector<long long> bi;
unordered_map<long long, long long> up[20];

long long layerOf(long long id) {
    long long s = (long long)sqrt((double)8.0 * id + 1.0);
    while (s * s < 8 * id + 1) ++s;
    while ((s - 1) * (s - 1) >= 8 * id + 1) --s;
    long long l = (s + 1) / 2;
    while (l * (l + 1) / 2 < id) ++l;
    while ((l - 1) * l / 2 >= id) --l;
    return l;
}

long long parent(long long id) {
    long long l = layerOf(id);
    if (l == 1) return id;
    long long j = id - l * (l - 1) / 2;
    long long b = bi[l - 1];
    long long jp = (j <= b) ? j : j - 1;
    return (l - 1) * (l - 2) / 2 + jp;
}

long long getParent(long long id) {
    auto it = up[0].find(id);
    if (it != up[0].end()) return it->second;
    long long p = parent(id);
    up[0][id] = p;
    return p;
}

long long jump(long long id, int k) {
    if (k == 0) return getParent(id);
    auto it = up[k].find(id);
    if (it != up[k].end()) return it->second;
    long long mid = jump(id, k - 1);
    long long res = jump(mid, k - 1);
    up[k][id] = res;
    return res;
}

long long climb(long long id, int steps) {
    for (int k = 0; k < 20; ++k) {
        if (steps & (1 << k)) id = jump(id, k);
    }
    return id;
}

long long lca(long long u, long long v) {
    long long lu = layerOf(u), lv = layerOf(v);
    if (lu > lv) u = climb(u, (int)(lu - lv));
    else if (lv > lu) v = climb(v, (int)(lv - lu));
    if (u == v) return u;
    for (int k = 19; k >= 0; --k) {
        if (jump(u, k) != jump(v, k)) {
            u = jump(u, k);
            v = jump(v, k);
        }
    }
    return getParent(u);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n >> q >> t;
    a.resize(n + 1);
    bi.resize(n + 1);
    for (int i = 1; i <= n; ++i) {
        cin >> a[i];
        bi[i] = a[i] - (long long)i * (i - 1) / 2;
    }
    long long total = (long long)(n + 1) * (n + 2) / 2;
    long long z = 0;
    for (int i = 0; i < q; ++i) {
        long long xu, yu;
        cin >> xu >> yu;
        long long x = ((xu - 1 + t * z) % total + total) % total + 1;
        long long y = ((yu - 1 + t * z) % total + total) % total + 1;
        z = lca(x, y);
        cout << z << "\n";
    }
    return 0;
}
// Time: O(q log n), Memory: O(q log n)
