#include <bits/stdc++.h>
using namespace std;
static int permsArr[720][6];
static int codeToIdx[46656];
static int swap0Idx[720][6], swap1Idx[720][6];
static int bestCost[720][64];
int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    // enumerate permutations (token at each position)
    vector<array<int,6> > perms;
    int a[6] = {0,1,2,3,4,5};
    do {
        array<int,6> p; for (int i = 0; i < 6; i++) p[i] = a[i];
        perms.push_back(p);
    } while (next_permutation(a, a + 6));
    int P = (int)perms.size();
    memset(codeToIdx, -1, sizeof(codeToIdx));
    for (int pi = 0; pi < P; pi++) {
        for (int i = 0; i < 6; i++) permsArr[pi][i] = perms[pi][i];
        int code = 0;
        for (int i = 5; i >= 0; i--) code = code * 6 + perms[pi][i];
        codeToIdx[code] = pi;
    }
    auto permIdxFrom = [&](const int* arr) -> int {
        int code = 0;
        for (int i = 5; i >= 0; i--) code = code * 6 + arr[i];
        return codeToIdx[code];
    };
    for (int pi = 0; pi < P; pi++) {
        for (int cur = 0; cur < 6; cur++) {
            int tmp[6];
            // swap cur with 0
            if (cur != 0) {
                for (int i = 0; i < 6; i++) tmp[i] = permsArr[pi][i];
                swap(tmp[cur], tmp[0]);
                swap0Idx[pi][cur] = permIdxFrom(tmp);
            } else swap0Idx[pi][cur] = pi;
            // swap cur with 5
            if (cur != 5) {
                for (int i = 0; i < 6; i++) tmp[i] = permsArr[pi][i];
                swap(tmp[cur], tmp[5]);
                swap1Idx[pi][cur] = permIdxFrom(tmp);
            } else swap1Idx[pi][cur] = pi;
        }
    }
    // BFS over (permIdx, cursor, canMask)
    const int STATES = 720 * 6 * 64;
    vector<int> dist(STATES, -1);
    vector<int> q;
    q.reserve(STATES);
    auto encode = [&](int pi, int cur, int mask) { return (pi * 6 + cur) * 64 + mask; };
    // identity permutation index
    int idPerm = 0;
    int startMask = 1 << permsArr[idPerm][0];
    int st = encode(idPerm, 0, startMask);
    dist[st] = 0; q.push_back(st);
    for (size_t head = 0; head < q.size(); head++) {
        int code = q[head];
        int tmp = code; int mask = tmp & 63; tmp >>= 6;
        int cur = tmp % 6; int pi = tmp / 6;
        int d = dist[code];
        #define PUSH(np, nc, nm) do { int ns = encode(np, nc, nm); if (dist[ns] < 0) { dist[ns] = d + 1; q.push_back(ns); } } while(0)
        if (cur > 0) {
            int nc = cur - 1;
            int tokn = permsArr[pi][nc];
            int nm = mask | (1 << tokn);
            PUSH(pi, nc, nm);
        }
        if (cur < 5) {
            int nc = cur + 1;
            int tokn = permsArr[pi][nc];
            int nm = mask | (1 << tokn);
            PUSH(pi, nc, nm);
        }
        if (cur != 0) {
            int np = swap0Idx[pi][cur];
            int movedToken = permsArr[pi][0]; // moves to cur (co-located)
            int nm = mask | (1 << movedToken);
            PUSH(np, cur, nm);
        }
        if (cur != 5) {
            int np = swap1Idx[pi][cur];
            int movedToken = permsArr[pi][5];
            int nm = mask | (1 << movedToken);
            PUSH(np, cur, nm);
        }
        #undef PUSH
    }
    // bestCost[pi][mask] = min dist over cursor and canMask superset of mask
    for (int pi = 0; pi < P; pi++) {
        for (int mask = 0; mask < 64; mask++) {
            int best = INT_MAX;
            for (int cur = 0; cur < 6; cur++) {
                int d = dist[encode(pi, cur, mask)];
                if (d >= 0 && d < best) best = d;
            }
            bestCost[pi][mask] = best;
        }
        for (int b = 0; b < 6; b++) {
            for (int mask = 0; mask < 64; mask++) {
                if (!(mask & (1 << b))) {
                    int v = bestCost[pi][mask | (1 << b)];
                    if (v < bestCost[pi][mask]) bestCost[pi][mask] = v;
                }
            }
        }
    }
    int t;
    if (!(cin >> t)) return 0;
    while (t--) {
        string sx, sy;
        cin >> sx >> sy;
        int s[6], y[6];
        for (int i = 0; i < 6; i++) { s[i] = sx[i] - '0'; y[i] = sy[i] - '0'; }
        int ans = INT_MAX;
        for (int pi = 0; pi < P; pi++) {
            int sum = 0;
            int need = 0;
            for (int pos = 0; pos < 6; pos++) {
                int tok = permsArr[pi][pos];
                int diff = s[tok] - y[pos];
                if (diff < 0) diff = -diff;
                sum += diff;
                if (diff > 0) need |= (1 << tok);
            }
            int base = bestCost[pi][need];
            if (base >= INT_MAX) continue;
            if (base + sum < ans) ans = base + sum;
        }
        cout << ans << "\n";
    }
    return 0;
}
