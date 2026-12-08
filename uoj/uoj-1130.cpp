// UOJ #1130 【UR #35】构树
// 结论/做法见 uoj-1130.md
#include <cstdio>
#include <cstring>
#include <algorithm>

namespace {

const int MAXN = 300005;

char ibuf[1 << 25];
int ipos = 0, ilen = 0;

int rdInt() {
    while (ipos < ilen && (ibuf[ipos] < '0' || ibuf[ipos] > '9')) ++ipos;
    int x = 0;
    while (ipos < ilen && ibuf[ipos] >= '0' && ibuf[ipos] <= '9') {
        x = x * 10 + (ibuf[ipos] - '0');
        ++ipos;
    }
    return x;
}

int eu[MAXN], ev[MAXN], ew[MAXN], ord[MAXN];

int dsu[MAXN], dsz[MAXN];
int compv[MAXN];        // compv[dsu-root vertex] = node id of current component
int repv[2 * MAXN];     // repv[node] = a vertex inside that component
int nodeW[2 * MAXN];
int hubV[2 * MAXN];
int favC[2 * MAXN];
int chArr[2 * MAXN], chStart[2 * MAXN], chCount[2 * MAXN];
long long eccv[2 * MAXN], diav[2 * MAXN];

// per-level temporaries
int cidA[MAXN], cidB[MAXN];
int ids[2 * MAXN];
int loc[2 * MAXN];
int lp[2 * MAXN], lsz[2 * MAXN], lhead[2 * MAXN], lnext[2 * MAXN];

int find_(int x) {
    while (dsu[x] != x) {
        dsu[x] = dsu[dsu[x]];
        x = dsu[x];
    }
    return x;
}

int lfind_(int x) {
    while (lp[x] != x) {
        lp[x] = lp[lp[x]];
        x = lp[x];
    }
    return x;
}

}  // namespace

int main() {
    ilen = (int)fread(ibuf, 1, sizeof(ibuf), stdin);
    int t = rdInt();
    int chsz = 0;
    while (t--) {
        int n = rdInt();
        int m = n - 1;
        for (int i = 0; i < m; ++i) {
            eu[i] = rdInt();
            ev[i] = rdInt();
            ew[i] = rdInt();
            ord[i] = i;
        }
        std::sort(ord, ord + m, [](int a, int b) { return ew[a] < ew[b]; });

        for (int v = 1; v <= n; ++v) {
            dsu[v] = v;
            dsz[v] = 1;
            compv[v] = v;
            repv[v] = v;
            hubV[v] = v;
            eccv[v] = 0;
            diav[v] = 0;
        }

        int nc = n;
        chsz = 0;
        int pos = 0;
        while (pos < m) {
            int w = ew[ord[pos]];
            int endp = pos;
            while (endp < m && ew[ord[endp]] == w) ++endp;
            int k = endp - pos;

            for (int i = 0; i < k; ++i) {
                int id = ord[pos + i];
                cidA[i] = compv[find_(eu[id])];
                cidB[i] = compv[find_(ev[id])];
            }

            int p = 0;
            for (int i = 0; i < k; ++i) {
                ids[p++] = cidA[i];
                ids[p++] = cidB[i];
            }
            std::sort(ids, ids + p);
            p = (int)(std::unique(ids, ids + p) - ids);
            for (int i = 0; i < p; ++i) loc[ids[i]] = i;

            for (int i = 0; i < p; ++i) {
                lp[i] = i;
                lsz[i] = 1;
            }
            for (int i = 0; i < k; ++i) {
                int a = lfind_(loc[cidA[i]]);
                int b = lfind_(loc[cidB[i]]);
                if (a == b) continue;
                if (lsz[a] < lsz[b]) std::swap(a, b);
                lp[b] = a;
                lsz[a] += lsz[b];
            }
            for (int i = 0; i < p; ++i) lhead[i] = -1;
            for (int i = 0; i < p; ++i) {
                int r = lfind_(i);
                lnext[i] = lhead[r];
                lhead[r] = i;
            }
            for (int r = 0; r < p; ++r) {
                if (lhead[r] < 0) continue;
                ++nc;
                nodeW[nc] = w;
                chStart[nc] = chsz;
                int cnt = 0;
                int base = -1;
                for (int q = lhead[r]; q >= 0; q = lnext[q]) {
                    int cid = ids[q];
                    chArr[chsz++] = cid;
                    ++cnt;
                    int rv = find_(repv[cid]);
                    if (base < 0) {
                        base = rv;
                    } else {
                        int a = base, b = rv;
                        if (dsz[a] < dsz[b]) std::swap(a, b);
                        if (a != b) {
                            dsu[b] = a;
                            dsz[a] += dsz[b];
                        }
                        base = a;
                    }
                }
                int rt = find_(base);
                compv[rt] = nc;
                repv[nc] = rt;
                chCount[nc] = cnt;
            }
            pos = endp;
        }

        for (int X = n + 1; X <= nc; ++X) {
            long long w = nodeW[X];
            long long e1 = 0, e2 = 0, e3 = 0;
            long long dm = 0, bestE = -1;
            int bestc = -1;
            int st = chStart[X], cnt = chCount[X];
            for (int i = 0; i < cnt; ++i) {
                int c = chArr[st + i];
                long long ce = eccv[c];
                if (ce > e1) {
                    e3 = e2;
                    e2 = e1;
                    e1 = ce;
                } else if (ce > e2) {
                    e3 = e2;
                    e2 = ce;
                } else if (ce > e3) {
                    e3 = ce;
                }
                if (ce > bestE) {
                    bestE = ce;
                    bestc = c;
                }
                if (diav[c] > dm) dm = diav[c];
            }
            long long cross = 0;
            if (cnt >= 2) cross = e1 + w + e2;
            if (cnt >= 3) {
                long long t2 = e2 + e3 + 2 * w;
                if (t2 > cross) cross = t2;
            }
            diav[X] = cross > dm ? cross : dm;
            eccv[X] = e1 > w + e2 ? e1 : w + e2;
            favC[X] = bestc;
            hubV[X] = hubV[bestc];
        }

        printf("%lld\n", diav[nc]);
        for (int X = n + 1; X <= nc; ++X) {
            int h = hubV[X];
            int fav = favC[X];
            int st = chStart[X], cnt = chCount[X];
            for (int i = 0; i < cnt; ++i) {
                int c = chArr[st + i];
                if (c == fav) continue;
                printf("%d %d %d\n", h, hubV[c], nodeW[X]);
            }
        }
    }
    return 0;
}
