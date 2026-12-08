#include <cstdio>
#include <cstdint>
#include <cstring>
#include <cstdlib>
#include <vector>
#include <string>
#include <algorithm>
#include <unordered_map>

using namespace std;

static int n, q;

/* 消去后保留的模式 */
static vector<pair<uint32_t, uint32_t> > cand; /* (fixedmask, values) */

static unordered_map<string, long long> memo;
static const size_t MEMO_CAP = 3000000;
static long long nodes = 0;
static long long node_limit = 200000000LL; /* 安全阀，正常测试远达不到 */

static inline int pc(uint32_t x) { return __builtin_popcount(x); }

static void build_key(string &k, uint32_t avail, const vector<pair<uint32_t, uint32_t> > &alive) {
    static vector<uint64_t> tmp;
    tmp.clear();
    for (size_t i = 0; i < alive.size(); i++) {
        uint64_t fm = (uint64_t)(alive[i].first & avail);
        uint64_t vl = (uint64_t)(alive[i].second & avail);
        tmp.push_back(fm | (vl << 32));
    }
    sort(tmp.begin(), tmp.end());
    k.clear();
    k.reserve(8 * tmp.size() + 8);
    for (size_t i = 0; i < tmp.size(); i++)
        for (int b = 0; b < 8; b++) k.push_back((char)((tmp[i] >> (8 * b)) & 0xFF));
    for (int b = 0; b < 4; b++) k.push_back((char)((avail >> (8 * b)) & 0xFF));
}

/* 去重 + 子集消去（alive 内可能重复：同一模式在不同分支带上相同剩余约束） */
static void normalize(vector<pair<uint32_t, uint32_t> > &v) {
    if (v.size() < 2) return;
    sort(v.begin(), v.end());
    v.erase(unique(v.begin(), v.end()), v.end());
    stable_sort(v.begin(), v.end(), [](const pair<uint32_t, uint32_t> &a, const pair<uint32_t, uint32_t> &b) {
        return pc(a.first) < pc(b.first);
    });
    vector<pair<uint32_t, uint32_t> > out;
    out.reserve(v.size());
    for (size_t i = 0; i < v.size(); i++) {
        uint32_t f = v[i].first, s = v[i].second;
        bool redundant = false;
        for (size_t j = 0; j < out.size(); j++) {
            uint32_t af = out[j].first, as = out[j].second;
            if ((af & ~f) == 0 && ((as ^ s) & af) == 0) { redundant = true; break; }
        }
        if (!redundant) out.push_back(v[i]);
    }
    v.swap(out);
}

static long long solve(uint32_t avail, vector<pair<uint32_t, uint32_t> > alive) {
    if (alive.empty()) return 0;
    nodes++;
    if (nodes > node_limit) return 0;
    for (size_t i = 0; i < alive.size(); i++)
        if ((alive[i].first & avail) == 0) return 1LL << pc(avail); /* 该模式在剩余位上无约束：全集 */

    int k = pc(avail);
    if (k == 0) return 1;
    if (alive.size() == 1) return 1LL << pc(~alive[0].first & avail);

    string key;
    if (memo.size() < MEMO_CAP) {
        build_key(key, avail, alive);
        unordered_map<string, long long>::iterator it = memo.find(key);
        if (it != memo.end()) return it->second;
    } else {
        key.clear();
    }

    /* 选位：优先"快被填满"的模式所占的位（权重 1/r^3，r = 该模式在未定维度上的固定位数） */
    int bestP = -1; double bestCnt = -1e18;
    for (int p = 0; p < n; p++) {
        if (!((avail >> p) & 1)) continue;
        double c = 0;
        for (size_t i = 0; i < alive.size(); i++) {
            uint32_t f = alive[i].first & avail;
            if ((f >> p) & 1) { int r = pc(f); c += 1.0 / (double)((double)r * r * r); }
        }
        if (c > bestCnt) { bestCnt = c; bestP = p; }
    }
    if (bestP < 0 || bestCnt <= 0) return 1LL << k;

    uint32_t avail2 = avail & ~(1u << bestP);
    vector<pair<uint32_t, uint32_t> > a0, a1;
    a0.reserve(alive.size()); a1.reserve(alive.size());
    for (size_t i = 0; i < alive.size(); i++) {
        uint32_t f = alive[i].first, s = alive[i].second;
        if ((f >> bestP) & 1) {
            if ((s >> bestP) & 1) a1.push_back(make_pair(f & avail2, s & avail2));
            else a0.push_back(make_pair(f & avail2, s & avail2));
        } else {
            a0.push_back(make_pair(f & avail2, s & avail2));
            a1.push_back(make_pair(f & avail2, s & avail2));
        }
    }
    normalize(a0); normalize(a1);
    long long r = solve(avail2, a0) + solve(avail2, a1);
    if (!key.empty()) memo[key] = r;
    return r;
}

int main(void) {
    if (scanf("%d %d", &n, &q) != 2) return 0;
    vector<string> s(q);
    char buf[128];
    for (int i = 0; i < q; i++) {
        if (scanf("%127s", buf) != 1) return 0;
        s[i] = buf;
        if ((int)s[i].size() != n) return 0;
    }
    for (int i = 0; i < q; i++) {
        bool all = true;
        for (int j = 0; j < n; j++) if (s[i][j] != '?') { all = false; break; }
        if (all) { printf("%lld\n", 1LL << n); return 0; }
    }
    vector<pair<uint32_t, uint32_t> > v;
    for (int i = 0; i < q; i++) {
        uint32_t fm = 0, vl = 0;
        for (int j = 0; j < n; j++) {
            char c = s[i][j];
            if (c == '0' || c == '1') { fm |= (1u << j); if (c == '1') vl |= (1u << j); }
        }
        v.push_back(make_pair(fm, vl));
    }
    normalize(v);
    uint32_t full = (n >= 32) ? 0xFFFFFFFFu : ((1u << n) - 1);
    long long ans = solve(full, v);
    printf("%lld\n", ans);
    return 0;
}
