// LOJ 539 「LibreOJ NOIP Round #1」旅游路线
// 1) 每个点 i 加油后油量 = min(c_i, C)，两次加油之间最多走 cap_i 条边。
//    max-plus 倍增求出 A[i][j] = 从 i 出发、走不超过 cap_i 条边到 j 的最大路程。
//    （"加油时油量已不小于 c_i 则不能加油" 这条限制可忽略：此时加油不增加油量还花钱，必不优。）
// 2) 钱数 q <= n^2，按预算 DP：F[i][b] = 在 i 空箱、预算 b 时能获得的最大路程
//    F[i][b] = 0 (b < p_i)，否则 max_j ( A[i][j] + F[j][b-p_i] )。
// 3) 每次询问二分最小 b 使 F[s][b] >= d，答案 q-b，不存在输出 -1。
#include <cstdio>
#include <cstring>
#include <cstdlib>
#include <algorithm>
#include <vector>
using namespace std;

typedef long long ll;
static const int NEGI = -1000000000;

static char *ibuf;
static size_t ipos, ilen;
static inline ll rd() {
    while (ipos < ilen && (ibuf[ipos] < '0' || ibuf[ipos] > '9') && ibuf[ipos] != '-') ipos++;
    bool neg = false;
    if (ipos < ilen && ibuf[ipos] == '-') { neg = true; ipos++; }
    ll x = 0;
    while (ipos < ilen && ibuf[ipos] >= '0' && ibuf[ipos] <= '9') { x = x * 10 + (ibuf[ipos] - '0'); ipos++; }
    return neg ? -x : x;
}

int main() {
    const size_t BUFSZ = 1u << 26;
    ibuf = (char *)malloc(BUFSZ);
    ilen = fread(ibuf, 1, BUFSZ, stdin);
    ipos = 0;

    int n = (int)rd(), m = (int)rd(), C = (int)rd(), T = (int)rd();
    vector<int> p(n), cap(n);
    for (int i = 0; i < n; i++) { p[i] = (int)rd(); int c = (int)rd(); cap[i] = min(c, C); }

    vector<vector<int>> one(n, vector<int>(n, NEGI));
    for (int i = 0; i < n; i++) one[i][i] = 0;
    for (int e = 0; e < m; e++) {
        int a = (int)rd() - 1, b = (int)rd() - 1, l = (int)rd();
        if (l > one[a][b]) one[a][b] = l;
    }
    // M0 = 至多 1 条边
    vector<vector<int>> M = one;

    // 预算上限
    int maxq = 0;
    vector<int> qs(T), ss(T), ds(T);
    for (int t = 0; t < T; t++) {
        ss[t] = (int)rd() - 1;
        qs[t] = (int)rd();
        ds[t] = (int)rd();
        if (qs[t] > maxq) maxq = qs[t];
    }

    // A[i][j]：从 i 出发走不超过 cap[i] 条边到 j 的最大路程
    vector<vector<int>> A(n, vector<int>(n, NEGI));
    int LOG = 1;
    while ((1LL << LOG) <= (ll)C) LOG++;      // 需要的二进制位
    vector<vector<vector<int>>> Mk(LOG);
    Mk[0] = M;
    for (int k = 1; k < LOG; k++) {
        const vector<vector<int>> &X = Mk[k - 1];
        vector<vector<int>> Y(n, vector<int>(n, NEGI));
        for (int i = 0; i < n; i++) {
            for (int t = 0; t < n; t++) {
                int x = X[i][t];
                if (x == NEGI) continue;
                const int *row = X[t].data();
                int *dst = Y[i].data();
                for (int j = 0; j < n; j++) {
                    int v = row[j];
                    if (v == NEGI) continue;
                    int cand = x + v;
                    if (cand > dst[j]) dst[j] = cand;
                }
            }
        }
        Mk[k] = std::move(Y);
    }
    for (int i = 0; i < n; i++) {
        vector<int> cur(n, NEGI);
        cur[i] = 0;
        int k = 0, c = cap[i];
        while (c > 0) {
            if (c & 1) {
                vector<int> nxt(n, NEGI);
                const vector<vector<int>> &X = Mk[k];
                for (int t = 0; t < n; t++) {
                    int x = cur[t];
                    if (x == NEGI) continue;
                    const int *row = X[t].data();
                    for (int j = 0; j < n; j++) {
                        int v = row[j];
                        if (v == NEGI) continue;
                        int cand = x + v;
                        if (cand > nxt[j]) nxt[j] = cand;
                    }
                }
                cur = std::move(nxt);
            }
            c >>= 1; k++;
        }
        A[i] = std::move(cur);
    }

    // 预算 DP：F[i][b]
    vector<vector<ll>> F(n, vector<ll>(maxq + 1, 0));
    for (int b = 1; b <= maxq; b++) {
        for (int i = 0; i < n; i++) {
            if (b < p[i]) { F[i][b] = 0; continue; }
            int base = b - p[i];
            ll best = 0;
            const int *ai = A[i].data();
            for (int j = 0; j < n; j++) {
                int a = ai[j];
                if (a == NEGI) continue;
                ll cand = (ll)a + F[j][base];
                if (cand > best) best = cand;
            }
            F[i][b] = best;
        }
    }

    // 回答询问
    char *out = (char *)malloc((size_t)T * 24 + 16);
    size_t outn = 0;
    for (int t = 0; t < T; t++) {
        int s = ss[t], q = qs[t], d = ds[t];
        int lo = 0, hi = q, ansb = -1;
        while (lo <= hi) {
            int mid = (lo + hi) >> 1;
            if (F[s][mid] >= (ll)d) { ansb = mid; hi = mid - 1; }
            else lo = mid + 1;
        }
        if (ansb < 0) {
            out[outn++] = '-'; out[outn++] = '1'; out[outn++] = '\n';
        } else {
            long long v = (long long)q - ansb;
            char tmp[24]; int tn = 0;
            if (v == 0) tmp[tn++] = '0';
            while (v > 0) { tmp[tn++] = char('0' + v % 10); v /= 10; }
            while (tn > 0) out[outn++] = tmp[--tn];
            out[outn++] = '\n';
        }
    }
    fwrite(out, 1, outn, stdout);
    return 0;
}
