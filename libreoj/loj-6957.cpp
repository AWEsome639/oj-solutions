#include <bits/stdc++.h>
using namespace std;

// LOJ 6957 / THUPC 2025 初赛 "好成绩"
// No input.  The math score x is an integer in [0, 150] satisfying:
//   x mod 3 == 2,  x mod 5 == 3,  x mod 7 == 6.
// Since 3, 5, 7 are pairwise coprime, CRT gives a unique residue modulo 105.
// Brute/CRT: 83 mod 3 = 2, 83 mod 5 = 3, 83 mod 7 = 6.
// The next candidate is 83 + 105 = 188 > 150, so the only possible score is 83.
int main() {
    for (int x = 0; x <= 150; ++x) {
        if (x % 3 == 2 && x % 5 == 3 && x % 7 == 6) {
            cout << x << "\n";
            return 0;
        }
    }
    return 0;
}
