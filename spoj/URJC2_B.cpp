#include <bits/stdc++.h>
using namespace std;
int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;
    string out;
    while (T--) {
        int N, K;
        scanf("%d %d", &N, &K);
        vector<vector<int>> darts(N, vector<int>(K));
        for (int i = 0; i < N; ++i)
            for (int j = 0; j < K; ++j) scanf("%d", &darts[i][j]);
        vector<int> score(N, 301), ptr(N, 0);
        int winner = -1;
        while (winner == -1) {
            bool any = false;
            for (int i = 0; i < N && winner == -1; ++i) {
                if (ptr[i] >= K) continue;
                any = true;
                int start = score[i];
                for (int d = 0; d < 3; ++d) {
                    if (ptr[i] >= K) break;
                    int x = darts[i][ptr[i]++];
                    if (score[i] - x < 0) { score[i] = start; break; }
                    score[i] -= x;
                    if (score[i] == 0) { winner = i; break; }
                }
            }
            if (!any) break;
        }
        if (winner == -1) out += "TIE\n";
        else { out += to_string(winner + 1); out.push_back('\n'); }
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
