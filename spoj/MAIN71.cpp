#include <bits/stdc++.h>
using namespace std;

// MAIN71 - compare strings under custom alphabet order

int main() {
    int T;
    cin >> T;
    while (T--) {
        string ordering, A, B;
        cin >> ordering >> A >> B;
        // Build rank: rank[c - 'a'] = position of c in ordering
        int rank[26];
        for (int i = 0; i < 26; ++i) {
            rank[ordering[i] - 'a'] = i;
        }
        // Compare A and B under custom order
        int n = A.size();
        char res = '=';
        for (int i = 0; i < n; ++i) {
            int ra = rank[A[i] - 'a'];
            int rb = rank[B[i] - 'a'];
            if (ra < rb) {
                res = '<';
                break;
            } else if (ra > rb) {
                res = '>';
                break;
            }
        }
        cout << res << '\n';
    }
    return 0;
}
