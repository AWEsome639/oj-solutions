#include <bits/stdc++.h>
using namespace std;

static const int MOD = 5000000;
static const int MAXX = 100002;
static int N, K;
static vector<vector<int> > bit;

static void bitAdd(int len, int idx, int val) {
    for (int i = idx; i <= MAXX; i += i & -i) {
        int nv = bit[len][i] + val;
        if (nv >= MOD) nv -= MOD;
        bit[len][i] = nv;
    }
}
static int bitSum(int len, int idx) {
    int s = 0;
    for (int i = idx; i > 0; i -= i & -i) {
        s += bit[len][i];
        if (s >= MOD) s -= MOD;
    }
    return s;
}

int main() {
    if (scanf("%d %d", &N, &K) != 2) return 0;
    bit.assign(K + 1, vector<int>(MAXX + 1, 0));
    for (int i = 0; i < N; i++) {
        int x;
        scanf("%d", &x);
        int idx = x + 1;
        for (int len = K; len >= 2; len--) {
            int cnt = bitSum(len - 1, idx - 1);
            if (cnt) bitAdd(len, idx, cnt);
        }
        bitAdd(1, idx, 1);
    }
    printf("%d\n", bitSum(K, MAXX) % MOD);
    return 0;
}
