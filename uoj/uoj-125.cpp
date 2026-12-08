// UOJ #125 【NOI2013】书法家 —— 逐列状态机 DP
//
// 读法（由题面 3 条定义直接翻译）：
//  记"列轮廓"= 该列被笔覆盖的格子集合。
//  N：每个矩形占据连续若干列且列内区间 [B_i,T_i] 恒定，相邻矩形列相接 ⇒
//     每一列恰是一个连续行区间 [b,t]。约束：
//       rect1 → rect2:  t2=t1, b2>b1            (strict)
//       rect_i → rect_{i+1} (3<=i<K): b<=b', t<=t', t>=b'-1
//       rect_{K-1} → rect_K:  b=b', t>t'        (strict)
//  O：外框 A(u,v,W,H) 去内洞(u+1,v+1,W-2,H-2)，W,H>=3 ⇒
//     列 u = 整列 [v,v+H-1]，中间列 = 两横条 {v, v+H-1}，列 u+W-1 = 整列，且 (v,H) 恒定。
//  I：3 个矩形 (工字) ⇒ 左侧列 = 两条 {Q1,H3}（可多列！只要求 P1<P2），
//     中间列 = 整段 [Q1,H3]（≥1 列），右侧列 = 两条（可多列，只要求 G2<G1）。
//     Q1=H1、H3=Q3=H2+1 ⇒ 上下横条各 1 行、t>=b+2。
//  ⚠ 三条「多列段」：N 的 4 种矩形、O 的中段、I 的左右横条中段 —— 凡可多列的都必须 max 自身续接。
//  间隔：u > R_K+1（N 后至少 1 空列），P1 > u+W（O 后至少 1 空列）。
//
// 于是 DP = 逐列推进，状态 = (阶段, 该列参数)。N 的 4 个阶段 + O 的 3 + I 的 3。
// 复杂度 O(n^2 m)（N 的矩形间转移用 2D 后缀/前缀 max 摊平）。
#include <cstdio>
#include <cstring>
#include <algorithm>
using namespace std;

static const int NEG = -1000000000;
static const int MAXW = 155;

static int n, m;
static int A[MAXW][505];          // A[row][col], row 1..n (1 = 最下)
static int pre_[MAXW];
static int W;
static int SZ;
static int S1[26000], S2[26000], S3[26000], S4[26000];
static int O1[26000], O2[26000], O3[26000];
static int I1[26000], I2[26000], I3[26000];
static int N1[26000], N2[26000], N3[26000], N4[26000];
static int P1[26000], P2[26000], P3[26000];
static int Q1[26000], Q2[26000], Q3[26000];
static int QQ[26000], SUF[26000];
static int nDone[505], oDone[505];

static inline void fillNEG(int *a) { for (int i = 0; i < SZ; i++) a[i] = NEG; }

