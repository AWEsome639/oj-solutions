#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main() {
    int N;
    if (scanf("%d", &N) != 1) return 0;
    vector<int> cnt(1000001, 0);
    int maxA = 0;
    for (int i = 0; i < N; ++i) {
        int a;
        scanf("%d", &a);
        cnt[a]++;
        if (a > maxA) maxA = a;
    }
    if (maxA == 0) { printf("2\n"); return 0; }
    int limit = 2 * maxA;
    vector<bool> comp(limit + 1, false);
    vector<int> primes;
    for (int i = 2; i <= limit; ++i) {
        if (!comp[i]) {
            primes.push_back(i);
            if ((ll)i * i <= limit)
                for (ll j = (ll)i * i; j <= limit; j += i) comp[(int)j] = true;
        }
    }
    vector<int> pcnt(maxA + 1, 0);
    vector<ll> psum(maxA + 1, 0);
    for (int v = 0; v <= maxA; ++v) {
        pcnt[v] = (v ? pcnt[v - 1] : 0) + cnt[v];
        psum[v] = (v ? psum[v - 1] : 0LL) + (ll)v * cnt[v];
    }
    auto getCnt = [&](int l, int r) -> ll {
        if (l > r || r < 0 || l > maxA) return 0;
        if (l < 0) l = 0;
        if (r > maxA) r = maxA;
        if (l > r) return 0;
        return pcnt[r] - (l ? pcnt[l - 1] : 0);
    };
    auto getSum = [&](int l, int r) -> ll {
        if (l > r || r < 0 || l > maxA) return 0;
        if (l < 0) l = 0;
        if (r > maxA) r = maxA;
        if (l > r) return 0;
        return psum[r] - (l ? psum[l - 1] : 0LL);
    };
    ll best = (ll)N;
    for (int p : primes) {
        ll cost = 0;
        for (int k = 0; (ll)k * p <= maxA; ++k) {
            int L = k * p;
            int R = (int)min((ll)maxA, (ll)(k + 1) * p - 1);
            if (L > R) break;
            int mid = (int)((ll)L + p / 2);
            int downR = min(R, mid);
            if (L <= downR) {
                ll c = getCnt(L, downR), s = getSum(L, downR);
                cost += s - c * (ll)L;
                if (cost >= best) break;
            }
            int upL = max(L, mid + 1);
            if (upL <= R) {
                ll c = getCnt(upL, R), s = getSum(upL, R);
                cost += c * (ll)(L + p) - s;
                if (cost >= best) break;
            }
        }
        if (cost < best) best = cost;
    }
    printf("%lld\n", best);
    return 0;
}
