// UOJ #469 【ZJOI2019】开关
// E = P * sum_{S: |S∩T| odd} 1/W(S),  P=sum p_i, W(S)=sum_{i in S} p_i
//    = (P/2) * ( sum_w C_w/w - sum_w A_w/w ),
//    C(x)=prod(1+x^{p_i}), A(x)=prod_{s_i=1}(1-x^{p_i}) * prod_{s_i=0}(1+x^{p_i})
#include <cstdio>
#include <vector>
#include <queue>
#include <algorithm>
#include <utility>

static const int MOD = 998244353;

static long long modpow(long long b, long long e) {
    b %= MOD;
    long long r = 1;
    while (e > 0) {
        if (e & 1) r = r * b % MOD;
        b = b * b % MOD;
        e >>= 1;
    }
    return r;
}

static void ntt(std::vector<int> &a, bool inv) {
    int n = (int)a.size();
    for (int i = 1, j = 0; i < n; ++i) {
        int bit = n >> 1;
        for (; j & bit; bit >>= 1) j ^= bit;
        j ^= bit;
        if (i < j) std::swap(a[i], a[j]);
    }
    for (int len = 2; len <= n; len <<= 1) {
        long long wl = modpow(3, (MOD - 1) / len);
        if (inv) wl = modpow(wl, MOD - 2);
        int half = len >> 1;
        for (int i = 0; i < n; i += len) {
            long long w = 1;
            for (int j = 0; j < half; ++j) {
                int u = a[i + j];
                int v = (int)(w * a[i + j + half] % MOD);
                int x = u + v;
                if (x >= MOD) x -= MOD;
                int y = u - v;
                if (y < 0) y += MOD;
                a[i + j] = x;
                a[i + j + half] = y;
                w = w * wl % MOD;
            }
        }
    }
    if (inv) {
        long long ninv = modpow(n, MOD - 2);
        for (int i = 0; i < n; ++i) a[i] = (int)((long long)a[i] * ninv % MOD);
    }
}

static std::vector<int> multiply(const std::vector<int> &A, const std::vector<int> &B) {
    int na = (int)A.size(), nb = (int)B.size();
    if (na == 0 || nb == 0) return std::vector<int>();
    int need = na + nb - 1;
    if (std::min(na, nb) <= 40) {
        std::vector<int> C(need, 0);
        for (int i = 0; i < na; ++i) {
            if (!A[i]) continue;
            long long ai = A[i];
            for (int j = 0; j < nb; ++j) {
                C[i + j] = (int)((C[i + j] + ai * B[j]) % MOD);
            }
        }
        return C;
    }
    int sz = 1;
    while (sz < need) sz <<= 1;
    std::vector<int> a(A.begin(), A.end()), b(B.begin(), B.end());
    a.resize(sz, 0);
    b.resize(sz, 0);
    ntt(a, false);
    ntt(b, false);
    for (int i = 0; i < sz; ++i) a[i] = (int)((long long)a[i] * b[i] % MOD);
    ntt(a, true);
    a.resize(need);
    return a;
}

struct Item {
    int len;
    int id;
};
struct CmpItem {
    bool operator()(const Item &x, const Item &y) const { return x.len > y.len; }
};

static std::vector<int> productTree(std::vector<std::vector<int> > &pool) {
    if (pool.empty()) return std::vector<int>(1, 1);
    std::vector<std::vector<int> > nodes;
    nodes.swap(pool);
    std::priority_queue<Item, std::vector<Item>, CmpItem> pq;
    for (int i = 0; i < (int)nodes.size(); ++i) pq.push(Item{(int)nodes[i].size(), i});
    while (pq.size() > 1) {
        Item x = pq.top();
        pq.pop();
        Item y = pq.top();
        pq.pop();
        std::vector<int> c = multiply(nodes[x.id], nodes[y.id]);
        nodes[x.id].clear();
        nodes[x.id].shrink_to_fit();
        nodes[y.id].clear();
        nodes[y.id].shrink_to_fit();
        nodes.push_back(std::move(c));
        pq.push(Item{(int)nodes.back().size(), (int)nodes.size() - 1});
    }
    return nodes[pq.top().id];
}

