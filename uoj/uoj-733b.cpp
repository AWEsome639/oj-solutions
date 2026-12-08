// UOJ #733 【JOISC2022】复兴计划 / Reconstruction Project
// 算法（相对旧稿 uoj-733d/e 的"反复重建 MST + 分治"是换算法，不是调常数）：
//
// 每条边 e 在 MST(x)（边权 |w-x|，Kruskal 用 (|w-x|, id) 严格序）中出现的 x 集合
// 是一个区间 [L_e, R_e]：
//   L_e = floor((w_e + T_e)/2) + 1 ，T_e = 前缀图（排序后 e 之前的边）中 u,v 的最大瓶颈；
//   R_e = floor((w_e + T'_e)/2)     ，T'_e = 后缀图（e 之后的边）中 u,v 的最小瓶颈；
//   不连通则对应端点取 -inf / +inf。
// 依据：x<w_e 时挡住 e 的是 |w_j-x| < w_e-x 的边，即 w_j > 2x-w_e 的前驱边集；
//       e 被接受 <=> 2x-w_e >= 最大瓶颈。x>w_e 对称。故接受集在 w_e 两侧各自单调。
// 平局处理：取「等距时较小权者优先」的严格序（kruskal 判定不变，成本不变），
//       于是偶数中点恰好只在左式 +1 / 右式不加，公式无 index 分支。
// 瓶颈用"前缀最大生成森林 / 后缀最小生成森林"逐边增量维护：加边成环时
// 被挤出的那条边就是瓶颈边，n<=500 用 BFS 找路径，单次 O(n)。
// 最后询问 X 严格递增，扫描一遍：ans(x) = sum_{active} |w_e-x|，O(1) 摊还每个事件。
//
// 总复杂度 O(n*m + m log m + Q)；旧稿是 ~1e9 次边扫描（分治 + 每次重扫边）。
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <algorithm>

using namespace std;

static const int MAXN = 505;
static const int MAXM = 100005;
static const long long NEG = -(1LL << 60);
static const long long POS = (1LL << 60);

static int N, M, Q;
static int ea[MAXM], eb[MAXM];
static long long ew[MAXM];
static int ordW[MAXM], ordL[MAXM], ordR[MAXM];
static long long Lof[MAXM], Rof[MAXM];

// ---------- 生成森林：双向链表邻接，插/删 O(1) ----------
static int fe[MAXN], fcnt;   // 森林中的边 id
static int fslot[MAXM];      // 边在 fe[] 中的下标，-1 = 不在森林
static int head[MAXN], anxt[2 * MAXM], aprv[2 * MAXM], frm[2 * MAXM];
static int par[MAXN], pare[MAXN], stamp[MAXN], que[MAXN], curStamp;

static inline void linkArc(int idx, int u) {
    frm[idx] = u;
    anxt[idx] = head[u];
    aprv[idx] = -1;
    if (head[u] != -1) aprv[head[u]] = idx;
    head[u] = idx;
}
static inline void unlinkArc(int idx) {
    int u = frm[idx], p = aprv[idx], nx = anxt[idx];
    if (p != -1) anxt[p] = nx;
    else head[u] = nx;
    if (nx != -1) aprv[nx] = p;
}

// 森林里 BFS 找 s->t 路径，找到返回 true；路径信息在 par[]/pare[]
static bool bfsPath(int s, int t) {
    curStamp++;
    stamp[s] = curStamp;
    par[s] = -1;
    int qh = 0, qt = 0;
    que[qt++] = s;
    while (qh < qt) {
        int u = que[qh++];
        if (u == t) return true;
        for (int a = head[u]; a != -1; a = anxt[a]) {
            int v = frm[a ^ 1];  // 弧 a 是 frm[a] -> frm[a^1]
            if (stamp[v] != curStamp) {
                stamp[v] = curStamp;
                par[v] = u;
                pare[v] = a >> 1;
                que[qt++] = v;
            }
        }
    }
    return false;
}

static inline void forestAppend(int e) {
    fslot[e] = fcnt;
    fe[fcnt++] = e;
    linkArc(2 * e, ea[e]);
    linkArc(2 * e + 1, eb[e]);
}
static inline void forestRemove(int e) {
    unlinkArc(2 * e);
    unlinkArc(2 * e + 1);
    int pos = fslot[e];
    int last = fe[--fcnt];
    if (pos < fcnt) {
        fe[pos] = last;
        fslot[last] = pos;
    }
    fslot[e] = -1;
}

// ---------- 快读 / 快写 ----------
static const int IBUF = 1 << 20;
static char ibuf[IBUF];
static int ipos = 0, ilen = 0;
static inline int gc() {
    if (ipos == ilen) {
        ilen = (int)fread(ibuf, 1, IBUF, stdin);
        ipos = 0;
        if (ilen <= 0) return -1;
    }
    return ibuf[ipos++];
}
static inline long long readInt() {
    int c = gc();
    while (c < '0' || c > '9') {
        if (c < 0) return 0;
        c = gc();
    }
    long long x = 0;
    while (c >= '0' && c <= '9') {
        x = x * 10 + (c - '0');
        c = gc();
    }
    return x;
}

static const int OBUF = 1 << 22;
static char obuf[OBUF];
static int opos = 0;
static inline void flushOut() {
    if (opos) {
        fwrite(obuf, 1, opos, stdout);
        opos = 0;
    }
}
static inline void writeNum(long long v) {
    if (opos + 24 > OBUF) flushOut();
    char tmp[24];
    int t = 0;
    if (v == 0) tmp[t++] = '0';
    while (v > 0) {
        tmp[t++] = (char)('0' + (int)(v % 10));
        v /= 10;
    }
    while (t) obuf[opos++] = tmp[--t];
    obuf[opos++] = '\n';
}

