#include <bits/stdc++.h>
// NOVICE21 - Count divisible in range
// For each query: count numbers in [A,B] divisible by N

using namespace std;

int main() {
    int T;
    cin >> T;
    while (T--) {
        long long A, B, N;
        cin >> A >> B >> N;
        long long res;
        if (A == 0) {
            // 0 is divisible by any N
            res = B / N + 1;
        } else {
            res = B / N - (A - 1) / N;
        }
        cout << res << '\n';
    }
    return 0;
}
