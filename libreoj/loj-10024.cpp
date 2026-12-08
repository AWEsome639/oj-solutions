// LOJ 10024 「一本通 1.3 练习 3」质数方阵  (USACO 4.3.2 prime3)
//
// 题意：5x5 方阵，每行（左->右）、每列（上->下）、两条对角线（自左向右读）
//       都是五位素数；这 12 个五位素数的数位和全部相等，该数位和与左上角
//       数字由输入给出。输出所有方案，按 25 位数字（行优先拼接）升序，
//       相邻方案之间空一行；无解输出 NONE。
//
// 读法：行左->右、列上->下、两条对角线均「自左向右」读（即反对角线按
//       (4,0),(3,1),(2,2),(1,3),(0,4) 的顺序，英文原题 "Both diagonals are
//       read from left to right"），且不含前导零，即每条线都必须是 10000..99999。
//
// 算法：筛出 10000..99999 的素数并按数位和 S 分组；先枚举第 0 行、第 0 列、
//       主对角线、反对角线这四条线（共 15 格定死），剩余 10 个未知格中 4 个
//       是自由的，每条线的最后一个未知位由「数位和 = S」唯一强制，因此每填
//       一位都能立即用素数表判定，几乎没有无用分支。最后按 25 位数字排序。
//
// 复杂度：外层是候选线数量的立方级别（|P_S| <= 757，单一首位的候选约其 1/9），
//         内层每层最多 10 个取值且逐个即时剪枝；最坏输入 (23,3) 实测 0.23s。

#include <algorithm>
#include <cstdio>
#include <cstring>
#include <string>
#include <vector>

namespace {

const int kLimit = 100000;  // 0 .. 99999

bool g_isPrime[kLimit];
int g_digitSum[kLimit];

// 取 p 的第 pos 位（pos=0 为最高位）
inline int digitOf(const int p, const int pos) {
    static const int kPow10[5] = {10000, 1000, 100, 10, 1};
    return (p / kPow10[pos]) % 10;
}

}  // namespace

