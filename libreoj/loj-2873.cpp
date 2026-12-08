// LibreOJ #2873 「JOISC 2014 Day1」有趣的家庭菜园
// 题意：最少相邻交换次数，使序列变成可「上凸」的峰形（非降后非增）。
// 结论：答案 = sum_i min(左侧严格比它高的株数, 右侧严格比它高的株数)。
// 复杂度 O(N log N)。
#include <bits/stdc++.h>
using namespace std;

struct Fenwick {
    int n;
    vector<int> t;
    explicit Fenwick(int n_ = 0) : n(n_), t(n_ + 1, 0) {}
    void add(int i, int v) {  // 1-indexed
        for (; i <= n; i += i & -i) t[i] += v;
    }
    int sum(int i) const {  // [1..i] 的前缀和
        int s = 0;
        for (; i > 0; i -= i & -i) s += t[i];
        return s;
    }
};

// h 为 0-indexed，返回最少相邻交换次数（答案可达 1e10 量级，用 long long）。
long long solve(const vector<int>& h) {
    int n = (int)h.size();
    if (n <= 1) return 0;

    vector<int> ord(n);
    for (int i = 0; i < n; ++i) ord[i] = i;
    sort(ord.begin(), ord.end(), [&](int a, int b) {
        if (h[a] != h[b]) return h[a] > h[b];
        return a < b;
    });

    Fenwick bit(n);
    long long ans = 0;
    int inserted = 0;  // 已插入的「严格更高」的株数
    for (int i = 0; i < n;) {
        int j = i;
        while (j < n && h[ord[j]] == h[ord[i]]) ++j;  // 同高度成组处理
        for (int k = i; k < j; ++k) {
            int p = ord[k] + 1;                          // 转为 1-indexed
            int leftTaller = bit.sum(p - 1);             // 左侧严格更高
            int rightTaller = inserted - bit.sum(p);     // 右侧严格更高
            ans += min(leftTaller, rightTaller);
        }
        for (int k = i; k < j; ++k) bit.add(ord[k] + 1, 1);
        inserted += j - i;
        i = j;
    }
    return ans;
}

int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;
    vector<int> h(n);
    for (int i = 0; i < n; ++i) {
        if (scanf("%d", &h[i]) != 1) return 0;
    }
    printf("%lld\n", solve(h));
    return 0;
}