int main() {
    N = (int)readInt();
    M = (int)readInt();
    if (N < 2 || N > MAXN || M < 1 || M > MAXM) {
        fprintf(stderr, "limit: N/M\n");
        return 1;
    }
    for (int i = 0; i < M; i++) {
        int a = (int)readInt(), b = (int)readInt();
        if (a < 1 || b > N || a > N || b < 1) {
            fprintf(stderr, "limit: edge idx\n");
            return 1;
        }
        ea[i] = a;
        eb[i] = b;
        ew[i] = readInt();
        if (ew[i] < 1 || ew[i] > 1000000000LL) {
            fprintf(stderr, "limit: W\n");
            return 1;
        }
    }
    Q = (int)readInt();
    if (Q < 1 || Q > 1000000) {
        fprintf(stderr, "limit: Q\n");
        return 1;
    }
    long long *xs = (long long *)malloc((size_t)Q * sizeof(long long));
    if (!xs) return 1;
    for (int j = 0; j < Q; j++) xs[j] = readInt();

    for (int i = 0; i < M; i++) ordW[i] = i;
    sort(ordW, ordW + M, [](int a, int b) {
        if (ew[a] != ew[b]) return ew[a] < ew[b];
        return a < b;
    });
    for (int i = 0; i < M; i++) fslot[i] = -1;
    for (int v = 0; v <= N; v++) head[v] = -1;
    for (int v = 0; v <= N; v++) stamp[v] = 0;
    curStamp = 0;

    // ---- 前缀最大生成森林 => L ----
    fcnt = 0;
    for (int t = 0; t < M; t++) {
        int i = ordW[t];
        if (ea[i] == eb[i]) {  // 自环永不在生成树（题面保证没有，防御）
            Lof[i] = POS;
            continue;
        }
        if (bfsPath(ea[i], eb[i])) {
            long long minw = POS;
            int jmin = -1;
            for (int v = eb[i]; v != ea[i]; v = par[v]) {
                int e = pare[v];
                if (ew[e] < minw) {
                    minw = ew[e];
                    jmin = e;
                }
            }
            Lof[i] = (ew[i] + minw) / 2 + 1;
            forestRemove(jmin);
            forestAppend(i);
        } else {
            Lof[i] = NEG;
            forestAppend(i);
        }
    }

    // ---- 后缀最小生成森林 => R ----
    for (int i = 0; i < M; i++) fslot[i] = -1;
    for (int v = 0; v <= N; v++) head[v] = -1;
    fcnt = 0;
    for (int t = M - 1; t >= 0; t--) {
        int i = ordW[t];
        if (ea[i] == eb[i]) {
            Rof[i] = NEG;
            continue;
        }
        if (bfsPath(ea[i], eb[i])) {
            long long maxw = -1;
            int jmax = -1;
            for (int v = eb[i]; v != ea[i]; v = par[v]) {
                int e = pare[v];
                if (ew[e] > maxw) {
                    maxw = ew[e];
                    jmax = e;
                }
            }
            Rof[i] = (ew[i] + maxw) / 2;
            forestRemove(jmax);
            forestAppend(i);
        } else {
            Rof[i] = POS;
            forestAppend(i);
        }
    }

    // ---- 询问递增扫描 ----
    bool sorted = true;
    for (int j = 1; j < Q; j++)
        if (xs[j] <= xs[j - 1]) {
            sorted = false;
            break;
        }
    if (!sorted) sort(xs, xs + Q);

    for (int i = 0; i < M; i++) ordL[i] = ordR[i] = i;
    sort(ordL, ordL + M, [](int a, int b) { return Lof[a] < Lof[b]; });
    sort(ordR, ordR + M, [](int a, int b) { return Rof[a] < Rof[b]; });

    unsigned char *active = (unsigned char *)calloc((size_t)M, 1);
    if (!active) return 1;
    int pL = 0, pR = 0, pW = 0;
    long long cnt = 0, sumW = 0, cnt1 = 0, sumW1 = 0;

    for (int q = 0; q < Q; q++) {
        long long x = xs[q];
        // (1) 权值指针：已激活且 w<=x 的边从"高位"挪到"低位"
        while (pW < M && ew[ordW[pW]] <= x) {
            int i = ordW[pW];
            if (active[i]) {
                cnt1++;
                sumW1 += ew[i];
            }
            pW++;
        }
        // (2) 激活 L<=x（此刻低位判定直接看 w<=x）
        while (pL < M && Lof[ordL[pL]] <= x) {
            int i = ordL[pL++];
            if (!active[i]) {
                active[i] = 1;
                cnt++;
                sumW += ew[i];
                if (ew[i] <= x) {
                    cnt1++;
                    sumW1 += ew[i];
                }
            }
        }
        // (3) 失活 R<x
        while (pR < M && Rof[ordR[pR]] < x) {
            int i = ordR[pR++];
            if (active[i]) {
                active[i] = 0;
                cnt--;
                sumW -= ew[i];
                if (ew[i] <= x) {
                    cnt1--;
                    sumW1 -= ew[i];
                }
            }
        }
        long long ans = (x * cnt1 - sumW1) + ((sumW - sumW1) - x * (cnt - cnt1));
        writeNum(ans);
    }
    flushOut();
    return 0;
}
