#include <bits/stdc++.h>
using namespace std;

// LOJ 2792 / CCO 2015 Day1 T1 "Hungry Fox"
// Fox starts with last-consumed temperature W (a sip of water).
// Eating a cracker of temperature t yields |t - last|, then last = t.
// Water may be drunk freely: before a cracker, last can be changed to W;
// drinking itself adds no tastiness.
//
// Minimum: sort temperatures. Eating in monotone order and using water when
// beneficial gives the answer:
//   max(0, W - minT) + max(maxT - W, 0).
//
// Maximum: an optimal order alternates the currently smallest and largest
// remaining temperatures; try both possible starting extremes.  For each
// next cracker, choose the better of eating it directly after the previous
// cracker or after a sip of water:
//   add max(|cur - prev|, |cur - W|).

long long calcMax(const vector<long long> &a, long long W, bool startSmall) {
    int n = (int)a.size();
    int l = 0, r = n - 1;
    vector<long long> seq;
    seq.reserve(n);
    if (startSmall) seq.push_back(a[l++]);
    else seq.push_back(a[r--]);
    bool takeLarge = startSmall;
    while (l <= r) {
        if (takeLarge) seq.push_back(a[r--]);
        else seq.push_back(a[l++]);
        takeLarge = !takeLarge;
    }
    long long total = llabs(seq[0] - W);
    for (int i = 1; i < n; ++i) {
        long long direct = llabs(seq[i] - seq[i - 1]);
        long long viaWater = llabs(seq[i] - W);
        total += max(direct, viaWater);
    }
    return total;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    long long W;
    if (!(cin >> n >> W)) return 0;
    vector<long long> a(n);
    for (long long &x : a) cin >> x;
    sort(a.begin(), a.end());

    long long minAns = max(0LL, W - a[0]) + max(0LL, a[n - 1] - W);
    long long maxAns = max(calcMax(a, W, true), calcMax(a, W, false));

    cout << minAns << ' ' << maxAns << '\n';
    return 0;
}
