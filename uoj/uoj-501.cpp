// UOJ #501 【JOISC2020】建筑装饰 4
// 传统构造题（非交互，无 SPJ；输出 A/B 串，多解任意）
// 做法：前向 DP，状态 (位置 i, C_i 取自 A 还是 B) 对应的「可选 A 的个数」构成一段连续区间 [lo,hi]。
//       转移只有两种来源（上一位置取 A / 取 B），区间各自整体平移 +1 或不动，合并后仍连续。
//       末尾取到 N 后从后往前按区间逐一回代即可。
// 复杂度 O(N) 时间、O(N) 内存；最坏 M=2N=10^6 个状态。
#include <cstdio>
#include <cstdlib>
#include <vector>
#include <algorithm>

namespace {
const int BUF = 1 << 16;
char buf[BUF];
int bufLen = 0, bufPos = 0;

inline int nextChar() {
    if (bufPos == bufLen) {
        bufLen = (int)fread(buf, 1, BUF, stdin);
        bufPos = 0;
        if (bufLen <= 0) return -1;
    }
    return buf[bufPos++];
}

int readInt() {
    int c = nextChar();
    while (c != -1 && (c < '0' || c > '9')) c = nextChar();
    int x = 0;
    while (c >= '0' && c <= '9') {
        x = x * 10 + (c - '0');
        c = nextChar();
    }
    return x;
}

// 把区间 [l,r]（l<0 表示空）并入 [lo,hi]
inline void addRange(int& lo, int& hi, int l, int r) {
    if (l < 0) return;
    if (lo < 0) { lo = l; hi = r; return; }
    if (l < lo) lo = l;
    if (r > hi) hi = r;
}
}  // namespace

int main() {
    int N = readInt();
    if (N < 1) return 0;
    int M = 2 * N;
    std::vector<int> A(M), B(M);
    for (int i = 0; i < M; i++) A[i] = readInt();
    for (int i = 0; i < M; i++) B[i] = readInt();

    std::vector<int> loA(M, -1), hiA(M, -1), loB(M, -1), hiB(M, -1);
    // 位置 0：取 A 用掉 1 个 A；取 B 用掉 0 个 A
    loA[0] = hiA[0] = 1;
    loB[0] = hiB[0] = 0;

    for (int i = 1; i < M; i++) {
        int lo = -1, hi = -1;
        if (A[i] >= A[i - 1]) addRange(lo, hi, loA[i - 1] < 0 ? -1 : loA[i - 1] + 1,
                                       loA[i - 1] < 0 ? -1 : hiA[i - 1] + 1);
        if (A[i] >= B[i - 1]) addRange(lo, hi, loB[i - 1] < 0 ? -1 : loB[i - 1] + 1,
                                       loB[i - 1] < 0 ? -1 : hiB[i - 1] + 1);
        loA[i] = lo; hiA[i] = hi;

        lo = -1; hi = -1;
        if (B[i] >= A[i - 1]) addRange(lo, hi, loA[i - 1], hiA[i - 1]);
        if (B[i] >= B[i - 1]) addRange(lo, hi, loB[i - 1], hiB[i - 1]);
        loB[i] = lo; hiB[i] = hi;
    }

    const int last = M - 1;
    char cur;
    if (loA[last] >= 0 && N >= loA[last] && N <= hiA[last]) cur = 'A';
    else if (loB[last] >= 0 && N >= loB[last] && N <= hiB[last]) cur = 'B';
    else { puts("-1"); return 0; }

    std::vector<char> ans(M + 1);
    ans[last] = cur;
    int j = N;  // 前缀里已用的 A 的个数
    for (int i = last; i >= 1; i--) {
        int curVal = (cur == 'A' ? A[i] : B[i]);
        int jp = j - (cur == 'A' ? 1 : 0);  // 位置 i-1 前缀里 A 的个数
        if (loA[i - 1] >= 0 && jp >= loA[i - 1] && jp <= hiA[i - 1] && A[i - 1] <= curVal) {
            cur = 'A';
        } else if (loB[i - 1] >= 0 && jp >= loB[i - 1] && jp <= hiB[i - 1] && B[i - 1] <= curVal) {
            cur = 'B';
        } else {
            puts("-1");
            return 0;
        }
        j = jp;
        ans[i - 1] = cur;
    }
    ans[M] = '\0';
    puts(&ans[0]);
    return 0;
}
