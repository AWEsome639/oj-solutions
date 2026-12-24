#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N, M;
    if (!(cin >> N >> M)) return 0;
    vector<string> S(N), T(M);
    for (int i = 0; i < N; ++i) cin >> S[i];
    for (int i = 0; i < M; ++i) cin >> T[i];
    for (int a = 0; a + M <= N; ++a)
        for (int b = 0; b + M <= N; ++b) {
            bool ok = true;
            for (int i = 0; i < M && ok; ++i)
                for (int j = 0; j < M; ++j)
                    if (S[a + i][b + j] != T[i][j]) { ok = false; break; }
            if (ok) { cout << (a + 1) << " " << (b + 1) << "\n"; return 0; }
        }
    return 0;
}
