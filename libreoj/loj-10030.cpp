// LibreOJ #10030 「一本通 1.4 练习 2」Keyboarding
// 原题：ICPC World Finals 2015 Problem F "Keyboarding"
//
// 题意：给定 r*c 的屏幕键盘，光标从左上角出发。每次按方向键，光标跳到该方向上
// 最近的、字符与"当前位置字符"不同的格子；若不存在则原地不动（白按一次，永不
// 优于不动）。按选择键则把光标所在字符打印出来。求打印 S 再加末尾换行（换行即
// 键盘上的 '*' 键）所需的最少按键次数。
//
// 建模：状态 = (k, cell)，表示已经打印了目标文本的前 k 个字符、光标在 cell。
//   * 方向键：4 条边，代价 1，去向预先算好的 jump 表（k 不变）；
//   * 选择键：仅当 key[cell] == target[k] 才有边，k -> k+1，代价 1。
//   （打印出与目标不符的字符一定不会出现在最优解里，故这些边直接丢掉。）
// 所有边权都是 1 => 逐层 BFS（按距离分层，用 bitset 记访问标记）即可得到最短路，
// 第一次生成 k == m 的状态时其层数就是答案。
//
// 复杂度：状态数 (|S|+2)*(r*c) <= 10002*2500 = 2.5e7，每条至多 5 条边，
// 时间 O(|S| * r * c)，空间 O(1/8 * |S| * r * c + r*c)（访问标记是 bitset）。

#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <string>
#include <vector>

int main() {
    // ---------- 一次性读入 stdin，再按空白切成 token ----------
    std::string raw;
    {
        char buf[1 << 16];
        std::size_t n;
        while ((n = std::fread(buf, 1, sizeof buf, stdin)) > 0) raw.append(buf, n);
    }

    std::vector<std::string> tok;
    for (std::size_t i = 0, n = raw.size(); i < n;) {
        while (i < n && static_cast<unsigned char>(raw[i]) <= ' ') ++i;
        std::size_t j = i;
        while (j < n && static_cast<unsigned char>(raw[j]) > ' ') ++j;
        if (j > i) tok.push_back(raw.substr(i, j - i));
        i = j;
    }
    if (tok.size() < 2) return 0;  // 空输入

    const int r = std::atoi(tok[0].c_str());
    const int c = std::atoi(tok[1].c_str());
    if (r <= 0 || c <= 0 || tok.size() < static_cast<std::size_t>(2 + r)) return 0;

    const int rc = r * c;
    std::vector<char> key(static_cast<std::size_t>(rc), '-');
    for (int i = 0; i < r; ++i) {
        const std::string &row = tok[static_cast<std::size_t>(2 + i)];
        const int len = static_cast<int>(row.size());
        for (int j = 0; j < c && j < len; ++j)
            key[static_cast<std::size_t>(i * c + j)] = row[static_cast<std::size_t>(j)];
    }

    // 目标文本 = S 再接一个换行（换行由 '*' 键打印出来）；S 无空白字符，故剩余
    // token 全部拼接即为其内容（顺带兼容 S 被折行/空串的情况）。
    std::string target;
    for (std::size_t t = static_cast<std::size_t>(2 + r); t < tok.size(); ++t) target += tok[t];
    target.push_back('*');

    // ---------- jump[cell*4 + d]：按方向 d 后落到的格子，-1 表示不会移动 ----------
    // 顺序：0=上, 1=下, 2=左, 3=右；按定义直接沿该方向扫描，跳过与当前字符相同的格子。
    std::vector<int> jump(static_cast<std::size_t>(rc) * 4, -1);
    for (int i = 0; i < r; ++i) {
        for (int j = 0; j < c; ++j) {
            const int cell = i * c + j;
            const char ch = key[static_cast<std::size_t>(cell)];
            int *dst = &jump[static_cast<std::size_t>(cell) * 4];
            for (int x = i - 1; x >= 0; --x)
                if (key[static_cast<std::size_t>(x * c + j)] != ch) { dst[0] = x * c + j; break; }
            for (int x = i + 1; x < r; ++x)
                if (key[static_cast<std::size_t>(x * c + j)] != ch) { dst[1] = x * c + j; break; }
            for (int y = j - 1; y >= 0; --y)
                if (key[static_cast<std::size_t>(i * c + y)] != ch) { dst[2] = i * c + y; break; }
            for (int y = j + 1; y < c; ++y)
                if (key[static_cast<std::size_t>(i * c + y)] != ch) { dst[3] = i * c + y; break; }
        }
    }

    const int m = static_cast<int>(target.size());  // 必须打印的字符个数（含末尾换行）
    // 状态编码：(k << shift) | cell，cell 占低 shift 位
    int shift = 0;
    while ((1 << shift) < rc) ++shift;
    const std::uint32_t cellMask = (1u << shift) - 1u;

    const std::size_t stateCnt = static_cast<std::size_t>(m + 1) * static_cast<std::size_t>(rc);
    std::vector<std::uint32_t> seen((stateCnt + 31) / 32, 0);  // 访问标记 bitset

    std::vector<std::uint32_t> cur, nxt;
    cur.reserve(64);
    nxt.reserve(64);

    seen[0] = 1u;  // 状态 (k=0, cell=0)
    cur.push_back(0u);

    int answer = -1;
    for (int dist = 0; !cur.empty() && answer < 0; ++dist) {
        nxt.clear();
        for (std::size_t s = 0; s < cur.size(); ++s) {
            const std::uint32_t id = cur[s];
            const int k = static_cast<int>(id >> shift);
            const int cell = static_cast<int>(id & cellMask);
            const int *dst = &jump[static_cast<std::size_t>(cell) * 4];

            for (int d = 0; d < 4; ++d) {
                const int t = dst[d];
                if (t < 0) continue;  // 该方向没有不同字符，白按不如不按
                const std::size_t idx = static_cast<std::size_t>(k) * rc + t;
                const std::uint32_t bit = 1u << (idx & 31u);
                if (seen[idx >> 5] & bit) continue;
                seen[idx >> 5] |= bit;
                nxt.push_back((static_cast<std::uint32_t>(k) << shift) |
                              static_cast<std::uint32_t>(t));
            }

            if (k < m && key[static_cast<std::size_t>(cell)] == target[static_cast<std::size_t>(k)]) {
                const int nk = k + 1;
                if (nk == m) {  // 目标文本打完，当前层数 + 1 就是最短距离
                    answer = dist + 1;
                    break;
                }
                const std::size_t idx = static_cast<std::size_t>(nk) * rc + cell;
                const std::uint32_t bit = 1u << (idx & 31u);
                if (!(seen[idx >> 5] & bit)) {
                    seen[idx >> 5] |= bit;
                    nxt.push_back((static_cast<std::uint32_t>(nk) << shift) |
                                  static_cast<std::uint32_t>(cell));
                }
            }
        }
        cur.swap(nxt);
    }

    std::printf("%d\n", answer);  // 题目保证有解；无解时为 -1（仅用于自测）
    return 0;
}
