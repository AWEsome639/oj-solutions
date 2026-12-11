#include <cstdio>
#include <vector>
using namespace std;
typedef unsigned long long ull;

static ull bas[64];
static vector<ull> vecs;

static void add(ull x) {
    for (int b = 63; b >= 0; --b) {
        if (!((x >> b) & 1ULL)) continue;
        if (!bas[b]) { bas[b] = x; return; }
        x ^= bas[b];
    }
}

int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;
    ull all = 0;
    for (int i = 0; i < n; ++i) {
        ull x;
        scanf("%llu", &x);
        all ^= x;
        add(x);
    }
    for (int b = 0; b < 64; ++b) if (bas[b]) vecs.push_back(bas[b]);
    int B = (int)vecs.size();
    ull pbasis[64] = {0}, pvec[64] = {0};
    for (int j = 0; j < B; ++j) {
        ull x = vecs[j];
        ull p = x & ~all;
        for (int b = 63; b >= 0; --b) {
            if (!((p >> b) & 1ULL)) continue;
            if (pvec[b]) {
                x ^= pvec[b];
                p = x & ~all;
            } else {
                pvec[b] = x;
                pbasis[b] = p;
                break;
            }
        }
    }
    ull cur = 0;
    for (int b = 63; b >= 0; --b) {
        if (((all >> b) & 1ULL)) continue;
        if (!((cur >> b) & 1ULL) && pvec[b]) cur ^= pvec[b];
    }
    ull target = cur & ~all;
    vector<ull> rows;
    vector<int> rhs;
    for (int bit = 0; bit < 64; ++bit) {
        if ((all >> bit) & 1ULL) continue;
        ull r = 0;
        for (int j = 0; j < B; ++j) if ((vecs[j] >> bit) & 1ULL) r |= (1ULL << j);
        rows.push_back(r);
        rhs.push_back((int)((target >> bit) & 1ULL));
    }
    vector<int> pcol;
    vector<ull> prow;
    vector<int> prhs;
    for (int i = 0; i < (int)rows.size(); ++i) {
        ull r = rows[i];
        int v = rhs[i];
        for (int k = 0; k < (int)pcol.size(); ++k) {
            if ((r >> pcol[k]) & 1ULL) { r ^= prow[k]; v ^= prhs[k]; }
        }
        if (r == 0) continue;
        int c = __builtin_ctzll(r);
        pcol.push_back(c);
        prow.push_back(r);
        prhs.push_back(v);
    }
    for (int a = (int)pcol.size() - 1; a >= 0; --a) {
        for (int b = 0; b < a; ++b) {
            if ((prow[b] >> pcol[a]) & 1ULL) {
                prow[b] ^= prow[a];
                prhs[b] ^= prhs[a];
            }
        }
    }
    vector<ull> coef(B, 0);
    for (int k = 0; k < (int)pcol.size(); ++k) {
        if (prhs[k]) coef[pcol[k]] ^= 1ULL;
    }
    int fixedCol[64];
    for (int i = 0; i < 64; ++i) fixedCol[i] = 0;
    for (int k = 0; k < (int)pcol.size(); ++k) fixedCol[pcol[k]] = 1;
    vector<ull> kern;
    for (int f = 0; f < B; ++f) {
        if (fixedCol[f]) continue;
        vector<ull> c(B, 0);
        c[f] = 1ULL;
        for (int k = 0; k < (int)pcol.size(); ++k) {
            if ((prow[k] >> f) & 1ULL) c[pcol[k]] ^= 1ULL;
        }
        ull x = 0;
        for (int j = 0; j < B; ++j) if (c[j]) x ^= vecs[j];
        kern.push_back(x);
    }
    ull x0 = 0;
    for (int j = 0; j < B; ++j) if (coef[j]) x0 ^= vecs[j];
    ull kb[64] = {0};
    for (int i = 0; i < (int)kern.size(); ++i) {
        ull x = kern[i];
        for (int b = 63; b >= 0; --b) {
            if (!((x >> b) & 1ULL)) continue;
            if (!kb[b]) { kb[b] = x; break; }
            x ^= kb[b];
        }
    }
    for (int b = 63; b >= 0; --b) {
        if (!((all >> b) & 1ULL)) continue;
        if (((x0 >> b) & 1ULL) && kb[b]) x0 ^= kb[b];
    }
    printf("%llu\n", x0);
    return 0;
}
