#include <bits/stdc++.h>
using namespace std;

static const int MOD = 1000003;
typedef long long ll;

/* ---------- fast io ---------- */
namespace io {
static const int BUF = 1 << 20;
static char ib[BUF];
static int ilen = 0, ipos = 0;
static char ob[1 << 16];
static int opos = 0;

static inline int gc() {
    if (ipos == ilen) {
        ilen = (int)fread(ib, 1, BUF, stdin);
        ipos = 0;
        if (ilen <= 0) return -1;
    }
    return (unsigned char)ib[ipos++];
}
static bool readInt(int &out) {
    int c = gc();
    while (c != -1 && (c < '0' || c > '9') && c != '-') c = gc();
    if (c == -1) return false;
    int sg = 1;
    if (c == '-') { sg = -1; c = gc(); }
    ll v = 0;
    while (c >= '0' && c <= '9') { v = v * 10 + (c - '0'); c = gc(); }
    out = (int)(sg * v);
    return true;
}
static void writeInt(ll x) {
    if (opos > (1 << 15)) { fwrite(ob, 1, opos, stdout); opos = 0; }
    if (x < 0) { ob[opos++] = '-'; x = -x; }
    char tmp[24];
    int t = 0;
    do { tmp[t++] = (char)('0' + (int)(x % 10)); x /= 10; } while (x);
    while (t) ob[opos++] = tmp[--t];
    ob[opos++] = '\n';
    if (opos > (1 << 15)) { fwrite(ob, 1, opos, stdout); opos = 0; }
}
static void flush() { if (opos) { fwrite(ob, 1, opos, stdout); opos = 0; } }
}  // namespace io

static ll fact[200005];
static void initFact() {
    fact[0] = 1;
    for (int i = 1; i < 200005; i++) fact[i] = fact[i - 1] * (ll)i % MOD;
}

static ll pw(ll b, ll e) {
    ll r = 1 % MOD;
    b %= MOD;
    while (e) {
        if (e & 1) r = r * b % MOD;
        b = b * b % MOD;
        e >>= 1;
    }
    return r;
}

/* determinant of k*k matrix mod MOD (MOD prime) */
static ll detMod(vector<vector<int> > a, int k) {
    if (k == 0) return 1 % MOD;
    ll d = 1;
    for (int i = 0; i < k; i++) {
        int piv = -1;
        for (int r = i; r < k; r++) if (a[r][i] != 0) { piv = r; break; }
        if (piv < 0) return 0;
        if (piv != i) { swap(a[i], a[piv]); d = (MOD - d) % MOD; }
        d = d * a[i][i] % MOD;
        ll inv = pw(a[i][i], MOD - 2);
        for (int r = i + 1; r < k; r++) {
            if (a[r][i] == 0) continue;
            ll f = (ll)a[r][i] * inv % MOD;
            if (f == 0) continue;
            for (int c = i; c < k; c++) {
                ll v = (a[r][c] - f * (ll)a[i][c]) % MOD;
                if (v < 0) v += MOD;
                a[r][c] = (int)v;
            }
        }
    }
    return d;
}

int main() {
    initFact();
    int n;
    while (io::readInt(n)) {
        if (n == 0) break;
        vector<int> outdeg(n, 0), indeg(n, 0);
        vector<vector<int> > adj(n), radj(n);
        vector<vector<int> > w(n, vector<int>(n, 0));  // w[u][v] = #keys u->v (loops kept)
        ll total = 0;
        for (int v = 0; v < n; v++) {
            int s;
            if (!io::readInt(s)) s = 0;
            for (int t = 0; t < s; t++) {
                int u;
                io::readInt(u);
                u -= 1;
                if (u < 0 || u >= n) continue;  /* defensive: out-of-range key */
                outdeg[v]++; indeg[u]++; total++;
                adj[v].push_back(u);
                radj[u].push_back(v);
                if (u == v) w[v][v]++; else w[v][u]++;
            }
        }
        if (total == 0) { io::writeInt(1); continue; }

        /* active vertices = those touching at least one key */
        vector<int> id(n, -1), act;
        for (int v = 0; v < n; v++) {
            if (outdeg[v] + indeg[v] > 0) { id[v] = (int)act.size(); act.push_back(v); }
        }
        if (id[0] < 0) { io::writeInt(0); continue; }

        bool ok = true;
        for (size_t i = 0; i < act.size() && ok; i++) {
            int v = act[i];
            if (outdeg[v] != indeg[v]) ok = false;
        }
        if (!ok) { io::writeInt(0); continue; }

        /* every active vertex must be in the same SCC as 0 -> check both directions */
        {
            vector<char> vis(n, 0);
            vector<int> st; st.push_back(0); vis[0] = 1;
            while (!st.empty()) {
                int x = st.back(); st.pop_back();
                for (size_t i = 0; i < adj[x].size(); i++) {
                    int y = adj[x][i];
                    if (!vis[y]) { vis[y] = 1; st.push_back(y); }
                }
            }
            for (size_t i = 0; i < act.size(); i++) if (!vis[act[i]]) ok = false;
            if (ok) {
                vector<char> vis2(n, 0);
                st.push_back(0); vis2[0] = 1;
                while (!st.empty()) {
                    int x = st.back(); st.pop_back();
                    for (size_t i = 0; i < radj[x].size(); i++) {
                        int y = radj[x][i];
                        if (!vis2[y]) { vis2[y] = 1; st.push_back(y); }
                    }
                }
                for (size_t i = 0; i < act.size(); i++) if (!vis2[act[i]]) ok = false;
            }
        }
        if (!ok) { io::writeInt(0); continue; }

        /* Matrix-Tree on act\{0}, self-loops excluded from the Laplacian */
        int k = (int)act.size() - 1;
        vector<vector<int> > mat(k, vector<int>(k, 0));
        for (int a = 0; a < k; a++) {
            int i = act[a + 1];
            /* diagonal = FULL out-degree of i with self-loops removed
               (edges into the root DO count here); off-diagonals only -w(i->j) */
            int dg = outdeg[i] - w[i][i];
            for (int b = 0; b < k; b++) {
                int j = act[b + 1];
                if (i == j) continue;
                mat[a][b] = (MOD - w[i][j] % MOD) % MOD;
            }
            mat[a][a] = dg % MOD;
        }
        ll ans = detMod(mat, k);
        ans = ans * (ll)(outdeg[0] % MOD) % MOD;
        for (size_t i = 0; i < act.size(); i++) {
            int v = act[i];
            int idx = outdeg[v] - 1;          /* outdeg[v] >= 1 for every active v */
            if (idx < 0) idx = 0;
            if (idx > 200004) idx = 200004;   /* defensive clamp (constraint: <= 2e5 keys) */
            ans = ans * fact[idx] % MOD;
        }
        io::writeInt(ans);
    }
    io::flush();
    return 0;
}