int main() {
    if (scanf("%d %d", &n, &m) != 2) return 0;
    for (int i = 1; i <= n; i++) {
        int r = n - i + 1;                    // 输入第 i 行 = 从下往上第 n-i+1 行
        for (int j = 1; j <= m; j++) scanf("%d", &A[r][j]);
    }
    W = n + 2;
    SZ = W * W;
    fillNEG(S1); fillNEG(S2); fillNEG(S3); fillNEG(S4);
    fillNEG(O1); fillNEG(O2); fillNEG(O3);
    fillNEG(I1); fillNEG(I2); fillNEG(I3);
    nDone[0] = oDone[0] = NEG;
    int ans = NEG;

    for (int j = 1; j <= m; j++) {
        pre_[0] = 0;
        for (int r = 1; r <= n; r++) pre_[r] = pre_[r - 1] + A[r][j];

        // ---------- N 阶段 1（rect1）：起笔或延长 ----------
        for (int b = 1; b <= n; b++) {
            int *row = &S1[b * W];
            int *nrow = &N1[b * W];
            for (int t = b; t <= n; t++) {
                int cs = pre_[t] - pre_[b - 1];
                int old = row[t];
                if (old < 0) old = 0;               // 从这里起笔
                nrow[t] = cs + old;
            }
        }
        // ---------- N 阶段 2（rect2）：t2=t1, b2>b1 ----------
        for (int t = 1; t <= n; t++) {
            int cur = NEG;                          // max_{b'<b} S1[b'][t]
            for (int b = 1; b <= t; b++) {
                int best = S2[b * W + t];
                if (cur > best) best = cur;
                N2[b * W + t] = (best <= NEG / 2) ? NEG : (pre_[t] - pre_[b - 1]) + best;
                if (S1[b * W + t] > cur) cur = S1[b * W + t];
            }
        }
        // ---------- Q = max(S2,S3)，供阶段 3/4 的矩形间转移 ----------
        for (int b = 1; b <= n; b++)
            for (int t = b; t <= n; t++) {
                int v = S2[b * W + t];
                if (S3[b * W + t] > v) v = S3[b * W + t];
                QQ[b * W + t] = v;
            }
        // SUF[b][t] = max_{t'>=t} QQ[b][t']
        for (int b = 1; b <= n; b++) {
            int cur = NEG;
            for (int t = n; t >= 1; t--) {
                if (t >= b && QQ[b * W + t] > cur) cur = QQ[b * W + t];
                SUF[b * W + t] = cur;
            }
        }
        // ---------- N 阶段 3（rect 3..K-1）：b<=b', t<=t', t>=b'-1  <=>  b'<=t+1 ----------
        for (int t = 1; t <= n; t++) {
            int cur = NEG;                          // max over b' in [b, min(t+1,n)]
            int hi = (t + 1 <= n) ? t + 1 : n;
            for (int b = hi; b >= 1; b--) {
                if (SUF[b * W + t] > cur) cur = SUF[b * W + t];
                if (b <= t) {
                    int best = S3[b * W + t];
                    if (cur > best) best = cur;
                    N3[b * W + t] = (best <= NEG / 2) ? NEG : (pre_[t] - pre_[b - 1]) + best;
                }
            }
        }
        // ---------- N 阶段 4（rectK）：b=b', t>t' ----------
        for (int b = 1; b <= n; b++) {
            int cur = NEG;                          // max_{t'<t} QQ[b][t']
            int *q = &QQ[b * W];
            for (int t = b; t <= n; t++) {
                int best = S4[b * W + t];
                if (cur > best) best = cur;
                N4[b * W + t] = (best <= NEG / 2) ? NEG : (pre_[t] - pre_[b - 1]) + best;
                if (q[t] > cur) cur = q[t];
            }
        }
        int mx4 = NEG;
        for (int b = 1; b <= n; b++)
            for (int t = b; t <= n; t++) if (N4[b * W + t] > mx4) mx4 = N4[b * W + t];
        nDone[j] = (nDone[j - 1] > mx4) ? nDone[j - 1] : mx4;
        int prevN = (j >= 3) ? nDone[j - 2] : NEG;   // N 在 <= j-2 列结束
        int prevO = (j >= 3) ? oDone[j - 2] : NEG;

        int mx3o = NEG;
        // ---------- O：整列 / 双横条 / 整列，t>=b+2 ----------
        for (int b = 1; b <= n - 2; b++) {
            for (int t = b + 2; t <= n; t++) {
                int cs = pre_[t] - pre_[b - 1];
                int bars = A[b][j] + A[t][j];
                int idx = b * W + t;
                // 左竖边（只有一列）——占位数组 O1 用 P1 存
                P1[idx] = (prevN <= NEG / 2) ? NEG : cs + prevN;
                int m2 = O1[idx];
                if (O2[idx] > m2) m2 = O2[idx];
                P2[idx] = (m2 <= NEG / 2) ? NEG : bars + m2;
                int v3 = (O2[idx] <= NEG / 2) ? NEG : cs + O2[idx];
                P3[idx] = v3;
                if (v3 > mx3o) mx3o = v3;
            }
        }
        oDone[j] = (oDone[j - 1] > mx3o) ? oDone[j - 1] : mx3o;

        // ---------- I：双横条 / 整段 / 双横条，t>=b+2 ----------
        int mx3i = NEG;
        for (int b = 1; b <= n - 2; b++) {
            for (int t = b + 2; t <= n; t++) {
                int cs = pre_[t] - pre_[b - 1];
                int bars = A[b][j] + A[t][j];
                int idx = b * W + t;
                // I 的左侧横条可以横跨多列（题面只要求 P1 < P2），必须允许续接 I1
                int m1 = I1[idx];
                if (prevO > m1) m1 = prevO;
                Q1[idx] = (m1 <= NEG / 2) ? NEG : bars + m1;
                int m2 = I1[idx];
                if (I2[idx] > m2) m2 = I2[idx];
                Q2[idx] = (m2 <= NEG / 2) ? NEG : cs + m2;
                int m3 = I2[idx];
                if (I3[idx] > m3) m3 = I3[idx];
                int v3 = (m3 <= NEG / 2) ? NEG : bars + m3;
                Q3[idx] = v3;
                if (v3 > mx3i) mx3i = v3;
            }
        }
        if (mx3i > ans) ans = mx3i;

        // 交换
        memcpy(S1, N1, sizeof(int) * SZ);
        memcpy(S2, N2, sizeof(int) * SZ);
        memcpy(S3, N3, sizeof(int) * SZ);
        memcpy(S4, N4, sizeof(int) * SZ);
        memcpy(O1, P1, sizeof(int) * SZ);
        memcpy(O2, P2, sizeof(int) * SZ);
        memcpy(O3, P3, sizeof(int) * SZ);
        memcpy(I1, Q1, sizeof(int) * SZ);
        memcpy(I2, Q2, sizeof(int) * SZ);
        memcpy(I3, Q3, sizeof(int) * SZ);
    }
    printf("%d\n", ans);
    return 0;
}