int main() {
    // ---------- 素数筛 + 数位和 ----------
    std::memset(g_isPrime, 1, sizeof(g_isPrime));
    g_isPrime[0] = false;
    g_isPrime[1] = false;
    for (int i = 2; i * i < kLimit; ++i) {
        if (g_isPrime[i]) {
            for (int j = i * i; j < kLimit; j += i) g_isPrime[j] = false;
        }
    }
    for (int p = 0; p < kLimit; ++p) {
        int s = 0;
        for (int x = p; x > 0; x /= 10) s += x % 10;
        g_digitSum[p] = s;
    }

    int wantedSum = 0, topLeft = 0;
    if (std::scanf("%d %d", &wantedSum, &topLeft) != 2) return 0;

    // ---------- 候选：五位素数 & 数位和 == wantedSum ----------
    // g_ok[p] == true  <=>  p 是五位素数且数位和恰为 wantedSum
    std::vector<char> ok(kLimit, 0);
    std::vector<int> candFirst[10];
    for (int p = 10000; p < kLimit; ++p) {
        if (g_isPrime[p] && g_digitSum[p] == wantedSum) {
            ok[p] = 1;
            candFirst[p / 10000].push_back(p);
        }
    }

    // 反对角线候选：直接按 (首位, 末位, 中心位) 建索引
    std::vector<int> diag2Cand[10][10][10];
    for (int p = 10000; p < kLimit; ++p) {
        if (!ok[p]) continue;
        diag2Cand[p / 10000][p % 10][(p / 100) % 10].push_back(p);
    }

    std::vector<std::string> answers;  // 每个方案 25 个字符，行优先

    if (topLeft >= 1 && topLeft <= 9) {
        const std::vector<int>& firstDigitCand = candFirst[topLeft];
        const int n0 = static_cast<int>(firstDigitCand.size());

        for (int i0 = 0; i0 < n0; ++i0) {
            const int r0 = firstDigitCand[i0];  // 第 0 行
            int a[5];
            for (int i = 0; i < 5; ++i) a[i] = digitOf(r0, i);

            for (int i1 = 0; i1 < n0; ++i1) {
                const int c0 = firstDigitCand[i1];  // 第 0 列
                int b[5];
                for (int i = 0; i < 5; ++i) b[i] = digitOf(c0, i);

                // 反对角线 q 按「自左向右」读：(4,0)=b[4], (3,1), (2,2), (1,3), (0,4)=a[4]
                const std::vector<int>* d2ByCenter = diag2Cand[b[4]][a[4]];
                bool centerOk[10];
                bool anyCenter = false;
                for (int cc = 0; cc < 10; ++cc) {
                    centerOk[cc] = !d2ByCenter[cc].empty();
                    anyCenter = anyCenter || centerOk[cc];
                }
                if (!anyCenter) continue;

                for (int i2 = 0; i2 < n0; ++i2) {
                    const int d1 = firstDigitCand[i2];  // 主对角线
                    int d[5];
                    for (int i = 0; i < 5; ++i) d[i] = digitOf(d1, i);
                    const int c = d[2];  // 中心格
                    if (!centerOk[c]) continue;

                    // ---- 反对角线：首位 b[4]、末位 a[4]、中心 c ----
                    const std::vector<int>& d2Group = d2ByCenter[c];
                    for (size_t g = 0; g < d2Group.size(); ++g) {
                        const int d2 = d2Group[g];
                        const int e3 = digitOf(d2, 1);  // (3,1)
                        const int e1 = digitOf(d2, 3);  // (1,3)

                        // 剩余未知格子（其余 15 格已被四条线定死）：
                        //   (1,2)=x12 (1,4)=x14 | (2,1)=x21 (2,3)=x23 (2,4)=x24
                        //   (3,2)=x32 (3,4)=x34 | (4,1)=x41 (4,2)=x42 (4,3)=x43
                        // 每条线的数位和 = wantedSum，故每条线最后一个未知位被唯一强制。
                        for (int x12 = 0; x12 <= 9; ++x12) {
                            // 第 1 行：b[1], d[1], x12, e1, x14
                            const int x14 = wantedSum - (b[1] + d[1] + x12 + e1);
                            if (x14 < 0 || x14 > 9) continue;
                            if (!ok[b[1] * 10000 + d[1] * 1000 + x12 * 100 + e1 * 10 + x14]) continue;

                            for (int x32 = 0; x32 <= 9; ++x32) {
                                // 第 2 列：a[2], x12, c, x32, x42
                                const int x42 = wantedSum - (a[2] + x12 + c + x32);
                                if (x42 < 0 || x42 > 9) continue;
                                if (!ok[a[2] * 10000 + x12 * 1000 + c * 100 + x32 * 10 + x42]) continue;

                                for (int x21 = 0; x21 <= 9; ++x21) {
                                    // 第 1 列：a[1], d[1], x21, e3, x41
                                    const int x41 = wantedSum - (a[1] + d[1] + x21 + e3);
                                    if (x41 < 0 || x41 > 9) continue;
                                    if (!ok[a[1] * 10000 + d[1] * 1000 + x21 * 100 + e3 * 10 + x41]) continue;

                                    for (int x23 = 0; x23 <= 9; ++x23) {
                                        // 第 2 行：b[2], x21, c, x23, x24
                                        const int x24 = wantedSum - (b[2] + x21 + c + x23);
                                        if (x24 < 0 || x24 > 9) continue;
                                        if (!ok[b[2] * 10000 + x21 * 1000 + c * 100 + x23 * 10 + x24]) continue;

                                        // 第 3 列：a[3], e1, x23, d[3], x43
                                        const int x43 = wantedSum - (a[3] + e1 + x23 + d[3]);
                                        if (x43 < 0 || x43 > 9) continue;
                                        if (!ok[a[3] * 10000 + e1 * 1000 + x23 * 100 + d[3] * 10 + x43]) continue;

                                        // 第 3 行：b[3], e3, x32, d[3], x34
                                        const int x34 = wantedSum - (b[3] + e3 + x32 + d[3]);
                                        if (x34 < 0 || x34 > 9) continue;
                                        if (!ok[b[3] * 10000 + e3 * 1000 + x32 * 100 + d[3] * 10 + x34]) continue;

                                        // 第 4 列：a[4], x14, x24, x34, d[4]
                                        if (!ok[a[4] * 10000 + x14 * 1000 + x24 * 100 + x34 * 10 + d[4]]) continue;
                                        // 第 4 行：b[4], x41, x42, x43, d[4]
                                        if (!ok[b[4] * 10000 + x41 * 1000 + x42 * 100 + x43 * 10 + d[4]]) continue;

                                        const int grid[5][5] = {
                                            {a[0], a[1], a[2], a[3], a[4]},
                                            {b[1], d[1], x12, e1, x14},
                                            {b[2], x21, c, x23, x24},
                                            {b[3], e3, x32, d[3], x34},
                                            {b[4], x41, x42, x43, d[4]},
                                        };
                                        std::string s;
                                        s.reserve(25);
                                        for (int i = 0; i < 5; ++i)
                                            for (int j = 0; j < 5; ++j)
                                                s.push_back(static_cast<char>('0' + grid[i][j]));
                                        answers.push_back(s);
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }

    // 按 25 位数字（行优先）升序：定长字符串字典序即为数值序
    std::sort(answers.begin(), answers.end());

    if (answers.empty()) {
        std::printf("NONE\n");
        return 0;
    }
    for (size_t i = 0; i < answers.size(); ++i) {
        if (i != 0) std::printf("\n");
        const std::string& s = answers[i];
        for (int r = 0; r < 5; ++r) {
            std::printf("%c%c%c%c%c\n", s[r * 5 + 0], s[r * 5 + 1], s[r * 5 + 2], s[r * 5 + 3],
                        s[r * 5 + 4]);
        }
    }
    return 0;
}
