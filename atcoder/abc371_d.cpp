#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N;
    cin >> N;
    vector<long long> X(N);
    for (int i = 0; i < N; i++) cin >> X[i];
    vector<long long> P(N);
    for (int i = 0; i < N; i++) cin >> P[i];

    // prefix sum of villagers
    vector<long long> pref(N + 1, 0);
    for (int i = 0; i < N; i++) pref[i + 1] = pref[i] + P[i];

    int Q;
    cin >> Q;
    while (Q--) {
        long long L, R;
        cin >> L >> R;
        // first index with X[i] >= L
        int lo = (int)(lower_bound(X.begin(), X.end(), L) - X.begin());
        // first index with X[i] > R
        int hi = (int)(upper_bound(X.begin(), X.end(), R) - X.begin());
        cout << pref[hi] - pref[lo] << "\n";
    }
    return 0;
}
