#include <bits/stdc++.h>
using namespace std;

// ABC332 C: greedy day by day.
// p = clean plain shirts remaining, l = clean purchased logo shirts remaining,
// bought = total logo shirts purchased so far.
// '0': wash everything -> p=M, l=bought.
// '1': needs any shirt; use plain first (save logo for '2' days), else logo,
//      else buy a new logo shirt and wear it immediately (l stays 0).
// '2': must wear a logo shirt; if none clean, buy one (bought++).
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N, M;
    string S;
    if (!(cin >> N >> M)) return 0;
    cin >> S;
    int p = M, l = 0, bought = 0;
    for (int i = 0; i < N; ++i) {
        char ch = S[i];
        if (ch == '0') {
            p = M;
            l = bought;
        } else if (ch == '1') {
            if (p > 0) --p;
            else if (l > 0) --l;
            else ++bought;
        } else { // '2'
            if (l > 0) --l;
            else ++bought;
        }
    }
    cout << bought << '\n';
    return 0;
}
