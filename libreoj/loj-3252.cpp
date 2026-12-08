#include <cstdio>
#include <algorithm>

// LOJ-3252 「JOI 2020 Final」只不过是长的领带
// 奇怪感 = max{a-b, 0}。给定 N+1 条领带、N 个员工，去掉一条后求「最大奇怪感」的最小值。
// 结论：把 A 与 B 都升序排序后按位配对最优（交换逆序对不会使最大值变大），
// 去掉排序后第 i 条时，配对为 A[k]-B[k] (k<i) 与 A[k+1]-B[k] (k>=i)。
// 前缀 max + 后缀 max 即可 O(N log N)。

typedef long long ll;

struct E {
    ll v;
    int id;
};

static E ea[200005];
static ll A[200005], B[200005], pre[200005], suf[200005], ans[200005];

static bool cmp(const E &x, const E &y){
    if (x.v != y.v) return x.v < y.v;
    return x.id < y.id;
}

int main(){
    int N;
    if (scanf("%d", &N) != 1) return 0;
    for (int i = 0; i <= N; i++) {
        scanf("%lld", &A[i]);
        ea[i].v = A[i];
        ea[i].id = i;
    }
    for (int i = 0; i < N; i++) scanf("%lld", &B[i]);
    std::sort(ea, ea + N + 1, cmp);
    std::sort(B, B + N);
    pre[0] = 0;
    for (int k = 0; k < N; k++) {
        ll d = ea[k].v - B[k];
        if (d < 0) d = 0;
        pre[k + 1] = std::max(pre[k], d);
    }
    suf[N] = 0;
    for (int k = N - 1; k >= 0; k--) {
        ll d = ea[k + 1].v - B[k];
        if (d < 0) d = 0;
        suf[k] = std::max(suf[k + 1], d);
    }
    for (int i = 0; i <= N; i++) ans[ea[i].id] = std::max(pre[i], suf[i]);
    for (int i = 0; i <= N; i++) printf("%lld%c", ans[i], i == N ? '\n' : ' ');
    return 0;
}
