#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef unsigned long long ull;
const int MOD = 998244353, PRIMITIVE_ROOT = 3;

static int modpow(int a, long long e) {
    long long r = 1, x = a;
    while (e) {
        if (e & 1) r = r * x % MOD;
        x = x * x % MOD;
        e >>= 1;
    }
    return (int)r;
}
static void ntt(vector<int> &a, bool invert) {
    int n = (int)a.size();
    for (int i = 1, j = 0; i < n; i++) {
        int bit = n >> 1;
        for (; j & bit; bit >>= 1) j ^= bit;
        j ^= bit;
        if (i < j) swap(a[i], a[j]);
    }
    for (int len = 2; len <= n; len <<= 1) {
        int wlen = modpow(PRIMITIVE_ROOT, (MOD - 1) / len);
        if (invert) wlen = modpow(wlen, MOD - 2);
        for (int i = 0; i < n; i += len) {
            long long w = 1;
            int half = len >> 1;
            for (int j = 0; j < half; j++) {
                int u = a[i + j];
                int v = (int)(a[i + j + half] * w % MOD);
                int x = u + v; if (x >= MOD) x -= MOD;
                int y = u - v; if (y < 0) y += MOD;
                a[i + j] = x;
                a[i + j + half] = y;
                w = w * wlen % MOD;
            }
        }
    }
    if (invert) {
        int inv_n = modpow(n, MOD - 2);
        for (int &x : a) x = (int)((long long)x * inv_n % MOD);
    }
}
static vector<int> convolution(vector<int> a, vector<int> b) {
    if (a.empty() || b.empty()) return {};
    int need = (int)a.size() + (int)b.size() - 1;
    int n = 1;
    while (n < need) n <<= 1;
    a.resize(n); b.resize(n);
    ntt(a, false); ntt(b, false);
    for (int i = 0; i < n; i++) a[i] = (int)((long long)a[i] * b[i] % MOD);
    ntt(a, true);
    a.resize(need);
    return a;
}


// Compute periodic coverage: bit i of dst = OR over k of src[i - k*n] (within [0,L-1]).
// Equivalent to folding src into an n-bit residue pattern and repeating it.
static void periodicCover(const vector<ull> &src, int n, int L, vector<ull> &dst, vector<ull> &pat) {
    int W = (int)src.size();
    int Wn = (n + 63) >> 6;
    if ((int)pat.size() < Wn) pat.resize(Wn);
    for (int j = 0; j < Wn; j++) pat[j] = 0ULL;
    for (int s = 0; s < L; s += n) {
        int len = min(n, L - s);
        int patWords = (len + 63) >> 6;
        for (int j = 0; j < patWords; j++) {
            int bitpos = (j << 6);
            int srcBitPos = s + bitpos;
            int sw = srcBitPos >> 6, sb = srcBitPos & 63;
            ull val = 0;
            if (sw < W) val = src[sw] >> sb;
            if (sb && sw + 1 < W) val |= src[sw + 1] << (64 - sb);
            int take = len - bitpos;
            if (take < 64) val &= (1ULL << take) - 1ULL;
            pat[j] |= val;
        }
    }
    for (int i = 0; i < W; i++) dst[i] = 0ULL;
    for (int s = 0; s < L; s += n) {
        int len = min(n, L - s);
        int patWords = (len + 63) >> 6;
        int dwBase = s >> 6, db = s & 63;
        for (int j = 0; j < patWords; j++) {
            ull val = pat[j];
            int rem = len - (j << 6);
            if (rem < 64) val &= (1ULL << rem) - 1ULL;
            int dw = dwBase + j;
            if (dw < W) dst[dw] |= val << db;
            if (db && dw + 1 < W) dst[dw + 1] |= val >> (64 - db);
        }
    }
}

