// UOJ #753 【APIO2022】火星  —— 分布式骨架位存储版（函数式通信题，不写 main）
//
// 模型（上一轮已与题面 + grader.cpp 双向核对）：
//   级别 k (0 <= k <= n-1) 处理 (i,j)，0 <= i,j <= m = 2(n-k-1)。
//   级别 k 的格 (i,j) 精确覆盖原图边长 L = 2k+3 的方块（行 i..i+L-1，列 j..j+L-1）。
//   9 个子块是级别 k-1 的格 (i+di, j+dj)，di,dj in {0,1,2}，边长 L-2。
//   级别 0 的子块即原始 1 bit 格：h[di][dj][0] = s[..]。
//   末级 k = n-1 只有 (0,0)，返回值须为岛屿数的二进制，最低位在首位。
//
// 本版策略（把"整块 L^2 bit"换成"骨架 |A|^2 bit"，不存连通性、不存划分）：
//   A(L) = {0,3,6,...,3*floor((L-2)/3)} ∪ {L-1}
//   S(L) = A(L) x A(L)，一格只存 S(L) 上这些位置的原图 0/1。
// 取回引理（本版的核心，已对 L=3..41 逐格穷举验证，脚本 /tmp/753b/skel.py）：
//   对任意 (x,y) in [0,L)^2，存在 di,dj in {0,1,2} 使
//     xp = x-di, yp = y-dj 满足 0 <= xp,yp <= L-3 且 xp,yp in A(L-2)。
//   证明要点：A(L) 的相邻元素间隔 <= 3、含 0 与 L-1，故 [0,L+1] 都被 {0,1,2} 平移命中；
//   末位 x=L-1 由 A 里显式补的 {L-1} 兜住（di=2 落到 L-3，正是 A(L-2) 的末位）。
//   ==> 父块要存的每个位都能从 9 个子块的骨架里读出；末级把 9 个子块骨架拼回整块再数岛。
// 位预算（判据 100）：|A(L)| = floor((L-2)/3) + 2，|A|^2 <= 100 <=> L <= 27（奇数）：
//   L = 3 -> 4 ; 5,7 -> 9 ; 9 -> 16 ; 11,13 -> 25 ; 15,17 -> 36/49 ; 19,21 -> 49/64 ; 23,25 -> 81 ; 27 -> 100
//   L = 29 -> 11^2 = 121 > 100  ==> 非末级只到 k = 12（L = 27），末级最多 k = 13（L = 29）
//   ==> n <= 14 完全精确。n >= 15 时在 k = 13（L = 29）显式 abort()，绝不静默截断/clamp。
//   下界说明：非末级 A(L) 必须 3-覆盖 [0,L+2)，最少 ceil((L+2)/3) 个元素，L=29 要 11 个（121 bit）
//   ==> 该"纯骨架位"方案的上限就是 n = 14，不是没试。
//   注意：旧的"n >= 6 就 abort"是旧版"整块 L^2 <= 100"的边界；本版把精确区间扩到 n <= 14，
//   所以失败边界同步改成 n >= 15（触发点 L=29 的 121 > 100），仍然是"显式 abort"而非静默。
//
// 与旧版的差别（uoj-753b.cpp）：不再存 L^2 的整块图案，只存 1/9 密度的骨架；
//   代价是每级多一层"按 (di,dj) 取回"的查表，收益是精确区间从 n <= 5 扩到 n <= 14。

#include "mars.h"

#include <vector>
#include <string>
#include <cstdlib>

namespace {

const int MAXSIDE = 64;   // L 上限：n <= 20 时末级 L = 41，取 64 留余量

// 轴骨架 A(L)：0,3,6,... (<= L-2) 加上末位 L-1（L <= 1 时只有 0，供级别 0 的子块使用）。
// 同时给出 位置 -> 骨架下标 的查表；不在骨架里记 -1。
void build_axis(int L, int *pos, int *idx, int &cnt)
{
    bool in[MAXSIDE];
    for (int t = 0; t < MAXSIDE; ++t) { in[t] = false; idx[t] = -1; }
    if (L <= 1) {
        in[0] = true;
    } else {
        if (L > MAXSIDE) abort();
        const int m = 3 * ((L - 2) / 3);   // 3 的倍数，且 <= L-2
        for (int x = 0; x <= m; x += 3) in[x] = true;
        in[L - 1] = true;                  // 末位兜底：di = 2 落到 L-3 = A(L-2) 的末位
    }
    cnt = 0;
    for (int x = 0; x < L; ++x)
        if (in[x]) { idx[x] = cnt; pos[cnt] = x; ++cnt; }
}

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
    const bool last = (k == n - 1); // 末级：只需输出岛屿数
    const int childL = L - 2;       // 子块（级别 k-1）边长

    std::string res(100, '0');

    // 子块骨架（两级都要用）：childL <= 1 时退化为单格 {0}
    int cpos[MAXSIDE], cidx[MAXSIDE], cnum = 0;
    if (childL >= 1) build_axis(childL, cpos, cidx, cnum);

    if (!last) {
        int pos[MAXSIDE], idx[MAXSIDE], num = 0;
        build_axis(L, pos, idx, num);
        if (num * num > 100) abort();   // 位预算超限：显式失败，不 clamp
        // 本级要存的每个骨架位，从某个子块的骨架里读回（取回引理保证必有一个 di,dj）
        for (int ax = 0; ax < num; ++ax)
            for (int ay = 0; ay < num; ++ay) {
                const int x = pos[ax], y = pos[ay];
                bool got = false;
                char bit = '0';
                for (int di = 0; di < 3 && !got; ++di)
                    for (int dj = 0; dj < 3 && !got; ++dj) {
                        const int xp = x - di, yp = y - dj;
                        if (xp < 0 || yp < 0 || xp > L - 3 || yp > L - 3) continue;
                        if (xp >= childL || yp >= childL) continue;
                        if (cidx[xp] < 0 || cidx[yp] < 0) continue;
                        bit = a[di][dj][cidx[xp] * cnum + cidx[yp]];
                        got = true;
                    }
                if (!got) abort();      // 取回引理不成立：绝不静默写 0
                res[idx[x] * num + idx[y]] = bit;
            }
        return res;
    }

    // 末级：用 9 个子块骨架把整块 L x L 还原出来，再数连通块
    if (L > MAXSIDE) abort();
    std::vector<std::string> g(L, std::string(L, '0'));
    for (int x = 0; x < L; ++x)
        for (int y = 0; y < L; ++y) {
            bool got = false;
            for (int di = 0; di < 3 && !got; ++di)
                for (int dj = 0; dj < 3 && !got; ++dj) {
                    const int xp = x - di, yp = y - dj;
                    if (xp < 0 || yp < 0 || xp > L - 3 || yp > L - 3) continue;
                    if (cidx[xp] < 0 || cidx[yp] < 0) continue;
                    g[x][y] = a[di][dj][cidx[xp] * cnum + cidx[yp]];
                    got = true;
                }
            if (!got) abort();
        }

    int cnt = count_islands(g, L);
    if (cnt < 0 || cnt >= (1 << 30)) abort();   // 自检：cnt 必须能放进低 31 位
    // 注意：移位宽度必须 < 32，否则 (int >> 33) 是 UB（x86 按 mod 32 截断）。
    // 本版最大 cnt = ceil(27^2/2) = 365（n <= 13），31 位足够。
    for (int b = 0; b < 31; ++b)
        if ((cnt >> b) & 1) res[b] = '1';
    return res;
}
