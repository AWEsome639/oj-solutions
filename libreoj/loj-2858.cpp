#include <bits/stdc++.h>
using namespace std;

struct Candy {
    long long s, t;
    int id;
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    vector<Candy> c(n), orig(n);
    for (int i = 0; i < n; ++i) {
        cin >> c[i].s >> c[i].t;
        c[i].id = i;
        orig[i] = c[i];
    }

    sort(c.begin(), c.end(), [](const Candy &x, const Candy &y) {
        long long ax = x.t - x.s, ay = y.t - y.s;
        if (ax != ay) return ax < ay;
        return x.t + x.s < y.t + y.s;
    });

    vector<int> chain(n);
    set<pair<long long, int>> lastB;
    int w = 0;
    for (auto &q : c) {
        long long B = q.t + q.s;
        auto it = lastB.upper_bound({B, INT_MAX});
        if (it == lastB.begin()) {
            ++w;
            chain[q.id] = w;
            lastB.insert({B, w});
        } else {
            --it;
            int id = it->second;
            chain[q.id] = id;
            lastB.erase(it);
            lastB.insert({B, id});
        }
    }

    cout << w << '\n';
    for (int i = 0; i < n; ++i) {
        cout << orig[i].s << ' ' << orig[i].t << ' ' << chain[i] << '\n';
    }
    return 0;
}
// Time: O(n log n), Memory: O(n)
