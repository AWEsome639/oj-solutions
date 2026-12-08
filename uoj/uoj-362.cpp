#include <cstdio>
#include <vector>
#include <cstring>

using namespace std;

static char ibuf[1 << 22];
static int ilen = 0, ipos = 0;

static inline int gc() {
    if (ipos == ilen) {
        ilen = (int)fread(ibuf, 1, sizeof(ibuf), stdin);
        ipos = 0;
        if (ilen <= 0) return -1;
    }
    return (unsigned char)ibuf[ipos++];
}

static int readInt() {
    int c = gc();
    while (c >= 0 && (c < '0' || c > '9')) c = gc();
    if (c < 0) return 0;
    int x = 0;
    while (c >= '0' && c <= '9') { x = x * 10 + (c - '0'); c = gc(); }
    return x;
}

const int INF = 0x3f3f3f3f;

int main() {
    int n = readInt();
    if (n < 2) return 0;
    int nb = n - 1;                       // number of doors / boundaries

    vector<int> C(nb);
    for (int i = 0; i < nb; ++i) C[i] = readInt();

    vector<int> B(n);
    vector<int> off(n);
    vector<int> keys;
    for (int i = 0; i < n; ++i) {
        B[i] = readInt();
        off[i] = (int)keys.size();
        for (int j = 0; j < B[i]; ++j) keys.push_back(readInt());
    }

    // p[k] = last room index i <= k holding key C[k] (-1 if none)
    // q[k] = first room index i >= k+1 holding key C[k] (-1 if none)
    vector<int> p(nb, -1), q(nb, INF);
    {
        vector<int> lastOcc(n + 1, -1);
        for (int i = 0; i < n; ++i) {
            for (int j = 0; j < B[i]; ++j) lastOcc[keys[off[i] + j]] = i;
            if (i < nb) p[i] = lastOcc[C[i]];
        }
    }
    {
        vector<int> firstOcc(n + 1, INF);
        for (int i = n - 1; i >= 0; --i) {
            if (i < nb) q[i] = firstOcc[C[i]];
            for (int j = 0; j < B[i]; ++j) firstOcc[keys[off[i] + j]] = i;
        }
    }

    // segment trees over boundaries 0..nb-1
    int sz = 1;
    while (sz < nb) sz <<= 1;
    vector<int> tmin(2 * sz), tmax(2 * sz);
    for (int i = 0; i < sz; ++i) {
        if (i < nb) { tmin[sz + i] = p[i]; tmax[sz + i] = q[i]; }
        else        { tmin[sz + i] = INF;  tmax[sz + i] = -1; }
    }
    for (int i = sz - 1; i >= 1; --i) {
        tmin[i] = tmin[2 * i] < tmin[2 * i + 1] ? tmin[2 * i] : tmin[2 * i + 1];
        tmax[i] = tmax[2 * i] > tmax[2 * i + 1] ? tmax[2 * i] : tmax[2 * i + 1];
    }

    vector<int> L(n), R(n);
    for (int x = 0; x < n; ++x) {
        int l = x, r = x;
        for (;;) {
            int nl = l;
            if (l > 0) {
                // largest j <= l-1 with q[j] > r
                int i = l - 1 + sz;
                int found = -1;
                if (tmax[i] > r) found = l - 1;
                else {
                    while (i > 1) {
                        if (i & 1) {
                            int s = i - 1;
                            if (tmax[s] > r) {
                                while (s < sz) s = (tmax[2 * s + 1] > r) ? 2 * s + 1 : 2 * s;
                                found = s - sz;
                                break;
                            }
                        }
                        i >>= 1;
                    }
                }
                nl = (found >= 0) ? found + 1 : 0;
                if (nl > l) nl = l;
            }
            // right expansion using nl
            int nr = r;
            if (r < nb) {
                int i = r + sz;
                int found = -1;
                if (tmin[i] < nl) found = r;
                else {
                    while (i > 1) {
                        if (!(i & 1)) {
                            int s = i + 1;
                            if (tmin[s] < nl) {
                                while (s < sz) s = (tmin[2 * s] < nl) ? 2 * s : 2 * s + 1;
                                int idx = s - sz;
                                if (idx < nb) found = idx;
                                break;
                            }
                        }
                        i >>= 1;
                    }
                }
                nr = (found >= 0) ? found : nb;
                if (nr < r) nr = r;
            }
            if (nl == l && nr == r) break;
            l = nl; r = nr;
        }
        L[x] = l; R[x] = r;
    }

    int Q = readInt();
    static char obuf[1 << 22];
    int opos = 0;
    for (int k = 0; k < Q; ++k) {
        int x = readInt() - 1, y = readInt() - 1;
        bool ok = (y >= L[x] && y <= R[x]);
        if (ok) { memcpy(obuf + opos, "YES\n", 4); opos += 4; }
        else    { memcpy(obuf + opos, "NO\n", 3);  opos += 3; }
        if (opos > (1 << 22) - 8) { fwrite(obuf, 1, opos, stdout); opos = 0; }
    }
    if (opos) fwrite(obuf, 1, opos, stdout);
    return 0;
}
