// UOJ #742 【ZJOI2022】简单题
// 结构定理（原图权值下）：每个点双分量只能是 单边 / 单环 / K_{2,k} 的剖分(theta)。
// 证明见 uoj-742.md。由此任意简单路径在点双树上唯一分解，各块独立相乘。
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <vector>
#include <algorithm>
using namespace std;
typedef long long ll;
static const int MOD = 998244353;

static inline int addmod(int a, int b) { int s = a + b; if (s >= MOD) s -= MOD; return s; }
static inline int submod(int a, int b) { int s = a - b; if (s < 0) s += MOD; return s; }
static inline int mulmod(ll a, ll b) { return (int)(a * b % MOD); }
static int pw(int a, int e) { ll r = 1; while (e) { if (e & 1) r = r * a % MOD; a = (int)((ll)a * a % MOD); e >>= 1; } return (int)r; }
static inline int invmod(int a) { return pw(a, MOD - 2); }

// ---------- fast IO ----------
static const int IBUFSZ = 1 << 20;
static char ibuf[IBUFSZ];
static int ibp = 0, ibl = 0;
static inline int gc() {
    if (ibp == ibl) { ibl = (int)fread(ibuf, 1, IBUFSZ, stdin); ibp = 0; if (ibl <= 0) return -1; }
    return (unsigned char)ibuf[ibp++];
}
static inline int readInt() {
    int c = gc();
    while (c != '-' && (c < '0' || c > '9')) { if (c == -1) return 0; c = gc(); }
    int s = 1;
    if (c == '-') { s = -1; c = gc(); }
    int x = 0;
    while (c >= '0' && c <= '9') { x = x * 10 + (c - '0'); c = gc(); }
    return x * s;
}
static char obuf[1 << 22];
static int obp = 0;
static inline void flushOut() { if (obp) { fwrite(obuf, 1, obp, stdout); obp = 0; } }
static inline void writeInt(int x) {
    if (x == 0) { if (obp + 2 > (1 << 22)) flushOut(); obuf[obp++] = '0'; obuf[obp++] = '\n'; return; }
    char t[12]; int n = 0;
    while (x) { t[n++] = (char)('0' + x % 10); x /= 10; }
    if (obp + n + 1 > (1 << 22)) flushOut();
    while (n) obuf[obp++] = t[--n];
    obuf[obp++] = '\n';
}

// ---------- graph ----------
static int n, m, q;
static vector<int> eu, ev, ew;      // per edge
static vector<int> head, nxt, toE;  // per half-edge
static vector<int> dfn, low;

// blocks
static int nB;
static vector<int> btype;   // 0 edge, 1 cycle, 2 theta
static vector<int> bsum;    // edge: w ; cycle: total ; theta: sum L_i
static vector<int> bk;      // theta: k
static vector<int> bh1, bh2; // theta hubs
static vector<int> cbstart;  // block vertex CSR
static vector<int> cbv;      // vertices (sorted per block)
static vector<int> cbr;      // branch (-1 for hub / non-theta)
static vector<ll>  cxa, cya; // theta distances to hubs (exact)

// block-cut tree
static vector<int> tstart, tadj;
static vector<int> parA, dep, order;

