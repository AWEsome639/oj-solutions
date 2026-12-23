#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    long long N, M;
    cout << fixed << setprecision(6);

    while (cin >> N >> M) {
        if (N == 0 && M == 0) break;

        long double ans;
        if (M < N) {
            // Not enough Rs 5 notes to provide change.
            ans = 0.0L;
        } else {
            // Ballot problem: valid sequences / all sequences.
            ans = 1.0L - (long double)N / (long double)(M + 1);
        }

        if (ans < 0.0L && ans > -1e-18L) ans = 0.0L;
        cout << ans << '\n';
    }

    return 0;
}
