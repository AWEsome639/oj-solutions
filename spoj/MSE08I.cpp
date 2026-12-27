#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    long long N, C;
    while (cin >> N >> C) {
        if (N == 0 || C == 0) {
            cout << 0 << '\n';
            continue;
        }
        long long q = C / (2 * N);
        long long bestT = 0;
        __int128 bestP = 0;
        for (long long T : {q - 1, q, q + 1}) {
            if (T < 0) continue;
            __int128 p = (__int128)T * (C - (__int128)N * T);
            if (p > bestP || (p == bestP && T < bestT)) {
                bestP = p;
                bestT = T;
            }
        }
        cout << bestT << '\n';
    }
    return 0;
}
