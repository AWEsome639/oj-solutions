#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false); cin.tie(nullptr);
    int T, F; cin >> T >> F;
    vector<vector<int>> games(T);
    int maxH = 0;
    for (int t = 0; t < T; t++) {
        int N; cin >> N;
        games[t].resize(N);
        for (int i = 0; i < N; i++) { cin >> games[t][i]; maxH = max(maxH, games[t][i]); }
    }
    vector<int> sg(maxH + 2, 0);
    for (int x = F; x <= maxH; x++) {
        vector<char> seen(128, 0);
        for (int M = 2; M <= x; ) {
            int q = x / M;
            int R = x / q;
            if (R > x) R = x;
            int upto = min(R, M + 1);
            for (int mm = M; mm <= upto; mm++) {
                int qq = x / mm;
                int r = x - mm * qq;
                int g = 0;
                if (r & 1) g ^= sg[qq + 1];
                if ((mm - r) & 1) g ^= sg[qq];
                if (g < 128) seen[g] = 1;
            }
            M = R + 1;
        }
        int mex = 0;
        while (mex < 128 && seen[mex]) mex++;
        sg[x] = mex;
    }
    for (int t = 0; t < T; t++) {
        int x = 0;
        for (int h : games[t]) x ^= sg[h];
        cout << (x != 0 ? 1 : 0);
        cout << (t + 1 == T ? '\n' : ' ');
    }
    return 0;
}
// Time: O(H sqrt H), Memory: O(H)
