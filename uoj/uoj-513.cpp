/*
 * UOJ #513. 【UR #19】清扫银河
 *
 * 提交形态：常规题（读入图，输出 "yes"/"no"），无 SPJ、无 grader/checker 附件。
 *
 * 思路：
 *   把所有边看成 GF(2) 上的向量，目标向量 t_e = c_e（被堵的边要翻转奇数次）。
 *   操作一 = 环空间 C 中元素，操作二 = 割空间 B 中元素，故可完成 <=> t in C + B。
 *   又 B = C^⊥（割空间是环空间的正交补），于是
 *        t in C+C^⊥ <=> 存在染色 x 使 t + δ(x) in C = ker(δ^T)
 *                    <=> δ^T t = δ^T δ x <=> L x = b
 *   其中 L = D + A 为模 2 拉普拉斯矩阵，b_v = v 上被堵边的条数 mod 2。
 *   判定 L x = b 有解：高斯消元求秩/一致性即可（b ⊥ ker L 等价）。
 *
 *   次数上限 m+1 不构成额外约束：环基有 m-n+c 个基本环（都是简单环），
 *   再加 1 次染色，共 <= m-n+c+1 <= m+1 次。
 *
 * 复杂度：O(T * n^3 / 64)，n <= 300。
 */
#include <cstdio>
#include <cstring>
#include <cstdint>

namespace {

const int MAXN = 300;
const int MAXW = (MAXN + 63) / 64;  // 5

int n, m;
int degParity[MAXN];             // 每个点的度数 mod 2
uint64_t mat[MAXN][MAXW];        // 模 2 拉普拉斯矩阵
uint64_t rhs[MAXN];              // b

char inBuf[1 << 22];
int inLen = 0, inPos = 0;

inline int gc() {
    if (inPos == inLen) {
        inLen = static_cast<int>(fread(inBuf, 1, sizeof(inBuf), stdin));
        inPos = 0;
        if (inLen <= 0) return -1;
    }
    return static_cast<unsigned char>(inBuf[inPos++]);
}

inline bool readInt(int &out) {
    int c = gc();
    while (c != -1 && (c < '0' || c > '9')) c = gc();
    if (c == -1) return false;
    int v = 0;
    while (c >= '0' && c <= '9') {
        v = v * 10 + (c - '0');
        c = gc();
    }
    out = v;
    return true;
}

}  // namespace

int main() {
    int T;
    if (!readInt(T)) return 0;

    static char outBuf[1 << 16];
    int outLen = 0;

    while (T-- > 0) {
        readInt(n);
        readInt(m);

        const int W = (n + 63) >> 6;
        for (int i = 0; i < n; i++) {
            memset(mat[i], 0, sizeof(uint64_t) * static_cast<size_t>(W));
            rhs[i] = 0;
            degParity[i] = 0;
        }

        for (int i = 0; i < m; i++) {
            int x, y, c;
            readInt(x);
            readInt(y);
            readInt(c);
            --x;
            --y;
            degParity[x] ^= 1;
            degParity[y] ^= 1;
            mat[x][y >> 6] ^= 1ULL << (y & 63);
            mat[y][x >> 6] ^= 1ULL << (x & 63);
            if (c != 0) {
                rhs[x] ^= 1;
                rhs[y] ^= 1;
            }
        }

        // 对角线：度数 mod 2
        for (int i = 0; i < n; i++) {
            if (degParity[i]) mat[i][i >> 6] ^= 1ULL << (i & 63);
        }

        // GF(2) 高斯消元（Gauss-Jordan），判 L x = b 是否相容
        int row = 0;
        for (int col = 0; col < n && row < n; col++) {
            const int w = col >> 6;
            const uint64_t mask = 1ULL << (col & 63);
            int sel = -1;
            for (int i = row; i < n; i++) {
                if (mat[i][w] & mask) {
                    sel = i;
                    break;
                }
            }
            if (sel < 0) continue;
            if (sel != row) {
                for (int k = 0; k < W; k++) {
                    uint64_t tmp = mat[row][k];
                    mat[row][k] = mat[sel][k];
                    mat[sel][k] = tmp;
                }
                uint64_t tmp = rhs[row];
                rhs[row] = rhs[sel];
                rhs[sel] = tmp;
            }
            for (int i = 0; i < n; i++) {
                if (i == row) continue;
                if (mat[i][w] & mask) {
                    for (int k = 0; k < W; k++) mat[i][k] ^= mat[row][k];
                    rhs[i] ^= rhs[row];
                }
            }
            ++row;
        }

        bool ok = true;
        for (int i = 0; i < n; i++) {
            bool allZero = true;
            for (int k = 0; k < W; k++) {
                if (mat[i][k]) {
                    allZero = false;
                    break;
                }
            }
            if (allZero && rhs[i]) {
                ok = false;
                break;
            }
        }

        const char *word = ok ? "yes\n" : "no\n";
        for (int i = 0; word[i] != '\0'; i++) {
            outBuf[outLen++] = word[i];
            if (outLen == static_cast<int>(sizeof(outBuf))) {
                fwrite(outBuf, 1, static_cast<size_t>(outLen), stdout);
                outLen = 0;
            }
        }
    }

    if (outLen > 0) fwrite(outBuf, 1, static_cast<size_t>(outLen), stdout);
    return 0;
}
