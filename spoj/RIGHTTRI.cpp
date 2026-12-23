#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
struct V { ll x, y; };
static inline V canon(ll x, ll y) {
    if (y < 0 || (y == 0 && x < 0)) { x = -x; y = -y; }
    return V{x, y};
}
static inline ll cross(const V& a, const V& b) {
    return a.x * b.y - a.y * b.x;
}
static inline bool angleLess(const V& a, const V& b) {
    return cross(a, b) > 0;
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    if (!(cin >> n)) return 0;
    vector<ll> x(n), y(n);
    for (int i = 0; i < n; ++i) cin >> x[i] >> y[i];
    long long answer = 0;
    vector<V> dirs; dirs.reserve(n - 1);
    vector<V> keys; keys.reserve(n - 1);
    vector<long long> cnts; cnts.reserve(n - 1);
    for (int i = 0; i < n; ++i) {
        dirs.clear();
        for (int j = 0; j < n; ++j) {
            if (j == i) continue;
            dirs.push_back(canon(x[j] - x[i], y[j] - y[i]));
        }
        sort(dirs.begin(), dirs.end(), angleLess);
        keys.clear(); cnts.clear();
        for (size_t k = 0; k < dirs.size(); ) {
            size_t t = k + 1;
            while (t < dirs.size() && cross(dirs[k], dirs[t]) == 0) ++t;
            keys.push_back(dirs[k]);
            cnts.push_back((long long)(t - k));
            k = t;
        }
        int g = (int)keys.size();
        for (int a = 0; a < g; ++a) {
            V p = canon(-keys[a].y, keys[a].x);
            if (!angleLess(keys[a], p)) continue;
            int lo = 0, hi = g - 1, found = -1;
            while (lo <= hi) {
                int mid = (lo + hi) >> 1;
                if (cross(keys[mid], p) == 0) { found = mid; break; }
                if (angleLess(keys[mid], p)) lo = mid + 1;
                else hi = mid - 1;
            }
            if (found != -1) answer += cnts[a] * cnts[found];
        }
    }
    cout << answer << '\n';
    return 0;
}
