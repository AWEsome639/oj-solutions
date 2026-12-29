#include <bits/stdc++.h>
using namespace std;

int n, m, K;
vector<long long> a;
vector<string> out;

// build a subtask with given indices (1-based), mm dishes; total mass = mm*K
void build(const vector<int>& idx, int mm) {
    multiset<pair<long long, int>> s; // (mass, id), ascending
    for (int i : idx) s.insert({a[i], i});
    int nn = (int)idx.size();
    // reduce to mm = nn - 1 by taking pure dishes from a material >= K
    while (mm > nn - 1) {
        auto it = prev(s.end());
        long long x = it->first;
        int id = it->second;
        s.erase(it);
        out.push_back(to_string(id) + " " + to_string(K));
        x -= K;
        if (x > 0) s.insert({x, id});
        mm--;
    }
    while (mm--) {
        if (s.size() == 1) {
            auto it = s.begin();
            out.push_back(to_string(it->second) + " " + to_string(K));
            s.erase(it);
            continue;
        }
        auto it = prev(s.end());
        long long x = it->first;
        int id = it->second;
        if (x == K) {
            s.erase(it);
            out.push_back(to_string(id) + " " + to_string(K));
            continue;
        }
        auto jt = s.begin();
        long long y = jt->first;
        int id2 = jt->second;
        s.erase(jt);
        s.erase(it);
        if (x > K) {
            // largest leaves K-y, smallest contributes y
            out.push_back(to_string(id) + " " + to_string(K - y) + " " +
                          to_string(id2) + " " + to_string(y));
            x -= K - y;
            if (x > 0) s.insert({x, id});
        } else {
            // largest fully used, smallest contributes K-x
            out.push_back(to_string(id) + " " + to_string(x) + " " +
                          to_string(id2) + " " + to_string(K - x));
            y -= K - x;
            if (y > 0) s.insert({y, id2});
        }
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
#ifdef ONLINE_JUDGE
    freopen("dish.in", "r", stdin);
    freopen("dish.out", "w", stdout);
#endif
    int T;
    cin >> T;
    while (T--) {
        cin >> n >> m >> K;
        a.assign(n + 1, 0);
        for (int i = 1; i <= n; i++) cin >> a[i];
        out.clear();

        if (m >= n - 1) {
            vector<int> idx;
            for (int i = 1; i <= n; i++) idx.push_back(i);
            build(idx, m);
            for (const string& s : out) cout << s << "\n";
            continue;
        }

        // m == n - 2: find subset S with sum(d_i - K) = -K
        const long long OFF = 2500005;
        const int SZ = 5100005;
        vector<bitset<SZ>> f(n + 1);
        f[0][OFF] = 1;
        for (int i = 1; i <= n; i++) {
            long long w = a[i] - K;
            f[i] = f[i - 1];
            if (w >= 0) f[i] |= f[i - 1] << w;
            else f[i] |= f[i - 1] >> (-w);
        }
        if (!f[n][OFF - K]) {
            cout << -1 << "\n";
            continue;
        }
        long long now = OFF - K;
        vector<bool> inS(n + 1, false);
        for (int i = n; i >= 1; i--) {
            long long w = a[i] - K;
            long long prev = now - w;
            if (prev >= 0 && prev < SZ && f[i - 1][prev]) {
                inS[i] = true;
                now = prev;
            }
        }
        vector<int> S, C;
        for (int i = 1; i <= n; i++) {
            if (inS[i]) S.push_back(i);
            else C.push_back(i);
        }
        build(S, (int)S.size() - 1);
        build(C, (int)C.size() - 1);
        for (const string& s : out) cout << s << "\n";
    }
    return 0;
}
