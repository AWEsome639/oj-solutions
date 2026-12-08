// LOJ 2021 「AHOI / HNOI2017」大佬
// ------------------------------------------------------------------
// 一、生存/天数 DP
//   dp[i][j] = 前 i 天、当前自信值 j 时，最多能空出多少天做"攻击性操作"。
//   攻击性操作（还嘴 / L++ / F*=L / 怼）都不改变自信值，所以只有"攻击日 vs 水题日"
//   的分布影响生存，而且在攻击日之间任意交换攻击动作都合法。
//   若第 i 天打最后一击：前 i-1 天需省出 d-1 个攻击日，且第 i 天被嘲讽后仍 >= 0，
//   所以 mx = max_i ( 1 + max_{j >= a_i} dp[i-1][j] ) 就是可用攻击日上限。
//
// 二、一次"怼"的伤害 (F, 最少天数 d)
//   等级从 0 涨到 L 需 L 次 L++；期间做 k 次 F*=L，乘数单调不减且都 <= L，
//   伤害 F = 各乘数之积，d = L + k + 1（最后一次是怼）。
//   ⇒ F 的所有质因子 <= 97，即 F 必须是 97-smooth 数。
//   反过来任意 97-smooth 的 F 都能拆成若干 <= 97 的因子相乘，所以"可达的 F 集合"
//   恰好就是 97-smooth 数（再筛掉 d 超预算的）。
//   于是：先生成 <= maxC 的全部 97-smooth 数，再做 DP 求每个 F 的最小 d：
//     D_p[F] = 用 <= p 的因子拼出 F 的最小因子个数
//     D_p[F] = min(D_{p-1}[F], D_p[F/p] + 1)          (p | F)
//     dmin[F] = min_p ( p + 1 + D_p[F] )
//   （若最优方案的最大因子是 q < p，它在 p=q 那一轮就被算到精确值，故 min 正确）
//
// 三、判定
//   g(F) = F - dmin(F)
//   - 只还嘴：C <= mx
//   - 一次怼：存在 F <= C 使 C-F <= mx-d  <=>  g(F) >= C - mx
//   - 两次怼：存在 F1+F2 <= C 且 g(F1)+g(F2) >= C - mx
//             （按 F 排序 + 前缀最大 g + 双指针 O(K) 判定）
// ------------------------------------------------------------------
#include <bits/stdc++.h>
using namespace std;

static const int NEG = -1000000;
static const int PRIMES[] = {2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37, 41, 43, 47, 53, 59, 61, 67, 71, 73, 79, 83, 89, 97};
static const int NP = 25;

int n, m, mc;
int a[105], w[105];
int dp[105][105];

int LIM;
vector<int> sm;  // 97-smooth numbers <= LIM, ascending

void gen(int idx, int cur) {
    sm.push_back(cur);
    for (int i = idx; i < NP; i++) {
        if (cur > LIM / PRIMES[i]) break;
        gen(i, cur * PRIMES[i]);
    }
}

int main() {
    if (scanf("%d %d %d", &n, &m, &mc) != 3) return 0;
    for (int i = 1; i <= n; i++) scanf("%d", &a[i]);
    for (int i = 1; i <= n; i++) scanf("%d", &w[i]);
    vector<long long> C(m);
    long long maxC = 0;
    for (int i = 0; i < m; i++) {
        scanf("%lld", &C[i]);
        maxC = max(maxC, C[i]);
    }

    // ---------- 一、求可用攻击日上限 mx ----------
    for (int j = 0; j <= mc; j++) dp[0][j] = NEG;
    dp[0][mc] = 0;
    int mx = 0;
    for (int i = 1; i <= n; i++) {
        for (int j = 0; j <= mc; j++) dp[i][j] = NEG;
        for (int j = 0; j <= mc; j++) {
            if (dp[i - 1][j] == NEG) continue;
            int j2 = j - a[i];
            if (j2 < 0) continue;
            dp[i][j2] = max(dp[i][j2], dp[i - 1][j] + 1);      // 攻击日
            int j3 = min(mc, j2 + w[i]);
            dp[i][j3] = max(dp[i][j3], dp[i - 1][j]);          // 水题日
        }
        int best = NEG;
        for (int j = a[i]; j <= mc; j++)
            if (dp[i - 1][j] > best) best = dp[i - 1][j];
        if (best != NEG) mx = max(mx, best + 1);
    }

    // ---------- 二、97-smooth 枚举 + 最小天数 DP ----------
    LIM = (int)maxC;
    sm.reserve(1000000);
    gen(0, 1);
    sort(sm.begin(), sm.end());
    sm.erase(unique(sm.begin(), sm.end()), sm.end());
    int K = (int)sm.size();

    // Dp[i] = 用 <= p 的因子拼出 sm[i] 的最少因子个数
    vector<unsigned char> Dp(K, 255);
    vector<short> dmin(K, 32000);
    Dp[0] = 0;  // F = 1

    // 对每个"最大因子"p，只需枚举 F = q*p（q 也是 smooth 数，F 必然在表里）
    for (int p = 2; p <= 98; p++) {
        int ptr = 0;
        int qlim = LIM / p;
        for (int qi = 0; qi < K; qi++) {
            int q = sm[qi];
            if (q > qlim) break;
            int F = q * p;
            while (ptr < K && sm[ptr] < F) ptr++;
            int i = ptr;  // sm[ptr] == F
            if (Dp[qi] < 255) {
                int nv = (int)Dp[qi] + 1;
                if (nv < (int)Dp[i]) Dp[i] = (unsigned char)nv;
            }
            if (Dp[i] < 255) {
                int cand = p + 1 + (int)Dp[i];
                if (cand < dmin[i]) dmin[i] = (short)cand;
            }
        }
    }

    // ---------- 三、整理候选并回答 ----------
    vector<long long> Fs;
    vector<long long> gs;
    Fs.reserve(K);
    gs.reserve(K);
    for (int i = 0; i < K; i++) {
        if (sm[i] < 2) continue;
        if ((int)dmin[i] > mx) continue;
        Fs.push_back(sm[i]);
        gs.push_back(sm[i] - dmin[i]);
    }
    int M = (int)Fs.size();
    vector<long long> pref(M);
    for (int i = 0; i < M; i++) pref[i] = (i ? max(pref[i - 1], gs[i]) : gs[i]);

    string out;
    out.reserve((size_t)m * 2);
    for (int q = 0; q < m; q++) {
        long long c = C[q];
        bool ok = (c <= mx);
        if (!ok && M > 0) {
            int pos = (int)(upper_bound(Fs.begin(), Fs.end(), c) - Fs.begin());
            if (pos > 0 && pref[pos - 1] >= c - mx) ok = true;
            if (!ok) {
                long long lim2 = c - Fs[0];
                if (lim2 >= Fs[0]) {
                    int j = (int)(upper_bound(Fs.begin(), Fs.end(), lim2) - Fs.begin()) - 1;
                    for (int i = 0; i < M && j >= 0; i++) {
                        while (j >= 0 && Fs[j] > c - Fs[i]) j--;
                        if (j < 0) break;
                        if (gs[i] + pref[j] >= c - mx) { ok = true; break; }
                    }
                }
            }
        }
        out.push_back(ok ? '1' : '0');
        out.push_back('\n');
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
