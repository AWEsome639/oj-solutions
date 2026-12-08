// Vijos P1652 笨笨的烟花摆放
//
// 题意：短语 s（'A'~'Z' 与空格，长度 <= 255，n <= 200）中每个字符展开成一个
//   5n 行 x 5n 列的"方阵"。方阵由 5x5 个"格点"组成，第 1、5 列恒为空白格点，
//   中间 3 列为字母格点；每个格点自身是 n*n 的点阵，图状共 10 种。
//
// 格点图状的规律（由题面 X 的 n=5 放大图、给出的 6 个图状、以及样例 VIJOS 的
// n=2 输出反解，并逐字节核对）：
//   把格点看成 n*n 的方块，令像素坐标为 (r,c) ∈ [0,n)^2，定义四个"半边三角形"
//       A: r + c <= n-1      （左上）
//       B: r <= c            （右上）
//       C: c <= r            （左下）
//       D: r + c >= n-1      （右下）
//   则四个角图状 a=A, b=B, c=C, d=D；四条边图状是相邻两角之交：
//       v = A & B（上）, ^ = C & D（下）, } = A & C（左）, { = B & D（右）；
//   o = 满格, 空格 = 全空。
//   该模型逐字节复现题面全部 25 行 X(n=5)、样例 10 行 VIJOS(n=2)，
//   并复现题面直接给出的 v/} /{/^/空格/o 六个 n=5 图状。
//
// 输出规模：5n 行，每行 5n*|s| 列，最大 1000 x 255000 ≈ 2.55e8 字符，
//   故整行先拼进 string 再 fwrite（一次一行的缓冲输出）。
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>
#include <vector>

// 26 个字母的 5 行 x 3 列格点表（15 个字符；' ' 表示空白格点）
static const char *LET[26] = {
    "aobo ooooo oo o",  // A
    "oobo ooo{o oood",  // B
    "aobo oo  o ocod",  // C
    "oobo oo oo oood",  // D
    "oooo  oooo  ooo",  // E
    "oooo  oooo  o  ",  // F
    "aobo oo  ococod",  // G
    "o oo ooooo oo o",  // H
    "ooo o  o  o ooo",  // I
    "ooo o  o  o oo ",  // J
    "o ooaooo{ocoo o",  // K
    "o  o  o  o  ooo",  // L
    "ovooooooooooooo",  // M
    "oboooooooooooco",  // N
    "aobo oo oo ocod",  // O
    "oobo ooodo  o  ",  // P
    "aobo oo oo oco{",  // Q
    "oobo ooo{o oo o",  // R
    "aobobocobococod",  // S
    "ooo o  o  o  o ",  // T
    "o oo oo oovocod",  // U
    "o oo oo oo o o ",  // V
    "ooooooooooooo^o",  // W
    "o oovo}o{o^oo o",  // X
    "o oo ocod o  o ",  // Y
    "ooo aoaodod ooo",  // Z
};

static const char GLYPH[10] = { ' ', 'a', 'b', 'c', 'd', 'o', 'v', '^', '}', '{' };

static int n;
static char c1 = '.', c2 = '*';

