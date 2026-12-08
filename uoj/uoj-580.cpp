// UOJ #580 【NOIP2020】排水系统
// 拓扑序推流；每个结点存既约分数 num/den，__int128 足够。
// 依据题面保证：任一接收口 -> 任一最终排水口至多经过 10 个中间结点，
// 且 0 <= d_i <= 5，故每层分母均为 <=11 个 {1,2,3,4,5} 之积的约数，
// 所有分母整除 60^11 ≈ 3.63e19，分子 <= m*den <= 3.7e20，均在 2^128 内。
#include <cstdio>
#include <cstdint>
#include <cstring>

typedef unsigned __int128 u128;
typedef long long ll;

static inline u128 gcd128(u128 a, u128 b) {
    while (b) { u128 t = a % b; a = b; b = t; }
    return a;
}

static char outbuf[1 << 22];
static int outpos = 0;

static void write128(u128 x) {
    if (!x) { outbuf[outpos++] = '0'; return; }
    char tmp[48];
    int k = 0;
    while (x) { tmp[k++] = (char)('0' + (int)(x % 10)); x /= 10; }
    while (k) outbuf[outpos++] = tmp[--k];
}

const int MAXN = 100005;
const int MAXE = 500005;

static int head[MAXN], nxt[MAXE], to_[MAXE], ecnt;
static int deg[MAXN], indeg[MAXN];
static u128 num[MAXN], den[MAXN];
static int order[MAXN], q[MAXN];

int main() {
    int n, m;
    if (scanf("%d %d", &n, &m) != 2) return 0;
    memset(head, -1, sizeof(int) * (n + 2));
    ecnt = 0;
    for (int i = 1; i <= n; i++) {
        int d;
        if (scanf("%d", &d) != 1) return 0;
        deg[i] = d;
        for (int k = 0; k < d; k++) {
            int v;
            if (scanf("%d", &v) != 1) return 0;
            to_[ecnt] = v;
            nxt[ecnt] = head[i];
            head[i] = ecnt++;
            indeg[v]++;
        }
    }
    // 拓扑排序（图上无环），入度 0 的结点先出队
    int qh = 0, qt = 0, cnt = 0;
    for (int i = 1; i <= n; i++)
        if (indeg[i] == 0) q[qt++] = i;
    while (qh < qt) {
        int u = q[qh++];
        order[cnt++] = u;
        for (int e = head[u]; e != -1; e = nxt[e])
            if (--indeg[to_[e]] == 0) q[qt++] = to_[e];
    }
    // 接收口 1..m：各 1 吨
    for (int i = 1; i <= m; i++) { num[i] = 1; den[i] = 1; }

    for (int idx = 0; idx < cnt; idx++) {
        int u = order[idx];
        if (deg[u] == 0) continue;          // 最终排水口
        u128 a = num[u], b = den[u];
        if (a == 0) continue;               // 无水可流
        for (int e = head[u]; e != -1; e = nxt[e]) {
            // a/b 均分给 deg[u] 份: (a/b)/d = a/(b*d)，先约掉 gcd(a,d)
            u128 d = (u128)deg[u];
            u128 g = gcd128(a, d);
            u128 an = a / g, ad = d / g;    // 单份 = an/(b*ad)
            u128 bn = an, bd = b * ad;      // 原 b 与 ad 互素? 不保证，但后续加法会约
            {
                u128 g2 = gcd128(bn, bd);
                bn /= g2; bd /= g2;
            }
            int v = to_[e];
            // 累加 num[v]/den[v] + bn/bd
            u128 cn = num[v], cd = den[v];
            if (cn == 0) { num[v] = bn; den[v] = bd; continue; }
            u128 g3 = gcd128(cd, bd);
            u128 cd1 = cd / g3, bd1 = bd / g3;      // lcm = cd1*bd
            u128 nn = cn * bd1 + bn * cd1;
            u128 dd = cd1 * bd;
            u128 g4 = gcd128(nn, dd);
            if (g4) { nn /= g4; dd /= g4; }
            num[v] = nn; den[v] = dd;
        }
    }
    for (int i = 1; i <= n; i++) {
        if (deg[i] != 0) continue;
        if (num[i] == 0) { write128(0); outbuf[outpos++] = ' '; write128(1); }
        else { write128(num[i]); outbuf[outpos++] = ' '; write128(den[i]); }
        outbuf[outpos++] = '\n';
        if (outpos > (1 << 22) - 128) { fwrite(outbuf, 1, outpos, stdout); outpos = 0; }
    }
    fwrite(outbuf, 1, outpos, stdout);
    return 0;
}
