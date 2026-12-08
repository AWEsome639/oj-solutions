// LOJ 3012 - "JOI 2019 Final" Growing Vegetable is Fun 3
//
// Task: given a string S over {R,G,Y}, rearrange it with adjacent swaps so
// that no two neighbouring characters are equal.  Output the minimum number
// of swaps, or -1 if impossible.
//
// ---------------------------------------------------------------------------
// Feasibility
// ---------------------------------------------------------------------------
// Let cnt[c] be the number of occurrences of colour c and N = |S|.
// A valid arrangement exists iff max_c cnt[c] <= ceil(N/2).
//   * Necessity: in an alternating sequence a colour can occupy at most the
//     ceil(N/2) odd (or even) positions, so a colour cannot appear more often.
//   * Sufficiency: put the occurrences of the most frequent colour on the
//     positions 1,3,5,... (the larger class) and distribute the remaining
//     colours on the other positions; because the remaining colours together
//     are at most floor(N/2) and no equal pair of the majority colour is
//     adjacent in that pattern, this can always be completed (the two other
//     colours can be ordered so that equal ones are not adjacent).  Hence the
//     DP below always finds a state when this condition holds.
//
// ---------------------------------------------------------------------------
// Cost of one fixed target string
// ---------------------------------------------------------------------------
// Take an occurrence of colour c in the target: it is the k-th occurrence of
// c in the target, and match it to the k-th occurrence of c in S (stable
// matching of equal letters).  This defines a permutation P of the original
// positions.  The minimum number of adjacent swaps needed to transform S into
// the target equals the number of inversions of P.
//   * One adjacent swap of two different letters changes the inversion count
//     by exactly 1, so at least inv(P) swaps are necessary.
//   * The stable matching attains inv(P): repeatedly take the first target
//     character and bubble its matched occurrence to the front.  The number
//     of swaps used is the number of still-unused positions before it; each
//     such pair is exactly one inversion, and the remaining order stays
//     stable.  Summing over the target gives inv(P).
//
// ---------------------------------------------------------------------------
// DP
// ---------------------------------------------------------------------------
// State (r,g,y,last): the first r+g+y target characters have been fixed and
// consist of the first r R's, first g G's and first y Y's of S (in the sense
// of the stable matching); 'last' is the colour of the last fixed character.
// Value = minimum total inversion contribution so far.
//
// Picking colour c next uses occurrence number used[c] of c in S, which sits
// at original position p = pos[c][used[c]].  The number of still-unused
// original positions strictly before p is
//        p - sum_d min(used[d], pref[d][p]),
// where pref[d][p] is the number of occurrences of colour d before p.
// (The used occurrences of colour d are exactly its first used[d] occurrences,
// so min(used[d], pref[d][p]) of them lie before p.)  Adding this count is
// exactly the number of inversions created by this character, so a single
// left-to-right sweep accumulates inv(P).
//
// Transitions forbid c == last, which enforces "no two equal neighbours".
// The answer is min over last of dp[cnt[R]][cnt[G]][cnt[Y]][last].
//
// Complexity: O(cnt[R] * cnt[G] * cnt[Y]) states, each with 3*3 transitions.
// With N <= 400 the product is at most about 134^3 ~ 2.4e6, so the DP easily
// fits the 500 ms / 1024 MiB limits.  The DP array is 3 * (R+1)(G+1)(Y+1)
// ints, about 29 MiB at worst.
//
// All arithmetic fits in int: the answer is at most N*(N-1)/2 = 79800.

#include <bits/stdc++.h>
using namespace std;

int main() {
    int N;
    string S;
    if (!(cin >> N)) return 0;
    cin >> S;

    int pos[3][400];
    int cnt[3] = {0, 0, 0};
    int pref[3][401];
    for (int d = 0; d < 3; d++) pref[d][0] = 0;

    int mp[256];
    mp[(int)'R'] = 0;
    mp[(int)'G'] = 1;
    mp[(int)'Y'] = 2;

    for (int i = 0; i < N; i++) {
        int c = mp[(int)S[i]];
        pos[c][cnt[c]++] = i;
        for (int d = 0; d < 3; d++) pref[d][i + 1] = pref[d][i] + (d == c);
    }

    int mx = max(cnt[0], max(cnt[1], cnt[2]));
    if (mx > (N + 1) / 2) {
        cout << -1 << "\n";
        return 0;
    }

    int R = cnt[0], G = cnt[1], Y = cnt[2];
    const int INF = 1000000000;

    long long states = 1LL * (R + 1) * (G + 1) * (Y + 1);
    vector<int> dp(states * 3, INF);

    // id of state (r,g,y,last)
    auto id = [&](int r, int g, int y, int last) -> long long {
        return (((1LL * r * (G + 1) + g) * (Y + 1) + y) * 3 + last);
    };

    // Place the first character: p - 0 positions remain before it.
    for (int c = 0; c < 3; c++) {
        if (cnt[c] > 0) {
            int r = (c == 0), g = (c == 1), y = (c == 2);
            dp[id(r, g, y, c)] = pos[c][0];
        }
    }

    for (int r = 0; r <= R; r++) {
        for (int g = 0; g <= G; g++) {
            for (int y = 0; y <= Y; y++) {
                if (r + g + y == 0) continue;
                int used[3] = {r, g, y};
                for (int last = 0; last < 3; last++) {
                    long long base = id(r, g, y, last);
                    int cur = dp[base];
                    if (cur >= INF) continue;
                    for (int c = 0; c < 3; c++) {
                        if (c == last || used[c] >= cnt[c]) continue;
                        int p = pos[c][used[c]];
                        int before = 0;
                        for (int d = 0; d < 3; d++) {
                            int u = used[d];
                            int q = pref[d][p];
                            before += (u < q ? u : q);
                        }
                        int add = p - before;
                        int nr = r + (c == 0);
                        int ng = g + (c == 1);
                        int ny = y + (c == 2);
                        long long nid = id(nr, ng, ny, c);
                        if (cur + add < dp[nid]) dp[nid] = cur + add;
                    }
                }
            }
        }
    }

    int ans = INF;
    for (int c = 0; c < 3; c++) ans = min(ans, dp[id(R, G, Y, c)]);
    if (ans >= INF) ans = -1;
    cout << ans << "\n";
    return 0;
}
