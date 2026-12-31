#include <bits/stdc++.h>
using namespace std;
// ABC470 C: maintain XOR of A under "increment one" and "decrement all positives"
// For each bit b keep parity of counts of values per residue class mod 2^(b+1);
// a global rotation offset makes the bulk decrement O(1) per bit.
static const int BMAX = 20;              // bits 0..19, 2^20 exceeds max value
int SB[BMAX];                            // class count = 2^(b+1)
int offB[BMAX];                          // rotation offset per bit
int stIdx[BMAX];                         // start of the "bit set" window in stored coords
int baseIdx[BMAX];                       // slice start inside arr
static vector<unsigned char> arr;
int ansBit[BMAX];
inline void flipCls(int b, int v) {      // toggle parity of class v mod 2^(b+1)
    int idx = (int)(((long long)v + offB[b]) % SB[b]);
    arr[baseIdx[b] + idx] ^= 1;
    int d = idx - stIdx[b]; if (d < 0) d += SB[b];
    if (d < (SB[b] >> 1)) ansBit[b] ^= 1;
}
inline void shiftAll() {                 // decrement every stored (positive) value
    for (int b = 0; b < BMAX; b++) {
        int s = stIdx[b], sz = SB[b], half = sz >> 1;
        int enter = s + half; if (enter >= sz) enter -= sz;
        ansBit[b] ^= arr[baseIdx[b] + s] ^ arr[baseIdx[b] + enter];
        offB[b]++; if (offB[b] == sz) offB[b] = 0;
        stIdx[b] = s + 1; if (stIdx[b] >= sz) stIdx[b] = 0;
    }
}
int main() {
    int N, Q;
    if (scanf("%d %d", &N, &Q) != 2) return 0;
    int total = 0;
    for (int b = 0; b < BMAX; b++) {
        SB[b] = 1 << (b + 1);
        baseIdx[b] = total; total += SB[b];
        offB[b] = 0;
        stIdx[b] = (0 + (1 << b)) % SB[b];
    }
    arr.assign(total, 0);
    vector<long long> baseVal(N + 1, 0);
    long long g = 0;                     // number of decrement-all operations so far
    string out; out.reserve((size_t)Q * 8);
    char buf[24];
    for (int qi = 0; qi < Q; qi++) {
        int tp; scanf("%d", &tp);
        if (tp == 1) {
            int x; scanf("%d", &x);
            long long cur = baseVal[x] - g; if (cur < 0) cur = 0;
            if (cur == 0) {                            // zero element starts to exist
                baseVal[x] = g + 1;
                for (int b = 0; b < BMAX; b++) flipCls(b, 1);
            } else {
                for (int b = 0; b < BMAX; b++) flipCls(b, (int)(cur % SB[b]));
                baseVal[x] = cur + 1 + g;
                long long nv = cur + 1;
                for (int b = 0; b < BMAX; b++) flipCls(b, (int)(nv % SB[b]));
            }
        } else {
            int p = arr[baseIdx[BMAX - 1] + (int)(((1LL + offB[BMAX - 1]) % SB[BMAX - 1]))];
            if (p) for (int b = 0; b < BMAX; b++) flipCls(b, 1);   // value 1 -> 0
            shiftAll();
            g++;
        }
        int ans = 0;
        for (int b = 0; b < BMAX; b++) if (ansBit[b]) ans |= (1 << b);
        int len = snprintf(buf, sizeof(buf), "%d\n", ans);
        out.append(buf, len);
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
