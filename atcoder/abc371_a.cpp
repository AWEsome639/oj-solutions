#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    char sab, sac, sbc;
    if (!(cin >> sab >> sac >> sbc)) return 0;
    // ages: bigger number = older. Try all permutations of {1,2,3} for A,B,C.
    int p[3] = {1, 2, 3};
    do {
        int A = p[0], B = p[1], C = p[2];
        bool okAB = (sab == '<') ? (A < B) : (A > B);
        bool okAC = (sac == '<') ? (A < C) : (A > C);
        bool okBC = (sbc == '<') ? (B < C) : (B > C);
        if (okAB && okAC && okBC) {
            if (A == 2) cout << "A\n";
            else if (B == 2) cout << "B\n";
            else cout << "C\n";
            return 0;
        }
    } while (next_permutation(p, p + 3));
    return 0;
}
