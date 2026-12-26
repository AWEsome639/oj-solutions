#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;
    string out;
    while (T--) {
        int N;
        ll K;
        scanf("%d %lld", &N, &K);
        vector<ll> a(N);
        ll hi = 0;
        for (int i = 0; i < N; i++) {
            scanf("%lld", &a[i]);
            if (a[i] > hi) hi = a[i];
        }
        ll lo = 0;
        while (lo < hi) {
            ll mid = lo + (hi - lo + 1) / 2;
            ll cnt = 0;
            for (int i = 0; i < N; i++) {
                cnt += a[i] / mid;
                if (cnt >= K) break;
            }
            if (cnt >= K) lo = mid;
            else hi = mid - 1;
        }
        out += to_string(lo);
        out.push_back('\n');
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
