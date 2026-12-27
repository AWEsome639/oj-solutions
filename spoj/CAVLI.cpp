#include <bits/stdc++.h>
using namespace std;

struct Point {
    long long x, y;
};

struct Chain {
    set<pair<long long, long long>> pts;
    __int128 sum = 0;
    bool upper;

    Chain(bool up) : upper(up) {}

    static __int128 cross(const pair<long long, long long>& a,
                          const pair<long long, long long>& b,
                          const pair<long long, long long>& c) {
        return (__int128)(b.first - a.first) * (c.second - a.second) -
               (__int128)(b.second - a.second) * (c.first - a.first);
    }

    static __int128 cross2(const pair<long long, long long>& a,
                           const pair<long long, long long>& b) {
        return (__int128)a.first * b.second - (__int128)a.second * b.first;
    }

    void add(pair<long long, long long> p) {
        auto it = pts.lower_bound(p);
        if (it != pts.end() && *it == p) return;

        auto succ = it;
        auto pred = (it == pts.begin() ? pts.end() : prev(it));

        if (pred != pts.end() && succ != pts.end()) {
            __int128 cr = cross(*pred, p, *succ);
            if (upper && cr >= 0) return;
            if (!upper && cr <= 0) return;
        }

        // insert
        auto inserted = pts.insert(p).first;
        // update sum for insertion between pred and succ
        if (pred != pts.end() && succ != pts.end()) {
            sum -= cross2(*pred, *succ);
        }
        if (pred != pts.end()) {
            sum += cross2(*pred, p);
        }
        if (succ != pts.end()) {
            sum += cross2(p, *succ);
        }

        // remove redundant left neighbors
        while (true) {
            auto it2 = inserted;
            if (it2 == pts.begin()) break;
            auto a = prev(it2);
            if (a == pts.begin()) break;
            auto b = prev(a);
            __int128 cr = cross(*b, *a, p);
            if (upper && cr >= 0) {
                // erase a
                auto l = b;
                auto r = inserted;
                sum -= cross2(*l, *a);
                sum -= cross2(*a, *r);
                sum += cross2(*l, *r);
                pts.erase(a);
                inserted = pts.find(p);
            } else if (!upper && cr <= 0) {
                auto l = b;
                auto r = inserted;
                sum -= cross2(*l, *a);
                sum -= cross2(*a, *r);
                sum += cross2(*l, *r);
                pts.erase(a);
                inserted = pts.find(p);
            } else {
                break;
            }
        }

        // remove redundant right neighbors
        while (true) {
            auto it2 = inserted;
            auto b = next(it2);
            if (b == pts.end()) break;
            auto c = next(b);
            if (c == pts.end()) break;
            __int128 cr = cross(p, *b, *c);
            if (upper && cr >= 0) {
                auto l = inserted;
                auto r = c;
                sum -= cross2(*l, *b);
                sum -= cross2(*b, *r);
                sum += cross2(*l, *r);
                pts.erase(b);
                inserted = pts.find(p);
            } else if (!upper && cr <= 0) {
                auto l = inserted;
                auto r = c;
                sum -= cross2(*l, *b);
                sum -= cross2(*b, *r);
                sum += cross2(*l, *r);
                pts.erase(b);
                inserted = pts.find(p);
            } else {
                break;
            }
        }
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N;
    cin >> N;
    vector<Point> pts(N);
    for (int i = 0; i < N; ++i) {
        cin >> pts[i].x >> pts[i].y;
    }
    string moves;
    cin >> moves;

    vector<int> orderX(N), orderY(N);
    iota(orderX.begin(), orderX.end(), 0);
    iota(orderY.begin(), orderY.end(), 0);
    sort(orderX.begin(), orderX.end(), [&](int a, int b) {
        return pts[a].x < pts[b].x;
    });
    sort(orderY.begin(), orderY.end(), [&](int a, int b) {
        return pts[a].y < pts[b].y;
    });

    vector<bool> removed(N, false);
    int ptrL = 0, ptrR = N - 1, ptrB = 0, ptrT = N - 1;
    vector<int> removals(N - 2);
    for (int k = 0; k < N - 2; ++k) {
        char c = moves[k];
        int idx;
        if (c == 'L') {
            while (removed[orderX[ptrL]]) ptrL++;
            idx = orderX[ptrL++];
        } else if (c == 'R') {
            while (removed[orderX[ptrR]]) ptrR--;
            idx = orderX[ptrR--];
        } else if (c == 'D') {
            while (removed[orderY[ptrB]]) ptrB++;
            idx = orderY[ptrB++];
        } else { // 'U'
            while (removed[orderY[ptrT]]) ptrT--;
            idx = orderY[ptrT--];
        }
        removed[idx] = true;
        removals[k] = idx;
    }

    // remaining two
    vector<int> remain;
    for (int i = 0; i < N; ++i) if (!removed[i]) remain.push_back(i);
    // start with these two
    Chain upper(true), lower(false);
    for (int idx : remain) {
        upper.add({pts[idx].x, pts[idx].y});
        lower.add({pts[idx].x, pts[idx].y});
    }

    vector<__int128> area2BySize(N + 1, 0);
    // add back in reverse
    for (int k = N - 3; k >= 0; --k) {
        int idx = removals[k];
        upper.add({pts[idx].x, pts[idx].y});
        lower.add({pts[idx].x, pts[idx].y});
        int cnt = N - k;
        __int128 area2 = upper.sum - lower.sum;
        if (area2 < 0) area2 = -area2;
        area2BySize[cnt] = area2;
    }

    for (int sz = N; sz >= 3; --sz) {
        __int128 a2 = area2BySize[sz];
        if (a2 % 2 == 0) {
            cout << (long long)(a2 / 2) << ".0\n";
        } else {
            cout << (long long)(a2 / 2) << ".5\n";
        }
    }

    return 0;
}
