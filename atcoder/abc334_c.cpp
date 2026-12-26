#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

// ABC334 C: build the sorted list R of colors of all remaining socks.
// (color i not in A appears twice, color in A appears once.)
// On a line, for any even number of sorted points, pairing adjacent points
// minimizes the sum of |differences| (uncrossing argument).
// - M = 2N-K even: answer = sum R[2i+1]-R[2i] (pref[M]).
// - M odd: exactly one sock is left unpaired. If it is R[p], the remaining
//   prefix R[0..p-1] and suffix R[p+1..M-1] are both paired adjacently, so p
//   must be even. Minimize pref[p] + suff[p+1] over even p.
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N, K;
    if (!(cin >> N >> K)) return 0;
    vector<int> socks(N + 1, 2);
    for (int i = 0; i < K; ++i) {
        int a;
        cin >> a;
        socks[a]--;
    }
    vector<ll> R;
    R.reserve(2 * N - K);
    for (int i = 1; i <= N; ++i) {
        for (int j = 0; j < socks[i]; ++j) R.push_back(i);
    }
    int M = (int)R.size();
    vector<ll> pref(M + 1, 0), suff(M + 1, 0);
    for (int i = 2; i <= M; i += 2) {
        pref[i] = pref[i - 2] + (R[i - 1] - R[i - 2]);
    }
    for (int i = M - 2; i >= 0; i -= 2) {
        suff[i] = suff[i + 2] + (R[i + 1] - R[i]);
    }
    ll ans;
    if (M % 2 == 0) {
        ans = pref[M];
    } else {
        ans = LLONG_MAX;
        for (int p = 0; p < M; p += 2) {
            ll cost = pref[p] + suff[p + 1];
            if (cost < ans) ans = cost;
        }
    }
    cout << ans << '\n';
    return 0;
}
