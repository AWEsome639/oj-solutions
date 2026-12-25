#include <bits/stdc++.h>
using namespace std;
int main() {
    int N, K;
    if (scanf("%d %d", &N, &K) != 2) return 0;
    int B = (int)sqrt((long double)N);
    while ((long long)(B + 1) * (B + 1) <= N) B++;
    while ((long long)B * B > N) B--;
    int B2 = N / (B + 1);
    vector<int> sgSmall(B + 1, 0), sgBig(B2 + 2, 0);
    auto getG = [&](int v) -> int {
        if (v <= B) return sgSmall[v];
        return sgBig[N / v];
    };
    int SZ = 2 * B + 100;
    vector<int> vis(SZ, 0);
    int stamp = 0;
    auto compute = [&](int q) -> int {
        ++stamp;
        int pref = 0;
        vis[0] = stamp;
        int j = 2;
        while (j <= q) {
            int v = q / j;
            int r = q / v;
            int len = r - j + 1;
            int g = getG(v);
            int cand = pref ^ g;
            if (cand < SZ) vis[cand] = stamp;
            if (len & 1) pref ^= g;
            j = r + 1;
        }
        int mex = 0;
        while (mex < SZ && vis[mex] == stamp) mex++;
        return mex;
    };
    for (int q = 1; q <= B; q++) sgSmall[q] = compute(q);
    for (int i = B2; i >= 1; i--) {
        int q = N / i;
        sgBig[i] = compute(q);
    }
    string out;
    for (int qi = 0; qi < K; qi++) {
        int W;
        if (scanf("%d", &W) != 1) break;
        int xr = 0;
        for (int i = 0; i < W; i++) {
            int x;
            scanf("%d", &x);
            int q = N / x;
            xr ^= getG(q);
        }
        out += (xr ? "Yes\n" : "No\n");
    }
    fputs(out.c_str(), stdout);
    return 0;
}
