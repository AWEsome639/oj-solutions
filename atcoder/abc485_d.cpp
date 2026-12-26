#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N;
    string S;
    cin >> N >> S;

    vector<int> leftGood(N, 0), rightGood(N, 0);
    {
        int mask = 0;
        for (int i = 0; i < N; i++) {
            mask |= 1 << (S[i] - 'A');
            if (mask == 7) leftGood[i] = 1;
        }
    }
    {
        int mask = 0;
        for (int i = N - 1; i >= 0; i--) {
            mask |= 1 << (S[i] - 'A');
            if (mask == 7) rightGood[i] = 1;
        }
    }

    vector<int> last(3, -1);
    vector<long long> pref(N + 1, 0);
    for (int i = 0; i < N; i++) {
        pref[i + 1] = pref[i] + leftGood[i];
    }

    long long ans = 0;
    for (int j = 0; j < N; j++) {
        last[S[j] - 'A'] = j;
        int L = min(last[0], min(last[1], last[2]));
        if (j < 1 || j > N - 2) continue;
        if (L < 1) continue;
        if (!rightGood[j + 1]) continue;
        int hi = min(j - 1, L - 1);
        if (hi >= 0) ans += pref[hi + 1];
    }

    cout << ans << "\n";
    return 0;
}
