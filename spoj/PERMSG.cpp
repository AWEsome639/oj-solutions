#include <bits/stdc++.h>
using namespace std;

const int MAXN = 100000;
int spf[MAXN+1];
int maxExp[MAXN+1];
int maxRes[MAXN+1];

void build_spf() {
    for (int i = 0; i <= MAXN; ++i) spf[i] = i;
    for (int i = 2; i*i <= MAXN; ++i) {
        if (spf[i] == i) {
            for (int j = i*i; j <= MAXN; j += i) {
                if (spf[j] == j) spf[j] = i;
            }
        }
    }
}

long long mod_pow(long long a, long long e, long long mod) {
    long long r = 1;
    while (e) {
        if (e & 1) r = (r * a) % mod;
        a = (a * a) % mod;
        e >>= 1;
    }
    return r;
}

long long extgcd(long long a, long long b, long long &x, long long &y) {
    if (b == 0) { x = 1; y = 0; return a; }
    long long x1, y1;
    long long g = extgcd(b, a % b, x1, y1);
    x = y1;
    y = x1 - (a / b) * y1;
    return g;
}

long long inv_mod(long long a, long long mod) {
    long long x, y;
    extgcd(a, mod, x, y);
    x %= mod;
    if (x < 0) x += mod;
    return x;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    build_spf();

    int N;
    cin >> N;
    vector<int> P(N);
    for (int i = 0; i < N; ++i) cin >> P[i];

    vector<int> given(N);
    for (int i = 0; i < N; ++i) cin >> given[i];

    // decompose cycles
    vector<int> cid(N, -1), pos(N, -1);
    vector<vector<int>> cycles;
    for (int i = 0; i < N; ++i) {
        if (cid[i] != -1) continue;
        int cur = i;
        vector<int> cyc;
        while (cid[cur] == -1) {
            cid[cur] = (int)cycles.size();
            pos[cur] = (int)cyc.size();
            cyc.push_back(cur);
            cur = P[cur];
        }
        cycles.push_back(cyc);
    }

    int C = (int)cycles.size();
    vector<int> cycleRes(C, -1); // residue mod L if constrained, else -1

    bool inconsistent = false;

    for (int i = 0; i < N; ++i) {
        if (given[i] == -1) continue;
        int y = given[i];
        if (cid[i] != cid[y]) {
            inconsistent = true;
            break;
        }
        int L = (int)cycles[cid[i]].size();
        int r = (pos[y] - pos[i]) % L;
        if (r < 0) r += L;
        if (cycleRes[cid[i]] == -1) {
            cycleRes[cid[i]] = r;
        } else if (cycleRes[cid[i]] != r) {
            inconsistent = true;
            break;
        }
    }

    if (inconsistent) {
        cout << "Inconsistent\n";
        return 0;
    }

    // combine constraints via prime-power CRT
    memset(maxExp, 0, sizeof(maxExp));
    memset(maxRes, 0, sizeof(maxRes));

    for (int c = 0; c < C; ++c) {
        if (cycleRes[c] == -1) continue;
        int L = (int)cycles[c].size();
        int r = cycleRes[c];
        int tmp = L;
        while (tmp > 1) {
            int p = spf[tmp];
            int e = 0;
            int pe = 1;
            while (tmp % p == 0) {
                tmp /= p;
                ++e;
                pe *= p;
            }
            int rp = r % pe;
            if (maxExp[p] == 0) {
                maxExp[p] = e;
                maxRes[p] = rp;
            } else {
                int oldPe = 1;
                for (int i = 0; i < maxExp[p]; ++i) oldPe *= p;
                if (e <= maxExp[p]) {
                    if (rp != (maxRes[p] % pe)) {
                        inconsistent = true;
                        break;
                    }
                } else {
                    if (maxRes[p] != (rp % oldPe)) {
                        inconsistent = true;
                        break;
                    }
                    maxExp[p] = e;
                    maxRes[p] = rp;
                }
            }
        }
        if (inconsistent) break;
    }

    if (inconsistent) {
        cout << "Inconsistent\n";
        return 0;
    }

    vector<int> out(N, -1);

    for (int c = 0; c < C; ++c) {
        int L = (int)cycles[c].size();
        if (cycleRes[c] != -1) {
            int r = cycleRes[c];
            for (int j = 0; j < L; ++j) {
                out[cycles[c][j]] = cycles[c][(j + r) % L];
            }
        } else {
            // check if L divides M
            bool divides = true;
            int tmp = L;
            while (tmp > 1) {
                int p = spf[tmp];
                int e = 0;
                while (tmp % p == 0) {
                    tmp /= p;
                    ++e;
                }
                if (maxExp[p] < e) {
                    divides = false;
                    break;
                }
            }
            if (divides) {
                // compute k mod L by CRT over prime powers p^e || L
                long long x = 0, curMod = 1;
                int tmp2 = L;
                while (tmp2 > 1) {
                    int p = spf[tmp2];
                    int e = 0; long long pe = 1;
                    while (tmp2 % p == 0) { tmp2 /= p; ++e; pe *= p; }
                    long long auth = maxRes[p] % pe;
                    long long diff = (auth - x) % pe;
                    if (diff < 0) diff += pe;
                    long long inv = inv_mod(curMod % pe, pe);
                    long long t = (diff * inv) % pe;
                    x += curMod * t;
                    curMod *= pe;
                    x %= curMod;
                }
                int r = (int)x;
                for (int j = 0; j < L; ++j) {
                    out[cycles[c][j]] = cycles[c][(j + r) % L];
                }
            } else {
                // leave -1
            }
        }
    }

    for (int i = 0; i < N; ++i) {
        if (i) cout << ' ';
        cout << out[i];
    }
    cout << '\n';

    return 0;
}
