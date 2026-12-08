// P1732 [TJOI2011] 序列
// b1 = a1；b_i = min_{j<i} |a_i - a_j|（i>1）
// 用 std::set 维护已出现值，取 lower_bound 及其前驱求最小差
#include <cstdio>
#include <set>
using namespace std;
int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;
    while (T--) {
        int n;
        if (scanf("%d", &n) != 1) break;
        set<long long> s;
        long long sum = 0, a;
        for (int i = 0; i < n; ++i) {
            scanf("%lld", &a);
            if (i == 0) { sum += a; s.insert(a); continue; }
            set<long long>::iterator it = s.lower_bound(a);
            long long best = -1;
            if (it != s.end()) best = *it - a;
            if (it != s.begin()) { set<long long>::iterator p = it; --p; long long d = a - *p; if (best < 0 || d < best) best = d; }
            sum += best;
            s.insert(a);
        }
        printf("%lld\n", sum);
    }
    return 0;
}
