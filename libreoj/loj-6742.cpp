#include <bits/stdc++.h>
using namespace std;

static const uint64_t MASK31 = (1ULL << 31) - 1;

struct Factor {
    vector<int> vars;
    vector<int> dims;
    vector<uint64_t> stride;
    vector<uint32_t> val;
    void calcStrides() {
        stride.resize(vars.size());
        uint64_t s = 1;
        for (size_t i = 0; i < vars.size(); ++i) {
            stride[i] = s;
            s *= (uint64_t)dims[i];
        }
    }
};


struct SimResult {
    vector<int> order;
    long double totalCost;
    uint64_t maxProd;
};

static SimResult simulateOrder(int V, const vector<int>& domSize, vector<uint64_t> factors,
                               const vector<double>& logDom, int mode, double wfill,
                               int topk, unsigned long long& rngState) {
    auto rnd = [&]() -> unsigned long long {
        rngState ^= rngState << 7;
        rngState ^= rngState >> 9;
        return rngState;
    };
    uint64_t alive = (V == 64 ? ~0ULL : ((1ULL << V) - 1));
    SimResult res;
    res.totalCost = 0;
    res.maxProd = 0;
    res.order.clear();
    res.order.reserve(V);
    int remaining = V;
    while (remaining > 0) {
        struct Cand { double key1, key2; int v; uint64_t newMask; long double logp; uint64_t sz; };
        vector<Cand> cands;
        cands.reserve(remaining);
        for (int v = 0; v < V; ++v) {
            uint64_t bit = 1ULL << v;
            if (!(alive & bit)) continue;
            uint64_t uni = 0;
            int fc = 0;
            for (uint64_t fm : factors) {
                if (fm & bit) { uni |= fm; ++fc; }
            }
            uint64_t nm = uni & ~bit;
            long double logp = 0;
            uint64_t sz = 1;
            int fill = 0;
            if (fc > 0) {
                for (int u = 0; u < V; ++u) if (nm & (1ULL << u)) {
                    logp += logDom[u];
                    sz *= (uint64_t)domSize[u];
                }
                // fill count
                for (int a = 0; a < V; ++a) if (nm & (1ULL << a)) {
                    for (int b = a + 1; b < V; ++b) if (nm & (1ULL << b)) {
                        bool tog = false;
                        uint64_t ab = (1ULL << a) | (1ULL << b);
                        for (uint64_t fm : factors) {
                            if ((fm & bit) && ((fm & ab) == ab)) { tog = true; break; }
                        }
                        if (!tog) ++fill;
                    }
                }
            }
            double key1, key2;
            if (mode == 0) { key1 = (double)logp; key2 = (double)fill + 1e-4 * logp; }
            else if (mode == 1) { key1 = (double)fill + 0.02 * (double)logp; key2 = (double)logp; }
            else { key1 = (double)logp + wfill * fill; key2 = (double)fill + 1e-3 * logp; }
            cands.push_back({key1, key2, v, nm, logp, sz});
        }
        int pick = 0;
        if (topk > 1 && cands.size() > 1) {
            // partial sort by (key1,key2)
            int k = min((int)cands.size(), topk);
            for (int i = 0; i < k; ++i) {
                int bi = i;
                for (int j = i + 1; j < (int)cands.size(); ++j) {
                    if (cands[j].key1 < cands[bi].key1 ||
                        (cands[j].key1 == cands[bi].key1 && cands[j].key2 < cands[bi].key2)) bi = j;
                }
                swap(cands[i], cands[bi]);
            }
            pick = (int)(rnd() % (unsigned long long)k);
        } else {
            for (int j = 1; j < (int)cands.size(); ++j) {
                if (cands[j].key1 < cands[pick].key1 ||
                    (cands[j].key1 == cands[pick].key1 && cands[j].key2 < cands[pick].key2)) pick = j;
            }
        }
        Cand c = cands[pick];
        int v = c.v;
        alive &= ~(1ULL << v);
        --remaining;
        res.order.push_back(v);
        uint64_t newMask = 0;
        vector<uint64_t> nf;
        nf.reserve(factors.size() + 1);
        bool touched = false;
        for (uint64_t fm : factors) {
            if (fm & (1ULL << v)) { touched = true; newMask |= fm; }
            else nf.push_back(fm);
        }
        if (touched) {
            newMask &= ~(1ULL << v);
            if (newMask) nf.push_back(newMask);
            factors.swap(nf);
            uint64_t sz = 1;
            for (int u = 0; u < V; ++u) if (newMask & (1ULL << u)) sz *= (uint64_t)domSize[u];
            if (sz > res.maxProd) res.maxProd = sz;
            res.totalCost += (long double)sz * (long double)domSize[v];
        }
    }
    return res;
}

