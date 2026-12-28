#include <bits/stdc++.h>
using namespace std;

long long move_km(long long k, long long C) {
    if (k <= 0 || C <= 1) return 0;
    long long q2 = (k + C - 1) / C;
    long long q1 = q2 - 1;
    if (q1 < 1) q1 = 1;
    long long best = 0;
    for (long long q : {q1, q2}) {
        long long A = k - 2 * q + 1;
        if (A < 0) continue;
        long long B = q * (C - 2) + 1;
        long long cand = min(A, B);
        if (cand > best) best = cand;
    }
    return best;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    while (n--) {
        long long I, d, C;
        cin >> I >> d >> C;
        long long k = I;
        for (long long step = 0; step < d; ++step) {
            k = move_km(k, C);
            if (k == 0) break;
        }
        cout << k << "\n";
    }
    return 0;
}
