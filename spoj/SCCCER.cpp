#include <bits/stdc++.h>
using namespace std;

// SCCCER - Soccer Ceremony
// N<=20, 4 teams. Rearrange players so no 3 consecutive seats share a team.
// Minimize moved players = N - max position matches kept by a valid arrangement.
// DP: position i, last color (4 = none), current run length, remaining counts.

int N;
vector<int> S;
map<tuple<int,int,int,int,int,int>,int> memo;

int dfs(int i, int last, int run, int r0, int r1, int r2, int r3) {
    if (i == N) return 0;
    auto key = make_tuple(last, run, r0, r1, r2, r3);
    auto it = memo.find(key);
    if (it != memo.end()) return it->second;
    int rem[4] = {r0, r1, r2, r3};
    int best = INT_MIN;
    for (int x = 0; x < 4; x++) {
        if (rem[x] == 0) continue;
        if (x == last && run == 2) continue;
        int nrun = (x == last) ? run + 1 : 1;
        rem[x]--;
        int sub = dfs(i + 1, x, nrun, rem[0], rem[1], rem[2], rem[3]);
        rem[x]++;
        if (sub != INT_MIN) best = max(best, (x == S[i] ? 1 : 0) + sub);
    }
    memo[key] = best;
    return best;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    cin >> T;
    while (T--) {
        string raw;
        cin >> N >> raw;
        int rem[4] = {0, 0, 0, 0};
        S.assign(N, 0);
        for (int i = 0; i < N; i++) {
            int c;
            if (raw[i] == 'C') c = 0;
            else if (raw[i] == 'P') c = 1;
            else if (raw[i] == 'N') c = 2;
            else c = 3;
            S[i] = c;
            rem[c]++;
        }
        memo.clear();
        int best = dfs(0, 4, 0, rem[0], rem[1], rem[2], rem[3]);
        if (best == INT_MIN) cout << -1 << "\n";
        else cout << N - best << "\n";
    }
    return 0;
}
