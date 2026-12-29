#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef unsigned long long ull;
static int expo[10][4] = {
    {0,0,0,0},{0,0,0,0},{1,0,0,0},{0,1,0,0},{2,0,0,0},{0,0,1,0},
    {1,1,0,0},{0,0,0,1},{3,0,0,0},{0,2,0,0}
};
static const int DA = 55, DB = 37, DC = 19, DD = 19;
static vector<int> idOf;
static inline int denseIdx(int a, int b, int c, int d) {
    return ((a * DB + b) * DC + c) * DD + d;
}
static vector<array<int,4> > states;
static vector<vector<ll> > cntv, cumv;
static vector<unsigned long long> prodv;
static vector<int> layerIds[19];
static ull countFor(int pid, ull M) {
    if (M == 0) return 0;
    string s = to_string(M);
    int len = (int)s.size();
    ull res = (len >= 2) ? (ull)cumv[len-1][pid] : 0;
    int pa = 0, pb = 0, pc = 0, pd = 0;
    const int p0 = states[pid][0], p1 = states[pid][1], p2 = states[pid][2], p3 = states[pid][3];
    for (int i = 0; i < len; i++) {
        int cur = s[i] - '0';
        int rem = len - i - 1;
        for (int d = 1; d < cur; d++) {
            int na = pa + expo[d][0], nb = pb + expo[d][1], nc = pc + expo[d][2], nd = pd + expo[d][3];
            if (na > p0 || nb > p1 || nc > p2 || nd > p3) continue;
            int need = denseIdx(p0 - na, p1 - nb, p2 - nc, p3 - nd);
            int nid = idOf[need];
            if (nid >= 0) res += (ull)cntv[rem][nid];
        }
        if (cur == 0) return res;
        pa += expo[cur][0]; pb += expo[cur][1]; pc += expo[cur][2]; pd += expo[cur][3];
        if (pa > p0 || pb > p1 || pc > p2 || pd > p3) return res;
    }
    if (pa == p0 && pb == p1 && pc == p2 && pd == p3) res++;
    return res;
}
static ull F(ull X) {
    if (X == 0) return 0;
    ull res = 0;
    for (int pid = 0; pid < (int)states.size(); pid++) {
        ull p = prodv[pid];
        if (p > X) continue;
        res += countFor(pid, X / p);
    }
    return res;
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    idOf.assign(DA * DB * DC * DD, -1);
    states.push_back(array<int,4>{0,0,0,0});
    idOf[denseIdx(0,0,0,0)] = 0;
    layerIds[0].push_back(0);
    for (int len = 1; len <= 18; len++) {
        vector<int> nxt;
        for (int pid : layerIds[len-1]) {
            for (int d = 1; d <= 9; d++) {
                array<int,4> t;
                for (int k = 0; k < 4; k++) t[k] = states[pid][k] + expo[d][k];
                int di = denseIdx(t[0], t[1], t[2], t[3]);
                int nid = idOf[di];
                if (nid < 0) {
                    nid = (int)states.size();
                    idOf[di] = nid;
                    states.push_back(t);
                }
                nxt.push_back(nid);
            }
        }
        sort(nxt.begin(), nxt.end());
        nxt.erase(unique(nxt.begin(), nxt.end()), nxt.end());
        layerIds[len] = nxt;
    }
    int S = (int)states.size();
    cntv.assign(19, vector<ll>(S, 0));
    cumv.assign(19, vector<ll>(S, 0));
    cntv[0][0] = 1;
    for (int len = 1; len <= 18; len++) {
        for (int pid : layerIds[len-1]) {
            ll c = cntv[len-1][pid];
            if (!c) continue;
            for (int d = 1; d <= 9; d++) {
                array<int,4> t;
                for (int k = 0; k < 4; k++) t[k] = states[pid][k] + expo[d][k];
                int nid = idOf[denseIdx(t[0], t[1], t[2], t[3])];
                cntv[len][nid] += c;
            }
        }
    }
    for (int pid = 0; pid < S; pid++) {
        ll acc = 0;
        for (int len = 1; len <= 18; len++) {
            acc += cntv[len][pid];
            cumv[len][pid] = acc;
        }
    }
    prodv.resize(S);
    for (int pid = 0; pid < S; pid++) {
        ull p = 1;
        for (int i = 0; i < states[pid][0]; i++) p *= 2;
        for (int i = 0; i < states[pid][1]; i++) p *= 3;
        for (int i = 0; i < states[pid][2]; i++) p *= 5;
        for (int i = 0; i < states[pid][3]; i++) p *= 7;
        prodv[pid] = p;
    }
    int T;
    if (!(cin >> T)) return 0;
    while (T--) {
        ull A, B;
        cin >> A >> B;
        cout << (F(B) - F(A - 1)) << "\n";
    }
    return 0;
}
