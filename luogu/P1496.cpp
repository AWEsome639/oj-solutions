// P1496 火烧赤壁：n 个左闭右开区间 [a,b)，求并集长度
// 排序后合并即可
#include <cstdio>
#include <algorithm>
using namespace std;
typedef long long ll;
static ll A[20005], B[20005];
static int idx[20005];
static bool cmpI(int x, int y) { return A[x] < A[y]; }
int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;
    for (int i = 0; i < n; ++i) { scanf("%lld %lld", &A[i], &B[i]); idx[i] = i; }
    sort(idx, idx + n, cmpI);
    ll total = 0;
    ll curL = A[idx[0]], curR = B[idx[0]];
    for (int k = 1; k < n; ++k) {
        int i = idx[k];
        if (A[i] > curR) { total += curR - curL; curL = A[i]; curR = B[i]; }
        else if (B[i] > curR) curR = B[i];
    }
    total += curR - curL;
    printf("%lld\n", total);
    return 0;
}
