#include <bits/stdc++.h>
using namespace std;
int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;
    string out;
    while (T--) {
        int K, H, N;
        scanf("%d %d %d", &K, &H, &N);
        vector<vector<int>> pref(K, vector<int>(N + 1, 0));
        for (int i = 0; i < K; ++i) {
            for (int j = 1; j <= N; ++j) {
                int x;
                scanf("%d", &x);
                pref[i][j] = pref[i][j - 1] + x;
            }
        }
        int Q;
        scanf("%d", &Q);
        for (int q = 0; q < Q; ++q) {
            int Ds, De;
            scanf("%d %d", &Ds, &De);
            int stressed = 0;
            for (int i = 0; i < K; ++i) {
                int sum = pref[i][De] - pref[i][Ds - 1];
                if (sum > H) ++stressed;
            }
            out += to_string(stressed) + " - " + to_string(K - stressed) + "\n";
        }
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
