// UOJ #180 【UR #12】实验室外的攻防战
// 完整程序，标准输入输出。判定 A 能否通过「交换相邻的降序对」变成 B。
// 结论：可行 <=> 对 B 中每一对逆序 (i<j, B[i]>B[j])，都有 posA[B[i]] < posA[B[j]]。
// 线段树按值域维护「已出现(在 B 中更靠前)的值的 posA 最大值」，逐位判定。
#include <cstdio>
#include <algorithm>
#include <vector>

namespace {

char buf[1 << 22];
int bufLen = 0;
int bufPos = 0;

inline int readChar() {
    if (bufPos == bufLen) {
        bufLen = static_cast<int>(fread(buf, 1, sizeof(buf), stdin));
        bufPos = 0;
        if (bufLen == 0) return -1;
    }
    return static_cast<unsigned char>(buf[bufPos++]);
}

inline int readInt() {
    int c = readChar();
    while (c != -1 && (c < '0' || c > '9')) c = readChar();
    int x = 0;
    while (c >= '0' && c <= '9') {
        x = x * 10 + (c - '0');
        c = readChar();
    }
    return x;
}

}  // namespace

int main() {
    int n = readInt();
    if (n <= 0) return 0;

    std::vector<int> posInA(n + 1, 0);
    for (int i = 1; i <= n; ++i) {
        int x = readInt();
        if (x >= 1 && x <= n) posInA[x] = i;
    }
    std::vector<int> B(n + 1, 0);
    for (int i = 1; i <= n; ++i) B[i] = readInt();

    int sz = 1;
    while (sz < n) sz <<= 1;
    std::vector<int> seg(2 * sz, 0);  // 叶子 sz+v-1 对应「值 v」

    bool ok = true;
    for (int i = 1; i <= n; ++i) {
        int v = B[i];
        int c = posInA[v];
        // 询问值域 [v+1, n] 内已出现值的 posInA 最大值
        int best = 0;
        int l = sz + v;           // 值 v+1 的叶子
        int r = sz + n - 1;       // 值 n 的叶子
        while (l <= r) {
            if (l & 1) best = std::max(best, seg[l++]);
            if (!(r & 1)) best = std::max(best, seg[r--]);
            l >>= 1;
            r >>= 1;
        }
        // 存在更靠前的更大值 x 满足 posA[x] > posA[v] => 该逆序对无法调整
        if (best > c) {
            ok = false;
            break;
        }
        int p = sz + v - 1;
        seg[p] = c;
        for (p >>= 1; p >= 1; p >>= 1) {
            seg[p] = std::max(seg[p << 1], seg[p << 1 | 1]);
        }
    }

    std::puts(ok ? "YES" : "NO");
    return 0;
}
