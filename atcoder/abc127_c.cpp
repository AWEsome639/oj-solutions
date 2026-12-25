#include <bits/stdc++.h>
using namespace std;

// Main function
int main() {
    // Fast IO
    ios::sync_with_stdio(false);
    cin.tie(0);

    // Read N and M
    int N, M;
    cin >> N >> M;

    // Initialize minR and maxL
    int minR = N;
    int maxL = 1;

    // Read all gates and update minR and maxL
    for (int i = 0; i < M; ++i) {
        int L, R;
        cin >> L >> R;
        if (L > maxL) maxL = L;
        if (R < minR) minR = R;
    }

    // The answer is the number of IDs in [maxL, minR]
    int ans = minR - maxL + 1;
    if (ans < 0) ans = 0;
    cout << ans << '\n';

    return 0;
}
