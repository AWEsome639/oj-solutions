#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

/*
  Median tracker:
  keeps all inserted values in two heaps so that the lower half is a max-heap
  and the upper half is a min-heap. lo.size() equals hi.size() or is one bigger,
  so lo.top() is always a median.
  cost() returns the minimum sum of |x - median| over all inserted values.
*/
struct MedianTracker {
    priority_queue<ll> lo;                            /* max-heap: lower half */
    priority_queue<ll, vector<ll>, greater<ll> > hi;   /* min-heap: upper half */
    ll sumLo, sumHi;

    MedianTracker() : sumLo(0), sumHi(0) {}

    void add(ll x) {
        if (lo.empty() || x <= lo.top()) {
            lo.push(x);
            sumLo += x;
        } else {
            hi.push(x);
            sumHi += x;
        }
        /* keep the two halves balanced */
        while ((ll)lo.size() > (ll)hi.size() + 1) {
            ll v = lo.top();
            lo.pop();
            sumLo -= v;
            hi.push(v);
            sumHi += v;
        }
        while ((ll)hi.size() > (ll)lo.size()) {
            ll v = hi.top();
            hi.pop();
            sumHi -= v;
            lo.push(v);
            sumLo += v;
        }
    }

    ll cost() const {
        if (lo.empty()) return 0;
        ll med = lo.top();
        ll n1 = (ll)lo.size();
        ll n2 = (ll)hi.size();
        /* sum of (med - x) for the lower half plus sum of (x - med) for the upper half */
        return med * n1 - sumLo + sumHi - med * n2;
    }
};

int main() {
    int K, N;
    if (scanf("%d %d", &K, &N) != 2) return 0;

    ll base = 0;                         /* cost independent of bridge positions */
    vector<pair<ll, pair<ll, ll> > > v;  /* (s + t, (s, t)) for river-crossing people */

    for (int i = 0; i < N; i++) {
        char P[4], Q[4];
        ll S, T;
        if (scanf("%s %lld %s %lld", P, &S, Q, &T) != 4) return 0;
        if (P[0] == Q[0]) {
            /* same bank: walk along the bank, bridges are useless */
            ll d = S - T;
            if (d < 0) d = -d;
            base += d;
        } else {
            /* different banks: one crossing is unavoidable */
            v.push_back(make_pair(S + T, make_pair(S, T)));
        }
    }

    sort(v.begin(), v.end());            /* sorting by s + t gives the optimal split order */
    int m = (int)v.size();

    vector<ll> pre(m + 1, 0), suf(m + 1, 0);

    MedianTracker left;
    for (int i = 1; i <= m; i++) {
        left.add(v[i - 1].second.first);
        left.add(v[i - 1].second.second);
        /* each crossing person also pays the bridge width 1 */
        pre[i] = left.cost() + (ll)i;
    }

    MedianTracker right;
    for (int i = m - 1; i >= 0; i--) {
        right.add(v[i].second.first);
        right.add(v[i].second.second);
        suf[i] = right.cost() + (ll)(m - i);
    }

    ll best;
    if (K <= 1) {
        /* one bridge serves everybody */
        best = pre[m];
    } else {
        /* two bridges: try every split point; i == 0 and i == m mean one bridge only */
        best = LLONG_MAX;
        for (int i = 0; i <= m; i++) {
            ll cur = pre[i] + suf[i];
            if (cur < best) best = cur;
        }
    }

    printf("%lld\n", base + best);
    return 0;
}
