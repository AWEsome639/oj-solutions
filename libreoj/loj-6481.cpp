#include <bits/stdc++.h>
using namespace std;

int n;
vector<int> r1, c1, r2, c2;
vector<int> matchTL;

void fail() {
    cout << "syntax error\n";
    exit(0);
}

struct Ev1 {
    long long c;
    int type;
    int r;
    int idx;
};

struct Ev2 {
    long long c;
    int type;
    int idx;
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n;
    r1.resize(n); c1.resize(n); r2.resize(n); c2.resize(n);
    for (int i = 0; i < n; ++i) cin >> r1[i] >> c1[i];
    for (int j = 0; j < n; ++j) cin >> r2[j] >> c2[j];

    vector<Ev1> e1;
    for (int i = 0; i < n; ++i) e1.push_back({c1[i], 0, r1[i], i});
    for (int j = 0; j < n; ++j) e1.push_back({c2[j], 1, r2[j], j});
    sort(e1.begin(), e1.end(), [](const Ev1& a, const Ev1& b) {
        if (a.c != b.c) return a.c < b.c;
        return a.type < b.type;
    });

    set<pair<int, int>> act;
    matchTL.assign(n, -1);
    vector<int> matchBR(n, -1);

    for (const Ev1& e : e1) {
        if (e.type == 0) {
            auto it = act.lower_bound({e.r, -1});
            if (it != act.end() && it->first == e.r) fail();
            act.insert({e.r, e.idx});
        } else {
            int j = e.idx;
            auto it = act.upper_bound({e.r, INT_MAX});
            if (it == act.begin()) fail();
            --it;
            int i = it->second;
            if (r1[i] >= r2[j] || c1[i] >= c2[j]) fail();
            matchTL[i] = j;
            matchBR[j] = i;
            act.erase(it);
        }
    }
    for (int i = 0; i < n; ++i) if (matchTL[i] < 0) fail();

    vector<int> RR2(n), CC2(n);
    for (int i = 0; i < n; ++i) {
        RR2[i] = r2[matchTL[i]];
        CC2[i] = c2[matchTL[i]];
    }

    vector<Ev2> e2;
    for (int i = 0; i < n; ++i) e2.push_back({c1[i], 0, i});
    for (int j = 0; j < n; ++j) e2.push_back({c2[j], 1, matchBR[j]});
    sort(e2.begin(), e2.end(), [](const Ev2& a, const Ev2& b) {
        if (a.c != b.c) return a.c < b.c;
        return a.type > b.type;
    });

    set<pair<int, int>> act2;
    auto okPair = [&](int a, int b) {
        if (RR2[a] < r1[b]) return true;
        if (r1[a] < r1[b] && RR2[b] < RR2[a] && c1[a] < c1[b] && CC2[b] < CC2[a]) return true;
        return false;
    };
    auto checkIt = [&](set<pair<int, int>>::iterator it) {
        if (it != act2.begin()) {
            auto p = prev(it);
            if (!okPair(p->second, it->second)) fail();
        }
        auto nx = next(it);
        if (nx != act2.end()) {
            if (!okPair(it->second, nx->second)) fail();
        }
    };

    for (const Ev2& e : e2) {
        if (e.type == 0) {
            auto it = act2.insert({r1[e.idx], e.idx}).first;
            checkIt(it);
        } else {
            int i = e.idx;
            auto it = act2.find({r1[i], i});
            if (it == act2.end()) fail();
            auto p = (it == act2.begin()) ? act2.end() : prev(it);
            auto nx = next(it);
            if (p != act2.end() && nx != act2.end()) {
                if (!okPair(p->second, nx->second)) fail();
            }
            act2.erase(it);
        }
    }

    for (int i = 0; i < n; ++i) cout << matchTL[i] + 1 << "\n";
    return 0;
}
// Time: O(n log n), Memory: O(n)
