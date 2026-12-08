// LOJ 524 「LibreOJ β Round #4」游戏
// 结论（已用 n<=4 的极小极大暴力验证）：
//   设 X 的个数为 k。
//   k=0 : 先手胜 iff 逆序对数为奇数（游戏无落子，直接判定）
//   n=1 : 先手负（只有 0 个逆序对）
//   k>=1, n>=2 : 最后一手能自由翻转总逆序对奇偶性，故先手胜 iff k 为奇数
#include <cstdio>
#include <cstring>
#include <cstdlib>

static int n;
static long long a[100005];
static int isX[100005];

// ---- Fenwick for inversion parity ----
static int bit[100005];
static inline void upd(int i) { for (; i <= n; i += i & -i) bit[i]++; }
static inline int qry(int i) { int s = 0; for (; i > 0; i -= i & -i) s += bit[i]; return s; }

static int cmpLL(const void *pa, const void *pb) {
    long long x = *(const long long *)pa, y = *(const long long *)pb;
    return (x < y) ? -1 : (x > y ? 1 : 0);
}

int main() {
    if (scanf("%d", &n) != 1) return 0;
    int k = 0;
    char buf[64];
    for (int i = 0; i < n; i++) {
        scanf("%s", buf);
        if (buf[0] == 'X') { isX[i] = 1; k++; }
        else { isX[i] = 0; a[i] = atoll(buf); }
    }
    if (k == 0) {
        // compress integer values
        static long long vals[100005];
        int m = 0;
        for (int i = 0; i < n; i++) if (!isX[i]) vals[m++] = a[i];
        qsort(vals, m, sizeof(long long), cmpLL);
        long long inv = 0;
        memset(bit, 0, sizeof(bit));
        for (int i = n - 1; i >= 0; i--) {
            // rank of a[i]
            int lo = 0, hi = m - 1;
            while (lo < hi) { int mid = (lo + hi) >> 1; if (vals[mid] < a[i]) lo = mid + 1; else hi = mid; }
            int r = lo + 1;
            inv += qry(r - 1);
            upd(r);
        }
        printf("%c\n", (inv & 1) ? 'W' : 'L');
        return 0;
    }
    if (n == 1) { printf("L\n"); return 0; }
    printf("%c\n", (k & 1) ? 'W' : 'L');
    return 0;
}
