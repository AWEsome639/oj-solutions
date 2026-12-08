// UOJ #151 【NOIP2015】斗地主「加强」版 —— 第 2 版（四带二解释开关翻宽松）
// 标准 IO + main。模型见 uoj-151b.md：
//   最优值 = min_{顺子多重集 S} ( |S| + R(剩余) )，R = 禁用顺子时的精确最少出牌数
//   R 用「每秩张数」压缩状态 (c1,c2,c3,c4,j) 记忆化暴搜；顺子搜索用整盘状态记忆化。
//
// ============================================================================
//  开关：四带二「两张单牌」的解释（本题唯一歧义口）
//    1 = 宽松：两张单牌允许同秩 —— 5555+66 算一发「四带二」（本版默认）
//    0 = 严格：两张单牌必须不同秩 —— 5555+66 不算，要 2 发
//  翻法：只改下面这一行的 1/0（或编译加 -DWIDE_FOUR_TWO_SINGLE=0）。
// ============================================================================
#ifndef WIDE_FOUR_TWO_SINGLE
#define WIDE_FOUR_TWO_SINGLE 1
#endif
#include <cstdio>
#include <cstring>
#include <cstdint>
#include <cstdlib>
#include <algorithm>
#include <unordered_map>

static const int INF = 1000000;

// 秩：3..13 = 3..13, 14 = A, 15 = 2, 16 = 小王, 17 = 大王
static int T, n;
static int cnt[18];

// ------------------------------------------------------------------
// 无顺子子问题：状态 (c1,c2,c3,c4,j)，c_k = 恰有 k 张的普通秩个数，j = 王数
// 精确记忆化（每条边一次出牌，枚举全部拆分）
// ------------------------------------------------------------------
static int memoR[14][14][14][14][3];

static int remSol(int c1, int c2, int c3, int c4, int j);

// 从「恰有 k 张的秩」里拿走 take 张（0<take<=k）
static inline void remRank(int a[], int k, int take) {
    a[k]--;
    if (k - take > 0) a[k - take]++;
}

