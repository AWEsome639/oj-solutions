#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
static ll egcd(ll a, ll b, ll &x, ll &y) {
    if (b == 0) { x = 1; y = 0; return a; }
    ll x1, y1; ll g = egcd(b, a % b, x1, y1);
    x = y1; y = x1 - (a / b) * y1; return g;
}
static int gcdInt(int a, int b) { while (b) { int t = a % b; a = b; b = t; } return a; }
static ll modInv(ll a, ll mod) {
    if (mod == 1) return 0;
    ll x, y; egcd(a, mod, x, y);
    x %= mod; if (x < 0) x += mod; return x;
}
static vector<int> parentSlot, parentCoset;
static int findSlot(int x) {
    int r = x;
    while (parentSlot[r] != r) r = parentSlot[r];
    while (parentSlot[x] != r) { int nx = parentSlot[x]; parentSlot[x] = r; x = nx; }
    return r;
}
static int findCoset(int x) {
    int r = x;
    while (parentCoset[r] != r) r = parentCoset[r];
    while (parentCoset[x] != r) { int nx = parentCoset[x]; parentCoset[x] = r; x = nx; }
    return r;
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    int T;
    if (!(cin >> T)) return 0;
    while (T--) {
        int N, M, q, p, m, d;
        cin >> N >> M >> q >> p >> m >> d;
        if (N <= 1) { cout << 0 << "\n"; continue; }
        M %= N;
        int g = gcdInt(d, N);
        int S = N / g;
        int dp = d / g;
        ll inv = modInv(dp % S, S);
        // slots for each coset b=0..g-1: h=0..S-1 plus sentinel h=S at base+S
        int stride = S + 1;
        parentSlot.assign(g * stride, 0);
        for (int b = 0; b < g; b++) {
            int base = b * stride;
            for (int h = 0; h <= S; h++) parentSlot[base + h] = base + h;
        }
        parentCoset.assign(g + 1, 0);
        for (int b = 0; b <= g; b++) parentCoset[b] = b;
        vector<int> freeCnt(g, S);
        auto removeSlot = [&](int b, int h) {
            int base = b * stride;
            parentSlot[base + h] = findSlot(base + h + 1);
        };
        auto removeCoset = [&](int b) {
            parentCoset[b] = findCoset(b + 1);
        };
        int targetHole = -1;
        if (M >= 0 && M < N) {
            int bM = M % g;
            int kM = (M - bM) / g;
            int hM = (S == 1) ? 0 : (int)((ll)kM * inv % S);
            removeSlot(bM, hM);
            freeCnt[bM]--;
            if (freeCnt[bM] == 0) removeCoset(bM);
            targetHole = M;
        }
        vector<int> perm(N, 0);
        if (M < 0 || M >= N) perm[0] = 0; // placeholder, fixed later
        ll c = 0;
        for (int i = 1; i < N; i++) {
            c = (c * q + p) % m;
            int start = (int)(c % g);
            int b = findCoset(start);
            int y;
            if (b >= g) {
                b = findCoset(0);
                y = b - start + g;
            } else {
                y = b - start;
            }
            ll val = c + y;
            ll Q = (val - b) / g;
            int h0 = (S == 1) ? 0 : (int)((Q % S) * inv % S);
            int base = b * stride;
            int hs = findSlot(base + h0);
            if (hs == base + S) {
                hs = findSlot(base);
            }
            int hIdx = hs - base;
            int k = (S == 1) ? 0 : (int)((ll)hIdx * dp % S);
            int r = b + g * k;
            perm[i] = r;
            removeSlot(b, hIdx);
            freeCnt[b]--;
            if (freeCnt[b] == 0) removeCoset(b);
        }
        if (targetHole == -1) {
            // find unique remaining free slot
            for (int b = 0; b < g; b++) {
                if (freeCnt[b] > 0) {
                    int base = b * stride;
                    int hs = findSlot(base);
                    int hIdx = hs - base;
                    int k = (S == 1) ? 0 : (int)((ll)hIdx * dp % S);
                    targetHole = b + g * k;
                    break;
                }
            }
        }
        // perm[j] = target position of item initially at position j (perm[0]=hole target)
        perm[0] = targetHole;
        // cycle decomposition of permutation perm
        vector<char> vis(N, 0);
        ll moves = 0;
        for (int i = 0; i < N; i++) {
            if (vis[i]) continue;
            int cur = i, len = 0;
            bool has0 = false;
            while (!vis[cur]) {
                vis[cur] = 1;
                if (cur == 0) has0 = true;
                len++;
                cur = perm[cur];
            }
            if (has0) {
                if (len >= 2) moves += len - 1;
            } else {
                if (len >= 2) moves += len + 1;
            }
        }
        cout << moves << "\n";
    }
    return 0;
}
