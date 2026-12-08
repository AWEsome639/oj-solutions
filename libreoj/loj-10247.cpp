// LibreOJ #10247 「一本通 6.7 练习 4」S-Nim
// 原题：HDU 1536 / POJ 2960
//
// 题意：给定可取石子数集合 S = {s_1, ..., s_k}（k <= 100, s_i <= 1e4）；
//       多组数据。每组给出 m 个局面（m <= 100），每个局面 n 堆（n <= 100,
//       a_i <= 1e4）。两人轮流从某一堆中取走 S 里的一个数，取不动者输。
//       逐局面输出先手胜负：W 必胜 / L 必败。读到 k == 0 结束。
//
// 做法：SG 定理。单堆游戏
//           g(0) = 0,  g(x) = mex{ g(x - s) : s in S, s <= x }
//       整个局面的 SG = 各堆 g(a_i) 的异或和；异或和非 0 则先手胜(W)，
//       否则先手败(L)。mex 用「时间戳标记」数组，每层只写不清零。
//
// 复杂度：每组 O(maxA * k + m * n)，maxA = max a_i <= 1e4；空间 O(maxA + k)。
//       注意 SG 只算到该组出现的最大石子数，不做 1e4 的固定上限。

#include <cstdio>
#include <vector>
#include <string>
#include <algorithm>

namespace {

const int BUFSIZE = 1 << 20;
char buf[BUFSIZE];
int inpos = 0, inlen = 0;

// 取一个字符；输入耗尽返回 -1。
inline int gc() {
    if (inpos >= inlen) {
        inlen = (int)fread(buf, 1, BUFSIZE, stdin);
        inpos = 0;
        if (inlen <= 0) { inlen = 0; return -1; }
    }
    return (unsigned char)buf[inpos++];
}

// 读一个整数；输入耗尽返回 -1（题面数据均非负，可安全作哨兵）。
inline int nextInt() {
    int c;
    do {
        c = gc();
        if (c < 0) return -1;
    } while (c <= ' ');
    int sign = 1;
    if (c == '-') {
        sign = -1;
        c = gc();
        if (c < 0) return -1;
    }
    int x = 0;
    while (c >= '0' && c <= '9') {
        x = x * 10 + (c - '0');
        c = gc();
    }
    return x * sign;
}

}  // namespace

int main() {
    int k;
    while ((k = nextInt()) > 0) {
        std::vector<int> s(k);
        for (int i = 0; i < k; ++i) s[i] = nextInt();
        // 允许列表去重（重复的 s 不改变可达集合）并按升序排列，便于提前 break。
        std::sort(s.begin(), s.end());
        s.erase(std::unique(s.begin(), s.end()), s.end());
        const int kk = (int)s.size();

        int m = nextInt();
        if (m < 0) break;                    // 输入意外截断，安全退出

        std::vector<std::vector<int> > pos(m);
        int maxA = 0;
        for (int i = 0; i < m; ++i) {
            int n = nextInt();
            if (n < 0) n = 0;
            pos[i].resize(n);
            for (int j = 0; j < n; ++j) {
                int a = nextInt();
                if (a < 0) a = 0;
                pos[i][j] = a;
                if (a > maxA) maxA = a;
            }
        }

        // 单堆 SG 表，只需算到本组出现过的最大石子数。
        std::vector<int> sg((size_t)maxA + 1, 0);
        std::vector<int> seen(kk + 2, 0);    // 时间戳标记，容量 k 个候选的 mex 上界为 k
        for (int x = 1; x <= maxA; ++x) {
            const int stamp = x;
            for (int i = 0; i < kk; ++i) {
                if (s[i] > x) break;         // s 已升序，后面的都不可取
                const int v = sg[x - s[i]];
                if (v < (int)seen.size()) seen[v] = stamp;
            }
            int g = 0;
            while (g < (int)seen.size() && seen[g] == stamp) ++g;
            sg[x] = g;
        }

        std::string out;
        out.reserve((size_t)m);
        for (int i = 0; i < m; ++i) {
            int x = 0;
            for (size_t j = 0; j < pos[i].size(); ++j) x ^= sg[pos[i][j]];
            out.push_back(x ? 'W' : 'L');
        }
        fputs(out.c_str(), stdout);
        fputc('\n', stdout);
    }
    return 0;
}