static void orShift(vector<ull> &dst, const vector<ull> &src, int shift) {
    int W = (int)src.size();
    if (shift == 0) {
        for (int i = 0; i < W; i++) dst[i] |= src[i];
        return;
    }
    if (shift > 0) {
        int ws = shift >> 6, bs = shift & 63;
        if (ws >= W) return;
        if (bs == 0) {
            for (int i = ws; i < W; i++) dst[i] |= src[i - ws];
        } else {
            for (int i = W - 1; i >= ws; i--) {
                ull v = src[i - ws] << bs;
                if (i - ws - 1 >= 0) v |= src[i - ws - 1] >> (64 - bs);
                dst[i] |= v;
            }
        }
    } else {
        int D = -shift;
        int ws = D >> 6, bs = D & 63;
        if (ws >= W) return;
        if (bs == 0) {
            for (int i = 0; i + ws < W; i++) dst[i] |= src[i + ws];
        } else {
            for (int i = 0; i < W; i++) {
                int j = i + ws;
                if (j >= W) break;
                ull v = src[j] >> bs;
                if (j + 1 < W) v |= src[j + 1] << (64 - bs);
                dst[i] |= v;
            }
        }
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    if (!(cin >> T)) return 0;
    while (T--) {
        int m;
        string x, y;
        cin >> m >> x >> y;
        int L = (int)x.size();
        if (m >= L) {
            cout << x << '\n';
            continue;
        }
        // constraints
        vector<int> cval(L, -1);
        vector<int> Pv[26];
        vector<pair<int,int> > cons;
        for (int i = 0; i < L; i++) {
            if (x[i] != '*' && y[i] != '*') {
                int v = (y[i] - x[i] + 26) % 26;
                cval[i] = v;
                Pv[v].push_back(i);
                cons.push_back({i, v});
            }
        }
        auto outputX = [&]() { cout << x << '\n'; };
        if (cons.empty()) {
            outputX();
            continue;
        }
        int K = (int)cons.size();
        vector<char> badD(L, 0);
        bool allSame = true;
        for (int i = 1; i < K; i++) if (cons[i].second != cons[0].second) { allSame = false; break; }
        if (!allSame) {
#ifdef FORCE_PAIR
            if (true) {
#else
            if (K <= 2000) {
#endif
                for (int a = 0; a < K; a++) {
                    for (int b = a + 1; b < K; b++) {
                        if (cons[a].second != cons[b].second) {
                            badD[cons[b].first - cons[a].first] = 1;
                        }
                    }
                }
            } else {
                vector<int> M(L), A(L), revMQ(L), revA(L);
                for (int i = 0; i < L; i++) {
                    if (cval[i] >= 0) {
                        M[i] = 1;
                        A[i] = cval[i];
                    }
                    revMQ[L - 1 - i] = (int)((long long)A[i] * A[i] % MOD);
                    revA[L - 1 - i] = A[i];
                }
                vector<int> conv1 = convolution(revMQ, M);
                vector<int> conv2 = convolution(revA, A);
                for (int d = 1; d < L; d++) {
                    long long s = (long long)conv1[L - 1 + d] + conv1[L - 1 - d]
                                  - 2LL * conv2[L - 1 + d];
                    s %= MOD;
                    if (s < 0) s += MOD;
                    if (s != 0) badD[d] = 1;
                }
            }
        }
        // valid n in (m/2, m]
        vector<int> V2;
        for (int n = m / 2 + 1; n <= m; n++) {
            bool ok = true;
            for (int d = n; d < L; d += n) {
                if (badD[d]) { ok = false; break; }
            }
            if (ok) V2.push_back(n);
        }
        if (V2.empty()) {
            outputX();
            continue;
        }
        // candidates: x unknown, y known
        vector<int> cand;
        for (int i = 0; i < L; i++) {
            if (x[i] == '*' && y[i] != '*') cand.push_back(i);
        }
        if (cand.empty()) {
            outputX();
            continue;
        }
        int n0 = V2.back();
        vector<int> resVal(n0, -1);
        for (auto &pr : cons) resVal[pr.first % n0] = pr.second;
        vector<int> active[26];
        for (int i : cand) {
            int v = resVal[i % n0];
            if (v >= 0) active[v].push_back(i);
        }
        string ans = x;
        int W = (L + 63) >> 6;
        vector<ull> Msrc(W), Alive(W), Tmp(W), Pat;
        vector<int> mark(m + 1, 0);
        int stamp = 0;
        const int SWITCH = 300;

        auto finishList = [&](int v, vector<int> &act, int lastIdx, vector<int> &v2) {
            for (int idx = lastIdx; idx >= 0 && !act.empty(); idx--) {
                int n = v2[idx];
                int classLen = (L - 1) / n + 1;
                long long costMark = (long long)Pv[v].size() + (long long)act.size();
                long long costScan = (long long)act.size() * classLen;
                if (costMark <= costScan) {
                    ++stamp;
                    for (int j : Pv[v]) mark[j % n] = stamp;
                    int sz = 0;
                    for (int i : act) if (mark[i % n] == stamp) act[sz++] = i;
                    act.resize(sz);
                } else {
                    int sz = 0;
                    for (int i : act) {
                        int r = i % n;
                        bool found = false;
                        for (int pos = r; pos < L; pos += n) {
                            int cv = cval[pos];
                            if (cv == v) { found = true; break; }
                            if (cv != -1) { found = false; break; }
                        }
                        if (found) act[sz++] = i;
                    }
                    act.resize(sz);
                }
            }
        };

        for (int v = 0; v < 26; v++) {
            if (active[v].empty()) continue;
            int remLast = (int)V2.size() - 2;
            if (remLast < 0) {
                // only n0
                for (int i : active[v]) ans[i] = char('A' + ((y[i] - 'A' - v + 26) % 26));
                continue;
            }
            if ((int)active[v].size() >= 4 * W) {
                fill(Msrc.begin(), Msrc.end(), 0ULL);
                fill(Alive.begin(), Alive.end(), 0ULL);
                for (int j : Pv[v]) Msrc[j >> 6] |= 1ULL << (j & 63);
                for (int i : active[v]) Alive[i >> 6] |= 1ULL << (i & 63);
                bool switched = false;
                for (int idx = remLast; idx >= 0; idx--) {
                    int n = V2[idx];
                    long long directShifts = 2LL * L / n + 1;
                    if (directShifts > 4) {
                        periodicCover(Msrc, n, L, Tmp, Pat);
                    } else {
                        fill(Tmp.begin(), Tmp.end(), 0ULL);
                        orShift(Tmp, Msrc, 0);
                        for (long long s = n; s < L; s += n) {
                            orShift(Tmp, Msrc, (int)s);
                            orShift(Tmp, Msrc, -(int)s);
                        }
                    }
                    int cnt = 0;
                    for (int w = 0; w < W; w++) {
                        Alive[w] &= Tmp[w];
                        cnt += __builtin_popcountll(Alive[w]);
                    }
                    if (cnt == 0) break;
                    if (cnt <= SWITCH) {
                        vector<int> rest;
                        rest.reserve(cnt);
                        for (int w = 0; w < W; w++) {
                            ull bits = Alive[w];
                            while (bits) {
                                int b = __builtin_ctzll(bits);
                                int pos = (w << 6) + b;
                                if (pos < L) rest.push_back(pos);
                                bits &= bits - 1;
                            }
                        }
                        finishList(v, rest, idx - 1, V2);
                        for (int i : rest) ans[i] = char('A' + ((y[i] - 'A' - v + 26) % 26));
                        switched = true;
                        break;
                    }
                }
                if (!switched) {
                    for (int w = 0; w < W; w++) {
                        ull bits = Alive[w];
                        while (bits) {
                            int b = __builtin_ctzll(bits);
                            int pos = (w << 6) + b;
                            if (pos < L) ans[pos] = char('A' + ((y[pos] - 'A' - v + 26) % 26));
                            bits &= bits - 1;
                        }
                    }
                }
            } else {
                vector<int> act = active[v];
                finishList(v, act, remLast, V2);
                for (int i : act) ans[i] = char('A' + ((y[i] - 'A' - v + 26) % 26));
            }
        }
        cout << ans << '\n';
    }
    return 0;
}
