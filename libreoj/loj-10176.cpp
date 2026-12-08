// LOJ 10176 「一本通 5.5 例 2」最大连续和
// 前缀和 S，答案 = max_j ( S[j] - min_{j-m <= i <= j-1} S[i] )，用单调队列维护窗口最小值。
#include <cstdio>
#include <algorithm>
using namespace std;

static long long S[200005];
static int dq[200005];

int main() {
    int n, m;
    if (scanf("%d %d", &n, &m) != 2) return 0;
    S[0] = 0;
    for (int i = 1; i <= n; i++) { int x; scanf("%d", &x); S[i] = S[i - 1] + x; }
    int head = 0, tail = 0;
    dq[tail++] = 0;
    long long best = -(1LL << 62);
    for (int j = 1; j <= n; j++) {
        while (head < tail && dq[head] < j - m) head++;
        if (head < tail) {
            long long v = S[j] - S[dq[head]];
            if (v > best) best = v;
        }
        while (head < tail && S[dq[tail - 1]] >= S[j]) tail--;
        dq[tail++] = j;
    }
    printf("%lld\n", best);
    return 0;
}
