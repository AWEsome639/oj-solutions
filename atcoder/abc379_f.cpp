#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main(){
    int N, Q;
    scanf("%d %d", &N, &Q);
    vector<int> H(N + 1);
    for (int i = 1; i <= N; i++) scanf("%d", &H[i]);
    // nxt[i]: smallest j>i with H[j] > H[i]
    vector<int> nxt(N + 2, 0);
    vector<int> stk;
    for (int i = N; i >= 1; i--) {
        while (!stk.empty() && H[stk.back()] < H[i]) stk.pop_back();
        nxt[i] = stk.empty() ? 0 : stk.back();
        stk.push_back(i);
    }
    // chainLen
    vector<int> cl(N + 2, 0);
    for (int i = N; i >= 1; i--) cl[i] = 1 + (nxt[i] ? cl[nxt[i]] : 0);
    const int LOG = 19;
    vector<vector<int>> up(LOG, vector<int>(N + 2, 0));
    for (int i = 1; i <= N; i++) up[0][i] = nxt[i];
    for (int k = 1; k < LOG; k++)
        for (int i = 1; i <= N; i++) up[k][i] = up[k - 1][up[k - 1][i]];
    // sparse table for range max
    int LOGM = 1;
    while ((1 << LOGM) <= N) LOGM++;
    vector<vector<int>> sp(LOGM, vector<int>(N + 1, 0));
    for (int i = 1; i <= N; i++) sp[0][i] = H[i];
    for (int k = 1; k < LOGM; k++)
        for (int i = 1; i + (1 << k) - 1 <= N; i++)
            sp[k][i] = max(sp[k - 1][i], sp[k - 1][i + (1 << (k - 1))]);
    auto rangeMax = [&](int l, int r) -> int {
        if (l > r) return 0;
        int k = 31 - __builtin_clz((unsigned)(r - l + 1));
        return max(sp[k][l], sp[k][r - (1 << k) + 1]);
    };
    string out;
    char buf[32];
    for (int qi = 0; qi < Q; qi++) {
        int l, r;
        scanf("%d %d", &l, &r);
        int T = rangeMax(l + 1, r);
        int cnt = 0;
        int p = r + 1;
        if (p <= N) {
            int total = cl[p];
            int steps = 0;
            int cur = p;
            for (int k = LOG - 1; k >= 0; k--) {
                int nx = up[k][cur];
                if (nx != 0 && H[nx] <= T) { steps += (1 << k); cur = nx; }
            }
            if (H[cur] <= T) steps++;
            cnt = total - steps;
        }
        snprintf(buf, sizeof(buf), "%d\n", cnt);
        out += buf;
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
