#include <bits/stdc++.h>
using namespace std;

static bool beats(int a, int b) {
    // 0 = rock, 1 = scissors, 2 = paper, 3 = lizard, 4 = Spock
    if (a == 0) return b == 1 || b == 3;
    if (a == 1) return b == 2 || b == 3;
    if (a == 2) return b == 0 || b == 4;
    if (a == 3) return b == 2 || b == 4;
    return b == 0 || b == 1;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;

    while (t--) {
        long long R[5], S[5];

        for (int i = 0; i < 5; ++i) cin >> R[i];
        for (int i = 0; i < 5; ++i) cin >> S[i];

        long long win = 0, lose = 0;

        for (int i = 0; i < 5; ++i) {
            for (int j = 0; j < 5; ++j) {
                if (beats(i, j)) {
                    win += R[i] * S[j];
                } else if (beats(j, i)) {
                    lose += R[i] * S[j];
                }
            }
        }

        long long decisive = win + lose;

        if (decisive == 0) {
            cout << 0 << '\n';
            continue;
        }

        long long den = decisive * decisive * decisive;
        long long num = 100LL * win * win * (win + 3LL * lose);

        long long ans = (2LL * num + den) / (2LL * den);
        cout << ans << '\n';
    }

    return 0;
}