static vector<int> chooseOrder(int V, const vector<int>& domSize, const vector<uint64_t>& initFactors) {
    vector<double> logDom(V);
    for (int i = 0; i < V; ++i) logDom[i] = log((double)domSize[i]);
    SimResult best;
    best.totalCost = 1e100L;
    best.maxProd = ~0ULL;
    unsigned long long rngState = 0x9e3779b97f4a7c15ULL;
    auto consider = [&](const SimResult& r) {
        // Prefer smaller total work; penalize huge single tables.
        long double score = r.totalCost + (long double)r.maxProd * 0.25L;
        long double bestScore = best.totalCost + (long double)best.maxProd * 0.25L;
        if (best.order.empty() || score < bestScore) best = r;
    };
    consider(simulateOrder(V, domSize, initFactors, logDom, 0, 0.0, 1, rngState));
    consider(simulateOrder(V, domSize, initFactors, logDom, 1, 0.0, 1, rngState));
    const double weights[] = {0.15, 0.35, 0.6, 1.0};
    for (double w : weights) consider(simulateOrder(V, domSize, initFactors, logDom, 2, w, 1, rngState));
    for (int t = 0; t < 70; ++t) {
        int mode = (t % 3 == 0) ? 0 : ((t % 3 == 1) ? 1 : 2);
        double w = 0.1 + 1.2 * ((t * 37 % 101) / 100.0);
        int topk = (t % 4 == 0) ? 2 : ((t % 4 == 1) ? 3 : 4);
        consider(simulateOrder(V, domSize, initFactors, logDom, mode, w, topk, rngState));
    }
    return best.order;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(NULL);
    string eq;
    if (!(cin >> eq)) return 0;
    int m;
    cin >> m;
    int dom[26];
    for (int i = 0; i < 26; ++i) dom[i] = 1023;
    for (int i = 0; i < m; ++i) {
        char a; int b;
        cin >> a >> b;
        dom[a - 'A'] &= ~(1 << b);
    }
    size_t eqpos = eq.find('=');
    if (eqpos == string::npos) { puts("0"); return 0; }
    string left = eq.substr(0, eqpos), res = eq.substr(eqpos + 1);
    vector<string> add;
    size_t st = 0;
    while (true) {
        size_t p = left.find('+', st);
        if (p == string::npos) { add.push_back(left.substr(st)); break; }
        add.push_back(left.substr(st, p - st));
        st = p + 1;
    }
    if (add.size() != 2 || res.empty() || add[0].empty() || add[1].empty()) { puts("0"); return 0; }
    string s1 = add[0], s2 = add[1];
    int l1 = s1.size(), l2 = s2.size(), lr = res.size();
    int mxadd = max(l1, l2);
    if (lr < mxadd || lr > mxadd + 1) { puts("0"); return 0; }
    int L = lr;
    dom[s1[0] - 'A'] &= ~1;
    dom[s2[0] - 'A'] &= ~1;
    dom[res[0] - 'A'] &= ~1;

    bool used[26] = {};
    for (char c : s1) used[c - 'A'] = true;
    for (char c : s2) used[c - 'A'] = true;
    for (char c : res) used[c - 'A'] = true;

    int letterVar[26];
    fill(letterVar, letterVar + 26, -1);
    vector<int> varLetter; // variable -> letter if >=0 else carry column
    vector<int> domSize;
    vector<vector<int>> adig(26);
    for (int i = 0; i < 26; ++i) {
        if (!used[i]) continue;
        if (dom[i] == 0) { puts("0"); return 0; }
        for (int d = 0; d <= 9; ++d) if ((dom[i] >> d) & 1) adig[i].push_back(d);
        letterVar[i] = (int)varLetter.size();
        varLetter.push_back(i);
        domSize.push_back((int)adig[i].size());
    }
    vector<int> carryVar(L + 1, -1);
    // carryVar[c] = variable for carry into column c, for 1 <= c <= L-1
    for (int c = 1; c <= L - 1; ++c) {
        carryVar[c] = (int)varLetter.size();
        varLetter.push_back(-c);
        domSize.push_back(2);
    }
    int V = (int)varLetter.size();

    auto getLetter = [&](const string& s, int c) -> int {
        int n = s.size();
        if (c >= n) return -1;
        return s[n - 1 - c] - 'A';
    };

    vector<Factor> factors;
    vector<uint64_t> initScopes;
    for (int c = 0; c < L; ++c) {
        int xL = getLetter(s1, c), yL = getLetter(s2, c), zL = getLetter(res, c);
        vector<int> scope;
        auto addScopeVar = [&](int v) {
            if (v < 0) return;
            if (find(scope.begin(), scope.end(), v) == scope.end()) scope.push_back(v);
        };
        if (xL >= 0) addScopeVar(letterVar[xL]);
        if (yL >= 0) addScopeVar(letterVar[yL]);
        if (zL >= 0) addScopeVar(letterVar[zL]);
        int cinVar = (c >= 1) ? carryVar[c] : -1;
        int coutVar = (c <= L - 2) ? carryVar[c + 1] : -1;
        addScopeVar(cinVar);
        addScopeVar(coutVar);
        sort(scope.begin(), scope.end());
        Factor f;
        f.vars = scope;
        uint64_t sz = 1;
        for (int v : scope) {
            int d = domSize[v];
            f.dims.push_back(d);
            sz *= d;
        }
        f.calcStrides();
        f.val.assign((size_t)sz, 0);
        // local positions
        auto posOf = [&](int v) -> int {
            if (v < 0) return -1;
            for (size_t i = 0; i < scope.size(); ++i) if (scope[i] == v) return (int)i;
            return -1;
        };
        int px = (xL >= 0) ? posOf(letterVar[xL]) : -1;
        int py = (yL >= 0) ? posOf(letterVar[yL]) : -1;
        int pz = (zL >= 0) ? posOf(letterVar[zL]) : -1;
        int pci = posOf(cinVar), pco = posOf(coutVar);
        vector<int> vals(scope.size(), 0);
        for (uint64_t idx = 0; idx < sz; ++idx) {
            uint64_t tmp = idx;
            for (size_t j = 0; j < scope.size(); ++j) {
                vals[j] = (int)(tmp % f.dims[j]);
                tmp /= f.dims[j];
            }
            int dx = 0, dy = 0, dz = 0;
            if (xL >= 0) dx = adig[xL][vals[px]];
            if (yL >= 0) dy = adig[yL][vals[py]];
            if (zL >= 0) dz = adig[zL][vals[pz]];
            int ci = (pci >= 0) ? vals[pci] : 0;
            int co = (pco >= 0) ? vals[pco] : 0;
            if (dx + dy + ci == dz + 10 * co) f.val[(size_t)idx] = 1;
        }
        bool any = false;
        for (uint32_t v : f.val) if (v) { any = true; break; }
        if (!any) { puts("0"); return 0; }
        factors.push_back(std::move(f));
        uint64_t smask = 0; for (int v : scope) smask |= (1ULL << v); initScopes.push_back(smask);
    }

    vector<int> elimOrder = chooseOrder(V, domSize, initScopes);
    vector<char> alive(V, 0);
    for (int v : elimOrder) alive[v] = 1;
    for (int oi = 0; oi < (int)elimOrder.size(); ++oi) {
        int v = elimOrder[oi];
        alive[v] = 0;

        vector<Factor> used;
        vector<Factor> rest;
        for (Factor& f : factors) {
            bool contains = false;
            for (int u : f.vars) if (u == v) { contains = true; break; }
            if (contains) used.push_back(std::move(f));
            else rest.push_back(std::move(f));
        }
        factors.clear();
        if (used.empty()) continue;

        Factor nf;
        if (used.size() == 1) {
            const Factor& f = used[0];
            int pv = -1;
            for (size_t t = 0; t < f.vars.size(); ++t) if (f.vars[t] == v) { pv = (int)t; break; }
            nf.vars.reserve(f.vars.size() - 1);
            for (size_t t = 0; t < f.vars.size(); ++t) if ((int)t != pv) {
                nf.vars.push_back(f.vars[t]);
                nf.dims.push_back(f.dims[t]);
            }
            uint64_t newSize = 1;
            for (int d : nf.dims) newSize *= (uint64_t)d;
            nf.calcStrides();
            nf.val.assign((size_t)newSize, 0);
            uint64_t lowCount = f.stride[pv];
            uint64_t domV = (uint64_t)f.dims[pv];
            uint64_t highCount = newSize / lowCount;
            const uint32_t* src = f.val.data();
            uint32_t* dst = nf.val.data();
            for (uint64_t hi = 0; hi < highCount; ++hi) {
                uint64_t baseF = hi * lowCount * domV;
                uint64_t baseN = hi * lowCount;
                for (uint64_t lo = 0; lo < lowCount; ++lo) {
                    uint64_t acc = 0;
                    for (uint64_t dv = 0; dv < domV; ++dv) {
                        acc += src[baseF + dv * lowCount + lo];
                    }
                    dst[baseN + lo] = (uint32_t)(acc & MASK31);
                }
            }
        } else {
            // union of scopes including v
            vector<int> uni;
            for (const Factor& f : used) for (int u : f.vars) if (find(uni.begin(), uni.end(), u) == uni.end()) uni.push_back(u);
            sort(uni.begin(), uni.end());
            int u = (int)uni.size();
            vector<int> dimsU(u);
            uint64_t total = 1;
            for (int j = 0; j < u; ++j) { dimsU[j] = domSize[uni[j]]; total *= (uint64_t)dimsU[j]; }

            vector<int> newVars;
            for (int x : uni) if (x != v) newVars.push_back(x);
            nf.vars = newVars;
            uint64_t newSize = 1;
            for (int x : newVars) { nf.dims.push_back(domSize[x]); newSize *= (uint64_t)domSize[x]; }
            nf.calcStrides();
            nf.val.assign((size_t)newSize, 0);

            int posV = -1;
            for (int j = 0; j < u; ++j) if (uni[j] == v) posV = j;
            vector<uint64_t> newMap(u, 0);
            int np = 0;
            for (int j = 0; j < u; ++j) {
                if (j == posV) continue;
                newMap[j] = nf.stride[np++];
            }
            vector<int> valsU(u, 0);
            uint64_t idxNew = 0;
            if (used.size() == 2) {
                const Factor& f0 = used[0];
                const Factor& f1 = used[1];
                vector<uint64_t> m0(u, 0), m1(u, 0);
                for (int j = 0; j < u; ++j) {
                    int uj = uni[j];
                    for (size_t t = 0; t < f0.vars.size(); ++t) if (f0.vars[t] == uj) { m0[j] = f0.stride[t]; break; }
                    for (size_t t = 0; t < f1.vars.size(); ++t) if (f1.vars[t] == uj) { m1[j] = f1.stride[t]; break; }
                }
                uint64_t idx0 = 0, idx1 = 0;
                const uint32_t* v0 = f0.val.data();
                const uint32_t* v1 = f1.val.data();
                uint32_t* dst = nf.val.data();
                for (uint64_t it = 0; it < total; ++it) {
                    uint32_t a = v0[(size_t)idx0];
                    if (a) {
                        uint32_t b = v1[(size_t)idx1];
                        if (b) {
                            uint64_t prod = ((uint64_t)a * b) & MASK31;
                            uint64_t nv = (uint64_t)dst[(size_t)idxNew] + prod;
                            dst[(size_t)idxNew] = (uint32_t)(nv & MASK31);
                        }
                    }
                    if (it + 1 == total) break;
                    for (int j = u - 1; j >= 0; --j) {
                        int nv = valsU[j] + 1;
                        if (nv < dimsU[j]) {
                            valsU[j] = nv;
                            idx0 += m0[j]; idx1 += m1[j]; idxNew += newMap[j];
                            break;
                        } else {
                            valsU[j] = 0;
                            uint64_t mul = (uint64_t)(dimsU[j] - 1);
                            idx0 -= mul * m0[j]; idx1 -= mul * m1[j]; idxNew -= mul * newMap[j];
                        }
                    }
                }
            } else {
                vector<vector<uint64_t>> fMap(used.size(), vector<uint64_t>(u, 0));
                for (size_t k = 0; k < used.size(); ++k) {
                    for (int j = 0; j < u; ++j) {
                        for (size_t t = 0; t < used[k].vars.size(); ++t) {
                            if (used[k].vars[t] == uni[j]) { fMap[k][j] = used[k].stride[t]; break; }
                        }
                    }
                }
                vector<uint64_t> curIdx(used.size(), 0);
                for (uint64_t it = 0; it < total; ++it) {
                    uint64_t prod = 1;
                    for (size_t k = 0; k < used.size(); ++k) {
                        uint32_t fv = used[k].val[(size_t)curIdx[k]];
                        if (fv == 0) { prod = 0; break; }
                        prod = (prod * fv) & MASK31;
                    }
                    if (prod) {
                        uint64_t nv = (uint64_t)nf.val[(size_t)idxNew] + prod;
                        nf.val[(size_t)idxNew] = (uint32_t)(nv & MASK31);
                    }
                    if (it + 1 == total) break;
                    for (int j = u - 1; j >= 0; --j) {
                        int nv = valsU[j] + 1;
                        if (nv < dimsU[j]) {
                            valsU[j] = nv;
                            for (size_t k = 0; k < used.size(); ++k) curIdx[k] += fMap[k][j];
                            idxNew += newMap[j];
                            break;
                        } else {
                            valsU[j] = 0;
                            uint64_t mul = (uint64_t)(dimsU[j] - 1);
                            for (size_t k = 0; k < used.size(); ++k) curIdx[k] -= mul * fMap[k][j];
                            idxNew -= mul * newMap[j];
                        }
                    }
                }
            }
        }
        bool any = false;
        for (uint32_t x : nf.val) if (x) { any = true; break; }
        if (!any) { puts("0"); return 0; }
        rest.push_back(std::move(nf));
        factors.swap(rest);
    }

    uint64_t ans = 1;
    for (const Factor& f : factors) {
        uint32_t x = f.val.empty() ? 1 : f.val[0];
        ans = (ans * x) & MASK31;
    }
    printf("%llu\n", (unsigned long long)ans);
    return 0;
}
