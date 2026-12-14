#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
const int MAXC = 400005;
const int LOG = 19;

int chainCnt = 0;
ll baseLabel[MAXC];
int chainLen[MAXC];
ll depthBase[MAXC];
int topCh[MAXC];
int topOff[MAXC];
int ad[MAXC]; // auxiliary depth (chain hops to root)
int anc[LOG][MAXC];
int ancOff[LOG][MAXC]; // landing offset after 2^j chain hops

int resolve(ll x) {
    int lo = 0, hi = chainCnt - 1;
    while (lo < hi) {
        int mid = (lo + hi + 1) >> 1;
        if (baseLabel[mid] <= x) lo = mid;
        else hi = mid - 1;
    }
    return lo;
}

// ancestor of node (ch, off) whose depth is exactly L
ll liftTo(int ch, int off, ll L) {
    while (true) {
        ll d = depthBase[ch] + off;
        if (d == L) return baseLabel[ch] + off;
        if (off >= d - L) return baseLabel[ch] + off - (d - L);
        // cross current chain upward
        ch = topCh[ch];
        off = topOff[ch];
    }
}

// landing node in chain lc when climbing from chain cur (initial offset off)
pair<int,int> climbToChain(int cur, int off, int lc) {
    for (int j = LOG - 1; j >= 0; j--) {
        int a = anc[j][cur];
        if (a == -1) continue;
        if (ad[a] >= ad[lc]) {
            off = ancOff[j][cur];
            cur = a;
        }
    }
    return {cur, off};
}

int lcaChain(int c1, int c2) {
    if (ad[c1] < ad[c2]) swap(c1, c2);
    int diff = ad[c1] - ad[c2];
    for (int j = 0; j < LOG; j++)
        if (diff >> j & 1) c1 = anc[j][c1];
    if (c1 == c2) return c1;
    for (int j = LOG - 1; j >= 0; j--)
        if (anc[j][c1] != anc[j][c2]) {
            c1 = anc[j][c1];
            c2 = anc[j][c2];
        }
    return anc[0][c1];
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    baseLabel[0] = 1;
    chainLen[0] = 1;
    depthBase[0] = 1;
    topCh[0] = -1;
    topOff[0] = 0;
    ad[0] = 0;
    anc[0][0] = -1;
    ancOff[0][0] = 0;
    chainCnt = 1;
    ll nextLabel = 2;

    int q;
    cin >> q;
    while (q--) {
        char op;
        int u, v;
        cin >> op >> u;
        if (op == 'P') {
            int s;
            cin >> s;
            int cu = resolve(u);
            int ou = (int)(u - baseLabel[cu]);
            ll du = depthBase[cu] + ou;
            int c = chainCnt++;
            baseLabel[c] = nextLabel;
            chainLen[c] = s;
            depthBase[c] = du + 1;
            topCh[c] = cu;
            topOff[c] = ou;
            ad[c] = ad[cu] + 1;
            anc[0][c] = cu;
            ancOff[0][c] = ou;
            for (int j = 1; j < LOG; j++) {
                int p = anc[j-1][c];
                if (p == -1) { anc[j][c] = -1; ancOff[j][c] = 0; }
                else {
                    anc[j][c] = anc[j-1][p];
                    ancOff[j][c] = ancOff[j-1][p];
                }
            }
            nextLabel += s;
        } else {
            cin >> v;
            int cu = resolve(u), ou = (int)(u - baseLabel[cu]);
            int cv = resolve(v), ov = (int)(v - baseLabel[cv]);
            ll du = depthBase[cu] + ou;
            ll dv = depthBase[cv] + ov;

            int lc = lcaChain(cu, cv);
            int lOff;
            if (cu == cv) {
                lOff = min(ou, ov);
            } else {
                auto pa = climbToChain(cu, ou, lc);
                auto pb = climbToChain(cv, ov, lc);
                lOff = min(pa.second, pb.second);
            }
            ll lcaDepth = depthBase[lc] + lOff;

            ll d = du + dv - 2 * lcaDepth;
            ll k = d / 2;
            ll ans;
            if (k <= du - lcaDepth) {
                ans = liftTo(cu, ou, du - k);
            } else {
                ans = liftTo(cv, ov, dv - (d - k));
            }
            cout << ans << '\n';
            cout.flush();
        }
    }
    return 0;
}
