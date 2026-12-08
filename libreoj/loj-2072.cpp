#include <cstdio>
#include <vector>
#include <algorithm>
#include <unordered_set>
using namespace std;
typedef unsigned long long u64;
static const u64 P1 = 0x9e3779b97f4a7c15ULL, P2 = 0xc2b2ae3d27d4eb4fULL, P3 = 0x165667b19e3779f9ULL;
static const u64 P4 = 0x27d4eb2f165667c5ULL, P5 = 0x85ebca77c2b2ae63ULL, P6 = 0xd6e8feb86659fd93ULL;
struct H { u64 a, b; };
static inline u64 sm(u64 x) {
    x += 0x9e3779b97f4a7c15ULL;
    x = (x ^ (x >> 30)) * 0xbf58476d1ce4e5b9ULL;
    x = (x ^ (x >> 27)) * 0x94d049bb133111ebULL;
    return x ^ (x >> 31);
}
static inline H F(H x) {
    return H{ sm(x.a ^ (x.b * P1)) ^ P3, sm(x.b + (x.a * P4) + P6) ^ P5 };
}
static inline H operator+(H x, H y) { return H{x.a + y.a, x.b + y.b}; }
static inline H operator-(H x, H y) { return H{x.a - y.a, x.b - y.b}; }
static inline bool operator==(H x, H y) { return x.a == y.a && x.b == y.b; }
struct HV { u64 a, b; };
struct HVHash { size_t operator()(const HV &h) const { return (size_t)(h.a ^ (h.b * 0x9e3779b97f4a7c15ULL)); } };
static inline bool operator==(const HV &x, const HV &y) { return x.a == y.a && x.b == y.b; }

static const int MAXN = 100005;
static vector<int> adjA[MAXN], adjB[MAXN];
static int parA[MAXN], parB[MAXN];
static int ordA[MAXN], ordB[MAXN];
static H dnA[MAXN], upA[MAXN], dnB[MAXN], upB[MAXN];
static H BASE = {1, 1};

static int buildOrder(vector<int> *adj, int n, int *par, int *ord) {
    int cnt = 0;
    int stk[MAXN], itTop[MAXN];
    int top = 0;
    stk[top++] = 1; par[1] = 0; ord[cnt++] = 1; itTop[0] = 0;
    while (top) {
        int u = stk[top - 1];
        int &i = itTop[top - 1];
        if (i < (int)adj[u].size()) {
            int v = adj[u][i++];
            if (v == par[u]) continue;
            if (v == 1) continue;
            par[v] = u; ord[cnt++] = v; itTop[top] = 0; stk[top++] = v;
        } else top--;
    }
    return cnt;
}
int main() {
    int N;
    if (scanf("%d", &N) != 1) return 0;
    for (int i = 0; i < N - 1; i++) {
        int a, b; scanf("%d %d", &a, &b);
        adjA[a].push_back(b); adjA[b].push_back(a);
    }
    int BN = N + 1;
    for (int i = 0; i < BN - 1; i++) {
        int a, b; scanf("%d %d", &a, &b);
        adjB[a].push_back(b); adjB[b].push_back(a);
    }
    // ---- tree A ----
    int na = buildOrder(adjA, N, parA, ordA);
    for (int i = na - 1; i >= 0; i--) {
        int u = ordA[i];
        H h = BASE;
        for (int v : adjA[u]) if (parA[v] == u) h = h + F(dnA[v]);
        dnA[u] = h;
    }
    upA[1] = H{0, 0};
    for (int i = 0; i < na; i++) {
        int u = ordA[i];
        for (int v : adjA[u]) if (parA[v] == u) {
            H t = dnA[u] - F(dnA[v]);
            if (u != 1) t = t + F(upA[u]);
            upA[v] = t;
        }
    }
    unordered_set<HV, HVHash> setA;
    for (int u = 1; u <= N; u++) {
        H h = dnA[u];
        if (u != 1) h = h + F(upA[u]);
        setA.insert(HV{h.a, h.b});
    }
    // ---- tree B ----
    int nb = buildOrder(adjB, BN, parB, ordB);
    for (int i = nb - 1; i >= 0; i--) {
        int u = ordB[i];
        H h = BASE;
        for (int v : adjB[u]) if (parB[v] == u) h = h + F(dnB[v]);
        dnB[u] = h;
    }
    upB[1] = H{0, 0};
    for (int i = 0; i < nb; i++) {
        int u = ordB[i];
        for (int v : adjB[u]) if (parB[v] == u) {
            H t = dnB[u] - F(dnB[v]);
            if (u != 1) t = t + F(upB[u]);
            upB[v] = t;
        }
    }
    int ans = -1;
    for (int v = 1; v <= BN; v++) {
        if ((int)adjB[v].size() != 1) continue;
        int p = adjB[v][0];
        H h;
        if (parB[v] == p) { // v is child of p
            h = dnB[p] - F(dnB[v]);
            if (p != 1) h = h + F(upB[p]);
        } else { // v is parent of p (v == 1)
            h = dnB[p];
        }
        if (setA.count(HV{h.a, h.b})) { ans = v; break; }
    }
    printf("%d\n", ans);
    return 0;
}
