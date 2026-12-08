// LOJ 501 「LibreOJ β Round」ZQC 的树列
// 结论：
//   把 A 压成极长等值段（块）序列 v1,v2,...,vt，块长 c1..ct。
//   * 块 i 若 v_i 严格介于左右两块的值之间 => 该块"自由"：可以整块不选，也可以在块内任取非空子集；
//     贡献 2^{c_i}。
//   * 否则（首块、末块、以及局部极值块）该块"必选"（不选则总变差严格变小），贡献 2^{c_i}-1。
//   于是 k = 2^E * Π(2^{c_i}-1)，即 k 可构造 ⇔ k/2^E 能写成若干 Mersenne 数 2^c-1 (c>=2) 的乘积。
// 构造：必选块取值 0/10 交替；自由块插在必选块之间取值 5（严格介于 0 与 10）。
//   k=1 用单元素；k=3 等价于 "1 1"，与官方样例一致。
#include <cstdio>
#include <vector>
#include <map>
#include <algorithm>
using namespace std;

typedef long long ll;

static vector<int> fac;
static map<ll, bool> memo;

static bool decomp(ll m) {
    if (m == 1) return true;
    map<ll, bool>::iterator it = memo.find(m);
    if (it != memo.end()) return it->second;
    memo[m] = false;
    for (int c = 60; c >= 2; c--) {
        ll M = (1LL << c) - 1;
        if (M > m) continue;
        if (m % M == 0 && decomp(m / M)) {
            fac.push_back(c);
            memo[m] = true;
            return true;
        }
    }
    memo[m] = false;
    return false;
}

int main() {
    ll K;
    if (scanf("%lld", &K) != 1) return 0;
    if (K <= 0) { printf("qnq\n"); return 0; }
    if (K == 1) { printf("1\n1\n"); return 0; }

    ll m = K;
    int e = 0;
    while (m % 2 == 0) { m /= 2; e++; }
    fac.clear();
    memo.clear();
    if (!decomp(m)) { printf("qnq\n"); return 0; }

    vector<pair<ll, int> > blocks;   // (值, 块长)
    if (fac.empty()) {
        // k = 2^e : 0 | 5...5 | 10
        blocks.push_back(make_pair(0LL, 1));
        blocks.push_back(make_pair(5LL, e));
        blocks.push_back(make_pair(10LL, 1));
    } else if ((int)fac.size() == 1 && e == 0) {
        // k = 2^c-1 : 单个等值块
        blocks.push_back(make_pair(1LL, fac[0]));
    } else {
        vector<int> forced = fac;
        if ((int)forced.size() == 1) forced.push_back(1);   // 补一个因子 1 的必选块
        ll v = 0;
        for (size_t i = 0; i < forced.size(); i++) {
            blocks.push_back(make_pair(v, forced[i]));
            if (i == 0 && e > 0) blocks.push_back(make_pair(5LL, e));
            v = (v == 0 ? 10 : 0);
        }
    }

    int n = 0;
    for (size_t i = 0; i < blocks.size(); i++) n += blocks[i].second;
    if (n <= 0 || n > 5000) { printf("qnq\n"); return 0; }
    printf("%d\n", n);
    bool first = true;
    for (size_t i = 0; i < blocks.size(); i++) {
        for (int j = 0; j < blocks[i].second; j++) {
            if (!first) putchar(' ');
            first = false;
            printf("%lld", blocks[i].first);
        }
    }
    putchar('\n');
    return 0;
}
