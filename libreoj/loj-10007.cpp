// loj-10007 「一本通 1.1 练习 3」线段
// 题意：n 条线段 [a_i, b_i]，选尽量多条使两两没有重合部分（端点相接可以）。
// 做法：经典区间调度 —— 按右端点升序排序，能选就选（a >= 上次选的 b）。
//       n <= 1e6，用 fread 快读。复杂度 O(n log n)。
#include <cstdio>
#include <algorithm>
using namespace std;

static const int MAXN = 1000005;
static int A[MAXN], B[MAXN];
static int idx[MAXN];

bool cmp(const int &x, const int &y) {
    if (B[x] != B[y]) return B[x] < B[y];
    return A[x] < A[y];
}

static char buf[1 << 25];
static int bufLen = 0, bufPos = 0;

static inline int readInt() {
    if (bufPos == bufLen) {
        bufLen = (int)fread(buf, 1, sizeof(buf), stdin);
        bufPos = 0;
        if (bufLen <= 0) return -1;
    }
    while (bufPos < bufLen && (buf[bufPos] < '0' || buf[bufPos] > '9')) bufPos++;
    int x = 0;
    while (bufPos < bufLen && buf[bufPos] >= '0' && buf[bufPos] <= '9') {
        x = x * 10 + (buf[bufPos] - '0');
        bufPos++;
    }
    return x;
}

int main() {
    int n = readInt();
    for (int i = 0; i < n; i++) {
        A[i] = readInt();
        B[i] = readInt();
        idx[i] = i;
    }
    sort(idx, idx + n, cmp);
    int cnt = 0;
    int last = -1;
    for (int k = 0; k < n; k++) {
        int i = idx[k];
        if (A[i] >= last) {
            cnt++;
            last = B[i];
        }
    }
    printf("%d\n", cnt);
    return 0;
}
