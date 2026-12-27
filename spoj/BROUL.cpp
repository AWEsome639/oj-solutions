#include <bits/stdc++.h>
using namespace std;

// Babylonian Roulette problem solver
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    while (true) {
        int P0, B, Pf;
        cin >> P0 >> B >> Pf;
        if (P0 == 0 && B == 0 && Pf == 0) break;

        // Check if (Pf - P0) is divisible by B
        if (B == 0 || (Pf - P0) % B != 0) {
            cout << "No accounting tablet\n";
            continue;
        }
        int T = (Pf - P0) / B;
        if (T == 0) {
            cout << "0\n";
        } else {
            cout << (abs(T) + 2) / 3 << '\n';
        }
    }
    return 0;
}