static int remSol(int c1, int c2, int c3, int c4, int j) {
    int &m = memoR[c1][c2][c3][c4][j];
    if (m >= 0) return m;
    int a[5];
    a[1] = c1; a[2] = c2; a[3] = c3; a[4] = c4;
    int total = c1 + 2 * c2 + 3 * c3 + 4 * c4 + j;
    if (total == 0) return m = 0;
    if (total == 1) return m = 1;

    int best = INF;
    int b[5];
    // 单张
    for (int k = 1; k <= 4; k++) if (a[k] > 0) {
        b[1] = a[1]; b[2] = a[2]; b[3] = a[3]; b[4] = a[4];
        remRank(b, k, 1);
        int v = 1 + remSol(b[1], b[2], b[3], b[4], j);
        if (v < best) best = v;
    }
    if (j > 0) {
        int v = 1 + remSol(c1, c2, c3, c4, j - 1);
        if (v < best) best = v;
    }
    // 对子
    for (int k = 2; k <= 4; k++) if (a[k] > 0) {
        b[1] = a[1]; b[2] = a[2]; b[3] = a[3]; b[4] = a[4];
        remRank(b, k, 2);
        int v = 1 + remSol(b[1], b[2], b[3], b[4], j);
        if (v < best) best = v;
    }
    // 三张
    for (int k = 3; k <= 4; k++) if (a[k] > 0) {
        b[1] = a[1]; b[2] = a[2]; b[3] = a[3]; b[4] = a[4];
        remRank(b, k, 3);
        int v = 1 + remSol(b[1], b[2], b[3], b[4], j);
        if (v < best) best = v;
    }
    // 炸弹 / 火箭
    if (a[4] > 0) {
        b[1] = a[1]; b[2] = a[2]; b[3] = a[3]; b[4] = a[4];
        remRank(b, 4, 4);
        int v = 1 + remSol(b[1], b[2], b[3], b[4], j);
        if (v < best) best = v;
    }
    if (j == 2) {
        int v = 1 + remSol(c1, c2, c3, c4, 0);
        if (v < best) best = v;
    }
    // 三带一 / 三带二：三张来自秩 r，kick 来自另一个秩（或王作单张）
    for (int kt = 3; kt <= 4; kt++) if (a[kt] > 0) {
        for (int kk = 1; kk <= 4; kk++) {
            int avail = a[kk] - (kk == kt ? 1 : 0);   // 必须是另一个秩
            if (avail < 1) continue;
            b[1] = a[1]; b[2] = a[2]; b[3] = a[3]; b[4] = a[4];
            remRank(b, kt, 3);
            remRank(b, kk, 1);
            int v = 1 + remSol(b[1], b[2], b[3], b[4], j);
            if (v < best) best = v;
        }
        if (j > 0) {   // 王作单张 kick
            b[1] = a[1]; b[2] = a[2]; b[3] = a[3]; b[4] = a[4];
            remRank(b, kt, 3);
            int v = 1 + remSol(b[1], b[2], b[3], b[4], j - 1);
            if (v < best) best = v;
        }
        for (int kk = 2; kk <= 4; kk++) {
            int avail = a[kk] - (kk == kt ? 1 : 0);
            if (avail < 1) continue;
            b[1] = a[1]; b[2] = a[2]; b[3] = a[3]; b[4] = a[4];
            remRank(b, kt, 3);
            remRank(b, kk, 2);
            int v = 1 + remSol(b[1], b[2], b[3], b[4], j);
            if (v < best) best = v;
        }
    }
    // 四带二：炸弹 + 两张单牌（来自两个不同秩 / 一单+一王 / 双王）
    if (a[4] > 0) {
        int av[5];
        av[1] = a[1]; av[2] = a[2]; av[3] = a[3]; av[4] = a[4] - 1;
        for (int k1 = 1; k1 <= 4; k1++) {
            if (av[k1] < 1) continue;
            for (int k2 = k1; k2 <= 4; k2++) {
                int need = (k1 == k2) ? 2 : 1;
                if (av[k2] < need) continue;
                b[1] = a[1]; b[2] = a[2]; b[3] = a[3]; b[4] = a[4];
                remRank(b, 4, 4);
                remRank(b, k1, 1);
                remRank(b, k2, 1);
                int v = 1 + remSol(b[1], b[2], b[3], b[4], j);
                if (v < best) best = v;
            }
        }
#if WIDE_FOUR_TWO_SINGLE
        // 【宽松解释】两张单牌取自同一个秩：5555+66（也覆盖 5555+666 取两张、5555+6666 取两张）
        for (int k1 = 2; k1 <= 4; k1++) if (av[k1] >= 1) {
            b[1] = a[1]; b[2] = a[2]; b[3] = a[3]; b[4] = a[4];
            remRank(b, 4, 4);
            remRank(b, k1, 2);
            int v = 1 + remSol(b[1], b[2], b[3], b[4], j);
            if (v < best) best = v;
        }
#endif
        if (j >= 1) {   // 一单 + 一王
            for (int k1 = 1; k1 <= 4; k1++) {
                if (av[k1] < 1) continue;
                b[1] = a[1]; b[2] = a[2]; b[3] = a[3]; b[4] = a[4];
                remRank(b, 4, 4);
                remRank(b, k1, 1);
                int v = 1 + remSol(b[1], b[2], b[3], b[4], j - 1);
                if (v < best) best = v;
            }
        }
        if (j == 2) {   // 双王
            b[1] = a[1]; b[2] = a[2]; b[3] = a[3]; b[4] = a[4];
            remRank(b, 4, 4);
            int v = 1 + remSol(b[1], b[2], b[3], b[4], 0);
            if (v < best) best = v;
        }
        // 四带二对：炸弹 + 两个不同秩的各一对
        for (int k1 = 2; k1 <= 4; k1++) {
            if (av[k1] < 1) continue;
            for (int k2 = k1; k2 <= 4; k2++) {
                int need = (k1 == k2) ? 2 : 1;
                if (av[k2] < need) continue;
                b[1] = a[1]; b[2] = a[2]; b[3] = a[3]; b[4] = a[4];
                remRank(b, 4, 4);
                remRank(b, k1, 2);
                remRank(b, k2, 2);
                int v = 1 + remSol(b[1], b[2], b[3], b[4], j);
                if (v < best) best = v;
            }
        }
    }
    return m = best;
}

