#include <cstdio>
#include <vector>
#include <algorithm>
using namespace std;
const long long MOD = 998244353LL;
int main() {
    int N, M;
    if (scanf("%d %d", &N, &M) != 2) return 0;
    vector<int> eu(M), ev(M), ec(M);
    vector<int> head(N + 1, -1), nxt(2 * M), to(2 * M), cst(2 * M);
    int idx = 0;
    for (int i = 0; i < M; i++) {
        int a, b, c;
        scanf("%d %d %d", &a, &b, &c);
        eu[i] = a; ev[i] = b; ec[i] = c;
        to[idx] = b; cst[idx] = c; nxt[idx] = head[a]; head[a] = idx++;
    }
    vector<int> dist(N + 1, -1), order;
    dist[1] = 0; order.push_back(1);
    for (size_t h = 0; h < order.size(); h++) {
        int u = order[h];
        for (int e = head[u]; e != -1; e = nxt[e]) {
            int v = to[e];
            if (dist[v] < 0) { dist[v] = dist[u] + 1; order.push_back(v); }
        }
    }
    int maxd = 0;
    for (int i = 1; i <= N; i++) if (dist[i] > maxd) maxd = dist[i];
    vector<vector<int> > byL(maxd + 1);
    for (int i = 1; i <= N; i++) if (dist[i] >= 1) byL[dist[i]].push_back(i);
    vector<vector<int> > byd(maxd + 1);
    for (int i = 0; i < M; i++) {
        int a = eu[i], b = ev[i];
        if (dist[a] >= 0 && dist[b] == dist[a] + 1 && dist[a] < maxd) byd[dist[a]].push_back(i);
    }
    vector<int> rk(N + 1, 0), br(N + 1, -1), bc(N + 1, -1), bu(N + 1, -1);
    vector<long long> val(N + 1, 0);
    vector<pair<int, int> > ps;
    for (int L = 1; L <= maxd; L++) {
        const vector<int> &vs = byL[L];
        for (size_t t = 0; t < vs.size(); t++) { br[vs[t]] = -1; bc[vs[t]] = -1; bu[vs[t]] = -1; }
        const vector<int> &es = byd[L - 1];
        for (size_t k = 0; k < es.size(); k++) {
            int e = es[k];
            int u = eu[e], v = ev[e], c = ec[e];
            int r = rk[u];
            if (br[v] < 0 || r < br[v] || (r == br[v] && c < bc[v])) { br[v] = r; bc[v] = c; bu[v] = u; }
        }
        ps.clear();
        for (size_t t = 0; t < vs.size(); t++) {
            int v = vs[t];
            ps.push_back(make_pair(br[v], bc[v]));
        }
        sort(ps.begin(), ps.end());
        ps.erase(unique(ps.begin(), ps.end()), ps.end());
        for (size_t t = 0; t < vs.size(); t++) {
            int v = vs[t];
            rk[v] = (int)(lower_bound(ps.begin(), ps.end(), make_pair(br[v], bc[v])) - ps.begin());
            val[v] = (val[bu[v]] * 10 + bc[v]) % MOD;
        }
    }
    for (int v = 2; v <= N; v++) printf("%lld\n", val[v]);
    return 0;
}
