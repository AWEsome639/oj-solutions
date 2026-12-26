#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N;
    if (!(cin >> N)) return 0;
    vector<long long> A(N);
    for (int i = 0; i < N; ++i) cin >> A[i];
    // 0-based: A[0] is wake-up, sleep intervals are [A[i], A[i+1]] for odd i.
    // pref[i] = total sleep time in [0, A[i]].
    vector<long long> pref(N, 0);
    for (int i = 0; i + 1 < N; ++i) {
        pref[i + 1] = pref[i];
        if (i % 2 == 1) pref[i + 1] += A[i + 1] - A[i];
    }
    auto sleepUntil = [&](long long x) -> long long {
        int idx = (int)(upper_bound(A.begin(), A.end(), x) - A.begin()) - 1;
        if (idx < 0) return 0;
        long long res = pref[idx];
        if (idx % 2 == 1 && idx + 1 < N) res += x - A[idx];
        return res;
    };
    int Q;
    cin >> Q;
    while (Q--) {
        long long l, r;
        cin >> l >> r;
        cout << sleepUntil(r) - sleepUntil(l) << '\n';
    }
    return 0;
}
