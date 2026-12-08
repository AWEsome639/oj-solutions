#include <cstdio>
#include <vector>
#include <algorithm>
using namespace std;
typedef long long ll;
static int primes[] = {2,3,5,7,11,13,17,19};
static vector<ll> dv;
static void gen(int idx, ll cur, const int *ex, int pc) {
    if (idx == pc) { dv.push_back(cur); return; }
    ll p = 1;
    for (int e = 0; e <= ex[idx]; ++e) {
        gen(idx + 1, cur * p, ex, pc);
        if (e < ex[idx]) p *= primes[idx];
    }
}
int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;
    ll m;
    if (scanf("%lld", &m) != 1) return 0;
    // 求 n! 中各素数的指数
    int ex[8];
    for (int i = 0; i < 8; ++i) {
        int e = 0; ll p = primes[i];
        while (p <= n) { e += (int)(n / p); p *= primes[i]; }
        ex[i] = e;
    }
    int pc = 0;
    while (pc < 8 && primes[pc] <= n) ++pc;
    dv.clear();
    gen(0, 1, ex, pc);
    sort(dv.begin(), dv.end());
    vector<ll> ans;
    ll rem = m;
    while (rem > 0) {
        int idx = (int)(upper_bound(dv.begin(), dv.end(), rem) - dv.begin()) - 1;
        if (idx < 0) { printf(">w<\n"); return 0; }
        ans.push_back(dv[idx]);
        rem -= dv[idx];
        if ((int)ans.size() > n) { printf(">w<\n"); return 0; }
    }
    for (size_t i = 0; i < ans.size(); ++i) printf("%lld\n", ans[i]);
    return 0;
}
