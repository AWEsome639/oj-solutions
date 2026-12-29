#include <bits/stdc++.h>
using namespace std;
int N, K;
vector<int> masks;
vector<int> sol;
int colUsed[16];
bool checkRow(int mid, int up, int down) {
    for (int c = 0; c < N; c++) {
        if ((mid >> (N - 1 - c)) & 1) continue;
        bool ok = false;
        if (c > 0 && ((mid >> (N - c)) & 1) == 0) ok = true;
        if (!ok && c + 1 < N && ((mid >> (N - 2 - c)) & 1) == 0) ok = true;
        if (!ok && up >= 0 && ((up >> (N - 1 - c)) & 1) == 0) ok = true;
        if (!ok && down >= 0 && ((down >> (N - 1 - c)) & 1) == 0) ok = true;
        if (!ok) return false;
    }
    return true;
}
bool dfs(int r) {
    if (r == N) {
        int up = (N >= 2) ? sol[N - 2] : -1;
        return checkRow(sol[N - 1], up, -1);
    }
    int d1 = N - 1 - r; // bit pos of main diag cell (r,r)
    int d2 = r;         // bit pos of anti diag cell (r,N-1-r)
    for (size_t mi = 0; mi < masks.size(); mi++) {
        int m = masks[mi];
        if ((m >> d1) & 1) continue;
        if ((m >> d2) & 1) continue;
        bool ok = true;
        for (int c = 0; c < N; c++) {
            if ((m >> (N - 1 - c)) & 1) {
                if (colUsed[c] + 1 > K) { ok = false; break; }
            }
        }
        if (!ok) continue;
        for (int c = 0; c < N; c++) {
            int used = colUsed[c] + (((m >> (N - 1 - c)) & 1) ? 1 : 0);
            int remaining = N - 1 - r;
            if (used + remaining < K) { ok = false; break; }
        }
        if (!ok) continue;
        if (r >= 1) {
            int up = (r >= 2) ? sol[r - 2] : -1;
            if (!checkRow(sol[r - 1], up, m)) continue;
        }
        for (int c = 0; c < N; c++) if ((m >> (N - 1 - c)) & 1) colUsed[c]++;
        sol[r] = m;
        if (dfs(r + 1)) return true;
        for (int c = 0; c < N; c++) if ((m >> (N - 1 - c)) & 1) colUsed[c]--;
    }
    return false;
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    int first = 1;
    while (cin >> N) {
        if (N == 0) break;
        cin >> K;
        masks.clear();
        for (int m = 0; m < (1 << N); m++) {
            if (__builtin_popcount((unsigned)m) == K) masks.push_back(m);
        }
        sol.assign(N, 0);
        memset(colUsed, 0, sizeof(colUsed));
        bool found = dfs(0);
        if (!first) cout << "\n";
        first = 0;
        if (found) {
            for (int r = 0; r < N; r++) {
                for (int c = 0; c < N; c++) {
                    if (c) cout << ' ';
                    cout << (((sol[r] >> (N - 1 - c)) & 1) ? 1 : 0);
                }
                cout << "\n";
            }
        }
    }
    return 0;
}
