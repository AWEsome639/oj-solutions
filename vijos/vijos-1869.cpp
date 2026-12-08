// Vijos P1869 电路板 (SDOI2014)
// 轮廓线（插头）DP：最短总长 + 方案数 mod 25619849。
//
// 题意模型（两个样例已逐字节验证）：
//   * 0 = 空格子；1 = 障碍，任何线都不能碰它。
//   * k 组点对，每组用一条路径连通；不同路径不能共边；可以共格子，但同一格内各线的
//     配对必须平面不交叉（{N,S} 与 {W,E} 同时出现非法）。
//   * 被元件占据的“接口”格子：该格的每个接口恰好引出一条边，其它线不得穿过该格。
//   * 代价 = 用到的边数。
//
// 状态压缩依据：已处理区域的每个连通分量都是一条链（内部格度数 2、接口格度数 1），
// 故恰有两个端点，端点只能是“接口”或“跨轮廓插头”。于是
//     · 已接上接口的链：1 接口 + 1 插头 => 恰好 1 个插头，插头带它的点对号；
//     · 尚未碰到接口的链：2 个插头，点对归属此刻无关，记 wildcard，等它接上接口时
//       再定性（这条“延后定性”把状态数压掉一个数量级）。
// 同一点对的两条链分别长在它的两个接口上，所以“同点对号的两个插头”必为不同链，
// 合并即该点对连通完成；wildcard 必以同 id 出现两次（同一条链的两端）。
//
// 状态编码：单个 u64。每 4 bit 一个插头槽（共 C+1 槽：0..C-1 竖向、C 为左插头）
//   0 = 空 | 1..K = 该点对的链 | K+1..K+5 = wildcard（按槽序首次出现规范化）
//   末尾 K bit = 已完成的点对集合。
#include <cstdio>
#include <cstring>
#include <cstdlib>
#include <cstdint>
#include <algorithm>
using namespace std;

typedef uint64_t u64;
typedef uint32_t u32;

static const int MOD = 25619849;
static const u64 EMPTY_KEY = ~0ULL;
static const u32 CNT_MASK = (1u << 25) - 1;

static int R, C, K, NS;            /* 行、列、点对数、插头槽数 = C+1 */
static int blocked[10][10];
static int termMask[10][10];
static int termPop[10][10];

/* ---------- 平铺开放寻址哈希表：按占用表迭代/清理 ---------- */
struct HMap {
    u64* key;
    u32* val;
    u32* occ;
    size_t cap, mask, cnt;
};
static HMap M[2];

static inline u64 mix64(u64 x) {
    x += 0x9e3779b97f4a7c15ULL;
    x = (x ^ (x >> 30)) * 0xbf58476d1ce4e5b9ULL;
    x = (x ^ (x >> 27)) * 0x94d049bb133111ebULL;
    return x ^ (x >> 31);
}
static void hInit(HMap& m, size_t cap) {
    m.cap = cap; m.mask = cap - 1; m.cnt = 0;
    m.key = (u64*)malloc(cap * sizeof(u64));
    m.val = (u32*)malloc(cap * sizeof(u32));
    m.occ = (u32*)malloc(cap * sizeof(u32));
    memset(m.key, 0xFF, cap * sizeof(u64));
}
static void hFree(HMap& m) { free(m.key); free(m.val); free(m.occ); m.key = NULL; m.val = NULL; m.occ = NULL; }
static void hClear(HMap& m) {
    for (size_t i = 0; i < m.cnt; i++) m.key[m.occ[i]] = EMPTY_KEY;
    m.cnt = 0;
}
static void hGrow(HMap& m) {
    HMap t;
    hInit(t, m.cap * 2);
    for (size_t i = 0; i < m.cnt; i++) {
        size_t idx = m.occ[i];
        size_t p = (size_t)(mix64(m.key[idx]) & t.mask);
        while (t.key[p] != EMPTY_KEY) p = (p + 1) & t.mask;
        t.key[p] = m.key[idx];
        t.val[p] = m.val[idx];
        t.occ[t.cnt++] = (u32)p;
    }
    hFree(m);
    m = t;
}
static inline void hAdd(HMap& m, u64 code, int len, int cnt) {
    if ((m.cnt + 1) * 10 >= m.cap * 6) hGrow(m);
    size_t idx = (size_t)(mix64(code) & m.mask);
    for (;;) {
        u64 k = m.key[idx];
        if (k == EMPTY_KEY) {
            m.key[idx] = code;
            m.val[idx] = (u32)(((u32)len << 25) | (u32)cnt);
            m.occ[m.cnt++] = (u32)idx;
            return;
        }
        if (k == code) {
            u32 v = m.val[idx];
            int ol = (int)(v >> 25);
            int oc = (int)(v & CNT_MASK);
            if (len < ol) m.val[idx] = (u32)(((u32)len << 25) | (u32)cnt);
            else if (len == ol) {
                int sum = oc + cnt;
                if (sum >= MOD) sum -= MOD;
                m.val[idx] = (u32)(((u32)ol << 25) | (u32)sum);
            }
            return;
        }
        idx = (idx + 1) & m.mask;
    }
}

