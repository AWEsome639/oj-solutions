#include <bits/stdc++.h>
using namespace std;

const long long MOD = 1000000007LL;

struct ParityDSU {
    vector<int> parent, color;
    map<int, int> id;
    int add(int k) {
        if (id.count(k)) return id[k];
        int v = (int)parent.size();
        id[k] = v;
        parent.push_back(v);
        color.push_back(0);
        return v;
    }
    int find(int x) {
        if (parent[x] == x) return x;
        int p = parent[x];
        int r = find(p);
        color[x] ^= color[p];
        parent[x] = r;
        return r;
    }
    // u xor v = w
    bool unite(int u, int v, int w) {
        int ru = find(u), rv = find(v);
        if (ru == rv) return (color[u] ^ color[v]) == w;
        parent[ru] = rv;
        color[ru] = color[u] ^ color[v] ^ w;
        return true;
    }
    bool anchored(int z, int x) { return find(z) == find(x); }
};

long long pow2(long long e) {
    long long r = 1, b = 2;
    while (e > 0) {
        if (e & 1) r = r * b % MOD;
        b = b * b % MOD;
        e >>= 1;
    }
    return r;
}

// family=0: vertical alternation free, totalVars=n; family=1: horizontal free, totalVars=m
long long countFamily(const vector<tuple<int,int,int>> &ms, int family, long long totalVars) {
    ParityDSU d;
    int c = d.add(-1), Z = d.add(-2);
    bool ok = true;
    for (auto &msg : ms) {
        int y = get<0>(msg), x = get<1>(msg), bit = get<2>(msg);
        int q = family == 0 ? x : y;
        int w = bit ^ ((family == 0 ? (y - 1) : (x - 1)) & 1);
        int v = (q == 1) ? Z : d.add(q);
        if (!d.unite(c, v, w)) ok = false;
    }
    if (!ok) return 0;
    set<int> roots;
    for (auto &kv : d.id) roots.insert(d.find(kv.second));
    int used = (int)d.id.size();
    int rank = used - (int)roots.size();
    return pow2(totalVars - rank);
}

int main() {
    long long n, m;
    int k;
    scanf("%lld %lld %d", &n, &m, &k);
    vector<tuple<int,int,int>> ms;
    int inter = -1;
    bool interOk = true;
    for (int i = 0; i < k; i++) {
        char s[4];
        int y, x;
        scanf("%s %d %d", s, &y, &x);
        int bit = (s[0] == '+') ? 1 : 0;
        ms.emplace_back(y, x, bit);
        int c0 = bit ^ ((y - 1) & 1) ^ ((x - 1) & 1);
        if (inter == -1) inter = c0;
        else if (inter != c0) interOk = false;
    }
    long long A = countFamily(ms, 0, m);
    long long B = countFamily(ms, 1, n);
    long long interCount;
    if (k == 0) interCount = 2;
    else interCount = interOk ? 1 : 0;
    long long ans = ((A + B - interCount) % MOD + MOD) % MOD;
    printf("%lld\n", ans);
    return 0;
}
// Time: O(k alpha(k)), Memory: O(k)