// ------------------------------------------------------------------
// 整盘搜索：f(state) = min( R(state), min_{顺子 σ⊆state} 1 + f(state−σ) )
// 记忆化在整盘张数向量上，避免顺子排列重复。
// ------------------------------------------------------------------
static std::unordered_map<std::uint64_t, int> memoF;

static inline std::uint64_t encState() {
    std::uint64_t k = 0;
    for (int r = 3; r <= 15; r++) k = k * 5 + (std::uint64_t)cnt[r];
    return k * 3 + (std::uint64_t)(cnt[16] + cnt[17]);
}

static int solveDFS() {
    std::uint64_t key = encState();
    std::unordered_map<std::uint64_t, int>::iterator it = memoF.find(key);
    if (it != memoF.end()) return it->second;

    int c[5] = {0, 0, 0, 0, 0};
    int j = cnt[16] + cnt[17];
    for (int r = 3; r <= 15; r++) c[cnt[r]]++;
    int best = remSol(c[1], c[2], c[3], c[4], j);
    if (best > 1) {
        // 单顺子：长度 >= 5，秩 3..14
        for (int s = 3; s <= 14; s++) {
            if (cnt[s] < 1) continue;
            int e = s;
            while (e + 1 <= 14 && cnt[e + 1] >= 1) e++;
            for (int L = 5; s + L - 1 <= e; L++) {
                for (int r = s; r < s + L; r++) cnt[r] -= 1;
                int v = 1 + solveDFS();
                for (int r = s; r < s + L; r++) cnt[r] += 1;
                if (v < best) { best = v; if (best <= 1) break; }
            }
            if (best <= 1) break;
        }
        // 双顺子：长度 >= 3（三对）
        if (best > 1) {
            for (int s = 3; s <= 14; s++) {
                if (cnt[s] < 2) continue;
                int e = s;
                while (e + 1 <= 14 && cnt[e + 1] >= 2) e++;
                for (int L = 3; s + L - 1 <= e; L++) {
                    for (int r = s; r < s + L; r++) cnt[r] -= 2;
                    int v = 1 + solveDFS();
                    for (int r = s; r < s + L; r++) cnt[r] += 2;
                    if (v < best) { best = v; if (best <= 1) break; }
                }
                if (best <= 1) break;
            }
        }
        // 三顺子：长度 >= 2（两连三张，无翅膀）
        if (best > 1) {
            for (int s = 3; s <= 14; s++) {
                if (cnt[s] < 3) continue;
                int e = s;
                while (e + 1 <= 14 && cnt[e + 1] >= 3) e++;
                for (int L = 2; s + L - 1 <= e; L++) {
                    for (int r = s; r < s + L; r++) cnt[r] -= 3;
                    int v = 1 + solveDFS();
                    for (int r = s; r < s + L; r++) cnt[r] += 3;
                    if (v < best) { best = v; if (best <= 1) break; }
                }
                if (best <= 1) break;
            }
        }
    }
    memoF[key] = best;
    return best;
}

int main() {
    if (scanf("%d %d", &T, &n) != 2) return 0;
    if (T < 1 || T > 100 || n < 1 || n > 23) abort();   // 超限
    memset(memoR, -1, sizeof(memoR));
    memoF.reserve(1 << 16);
    int out[128];
    for (int tc = 0; tc < T; tc++) {
        memset(cnt, 0, sizeof(cnt));
        for (int i = 0; i < n; i++) {
            int a, b;
            if (scanf("%d %d", &a, &b) != 2) abort();
            int r;
            if (a == 0) r = (b == 1 ? 16 : 17);
            else if (a == 1) r = 14;
            else if (a == 2) r = 15;
            else if (a >= 3 && a <= 13) r = a;
            else abort();
            cnt[r]++;
            if (cnt[r] > 4) abort();   // 非法输入
        }
        if (cnt[16] > 1 || cnt[17] > 1) abort();
        if (memoF.size() > 400000) memoF.clear();
        out[tc] = solveDFS();
    }
    for (int tc = 0; tc < T; tc++) printf("%d\n", out[tc]);
    return 0;
}
