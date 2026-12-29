#include <bits/stdc++.h>
using namespace std;
struct Nation {
    string name;
    char type;
    long long x, y;
    int q;
};
static int pts(int pos, int r) {
    if (pos <= r) return r - pos + 1;
    return 0;
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    int tc;
    if (!(cin >> tc)) return 0;
    while (tc--) {
        int s;
        cin >> s;
        vector<Nation> nat(s);
        for (int i = 0; i < s; i++) {
            cin >> nat[i].name >> nat[i].type;
            cin >> nat[i].x >> nat[i].y >> nat[i].q;
        }
        int r;
        cin >> r;
        string targetName;
        cin >> targetName;
        int T = -1;
        for (int i = 0; i < s; i++) if (nat[i].name == targetName) T = i;
        int base = 0;
        vector<int> pPos; // initial position of T in each political voter's ballot
        vector<int> qPos; // initial position of T in each quality voter's ballot
        for (int v = 0; v < s; v++) {
            if (v == T) continue;
            if (nat[v].type == 'p') {
                long long dxT = nat[v].x - nat[T].x, dyT = nat[v].y - nat[T].y;
                long long dT = dxT * dxT + dyT * dyT;
                int pos = 1;
                for (int a = 0; a < s; a++) {
                    if (a == v || a == T) continue;
                    long long dx = nat[v].x - nat[a].x, dy = nat[v].y - nat[a].y;
                    long long d = dx * dx + dy * dy;
                    if (d < dT) pos++;
                }
                pPos.push_back(pos);
                base += pts(pos, r);
            } else {
                int qT = nat[T].q;
                int pos = qT;
                if (nat[v].q < qT) pos--;
                qPos.push_back(pos);
                base += pts(pos, r);
            }
        }
        int budget = s - 1;
        const int NEG = -1000000000;
        vector<int> dp(budget + 1, NEG);
        dp[0] = 0;
        for (int pos : pPos) {
            vector<int> ndp(budget + 1, NEG);
            int maxx = min(budget, pos - 1);
            int oldP = pts(pos, r);
            for (int used = 0; used <= budget; used++) {
                if (dp[used] == NEG) continue;
                for (int x = 0; x <= maxx && used + x <= budget; x++) {
                    int gain = pts(pos - x, r) - oldP;
                    int &ref = ndp[used + x];
                    if (dp[used] + gain > ref) ref = dp[used] + gain;
                }
            }
            dp.swap(ndp);
        }
        int ans = 0;
        for (int P = 0; P <= budget; P++) {
            if (dp[P] == NEG) continue;
            int loss = 0;
            for (int pos : qPos) {
                int np = min(s - 1, pos + P);
                loss += pts(pos, r) - pts(np, r);
            }
            int val = base + dp[P] - loss;
            if (val > ans) ans = val;
        }
        cout << ans << '\n';
    }
    return 0;
}
