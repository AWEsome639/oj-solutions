// JC15C - Walking Jumper
// N<=1000. Minimal starting oxygen to reach position N+1.
// State (i, c): position i, remaining cooldown c (0 = may jump).
#include <cstdio>
#include <vector>
#include <string>
#include <algorithm>
using namespace std;

int N;
string S;

// Feasibility DP for a given starting oxygen O. Returns max oxygen at end, -1 if unreachable.
int maxOxygen(int O, vector<vector<int>>& dp) {
    for (int i = 0; i <= N + 1; ++i)
        fill(dp[i].begin(), dp[i].end(), -1);
    dp[0][0] = O;
    for (int i = 0; i <= N + 1; ++i) {
        for (int c = 0; c <= N + 1; ++c) {
            int o = dp[i][c];
            if (o < 0) continue;
            // Walk one step
            int ni = i + 1;
            if (ni <= N + 1) {
                int d = (ni >= 1 && ni <= N) ? (S[ni - 1] == '+' ? 1 : -1) : 0;
                int nv = o + d;
                if (nv >= 1) {
                    int nc = max(c - 1, 0);
                    dp[ni][nc] = max(dp[ni][nc], nv);
                }
            }
            // Jump K (only when cooldown == 0). Landing cell nj is entered.
            if (c == 0) {
                for (int K = 1; K <= o; ++K) {
                    int nj = i + K;
                    if (nj > N + 1) break;
                    int d = (nj >= 1 && nj <= N) ? (S[nj - 1] == '+' ? 1 : -1) : 0;
                    int nv = o + d;
                    if (nv >= 1) dp[nj][K] = max(dp[nj][K], nv);
                }
            }
        }
    }
    int best = -1;
    for (int c = 0; c <= N + 1; ++c) best = max(best, dp[N + 1][c]);
    return best;
}

int main() {
    if (scanf("%d", &N) != 1) return 0;
    char buf[1005];
    scanf("%s", buf);
    S = buf;

    vector<vector<int>> dp(N + 2, vector<int>(N + 2, -1));

    // Binary search minimal O
    int lo = 1, hi = N + 1, ans = hi;
    while (lo <= hi) {
        int mid = (lo + hi) / 2;
        if (maxOxygen(mid, dp) >= 1) { ans = mid; hi = mid - 1; }
        else lo = mid + 1;
    }

    // Re-run with optimal O and reconstruct path
    for (int i = 0; i <= N + 1; ++i) fill(dp[i].begin(), dp[i].end(), -1);
    dp[0][0] = ans;
    vector<vector<int>> parI(N + 2, vector<int>(N + 2, -1));
    vector<vector<int>> parC(N + 2, vector<int>(N + 2, -1));
    vector<vector<char>> act(N + 2, vector<char>(N + 2, 0));
    vector<vector<int>> actK(N + 2, vector<int>(N + 2, 0));

    for (int i = 0; i <= N + 1; ++i) {
        for (int c = 0; c <= N + 1; ++c) {
            int o = dp[i][c];
            if (o < 0) continue;
            int ni = i + 1;
            if (ni <= N + 1) {
                int d = (ni >= 1 && ni <= N) ? (S[ni - 1] == '+' ? 1 : -1) : 0;
                int nv = o + d;
                if (nv >= 1) {
                    int nc = max(c - 1, 0);
                    if (nv > dp[ni][nc]) {
                        dp[ni][nc] = nv; parI[ni][nc] = i; parC[ni][nc] = c;
                        act[ni][nc] = 'W'; actK[ni][nc] = 0;
                    }
                }
            }
            if (c == 0) {
                for (int K = 1; K <= o; ++K) {
                    int nj = i + K;
                    if (nj > N + 1) break;
                    int d = (nj >= 1 && nj <= N) ? (S[nj - 1] == '+' ? 1 : -1) : 0;
                    int nv = o + d;
                    if (nv >= 1 && nv > dp[nj][K]) {
                        dp[nj][K] = nv; parI[nj][K] = i; parC[nj][K] = c;
                        act[nj][K] = 'J'; actK[nj][K] = K;
                    }
                }
            }
        }
    }

    int ec = -1;
    for (int c = 0; c <= N + 1; ++c) if (dp[N + 1][c] >= 1) { ec = c; break; }

    vector<string> path;
    int ci = N + 1, cc = ec;
    while (ci != 0) {
        if (act[ci][cc] == 'W') path.push_back("W");
        else path.push_back("J " + to_string(actK[ci][cc]));
        int pi = parI[ci][cc], pc = parC[ci][cc];
        ci = pi; cc = pc;
    }
    reverse(path.begin(), path.end());

    printf("%d\n", ans);
    for (auto& s : path) printf("%s\n", s.c_str());
    return 0;
}
