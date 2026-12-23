#include <bits/stdc++.h>
using namespace std;

int main() {
    const int L[8][3] = {{0,1,2},{3,4,5},{6,7,8},{0,3,6},{1,4,7},{2,5,8},{0,4,8},{2,4,6}};
    string s;
    while (cin >> s) {
        if (s == "end") break;
        int x = 0, o = 0;
        for (int i = 0; i < 9; ++i) {
            if (s[i] == 'X') ++x;
            else if (s[i] == 'O') ++o;
        }
        bool xw = false, ow = false;
        for (int i = 0; i < 8; ++i) {
            char a = s[L[i][0]], b = s[L[i][1]], c = s[L[i][2]];
            if (a == b && b == c) {
                if (a == 'X') xw = true;
                else if (a == 'O') ow = true;
            }
        }
        // X moves first, so counts must be x == o or x == o + 1
        bool full = true;
        for (int i = 0; i < 9; ++i) if (s[i] == '.') { full = false; break; }
        bool ok = (x == o || x == o + 1);
        if (ok && !(full || xw || ow)) ok = false;  // must be a final (terminal) position
        if (ok) {
            if (xw && ow) ok = false;          // game stops at the first win, both winning is impossible
            else if (xw) ok = (x == o + 1);    // X won, so X made the last move
            else if (ow) ok = (x == o);        // O won, so O made the last move
        }
        cout << (ok ? "valid" : "invalid") << '\n';
    }
    return 0;
}