/* ---------- 状态编解码 ---------- */
static inline void decode(u64 code, int* s) {
    for (int i = 0; i < NS; i++) s[i] = (int)((code >> (4 * i)) & 15ULL);
}
static inline u64 enc(const int* s, int comp) {
    u64 c = 0;
    for (int i = 0; i < NS; i++) c |= (u64)(u32)s[i] << (4 * i);
    return c | ((u64)(u32)comp << (4 * NS));
}
static inline void canon(int* s) {
    int mp[16];
    for (int i = 0; i < 16; i++) mp[i] = 0;
    int nxt = K + 1;
    for (int i = 0; i < NS; i++) {
        int v = s[i];
        if (v > K) {
            if (!mp[v]) mp[v] = nxt++;
            s[i] = mp[v];
        }
    }
}
static inline int freshWild(const int* s) {
    int mx = K;
    for (int i = 0; i < NS; i++) if (s[i] > mx) mx = s[i];
    return mx + 1;
}

int main() {
    static int g[10][10];
    static int T1r[10], T1c[10], T2r[10], T2c[10];
    static int s[10], t[10], rlf[2], rlt[2];

    hInit(M[0], 1 << 12);
    hInit(M[1], 1 << 12);

    while (true) {
        int n, m, k;
        if (scanf("%d %d %d", &n, &m, &k) != 3) break;
        if (n == 0 && m == 0 && k == 0) break;
        for (int r = 0; r < m; r++)
            for (int c = 0; c < n; c++) scanf("%d", &g[r][c]);

        int px[10], py[10], qx[10], qy[10];
        bool bad = false;
        for (int i = 0; i < k; i++) {
            if (scanf("%d %d %d %d", &px[i], &py[i], &qx[i], &qy[i]) != 4) { bad = true; break; }
            if (px[i] == qx[i] && py[i] == qy[i]) bad = true;
            if (px[i] < 0 || px[i] >= m || py[i] < 0 || py[i] >= n ||
                qx[i] < 0 || qx[i] >= m || qy[i] < 0 || qy[i] >= n) bad = true;
            else if (g[px[i]][py[i]] != 0 || g[qx[i]][qy[i]] != 0) bad = true;
        }
        if (bad) { printf("-1 0\n"); continue; }
        if (k == 0) { printf("0 1\n"); continue; }

        /* 列数取较小者，减少插头槽 */
        if (n <= m) {
            R = m; C = n;
            for (int r = 0; r < R; r++)
                for (int c = 0; c < C; c++) blocked[r][c] = g[r][c];
            for (int i = 0; i < k; i++) {
                T1r[i] = px[i]; T1c[i] = py[i];
                T2r[i] = qx[i]; T2c[i] = qy[i];
            }
        } else {
            R = n; C = m;
            for (int r = 0; r < R; r++)
                for (int c = 0; c < C; c++) blocked[r][c] = g[c][r];
            for (int i = 0; i < k; i++) {
                T1r[i] = py[i]; T1c[i] = px[i];
                T2r[i] = qy[i]; T2c[i] = qx[i];
            }
        }
        K = k;
        NS = C + 1;
        for (int r = 0; r < R; r++)
            for (int c = 0; c < C; c++) termMask[r][c] = 0;
        bool selfLoop = false;
        for (int i = 0; i < k; i++) {
            if (T1r[i] == T2r[i] && T1c[i] == T2c[i]) selfLoop = true;
            termMask[T1r[i]][T1c[i]] |= 1 << i;
            termMask[T2r[i]][T2c[i]] |= 1 << i;
        }
        if (selfLoop) { printf("-1 0\n"); continue; }
        for (int r = 0; r < R; r++)
            for (int c = 0; c < C; c++) {
                int pc = 0, x = termMask[r][c];
                while (x) { pc += x & 1; x >>= 1; }
                termPop[r][c] = pc;
            }

        const int fullComp = (1 << k) - 1;
        int curId = 0;
        hClear(M[0]);
        hAdd(M[0], 0, 0, 1);

        for (int r = 0; r < R; r++) {
            for (int c = 0; c < C; c++) {
                HMap& cm = M[curId];
                HMap& nm = M[curId ^ 1];
                hClear(nm);
                const int shc = 4 * c, shC = 4 * C;
                const int tmask = termMask[r][c];
                const bool canD = (r + 1 < R);
                const bool canR = (c + 1 < C);
                const u64 clearMask = (~(15ULL << shc)) & (~(15ULL << shC)) & (~(1023ULL << (4 * NS)));

                for (size_t q0 = 0; q0 < cm.cnt; q0++) {
                    const size_t slot = cm.occ[q0];
                    const u64 code = cm.key[slot];
                    const u32 v = cm.val[slot];
                    const int len = (int)(v >> 25);
                    const int cnt = (int)(v & CNT_MASK);
                    const int comp = (int)((code >> (4 * NS)) & 1023ULL);
                    const int U = (int)((code >> shc) & 15ULL);
                    const int L = (int)((code >> shC) & 15ULL);
                    const u64 base = code & clearMask;      /* 槽 c/C 与 comp 字段清零 */

                    if (blocked[r][c]) {
                        if (U || L) continue;
                        hAdd(nm, code, len, cnt);
                        continue;
                    }
                    if (comp == fullComp) {
                        if (U || L) continue;              /* 有开口却无接口可接 -> 必成环 */
                        hAdd(nm, code, len, cnt);
                        continue;
                    }

                    decode(code, s);
                    bool hasWild = false;
                    for (int i = 0; i < NS; i++) if (s[i] > K) { hasWild = true; break; }

                    /* 每次转移：设 comp2 / vc / vR / (rlf,rlt,nrl) / add，然后 EMIT */
                    int comp2 = comp, vc = 0, vR = 0, nrl = 0, add = 0;


#define EMIT_NOW() do { \
                        if (!hasWild) { \
                            u64 e = base | ((u64)(u32)comp2 << (4 * NS)) \
                                      | ((u64)(u32)vc << shc) | ((u64)(u32)vR << shC); \
                            hAdd(nm, e, len + add, cnt); \
                        } else { \
                            for (int qi = 0; qi < NS; qi++) t[qi] = s[qi]; \
                            t[c] = vc; t[C] = vR; \
                            for (int z = 0; z < nrl; z++) \
                                for (int qi = 0; qi < NS; qi++) if (t[qi] == rlf[z]) t[qi] = rlt[z]; \
                            canon(t); \
                            hAdd(nm, enc(t, comp2), len + add, cnt); \
                        } } while (0)

                    if (tmask) {
                        /* ================= 接口（端子）格 ================= */
                        const int tcnt = termPop[r][c];
                        int assigned = 0, nwild = 0, wildVal[2];
                        bool ok = true;
                        if (U) {
                            if (U <= K) {
                                if (!((tmask >> (U - 1)) & 1) || (assigned & (1 << (U - 1)))) ok = false;
                                else assigned |= 1 << (U - 1);
                            } else wildVal[nwild++] = U;
                        }
                        if (ok && L) {
                            if (L <= K) {
                                if (!((tmask >> (L - 1)) & 1) || (assigned & (1 << (L - 1)))) ok = false;
                                else assigned |= 1 << (L - 1);
                            } else wildVal[nwild++] = L;
                        }
                        if (!ok) continue;
                        if (nwild == 2 && U == L) continue;      /* 同一条链两端接到两个不同接口 */
                        if (tcnt > 4) continue;

                        int freeT[4], nfree = 0;
                        for (int q = 1; q <= K; q++)
                            if (((tmask >> (q - 1)) & 1) && !((assigned >> (q - 1)) & 1)) freeT[nfree++] = q;
                        const int nin = (U ? 1 : 0) + (L ? 1 : 0);
                        const int nout = tcnt - nin;
                        if (nfree < nwild || nout < 0 || nout > 2) continue;
                        if (nfree - nwild != nout) continue;
                        if (nout == 2 && !(canD && canR)) continue;
                        if (nout == 1 && !canD && !canR) continue;

                        int selA[12], selB[12], nsel = 0;
                        if (nwild == 0) { selA[0] = -1; selB[0] = -1; nsel = 1; }
                        else if (nwild == 1) {
                            for (int i = 0; i < nfree; i++) { selA[nsel] = freeT[i]; selB[nsel] = -1; nsel++; }
                        } else {
                            for (int i = 0; i < nfree; i++)
                                for (int j = 0; j < nfree; j++)
                                    if (i != j) { selA[nsel] = freeT[i]; selB[nsel] = freeT[j]; nsel++; }
                        }

                        for (int si = 0; si < nsel; si++) {
                            comp2 = comp;
                            if (U && U <= K) comp2 |= 1 << (U - 1);   /* 该链在第二个接口收尾 */
                            if (L && L <= K) comp2 |= 1 << (L - 1);
                            nrl = 0;
                            int ca = selA[si], cb = selB[si];
                            bool ok2 = true;
                            if (nwild >= 1) {
                                if ((comp2 >> (ca - 1)) & 1) ok2 = false;
                                else { rlf[nrl] = wildVal[0]; rlt[nrl] = ca; nrl++; }
                            }
                            if (ok2 && nwild == 2) {
                                if ((comp2 >> (cb - 1)) & 1) ok2 = false;
                                else { rlf[nrl] = wildVal[1]; rlt[nrl] = cb; nrl++; }
                            }
                            if (!ok2) continue;
                            int rest[4], nr = 0;
                            {
                                int ua = 0, ub = 0;
                                for (int i = 0; i < nfree; i++) {
                                    int q = freeT[i];
                                    if (q == ca && !ua) { ua = 1; continue; }
                                    if (q == cb && !ub) { ub = 1; continue; }
                                    rest[nr++] = q;
                                }
                            }
                            if (nr != nout) continue;
                            for (int q = 0; q < nr; q++) if ((comp2 >> (rest[q] - 1)) & 1) ok2 = false;
                            if (!ok2) continue;

                            if (nr == 0) {
                                vc = 0; vR = 0; add = 0;
                                EMIT_NOW();
                            } else if (nr == 1) {
                                add = 1;
                                if (canD) { vc = rest[0]; vR = 0; EMIT_NOW(); }
                                if (canR) { vc = 0; vR = rest[0]; EMIT_NOW(); }
                            } else {
                                add = 2;
                                vc = rest[0]; vR = rest[1]; EMIT_NOW();
                                vc = rest[1]; vR = rest[0]; EMIT_NOW();
                            }
                        }
                        continue;
                    }

                    /* ================= 空格子 ================= */
                    if (!U && !L) {
                        comp2 = comp; vc = 0; vR = 0; add = 0; nrl = 0;
                        EMIT_NOW();                              /* 本格不布线 */
                        if (canD && canR) {                       /* 新开一条 wildcard 链 */
                            int w = freshWild(s);
                            vc = w; vR = w; add = 2;
                            EMIT_NOW();
                        }
                        continue;
                    }
                    if (U && !L) {
                        comp2 = comp; nrl = 0; add = 1;
                        if (canD) { vc = U; vR = 0; EMIT_NOW(); }
                        if (canR) { vc = 0; vR = U; EMIT_NOW(); }
                        continue;
                    }
                    if (!U && L) {
                        comp2 = comp; nrl = 0; add = 1;
                        if (canD) { vc = L; vR = 0; EMIT_NOW(); }
                        if (canR) { vc = 0; vR = L; EMIT_NOW(); }
                        continue;
                    }

                    /* 上、左都有插头 */
                    {
                        bool okMerge;
                        int mc = comp;
                        if (U <= K && L <= K) {
                            if (U != L) okMerge = false;
                            else { okMerge = true; mc = comp | (1 << (U - 1)); }
                        } else if (U > K && L > K) {
                            okMerge = (U != L);               /* 同一条链两端相遇 -> 成环 */
                        } else okMerge = true;

                        int wnew = freshWild(s);
                        comp2 = mc; nrl = 0; add = 0;
                        if (okMerge) {
                            rlf[0] = -1; rlt[0] = -1; nrl = 0;
                            if (U <= K && L > K) { rlf[nrl] = L; rlt[nrl] = U; nrl++; }
                            else if (U > K && L <= K) { rlf[nrl] = U; rlt[nrl] = L; nrl++; }
                            else if (U > K && L > K) { rlf[nrl] = L; rlt[nrl] = U; nrl++; }
                            vc = 0; vR = 0;
                            EMIT_NOW();                       /* (A) 角接 {N,W} */
                        }
                        if (canD && canR) {
                            comp2 = comp; nrl = 0; add = 2;
                            vc = L; vR = U;
                            EMIT_NOW();                       /* (B) 角接 {N,E}+{W,S}，各自穿过 */
                        }
                        if (okMerge && canD && canR) {
                            comp2 = mc; nrl = 0; add = 2;
                            if (U <= K && L > K) { rlf[nrl] = L; rlt[nrl] = U; nrl++; }
                            else if (U > K && L <= K) { rlf[nrl] = U; rlt[nrl] = L; nrl++; }
                            else if (U > K && L > K) { rlf[nrl] = L; rlt[nrl] = U; nrl++; }
                            vc = wnew; vR = wnew;
                            EMIT_NOW();                       /* (C) 角接 {N,W} + 新 wildcard {S,E} */
                        }
                    }
#undef EMIT_NOW
                }
                curId ^= 1;
            }
        }

        {
            HMap& cm = M[curId];
            const u64 want = ((u64)(u32)fullComp) << (4 * NS);
            size_t idx = (size_t)(mix64(want) & cm.mask);
            int bl = -1, bc = 0;
            for (;;) {
                u64 kk = cm.key[idx];
                if (kk == EMPTY_KEY) break;
                if (kk == want) { bl = (int)(cm.val[idx] >> 25); bc = (int)(cm.val[idx] & CNT_MASK); break; }
                idx = (idx + 1) & cm.mask;
            }
            if (bl < 0) printf("-1 0\n");
            else printf("%d %d\n", bl, bc);
        }
    }
    hFree(M[0]); hFree(M[1]);
    return 0;
}
