#include <bits/stdc++.h>
using namespace std;

// ABC320 C: three reels of period M over digits. At each integer second we may
// press at most one button. Fix the target digit d and the order in which the
// three reels are stopped. For a fixed order, greedily stop each reel at the
// earliest time strictly after the previous stop at which it shows d; delaying
// can never help. Try all 10 digits and all 6 orders.
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int M;
    string S[3];
    if (!(cin >> M >> S[0] >> S[1] >> S[2])) return 0;
    const int INF = 1e9;
    int ans = INF;
    for (char d = '0'; d <= '9'; ++d) {
        bool has = true;
        for (int r = 0; r < 3; ++r)
            if (S[r].find(d) == string::npos) has = false;
        if (!has) continue;
        vector<int> perm = {0, 1, 2};
        do {
            long long t = -1;
            bool ok = true;
            for (int k = 0; k < 3; ++k) {
                int r = perm[k];
                long long nt = t + 1;
                bool found = false;
                for (int step = 0; step < M; ++step) {
                    if (S[r][(int)(nt % M)] == d) { found = true; break; }
                    ++nt;
                }
                if (!found) { ok = false; break; }
                t = nt;
            }
            if (ok) ans = min(ans, (int)t);
        } while (next_permutation(perm.begin(), perm.end()));
    }
    cout << (ans == INF ? -1 : ans) << '\n';
    return 0;
}