int main() {
    int n = 0;
    if (scanf("%d", &n) != 1 || n <= 0) return 0;
    std::vector<int> s(n), p(n);
    for (int i = 0; i < n; ++i) {
        if (scanf("%d", &s[i]) != 1) return 0;
    }
    long long P = 0;
    for (int i = 0; i < n; ++i) {
        if (scanf("%d", &p[i]) != 1) return 0;
        P += p[i];
    }
    bool anyOne = false;
    for (int i = 0; i < n; ++i) {
        if (s[i]) anyOne = true;
    }
    if (!anyOne) {
        printf("0\n");
        return 0;
    }

    std::vector<long long> fact(n + 1), invfact(n + 1);
    fact[0] = 1;
    for (int i = 1; i <= n; ++i) fact[i] = fact[i - 1] * i % MOD;
    invfact[n] = modpow(fact[n], MOD - 2);
    for (int i = n; i >= 1; --i) invfact[i - 1] = invfact[i] * i % MOD;

    // group equal p: a = #(s=1), b = #(s=0)
    std::vector<std::pair<int, int> > order(n);
    for (int i = 0; i < n; ++i) order[i] = std::make_pair(p[i], s[i]);
    std::sort(order.begin(), order.end());

    std::vector<std::vector<int> > pc, pa;
    for (int i = 0; i < n;) {
        int j = i;
        int v = order[i].first;
        int a = 0, b = 0;
        while (j < n && order[j].first == v) {
            if (order[j].second) ++a; else ++b;
            ++j;
        }
        int c = a + b;
        {
            std::vector<int> f((long long)c * v + 1, 0);
            for (int k = 0; k <= c; ++k) {
                long long comb = fact[c] * invfact[k] % MOD * invfact[c - k] % MOD;
                f[(long long)k * v] = (int)comb;
            }
            pc.push_back(std::move(f));
        }
        if (a > 0) {
            std::vector<int> f((long long)a * v + 1, 0);
            for (int k = 0; k <= a; ++k) {
                long long comb = fact[a] * invfact[k] % MOD * invfact[a - k] % MOD;
                if (k & 1) f[(long long)k * v] = (int)((MOD - comb) % MOD);
                else f[(long long)k * v] = (int)comb;
            }
            pa.push_back(std::move(f));
        }
        if (b > 0) {
            std::vector<int> f((long long)b * v + 1, 0);
            for (int k = 0; k <= b; ++k) {
                long long comb = fact[b] * invfact[k] % MOD * invfact[b - k] % MOD;
                f[(long long)k * v] = (int)comb;
            }
            pa.push_back(std::move(f));
        }
        i = j;
    }

    std::vector<int> C = productTree(pc);
    std::vector<int> A = productTree(pa);

    // inverses 1..P
    int Pm = (int)P;
    std::vector<int> inv(Pm + 1, 0);
    if (Pm >= 1) {
        inv[1] = 1;
        for (int i = 2; i <= Pm; ++i) {
            inv[i] = (int)((long long)(MOD - MOD / i) * inv[MOD % i] % MOD);
        }
    }
    long long SC = 0, SA = 0;
    for (int w = 1; w <= Pm; ++w) {
        if (w < (int)C.size()) SC = (SC + (long long)C[w] * inv[w]) % MOD;
        if (w < (int)A.size()) SA = (SA + (long long)A[w] * inv[w]) % MOD;
    }
    long long diff = ((SC - SA) % MOD + MOD) % MOD;
    const long long inv2 = (MOD + 1) / 2;
    long long ans = (P % MOD) * inv2 % MOD * diff % MOD;
    printf("%lld\n", ans);
    return 0;
}
