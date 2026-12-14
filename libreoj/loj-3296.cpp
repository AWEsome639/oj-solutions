#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N, S, G;
    cin >> N >> S >> G;
    vector<string> note(N);
    for (int i = 0; i < N; i++) cin >> note[i];
    vector<vector<char>> compat(N, vector<char>(N, 0));
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            int d = 0;
            for (int k = 0; k < S; k++) if (note[i][k] != note[j][k]) d++;
            compat[i][j] = (d <= G);
        }
    }
    int L;
    cin >> L;
    vector<int> mel(L);
    for (int i = 0; i < L; i++) { cin >> mel[i]; mel[i]--; }

    const int INF = 1e9;
    vector<int> prev(N, INF), cur(N, INF);
    vector<vector<unsigned char>> par(L, vector<unsigned char>(N, 255));

    for (int j = 0; j < N; j++) prev[j] = (j != mel[0]);

    for (int i = 1; i < L; i++) {
        int a = -1, b = -1;
        for (int j = 0; j < N; j++) {
            if (a == -1 || prev[j] < prev[a]) { b = a; a = j; }
            else if (b == -1 || prev[j] < prev[b]) { b = j; }
        }
        for (int j = 0; j < N; j++) {
            int best = INF, bestFrom = -1;
            if (a != -1 && compat[a][j]) { best = prev[a]; bestFrom = a; }
            if (b != -1 && compat[b][j] && prev[b] < best) { best = prev[b]; bestFrom = b; }
            if (best == INF) {
                for (int p = 0; p < N; p++) {
                    if (compat[p][j] && prev[p] < best) { best = prev[p]; bestFrom = p; }
                }
            }
            cur[j] = best + (j != mel[i] ? 1 : 0);
            par[i][j] = (unsigned char)bestFrom;
        }
        prev.swap(cur);
    }

    int end = 0;
    for (int j = 1; j < N; j++) if (prev[j] < prev[end]) end = j;
    cout << prev[end] << "\n";
    vector<int> ans(L);
    int curNote = end;
    for (int i = L - 1; i >= 0; i--) {
        ans[i] = curNote + 1;
        if (i > 0) curNote = par[i][curNote];
    }
    for (int i = 0; i < L; i++) cout << ans[i] << (i + 1 == L ? "\n" : " ");
    return 0;
}
// Time: O(L*N^2 + N^2*S), Memory: O(L*N + N^2)
