// LOJ 2347 「JOI 2018 Final」寒冬暖炉
// 客人的到访时刻 T_i 递增且互不相同；第 i 位客人占用 [T_i, T_i+1]。
// 一次点火照亮一个连续的客人编号段 [l,r]，耗时 T_r + 1 - T_l。
// 用 K 次点火 <=> 把排序后的 N 位客人切成 K 段。切开相邻客人 i / i+1 时
// 节省 (T_{i+1} - T_i - 1)，故答案是 (T_N + 1 - T_1) 减去最大的 K-1 个间隔。
#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, k;
    if (scanf("%d %d", &n, &k) != 2) return 0;
    vector<long long> t(n);
    for (int i = 0; i < n; i++) scanf("%lld", &t[i]);

    long long total = t[n - 1] + 1 - t[0];   // 只点一次火
    vector<long long> gaps;
    gaps.reserve(n > 0 ? n - 1 : 0);
    for (int i = 0; i + 1 < n; i++) gaps.push_back(t[i + 1] - t[i] - 1);
    sort(gaps.begin(), gaps.end(), greater<long long>());

    int take = min<long long>(k - 1, (long long)gaps.size());
    for (int i = 0; i < take; i++) total -= gaps[i];

    printf("%lld\n", total);
    return 0;
}
