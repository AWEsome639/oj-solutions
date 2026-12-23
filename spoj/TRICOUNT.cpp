#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    if (!(cin >> T)) return 0;

    while (T--) {
        long long N;
        cin >> N;
        // Total triangles = floor(N * (N + 2) * (2N + 1) / 8)
        cout << N * (N + 2) * (2 * N + 1) / 8 << '\n';
    }

    return 0;
}
