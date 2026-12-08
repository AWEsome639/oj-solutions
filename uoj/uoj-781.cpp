// UOJ #781 新年的平衡兔环
//
// 题意：圆环 F = { r^2 <= x^2+y^2 <= R^2 }，n 个质量 a_i，
//       问是否存在 p_i in F 使 sum a_i p_i = 0。
//
// 记 b_i = |a_i p_i|（即每只兔子到原点的"力矩长度"），则
//   b_i 可取区间 [l_i, u_i]，其中 l_i = a_i*r, u_i = a_i*R（连续可调）。
// 给定长度 b_i，存在一组方向使向量和为 0 <=> 最长边不超过其余之和，
//   即 2*max(b) <= sum(b)（多边形闭合判据；n=1 时退化为 b_1 = 0）。
// 故问题变成：是否存在 b_i in [l_i, u_i] 满足 2*max(b) <= sum(b)。
//
// 结论：取 b 的一个"总和最大"的可行点，则可证明它至多有一个分量没顶到上界
//   （若有两个分量可增，同时把它们各加 delta 仍可行，与最大性矛盾）。
// 于是只需枚举"没顶到上界的那一个" k：b_i = u_i (i != k), b_k = t in [l_k,u_k]。
// 约束化为 2*max(t, V_k) <= t + U_k，其中
//   U_k = sum_{i!=k} u_i, V_k = max_{i!=k} u_i。
// 令 f(t) = t + U_k - 2*max(t, V_k)，f 为单峰（顶点 t = V_k），故
//   可行 t 集 = [max(0, 2*V_k - U_k), U_k]，
// 与 [l_k, u_k] 有交即 YES。
// 复杂度 O(n log n)（只为求 top-2 上界），数值用 long long。

#include <cstdio>
#include <vector>
#include <algorithm>

typedef long long ll;

int main() {
    int n;
    ll r, R;
    if (scanf("%d %lld %lld", &n, &r, &R) != 3) return 0;

    std::vector<ll> a(n), lo(n), u(n);
    for (int i = 0; i < n; ++i) {
        if (scanf("%lld", &a[i]) != 1) a[i] = 0;
        lo[i] = a[i] * r;   // = l_i
        u[i] = a[i] * R;    // = u_i
    }

    ll total = 0;
    for (int i = 0; i < n; ++i) total += u[i];

    std::vector<ll> su(u);
    std::sort(su.begin(), su.end());          // 升序：末尾为最大
    ll mx = su[n - 1];
    ll mx2 = (n >= 2) ? su[n - 2] : 0;

    bool ok = false;
    for (int i = 0; i < n && !ok; ++i) {
        ll othersSum = total - u[i];
        ll othersMax = (u[i] == mx) ? mx2 : mx;
        ll loT = 2 * othersMax - othersSum;
        if (loT < 0) loT = 0;
        ll hiT = othersSum;
        ll L = std::max(loT, lo[i]);
        ll H = std::min(hiT, u[i]);
        if (L <= H) ok = true;
    }

    puts(ok ? "YES" : "NO");
    return 0;
}
