// UOJ #753 【APIO2022】火星  —— 朴素版（函数式通信题，不写 main）
//
// 模型（已用题面 + grader.cpp 双向核对）：
//   级别 k (0 <= k <= n-1) 处理 (i,j)，0 <= i,j <= m = 2(n-k-1)。
//   级别 k 的格 (i,j) 精确覆盖原图边长 L = 2k+3 的方块：行 i..i+L-1，列 j..j+L-1。
//   9 个子块是级别 k-1 的格 (i+di, j+dj)，di,dj in {0,1,2}，边长 L-2。
//   级别 0 的子块即原始 1 bit 格：h[di][dj][0] = s[..]。
//   末级 k = n-1 只有 (0,0)，返回值须为岛屿数的二进制，最低位在首位。
//
// 本版策略：把整块 (2k+3)^2 的 0/1 图案平铺进 100 bit（索引 px*L+py）。
//   精确条件：非末级需存储，要求 L^2 <= 100  <=>  L <= 10  <=>  k <= 3；
//   末级只输出计数，不存图案，所以 n-1 <= 4 时仍然精确。
//   ==> n <= 5 完全正确（覆盖子任务 n<=2 (6 分) 与 n<=4 (8 分)）。
//   超预算一律 abort()，绝不静默截断（未做任何 clamp）。

#include "mars.h"

#include <vector>
#include <string>
#include <cstdlib>
#include <cstdio>

namespace {

const int MAXSIDE = 64;   // 末级最大重建边长上限（n<=5 时为 11）

int count_islands(const std::vector<std::string> &g, int L)
{
    static int vis[MAXSIDE][MAXSIDE];
    for (int x = 0; x < L; ++x)
        for (int y = 0; y < L; ++y)
            vis[x][y] = 0;

    int islands = 0;
    static int qx[MAXSIDE * MAXSIDE], qy[MAXSIDE * MAXSIDE];
    for (int x0 = 0; x0 < L; ++x0)
        for (int y0 = 0; y0 < L; ++y0) {
            if (g[x0][y0] != '1' || vis[x0][y0]) continue;
            ++islands;
            int head = 0, tail = 0;
            qx[tail] = x0; qy[tail] = y0; ++tail;
            vis[x0][y0] = 1;
            while (head < tail) {
                int x = qx[head], y = qy[head]; ++head;
                static const int dx[4] = {1, -1, 0, 0};
                static const int dy[4] = {0, 0, 1, -1};
                for (int d = 0; d < 4; ++d) {
                    int nx = x + dx[d], ny = y + dy[d];
                    if (nx < 0 || ny < 0 || nx >= L || ny >= L) continue;
                    if (g[nx][ny] != '1' || vis[nx][ny]) continue;
                    vis[nx][ny] = 1;
                    qx[tail] = nx; qy[tail] = ny; ++tail;
                }
            }
        }
    return islands;
}

} // namespace

std::string process(std::vector<std::vector<std::string> > a, int i, int j, int k, int n)
{
    (void)i; (void)j;
    const int L = 2 * k + 3;        // 本级格覆盖的方块边长
    const int childL = L - 2;       // 每个子块的边长（级别 k-1）
    const bool last = (k == n - 1); // 末级：只需输出岛屿数

    std::string res(100, '0');

    if (!last) {
        // 必须把整块图案向下传递
        if (L > MAXSIDE) abort();
        if (L * L > 100) abort();  // 位预算超限：显式失败，不 clamp
        std::vector<std::string> g(L, std::string(L, '0'));
        for (int di = 0; di < 3; ++di)
            for (int dj = 0; dj < 3; ++dj)
                for (int x = 0; x < childL; ++x)
                    for (int y = 0; y < childL; ++y)
                        g[di + x][dj + y] = a[di][dj][x * childL + y];
        for (int x = 0; x < L; ++x)
            for (int y = 0; y < L; ++y)
                res[x * L + y] = g[x][y];
        return res;
    }

    // 末级：9 个子块的图案无重叠拼成 L x L，数连通块
    if (L > MAXSIDE) abort();
    std::vector<std::string> g(L, std::string(L, '0'));
    for (int di = 0; di < 3; ++di)
        for (int dj = 0; dj < 3; ++dj)
            for (int x = 0; x < childL; ++x)
                for (int y = 0; y < childL; ++y)
                    g[di + x][dj + y] = a[di][dj][x * childL + y];

    int cnt = count_islands(g, L);
    if (cnt < 0 || cnt >= 100) abort();   // 位数自检：cnt 必须能放进 100 bit
    // 注意：移位宽度必须 < 32，否则 (int >> 33) 是 UB（x86 按 mod 32 截断，
    // 会把 b=1 的位顺带写到 b=33 上；本版正是踩过这个坑）。
    for (int b = 0; b < 32; ++b)
        if ((cnt >> b) & 1) res[b] = '1';
    return res;
}
