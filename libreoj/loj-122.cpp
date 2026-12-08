// LOJ 122 「强制在线」动态图连通性
// 部分分：无删边阶段用并查集 O(alpha)；一旦出现删边，改用邻接位集 BFS（O(N^2/64)/询问）。
// 小 N（<=600）全过，N=5000 且删边多时会 TLE（完整解需要 LCT 或 sqrt 重建）。
#include <cstdio>
#include <vector>
#include <cstring>
using namespace std;
typedef unsigned long long ull;

int N, M, W;
vector<ull> adj;      // N * W
vector<int> par, rk;
bool hasDel = false;

int find(int x) { while (par[x] != x) { par[x] = par[par[x]]; x = par[x]; } return x; }
void unite(int a, int b) {
    a = find(a); b = find(b);
    if (a == b) return;
    if (rk[a] < rk[b]) swap(a, b);
    par[b] = a;
    if (rk[a] == rk[b]) rk[a]++;
}

static inline void setBit(int u, int v) { adj[(size_t)u * W + (v >> 6)] |= 1ULL << (v & 63); }
static inline void clrBit(int u, int v) { adj[(size_t)u * W + (v >> 6)] &= ~(1ULL << (v & 63)); }

bool bfsConn(int s, int t) {
    if (s == t) return true;
    static vector<ull> vis, front, nxt;
    vis.assign(W, 0); front.assign(W, 0);
    vis[s >> 6] |= 1ULL << (s & 63);
    front[s >> 6] |= 1ULL << (s & 63);
    while (true) {
        if ((vis[t >> 6] >> (t & 63)) & 1) return true;
        nxt.assign(W, 0);
        bool any = false;
        for (int w = 0; w < W; w++) {
            ull bits = front[w];
            while (bits) {
                int b = __builtin_ctzll(bits);
                bits &= bits - 1;
                int u = (w << 6) + b;
                if (u < 1 || u > N) continue;
                const ull *row = &adj[(size_t)u * W];
                for (int k = 0; k < W; k++) nxt[k] |= row[k];
                any = true;
            }
        }
        if (!any) return false;
        bool nz = false;
        for (int k = 0; k < W; k++) {
            nxt[k] &= ~vis[k];
            if (nxt[k]) nz = true;
        }
        if (!nz) return false;
        for (int k = 0; k < W; k++) { vis[k] |= nxt[k]; front[k] = nxt[k]; }
    }
}

int main() {
    if (scanf("%d %d", &N, &M) != 2) return 0;
    W = (N + 64) >> 6;                    // 节点编号 1..N
    adj.assign((size_t)(N + 1) * W, 0);
    par.resize(N + 1); rk.assign(N + 1, 1);
    for (int i = 1; i <= N; i++) par[i] = i;
    int lastans = 0;
    for (int i = 0; i < M; i++) {
        int op, x, y;
        scanf("%d %d %d", &op, &x, &y);
        x ^= lastans; y ^= lastans;
        if (op == 0) {
            setBit(x, y); setBit(y, x);
            if (!hasDel) unite(x, y);
        } else if (op == 1) {
            clrBit(x, y); clrBit(y, x);
            hasDel = true;
        } else {
            bool conn;
            if (!hasDel) conn = (find(x) == find(y));
            else conn = bfsConn(x, y);
            if (conn) { printf("Y\n"); lastans = x; }
            else { printf("N\n"); lastans = y; }
        }
    }
    return 0;
}
