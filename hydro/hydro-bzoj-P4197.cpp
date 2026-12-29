#include <bits/stdc++.h>
using namespace std;
int n;
long long P;
static const int S = 256;
static long long f[S][S], g1[S][S], g2[S][S], nf[S][S];

int main() {
    if (!(cin >> n >> P)) return 0;
    if (P == 1) { cout << 0 << "\n"; return 0; }
    vector<int> smallPrimes = {2,3,5,7,11,13,17,19};
    vector<vector<int> > groups;
    map<int,int> gid;
    vector<int> indiv;
    for (int x = 2; x <= n; x++) {
        int t = x, mask = 0;
        for (int i = 0; i < (int)smallPrimes.size(); i++) {
            if (t % smallPrimes[i] == 0) {
                mask |= (1 << i);
                while (t % smallPrimes[i] == 0) t /= smallPrimes[i];
            }
        }
        if (t == 1) {
            indiv.push_back(mask);
        } else {
            if (!gid.count(t)) { gid[t] = (int)groups.size(); groups.push_back(vector<int>()); }
            groups[gid[t]].push_back(mask);
        }
    }
    memset(f, 0, sizeof(f));
    f[0][0] = 1 % P;
    // smooth numbers: independent choices
    for (size_t e = 0; e < indiv.size(); e++) {
        int m = indiv[e];
        memcpy(nf, f, sizeof(f));
        for (int a = 0; a < S; a++) {
            for (int b = 0; b < S; b++) {
                long long v = f[a][b];
                if (!v) continue;
                if ((m & b) == 0) {
                    long long &dst = nf[a | m][b];
                    dst += v; if (dst >= P) dst -= P;
                }
                if ((m & a) == 0) {
                    long long &dst = nf[a][b | m];
                    dst += v; if (dst >= P) dst -= P;
                }
            }
        }
        memcpy(f, nf, sizeof(f));
    }
    // groups sharing a large prime
    for (size_t gi = 0; gi < groups.size(); gi++) {
        memcpy(g1, f, sizeof(f));
        memcpy(g2, f, sizeof(f));
        for (size_t ei = 0; ei < groups[gi].size(); ei++) {
            int m = groups[gi][ei];
            memcpy(nf, g1, sizeof(f));
            for (int a = 0; a < S; a++) {
                for (int b = 0; b < S; b++) {
                    long long v = g1[a][b];
                    if (!v) continue;
                    if ((m & b) == 0) {
                        long long &dst = nf[a | m][b];
                        dst += v; if (dst >= P) dst -= P;
                    }
                }
            }
            memcpy(g1, nf, sizeof(f));
            memcpy(nf, g2, sizeof(f));
            for (int a = 0; a < S; a++) {
                for (int b = 0; b < S; b++) {
                    long long v = g2[a][b];
                    if (!v) continue;
                    if ((m & a) == 0) {
                        long long &dst = nf[a][b | m];
                        dst += v; if (dst >= P) dst -= P;
                    }
                }
            }
            memcpy(g2, nf, sizeof(f));
        }
        for (int a = 0; a < S; a++) {
            for (int b = 0; b < S; b++) {
                long long v = g1[a][b] + g2[a][b] - f[a][b];
                v %= P; if (v < 0) v += P;
                f[a][b] = v;
            }
        }
    }
    long long ans = 0;
    for (int a = 0; a < S; a++)
        for (int b = 0; b < S; b++) {
            ans += f[a][b]; if (ans >= P) ans -= P;
        }
    cout << ans % P << "\n";
    return 0;
}
