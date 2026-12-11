#include <bits/stdc++.h>
using namespace std;
int main() {
    int N;
    if (!(cin >> N)) return 0;
    int tot = 2 * N + 2;
    vector<long long> A(tot + 1);
    for (int i = 1; i <= tot; i++) cin >> A[i];
    const long long NEG = LLONG_MIN / 4;
    vector<long long> suf(tot + 3, NEG);
    for (int i = tot; i >= 1; i--) {
        suf[i] = suf[i + 1];
        if (i % 2 == 0 && A[i] > suf[i]) suf[i] = A[i];
    }
    long long ans = NEG;
    for (int p = 1; p + 1 <= tot; p += 2) {
        if (suf[p + 1] > NEG / 2) {
            long long v = A[p] + suf[p + 1];
            if (v > ans) ans = v;
        }
    }
    cout << ans << "\n";
    return 0;
}
