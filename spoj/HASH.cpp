#include <bits/stdc++.h>
using namespace std;
using u64 = unsigned long long;
using u128 = __uint128_t;

u128 floor_sum(u64 n, u64 m, u64 a, u64 b) {
    u128 ans = 0;
    while (true) {
        if (a >= m) {
            ans += (u128)(n - 1) * n * (a / m) / 2;
            a %= m;
        }
        if (b >= m) {
            ans += (u128)n * (b / m);
            b %= m;
        }
        u128 y = (u128)a * n + b;
        if (y < m) break;
        n = (u64)(y / m);
        b = (u64)(y % m);
        swap(m, a);
    }
    return ans;
}

u64 count_leq(u64 N, u64 m, u64 a, u64 A, u64 R) {
    if (R == (u64)-1) return 0;
    if (R >= m - 1) return N;
    u64 offset = m - 1 - R;
    u128 s1 = floor_sum(N, m, a, A + offset);
    u128 s2 = floor_sum(N, m, a, A);
    u128 diff = s1 - s2;
    u64 res = N - (u64)diff;
    return res;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    cin >> t;
    while (t--) {
        u64 a, b, x, n, c, d, m;
        cin >> a >> b >> x >> n >> c >> d >> m;
        u64 N = n + 1;
        u64 A = a * x + b;
        u64 ans = count_leq(N, m, a, A, d) - count_leq(N, m, a, A, c - 1);
        cout << ans << '\n';
    }
    return 0;
}
