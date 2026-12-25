#include <bits/stdc++.h>
using namespace std;

// LOJ 6909 / THUPC 2024 preliminary "三步棋" (Three-step chess)
// Both players place stones of the same colour on a 5x5 board.  A player who
// completes the given fixed (non-rotatable) connected pattern wins if the
// number of stones on the board at that moment is a multiple of 3; otherwise
// that player loses (the opponent wins).  For each query print "Far" if the
// first player wins under optimal play, else "Away".
//
// Classification by the number of stones t in the pattern (see the public
// editorial for THUPC 2024 preliminary M):
//   t == 1 : first player loses (only first completion is at move 1, not 0 mod 3)
//   t == 2 : first player wins
//   t == 3 : first player loses
//   t == 4 : first player loses for the straight bar (I) and the square (O);
//            wins for the other free tetrominoes (T, L/J, S/Z).
// For a tetromino, the bar has a bounding-box side of length 3 (span >= 3),
// the square has bounding box 1x1 (spans 0,0); the remaining shapes have span
// (dy,dx) in {(0,1),(1,0),(1,1)}, i.e. both spans < 3 and at least one >= 2.
// Hence: Far iff t == 2, or (t == 4 and (h >= 2 || w >= 2) and (h < 3 && w < 3)),
// where h,w are bounding-box spans (max-min coordinates), exactly the rule from
// the editorial.  Only the pattern is read; board positions are irrelevant.
int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    int T;
    if (!(cin >> T)) return 0;
    while (T--) {
        int cnt = 0, mnx = 6, mny = 6, mxx = -1, mxy = -1;
        for (int i = 1; i <= 5; ++i) {
            string row;
            cin >> row;
            for (int j = 1; j <= 5; ++j) {
                if (row[j - 1] == 'o') {
                    ++cnt;
                    mnx = min(mnx, i); mxx = max(mxx, i);
                    mny = min(mny, j); mxy = max(mxy, j);
                }
            }
        }
        int h = mxx - mnx, w = mxy - mny;
        bool far = (cnt == 2) || (cnt == 4 && (h >= 2 || w >= 2) && (h < 3 && w < 3));
        cout << (far ? "Far" : "Away") << "\n";
    }
    return 0;
}
