// LOJ #172 多项式欧几里得：求 P(x)Q(x) ≡ 1 (mod M(x))，朴素扩展欧几里得 O(n^2)
#include <cstdio>
#include <vector>
#include <algorithm>
using namespace std;
typedef long long ll;
static const int MOD = 998244353;

static int modpow(int a, ll e) {
    ll r = 1, x = a;
    while (e) { if (e & 1) r = r * x % MOD; x = x * x % MOD; e >>= 1; }
    return (int)r;
}

static int degOf(const vector<int>& a) {
    int d = (int)a.size() - 1;
    while (d >= 0 && a[d] == 0) d--;
    return d;
}

static void trim(vector<int>& a) {
    while (!a.empty() && a.back() == 0) a.pop_back();
}

// a = q*b + r
static void divmod(const vector<int>& a, const vector<int>& b, vector<int>& q, vector<int>& r) {
    int da = degOf(a), db = degOf(b);
    vector<int> aa(a);
    if ((int)aa.size() < da + 1) aa.resize(da + 1, 0);
    if (da < db) { q.assign(1, 0); r = a; trim(r); return; }
    q.assign(da - db + 1, 0);
    int invLead = modpow(b[db], MOD - 2);
    for (int i = da; i >= db; i--) {
        if (aa[i] == 0) continue;
        int coef = (int)((ll)aa[i] * invLead % MOD);
        q[i - db] = coef;
        for (int j = 0; j <= db; j++)
            aa[i - db + j] = (int)((aa[i - db + j] - (ll)coef * b[j] % MOD + MOD) % MOD);
    }
    r.assign(aa.begin(), aa.begin() + db);
    trim(q);
    trim(r);
}

static vector<int> polyMul(const vector<int>& a, const vector<int>& b) {
    if (a.empty() || b.empty()) return vector<int>();
    vector<int> r(a.size() + b.size() - 1, 0);
    for (size_t i = 0; i < a.size(); i++) {
        if (!a[i]) continue;
        for (size_t j = 0; j < b.size(); j++)
            r[i + j] = (int)((r[i + j] + (ll)a[i] * b[j]) % MOD);
    }
    return r;
}

static vector<int> polySub(const vector<int>& a, const vector<int>& b) {
    vector<int> r(max(a.size(), b.size()), 0);
    for (size_t i = 0; i < r.size(); i++) {
        int x = i < a.size() ? a[i] : 0;
        int y = i < b.size() ? b[i] : 0;
        r[i] = (x - y + MOD) % MOD;
    }
    trim(r);
    return r;
}

int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;
    vector<int> M(n + 1), P(n);
    for (int i = 0; i <= n; i++) scanf("%d", &M[i]);
    for (int i = 0; i < n; i++) scanf("%d", &P[i]);
    vector<int> r0 = M, r1 = P;
    trim(r0); trim(r1);
    vector<int> s0(1, 0), s1(1, 1);   // r0=M, r1=P 对应 P 的系数
    while (degOf(r1) >= 0) {
        vector<int> q, r2;
        divmod(r0, r1, q, r2);
        vector<int> s2 = polySub(s0, polyMul(q, s1));
        r0 = r1; r1 = r2;
        s0 = s1; s1 = s2;
    }
    // r0 为非零常数
    int inv = modpow(r0[0], MOD - 2);
    vector<int> Q(n, 0);
    for (int i = 0; i < n; i++) {
        int v = i < (int)s0.size() ? s0[i] : 0;
        Q[i] = (int)((ll)v * inv % MOD);
    }
    for (int i = 0; i < n; i++) {
        if (i) printf(" ");
        printf("%d", Q[i]);
    }
    printf("\n");
    return 0;
}
