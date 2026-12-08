// UOJ #118 【UR #8】赴京赶考
// 关键观察：第 i 行到第 i+1 行（循环）的竖向移动，代价 = a_i xor a_{i+1}，
//           与列无关；第 j 列到第 j+1 列的横向移动，代价 = b_j xor b_{j+1}，与行无关。
//           故任意路径总代价 = 竖向步代价之和 + 横向步代价之和，两者可分离。
//           ⇒ 行环上 x_s→x_e 的最短路 + 列环上 y_s→y_e 的最短路，前缀和 O(1) 回答。
#include <cstdio>
#include <algorithm>
#include <vector>

static char ibuf[1 << 20];
static int ipos = 0, ilen = 0;

static inline int readChar() {
    if (ipos == ilen) {
        ilen = (int)fread(ibuf, 1, sizeof(ibuf), stdin);
        ipos = 0;
        if (ilen <= 0) return -1;
    }
    return (unsigned char)ibuf[ipos++];
}

static inline int readInt() {
    int c = readChar();
    while (c != -1 && (c < '0' || c > '9') && c != '-') c = readChar();
    int sign = 1;
    if (c == '-') { sign = -1; c = readChar(); }
    int v = 0;
    while (c >= '0' && c <= '9') { v = v * 10 + (c - '0'); c = readChar(); }
    return v * sign;
}

static void writeInt(int v) {
    if (v >= 10) writeInt(v / 10);
    putchar('0' + v % 10);
}

int main() {
    int n = readInt(), m = readInt();
    if (n <= 0 || m <= 0) return 0;

    std::vector<int> a(n), b(m);
    for (int i = 0; i < n; ++i) a[i] = readInt() & 1;
    for (int j = 0; j < m; ++j) b[j] = readInt() & 1;

    // sr[k] = sum_{i<k} (a_i xor a_{i+1 mod n})；行环上前进 x→y 的代价 = 循环区间和
    std::vector<int> sr(n + 1, 0), sc(m + 1, 0);
    for (int i = 0; i < n; ++i) sr[i + 1] = sr[i] + (a[i] ^ a[(i + 1) % n]);
    for (int j = 0; j < m; ++j) sc[j + 1] = sc[j] + (b[j] ^ b[(j + 1) % m]);
    const int totalR = sr[n], totalC = sc[m];

    int q = readInt();
    while (q-- > 0) {
        int xs = readInt() - 1, ys = readInt() - 1;
        int xe = readInt() - 1, ye = readInt() - 1;

        int dr = (xe >= xs) ? (sr[xe] - sr[xs]) : (totalR - sr[xs] + sr[xe]);
        dr = std::min(dr, totalR - dr);
        int dc = (ye >= ys) ? (sc[ye] - sc[ys]) : (totalC - sc[ys] + sc[ye]);
        dc = std::min(dc, totalC - dc);

        writeInt(dr + dc);
        putchar('\n');
    }
    return 0;
}