int main() {
    // ---------- 读入（c1 可能是空格，不能用 >> 读） ----------
    std::string in;
    {
        char buf[1 << 16];
        size_t got;
        while ((got = fread(buf, 1, sizeof(buf), stdin)) > 0) in.append(buf, got);
    }
    size_t pos = 0;
    while (pos < in.size() && (in[pos] == ' ' || in[pos] == '\t' || in[pos] == '\n' || in[pos] == '\r')) ++pos;
    n = 0;
    while (pos < in.size() && in[pos] >= '0' && in[pos] <= '9') { n = n * 10 + (in[pos] - '0'); ++pos; }

    size_t eol = in.find('\n', pos);
    std::string rem = (eol == std::string::npos) ? in.substr(pos) : in.substr(pos, eol - pos);
    while (!rem.empty() && rem.back() == '\r') rem.pop_back();
    pos = (eol == std::string::npos) ? in.size() : eol + 1;

    if (rem.size() >= 2) {                       // 两个字符与 n 同一行
        c1 = rem[0]; c2 = rem[1];
    } else {
        if (!rem.empty()) c1 = rem[0];
        size_t e2 = in.find('\n', pos);
        std::string l2 = (e2 == std::string::npos) ? in.substr(pos) : in.substr(pos, e2 - pos);
        while (!l2.empty() && l2.back() == '\r') l2.pop_back();
        pos = (e2 == std::string::npos) ? in.size() : e2 + 1;
        if (rem.empty()) {
            if (l2.size() >= 2) { c1 = l2[0]; c2 = l2[1]; }
            else if (l2.size() == 1) { c1 = l2[0]; c2 = ' '; }
        } else if (!l2.empty()) {
            c2 = l2[0];
        }
    }

    std::string s;                               // 第三行：短语
    if (pos < in.size()) {
        size_t e3 = in.find('\n', pos);
        s = (e3 == std::string::npos) ? in.substr(pos) : in.substr(pos, e3 - pos);
        while (!s.empty() && s.back() == '\r') s.pop_back();
    }

    const int W = 5 * n;        // 一个字母的宽度
    const int H = 5 * n;        // 总行数

    // rowstr[g] 的第 k 行（n 个字符）= 图状 g 在该行的像素。
    // 每个图状 = 满格减去一段连续"缺口"区间 [lo,hi]（缺口填 c1，其余填 c2）。
    std::vector<std::string> rowstr(10);
    for (int g = 0; g < 10; ++g) {
        char gch = GLYPH[g];
        rowstr[g].assign((size_t)H * (size_t)n, c2);
        for (int k = 0; k < H; ++k) {
            const int r = k % n;
            char *dst = &rowstr[g][(size_t)k * n];
            int lo = 0, hi = -1;                       // 默认无缺口（满格）
            switch (gch) {
                case 'o': lo = 0;  hi = -1; break;                       // 满格
                case ' ': lo = 0;  hi = n - 1; break;                    // 全空
                case 'a': lo = 0;  hi = n - 1 - r; break;                // A
                case 'b': lo = r;  hi = n - 1; break;                    // B
                case 'c': lo = 0;  hi = r; break;                        // C
                case 'd': lo = n - 1 - r; hi = n - 1; break;             // D
                case 'v': lo = r;  hi = n - 1 - r; break;                // A & B
                case '^': lo = n - 1 - r; hi = r; break;                 // C & D
                case '}': lo = 0;  hi = (r < n - 1 - r) ? r : (n - 1 - r); break;   // A & C
                default : lo = (r > n - 1 - r) ? r : (n - 1 - r); hi = n - 1; break; // B & D
            }
            for (int c = lo; c <= hi; ++c) dst[c] = c1;
        }
    }

    // ---------- 输出 ----------
    static char obuf[1 << 20];
    setvbuf(stdout, obuf, _IOFBF, sizeof(obuf));

    int blankIdx = 0;                    // GLYPH[0] == ' '
    std::string blk[26];
    std::vector<char> used(26, 0);
    for (size_t i = 0; i < s.size(); ++i)
        if (s[i] >= 'A' && s[i] <= 'Z') used[s[i] - 'A'] = 1;

    std::string row;
    row.reserve((size_t)W * (s.empty() ? 1 : s.size()) + 8);
    for (int k = 0; k < H; ++k) {
        const int cr = k / n;
        const char *blankRow = rowstr[blankIdx].data() + (size_t)k * n;
        for (int ci = 0; ci < 26; ++ci) {
            if (!used[ci]) continue;
            std::string &b = blk[ci];
            const char *cs = LET[ci];
            b.clear();
            b.append(blankRow, n);                       // 第 1 列空白
            for (int j = 0; j < 3; ++j) {                // 中间 3 列字母格点
                char gch = cs[cr * 3 + j];
                int gi = 0;
                for (int t = 0; t < 10; ++t) if (GLYPH[t] == gch) { gi = t; break; }
                b.append(rowstr[gi].data() + (size_t)k * n, n);
            }
            b.append(blankRow, n);                       // 第 5 列空白
        }
        row.clear();
        for (size_t i = 0; i < s.size(); ++i) {
            char ch = s[i];
            if (ch >= 'A' && ch <= 'Z') row += blk[ch - 'A'];
            else row.append((size_t)W, c1);              // 空格字符 = 5 个空白格点
        }
        fwrite(row.data(), 1, row.size(), stdout);
        fputc('\n', stdout);
    }
    fflush(stdout);
    return 0;
}