int main() {
    n = readInt(); m = readInt(); q = readInt();
    eu.resize(m); ev.resize(m); ew.resize(m);
    head.assign(n, -1);
    nxt.resize(2 * (size_t)m); toE.resize(2 * (size_t)m);
    for (int i = 0; i < m; i++) {
        int u = readInt() - 1, v = readInt() - 1, w = readInt();
        eu[i] = u; ev[i] = v; ew[i] = w;
        int e = 2 * i;
        toE[e] = v; nxt[e] = head[u]; head[u] = e;
        toE[e + 1] = u; nxt[e + 1] = head[v]; head[v] = e + 1;
    }

    // ---------- iterative Tarjan for vertex-biconnected components ----------
    dfn.assign(n, 0); low.assign(n, 0);
    vector<int> estk; estk.reserve((size_t)m);
    vector<int> bEdgeFlat;                // all block edges concatenated
    vector<int> bEdgeStart; bEdgeStart.push_back(0);
    {
        vector<int> tmpBlk;
        vector<int> fv, fpe, fit;         // frame stack
        fv.reserve(64); fpe.reserve(64); fit.reserve(64);
        int timer = 0;
        for (int s = 0; s < n; s++) {
            if (dfn[s]) continue;
            dfn[s] = low[s] = ++timer;
            fv.clear(); fpe.clear(); fit.clear();
            fv.push_back(s); fpe.push_back(-1); fit.push_back(head[s]);
            while (!fv.empty()) {
                int v = fv.back();
                int it = fit.back();
                if (it == -1) {
                    int pe = fpe.back();
                    fv.pop_back(); fpe.pop_back(); fit.pop_back();
                    if (pe != -1) {
                        int p = toE[pe];
                        if (low[v] < low[p]) low[p] = low[v];
                        if (low[v] >= dfn[p]) {
                            int want = pe >> 1;
                            tmpBlk.clear();
                            while (true) {
                                int x = estk.back(); estk.pop_back();
                                tmpBlk.push_back(x);
                                if (x == want) break;
                            }
                            for (int x : tmpBlk) bEdgeFlat.push_back(x);
                            bEdgeStart.push_back((int)bEdgeFlat.size());
                        }
                    }
                } else {
                    fit.back() = nxt[it];
                    if (it == fpe.back()) continue;
                    int u = toE[it];
                    if (!dfn[u]) {
                        estk.push_back(it >> 1);
                        dfn[u] = low[u] = ++timer;
                        fv.push_back(u); fpe.push_back(it ^ 1); fit.push_back(head[u]);
                    } else if (dfn[u] < dfn[v]) {
                        estk.push_back(it >> 1);
                        if (dfn[u] < low[v]) low[v] = dfn[u];
                    }
                }
            }
        }
    }
    nB = (int)bEdgeStart.size() - 1;
    btype.assign(nB, 0); bsum.assign(nB, 0); bk.assign(nB, 0);
    bh1.assign(nB, -1); bh2.assign(nB, -1);
    cbstart.assign(nB + 1, 0);
    cbv.reserve(2 * (size_t)m); cbr.reserve(2 * (size_t)m);
    cxa.reserve(2 * (size_t)m); cya.reserve(2 * (size_t)m);

    {
        vector<int> mark(n, -1);
        vector<int> vidx(n, 0);          // 顶点 -> 本块内局部下标（全局复用，避免 OOB）
        vector<int> verts;
        vector<int> lhead, lto, lnex, lw;
        vector<int> tmpV; vector<ll> tmpD;
        for (int b = 0; b < nB; b++) {
            int e0 = bEdgeStart[b], e1 = bEdgeStart[b + 1];
            int ne = e1 - e0;
            verts.clear();
            for (int j = e0; j < e1; j++) {
                int e = bEdgeFlat[j];
                int u = eu[e], v = ev[e];
                if (mark[u] != b) { mark[u] = b; verts.push_back(u); }
                if (mark[v] != b) { mark[v] = b; verts.push_back(v); }
            }
            int nv = (int)verts.size();
            if (ne == 1) {
                btype[b] = 0; bsum[b] = ew[bEdgeFlat[e0]] % MOD;
            } else if (ne == nv) {
                btype[b] = 1;
                ll s = 0;
                for (int j = e0; j < e1; j++) s += ew[bEdgeFlat[j]];
                bsum[b] = (int)(s % MOD);
            } else {
                // theta: build local adjacency
                btype[b] = 2;
                for (int i = 0; i < nv; i++) vidx[verts[i]] = i;
                lhead.assign(nv, -1);
                lto.resize(2 * (size_t)ne); lnex.resize(2 * (size_t)ne); lw.resize(2 * (size_t)ne);
                vector<int> deg(nv, 0);
                int cnt = 0;
                for (int j = e0; j < e1; j++) {
                    int e = bEdgeFlat[j];
                    int iu = vidx[eu[e]], iv = vidx[ev[e]], w = ew[e];
                    int h = 2 * cnt++; lto[h] = iv; lw[h] = w; lnex[h] = lhead[iu]; lhead[iu] = h; deg[iu]++;
                    int h2 = h + 1;    lto[h2] = iu; lw[h2] = w; lnex[h2] = lhead[iv]; lhead[iv] = h2; deg[iv]++;
                }
                int lx = -1, ly = -1;
                for (int i = 0; i < nv; i++) if (deg[i] >= 3) { if (lx < 0) lx = i; else if (ly < 0) ly = i; else { lx = -2; break; } }
                if (lx < 0 || ly < 0) { fprintf(stderr, "BAD BLOCK (hubs)\n"); abort(); }
                int k = deg[lx];
                if (k != ne - nv + 2) { fprintf(stderr, "BAD THETA k\n"); abort(); }
                bk[b] = k; bh1[b] = verts[lx]; bh2[b] = verts[ly];
                ll sumL = 0;
                // per-vertex info arrays
                vector<int> vbr(nv, -1); vector<ll> vxa(nv, 0), vya(nv, 0);
                int bid = 0;
                for (int h = lhead[lx]; h != -1; h = lnex[h]) {
                    int cur = lto[h]; ll dist = lw[h];
                    if (cur == ly) {
                        sumL += dist; bid++; continue;
                    }
                    tmpV.clear(); tmpD.clear();
                    tmpV.push_back(cur); tmpD.push_back(dist);
                    int prev = lx;
                    ll L = -1;
                    while (true) {
                        int nh = -1;
                        for (int hh = lhead[cur]; hh != -1; hh = lnex[hh]) if (lto[hh] != prev) { nh = hh; if (lto[hh] == ly) break; }
                        if (nh < 0) { fprintf(stderr, "BAD THETA walk\n"); abort(); }
                        int nx2 = lto[nh]; dist += lw[nh];
                        if (nx2 == ly) { L = dist; break; }
                        prev = cur; cur = nx2;
                        tmpV.push_back(cur); tmpD.push_back(dist);
                    }
                    sumL += L;
                    for (size_t t = 0; t < tmpV.size(); t++) { int vv = tmpV[t]; vbr[vv] = bid; vxa[vv] = tmpD[t]; vya[vv] = L - tmpD[t]; }
                    bid++;
                }
                if (bid != k) { fprintf(stderr, "BAD THETA branches\n"); abort(); }
                bsum[b] = (int)(sumL % MOD);
                // sort vertices, store aligned
                vector<int> ord(nv);
                for (int i = 0; i < nv; i++) ord[i] = i;
                sort(ord.begin(), ord.end(), [&](int a, int c) { return verts[a] < verts[c]; });
                for (int t = 0; t < nv; t++) {
                    int i = ord[t];
                    cbv.push_back(verts[i]);
                    cbr.push_back(vbr[i]); cxa.push_back(vxa[i]); cya.push_back(vya[i]);
                }
                cbstart[b + 1] = (int)cbv.size();
                continue;
            }
            // non-theta: sorted vertices, placeholder info
            sort(verts.begin(), verts.end());
            for (int v : verts) { cbv.push_back(v); cbr.push_back(-1); cxa.push_back(0); cya.push_back(0); }
            cbstart[b + 1] = (int)cbv.size();
        }
    }

    // ---------- block-cut tree ----------
    int Ntot = n + nB;
    {
        vector<int> tdeg(Ntot, 0);
        for (int b = 0; b < nB; b++) {
            int c = cbstart[b + 1] - cbstart[b];
            tdeg[n + b] = c;
            for (int j = cbstart[b]; j < cbstart[b + 1]; j++) tdeg[cbv[j]]++;
        }
        tstart.assign(Ntot + 1, 0);
        for (int i = 0; i < Ntot; i++) tstart[i + 1] = tstart[i] + tdeg[i];
        tadj.assign(tstart[Ntot], 0);
        vector<int> cur(tstart.begin(), tstart.end() - 1);
        for (int b = 0; b < nB; b++) {
            int nb = n + b;
            for (int j = cbstart[b]; j < cbstart[b + 1]; j++) {
                int v = cbv[j];
                tadj[cur[nb]++] = v;
                tadj[cur[v]++] = nb;
            }
        }
    }
    parA.assign(Ntot, -1); dep.assign(Ntot, 0);
    order.reserve(Ntot);
    {
        parA[0] = 0; order.push_back(0);
        for (size_t i = 0; i < order.size(); i++) {
            int v = order[i];
            for (int j = tstart[v]; j < tstart[v + 1]; j++) {
                int u = tadj[j];
                if (parA[u] != -1) continue;
                parA[u] = v; dep[u] = dep[v] + 1; order.push_back(u);
            }
        }
        if ((int)order.size() != Ntot) { fprintf(stderr, "NOT CONNECTED\n"); abort(); }
    }

    // ---------- prefix group elements ----------
    vector<int> preK(Ntot), preW(Ntot), invPreK(Ntot);
    preK[0] = 1; preW[0] = 0; invPreK[0] = 1;
    // theta lookup helper lambda: returns (K, Wmod) for pair (a,c) in block b
    auto blockPair = [&](int b, int a, int c, int &K, int &W) {
        if (btype[b] == 0) { K = 1; W = bsum[b]; return; }
        if (btype[b] == 1) { K = 2; W = bsum[b]; return; }
        int lo = cbstart[b], hi = cbstart[b + 1];
        int ia = (int)(lower_bound(cbv.begin() + lo, cbv.begin() + hi, a) - (cbv.begin() + lo));
        int ic = (int)(lower_bound(cbv.begin() + lo, cbv.begin() + hi, c) - (cbv.begin() + lo));
        int idxa = lo + ia, idxc = lo + ic;
        int ka = a, kc = c;
        if (ka == kc) { K = 1; W = 0; return; }
        bool ha = (ka == bh1[b] || ka == bh2[b]);
        bool hc = (kc == bh1[b] || kc == bh2[b]);
        int kk = bk[b];
        if (ha && hc) { K = kk; W = bsum[b]; return; }
        ll Lsum = bsum[b];
        if (ha) {
            // hub a, internal c on branch
            ll xc = cxa[idxc], yc = cya[idxc];
            ll Li = (xc + yc) % MOD;
            K = kk;
            ll w;
            if (ka == bh1[b]) w = xc + (ll)(kk - 1) * yc + (Lsum - Li);
            else w = yc + (ll)(kk - 1) * xc + (Lsum - Li);
            W = (int)(((w % MOD) + MOD) % MOD);
            return;
        }
        if (hc) {
            ll xa = cxa[idxa], ya = cya[idxa];
            ll Li = (xa + ya) % MOD;
            K = kk;
            ll w;
            if (kc == bh1[b]) w = xa + (ll)(kk - 1) * ya + (Lsum - Li);
            else w = ya + (ll)(kk - 1) * xa + (Lsum - Li);
            W = (int)(((w % MOD) + MOD) % MOD);
            return;
        }
        int ba = cbr[idxa], bc = cbr[idxc];
        ll xa = cxa[idxa], ya = cya[idxa], xc2 = cxa[idxc], yc2 = cya[idxc];
        ll Li = xa + ya, Lm = xc2 + yc2;
        if (ba == bc) {
            K = kk;
            // a 必须取离 x 更近的那个：路径 = 直走(差) + (k-1)条经另一端(近端到x + 远端到y) + (sumL - L_i)
            ll xp = xa, yp = ya, xq = xc2, yq = yc2;
            if (xp > xq) { swap(xp, xq); swap(yp, yq); }
            ll w = (xq - xp) % MOD
                 + (ll)(kk - 1) % MOD * ((xp + yq) % MOD) % MOD
                 + ((Lsum - (Li % MOD)) % MOD + MOD) % MOD;
            W = (int)(w % MOD);
        } else {
            K = 2 * kk - 2;
            ll w = (ll)(kk - 3) % MOD * ((Li + Lm) % MOD) % MOD + 2 * Lsum % MOD;
            W = (int)(((w % MOD) + MOD) % MOD);
        }
    };
    for (size_t oi = 1; oi < order.size(); oi++) {
        int v = order[oi], p = parA[v];
        if (v >= n) { preK[v] = preK[p]; preW[v] = preW[p]; invPreK[v] = invPreK[p]; }
        else {
            int b = p - n, pp = parA[p];
            int K, W;
            blockPair(b, pp, v, K, W);
            int ik = invmod(K);
            preK[v] = mulmod(preK[pp], K);
            preW[v] = addmod(preW[pp], mulmod(W, ik));
            invPreK[v] = mulmod(invPreK[pp], ik);
        }
    }

    // ---------- binary lifting ----------
    int LOG = 1; while ((1 << LOG) < Ntot) LOG++;
    vector<int> up((size_t)Ntot * LOG);
    for (int v = 0; v < Ntot; v++) up[(size_t)v * LOG] = parA[v];
    for (int k = 1; k < LOG; k++)
        for (int v = 0; v < Ntot; v++)
            up[(size_t)v * LOG + k] = up[(size_t)up[(size_t)v * LOG + k - 1] * LOG + k - 1];
    auto jumpUp = [&](int u, int d) {
        for (int k = 0; k < LOG; k++) if ((d >> k) & 1) u = up[(size_t)u * LOG + k];
        return u;
    };
    auto lca = [&](int u, int v) {
        if (dep[u] < dep[v]) { int t = u; u = v; v = t; }
        u = jumpUp(u, dep[u] - dep[v]);
        if (u == v) return u;
        for (int k = LOG - 1; k >= 0; k--) {
            int a = up[(size_t)u * LOG + k], c = up[(size_t)v * LOG + k];
            if (a != c) { u = a; v = c; }
        }
        return up[(size_t)u * LOG];
    };

    // ---------- answer queries ----------
    for (int qi = 0; qi < q; qi++) {
        int S = readInt() - 1, T = readInt() - 1;
        if (S == T) { writeInt(0); continue; }
        int L = lca(S, T);
        int Ktot, Xtot;
        if (L < n) {
            int iL = invPreK[L];
            Ktot = mulmod(mulmod(preK[S], iL), mulmod(preK[T], iL));
            Xtot = addmod(submod(preW[S], preW[L]), submod(preW[T], preW[L]));
        } else {
            int c1 = jumpUp(S, dep[S] - dep[L] - 1);
            int c2 = jumpUp(T, dep[T] - dep[L] - 1);
            int b = L - n;
            int Kb, Wb;
            blockPair(b, c1, c2, Kb, Wb);
            int ik = invmod(Kb);
            int f1 = mulmod(preK[S], invPreK[c1]);
            int f2 = mulmod(preK[T], invPreK[c2]);
            Ktot = mulmod(mulmod(f1, f2), Kb);
            Xtot = addmod(addmod(submod(preW[S], preW[c1]), submod(preW[T], preW[c2])), mulmod(Wb, ik));
        }
        writeInt(mulmod(Ktot, Xtot));
    }
    flushOut();
    return 0;
}
