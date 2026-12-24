#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N;
    if (!(cin >> N)) return 0;
    vector<long long> q(N), r(N);
    for (int i = 0; i < N; ++i) cin >> q[i] >> r[i];
    int Q;
    cin >> Q;
    while (Q--) {
        int t; long long d;
        cin >> t >> d; --t;
        long long rem = d % q[t];
        long long add = (r[t] - rem + q[t]) % q[t];
        cout << (d + add) << "\n";
    }
    return 0;
}
