#include <bits/stdc++.h>
using namespace std;

int n;
vector<pair<long long,long long>> meteors;

typedef pair<double,double> Interval;

vector<Interval> mergeIntervals(vector<Interval> v) {
    sort(v.begin(), v.end());
    vector<Interval> res;
    for (auto &iv : v) {
        if (iv.first > iv.second) continue;
        if (!res.empty() && iv.first <= res.back().second + 1e-9) {
            res.back().second = max(res.back().second, iv.second);
        } else {
            res.push_back(iv);
        }
    }
    return res;
}

bool feasible(double D) {
    vector<Interval> iv;
    iv.push_back({0.0, 0.0});
    long long prevT = 0;
    int i = 0;
    while (i < n) {
        long long t = meteors[i].first;
        double delta = (double)(t - prevT);
        vector<Interval> expanded;
        for (auto &p : iv) {
            double l = p.first - delta;
            double r = p.second + delta;
            l = max(l, (double)-t);
            r = min(r, (double)t);
            if (l <= r + 1e-9) expanded.push_back({l, r});
        }
        iv = mergeIntervals(expanded);
        while (i < n && meteors[i].first == t) {
            double x = meteors[i].second;
            double a = x - D, b = x + D;
            vector<Interval> cut;
            for (auto &p : iv) {
                if (p.second < a - 1e-9 || p.first > b + 1e-9) {
                    cut.push_back(p);
                } else {
                    if (p.first <= a + 1e-9) cut.push_back({p.first, a});
                    if (p.second >= b - 1e-9) cut.push_back({b, p.second});
                }
            }
            iv = mergeIntervals(cut);
            i++;
        }
        if (iv.empty()) return false;
        prevT = t;
    }
    return !iv.empty();
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n;
    meteors.resize(n);
    for (int i = 0; i < n; i++) {
        cin >> meteors[i].first >> meteors[i].second;
    }
    sort(meteors.begin(), meteors.end());
    double lo = 0.0, hi = 2e9 + 10.0;
    for (int iter = 0; iter < 60; iter++) {
        double mid = (lo + hi) / 2;
        if (feasible(mid)) lo = mid; else hi = mid;
    }
    cout << fixed << setprecision(1) << lo << "\n";
    return 0;
}
// Time: O(60 n K), Memory: O(n+K)
