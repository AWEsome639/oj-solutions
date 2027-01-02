#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main(){
    int N, M;
    ll K;
    scanf("%d %d %lld", &N, &M, &K);
    vector<ll> A(N);
    ll sum = 0;
    for (int i = 0; i < N; i++) { scanf("%lld", &A[i]); sum += A[i]; }
    ll R = K - sum;
    vector<int> ord(N);
    for (int i = 0; i < N; i++) ord[i] = i;
    sort(ord.begin(), ord.end(), [&](int x, int y) {
        if (A[x] != A[y]) return A[x] > A[y];
        return x < y;
    });
    vector<ll> B(N);
    vector<int> pos(N);
    for (int i = 0; i < N; i++) { B[i] = A[ord[i]]; pos[ord[i]] = i; }
    vector<ll> P(N + 1, 0);
    for (int i = 0; i < N; i++) P[i + 1] = P[i] + B[i];
    vector<ll> ans(N, -1);
    for (int i = 0; i < N; i++) {
        int p = pos[i];
        int take = M + (p < M ? 1 : 0);
        // returns sum over j in [0,take)\{p} of max(0, T - B[j])
        auto needOf = [&](ll T) -> ll {
            int lo = 0, hi = take;
            while (lo < hi) {
                int mid = (lo + hi) / 2;
                if (B[mid] < T) hi = mid; else lo = mid + 1;
            }
            int k = lo; // first index with B[k] < T
            if (k >= take) return 0;
            ll cnt = take - k;
            ll s = P[take] - P[k];
            if (p >= k && p < take) { cnt -= 1; s -= B[p]; }
            return cnt * T - s;
        };
        auto ok = [&](ll x) -> bool {
            ll s = A[i] + x;
            return needOf(s + 1) > R - x;
        };
        if (!ok(R)) { ans[i] = -1; continue; }
        ll lo = 0, hi = R;
        while (lo < hi) {
            ll mid = lo + (hi - lo) / 2;
            if (ok(mid)) hi = mid; else lo = mid + 1;
        }
        ans[i] = lo;
    }
    for (int i = 0; i < N; i++) printf("%lld%c", ans[i], i + 1 == N ? '\n' : ' ');
    return 0;
}
