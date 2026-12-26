#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

// ABC309 C: medicine i is taken on days 1..a_i with b_i pills per day.
// If total pills on day 1 (sum b_i) <= K, answer is 1. Otherwise medicine i
// stops contributing from day a_i+1. Sort these removal events by day, subtract
// all b's ending at that day, and the first day with remaining pills <= K is
// the answer. Sums fit in signed 64-bit (N*max b <= 3e14).
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N;
    ll K;
    if (!(cin >> N >> K)) return 0;
    vector<pair<ll, ll> > ev(N);
    ll total = 0;
    for (int i = 0; i < N; ++i) {
        ll a, b;
        cin >> a >> b;
        ev[i] = make_pair(a + 1, b);
        total += b;
    }
    if (total <= K) {
        cout << 1 << '\n';
        return 0;
    }
    sort(ev.begin(), ev.end());
    ll cur = total;
    int i = 0;
    while (i < N) {
        ll day = ev[i].first;
        ll sub = 0;
        while (i < N && ev[i].first == day) {
            sub += ev[i].second;
            ++i;
        }
        cur -= sub;
        if (cur <= K) {
            cout << day << '\n';
            return 0;
        }
    }
    return 0;
}
