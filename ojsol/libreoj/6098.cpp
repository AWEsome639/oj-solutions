#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    vector<long long> u(n), v(n);
    const long long L = 100000;
    for (int i = 0; i < n; ++i) {
        long long x, y;
        cin >> x >> y;
        u[i] = x + y;
        v[i] = x - y;
    }
    sort(u.begin(), u.end());
    sort(v.begin(), v.end());

    auto cost = [&](long long val, const vector<long long>& a) {
        long long s = 0;
        for (long long z : a) s += llabs(val - z);
        return s;
    };

    vector<long long> Uc, Vc;
    long long um0 = u[(n - 1) / 2], um1 = u[n / 2];
    long long vm0 = v[(n - 1) / 2], vm1 = v[n / 2];
    for (long long z : {um0, um1, um0 - 1, um1 - 1, um0 + 1, um1 + 1, 0LL, 2 * L})
        if (z >= 0 && z <= 2 * L) Uc.push_back(z);
    for (long long z : {vm0, vm1, vm0 - 1, vm1 - 1, vm0 + 1, vm1 + 1, -L, L})
        if (z >= -L && z <= L) Vc.push_back(z);
    sort(Uc.begin(), Uc.end()); Uc.erase(unique(Uc.begin(), Uc.end()), Uc.end());
    sort(Vc.begin(), Vc.end()); Vc.erase(unique(Vc.begin(), Vc.end()), Vc.end());

    long long ans = LLONG_MAX;
    for (long long U : Uc) {
        long long cu = cost(U, u);
        for (long long V : Vc) {
            if (((U - V) & 1) != 0) continue;
            long long X = (U + V) / 2, Y = (U - V) / 2;
            if (X < 0 || X > L || Y < 0 || Y > L) continue;
            long long s = (cu + cost(V, v)) / 2;
            ans = min(ans, s);
        }
    }
    cout << ans << '\n';
    return 0;
}
