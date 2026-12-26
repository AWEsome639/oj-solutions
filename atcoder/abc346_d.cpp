#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N;
    string S;
    if (!(cin >> N)) return 0;
    cin >> S;
    vector<long long> C(N);
    for (int i = 0; i < N; ++i) cin >> C[i];

    // pref[b][k]: cost to make S[0..k-1] alternating starting with bit b.
    vector<long long> pref[2];
    pref[0].assign(N + 1, 0);
    pref[1].assign(N + 1, 0);
    for (int j = 0; j < N; ++j) {
        int s = S[j] - '0';
        int t0 = j & 1;  // pattern starting with 0
        int t1 = t0 ^ 1; // pattern starting with 1
        pref[0][j + 1] = pref[0][j] + (s != t0 ? C[j] : 0);
        pref[1][j + 1] = pref[1][j] + (s != t1 ? C[j] : 0);
    }
    // suf[j][b]: cost to make S[j..N-1] alternating with S[j]=b.
    vector<array<long long, 2>> suf(N + 1);
    suf[N][0] = suf[N][1] = 0;
    for (int j = N - 1; j >= 0; --j) {
        int s = S[j] - '0';
        for (int b = 0; b < 2; ++b) {
            long long add = (s != b ? C[j] : 0);
            suf[j][b] = add + (j + 1 < N ? suf[j + 1][b ^ 1] : 0);
        }
    }
    long long ans = LLONG_MAX;
    // The unique equal adjacent pair is (i, i+1), both equal to ch.
    for (int i = 0; i + 1 < N; ++i) {
        for (int ch = 0; ch < 2; ++ch) {
            int startBit = ch ^ (i & 1);
            long long left = pref[startBit][i + 1];
            long long right = suf[i + 1][ch];
            ans = min(ans, left + right);
        }
    }
    cout << ans << '\n';
    return 0;
}
