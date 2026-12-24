#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
static inline ll cellValue(ll N, ll r, ll c) {
    ll s = r + c;
    ll before;
    if (s <= N - 1) before = s * (s + 1) / 2;
    else {
        ll rem = 2 * N - 1 - s;
        before = N * N - rem * (rem + 1) / 2;
    }
    ll rmin = max(0LL, s - (N - 1));
    ll rmax = min(N - 1, s);
    ll pos = (s % 2 == 0) ? (rmax - r) : (r - rmin);
    return before + pos + 1;
}
int main() {
    ll N; int K;
    if (scanf("%lld %d", &N, &K) != 2) return 0;
    string moves;
    cin >> moves;
    ll r = 0, c = 0;
    ll sum = cellValue(N, r, c);
    for (int i = 0; i < K; ++i) {
        char ch = moves[i];
        if (ch == 'U') --r;
        else if (ch == 'D') ++r;
        else if (ch == 'L') --c;
        else if (ch == 'R') ++c;
        sum += cellValue(N, r, c);
    }
    printf("%lld\n", sum);
    return 0;
}
